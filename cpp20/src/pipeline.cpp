#include "silica/pipeline.hpp"

namespace silica {

Pipeline::Pipeline(std::string id, ModelEntry model, MemoryGrant grant)
  : id_(std::move(id))
  , model_(std::move(model))
  , grant_(grant)
{}

StageResult<void> Pipeline::run(StageContext& ctx) {
  state_ = PipelineState::Running;
  progress_ = 0.0;
  last_error_ = ErrorCode::Ok;
  last_message_.clear();

  struct Step {
    std::string_view name;
    StageResult<void> (Pipeline::*fn)(StageContext&);
  };

  const Step steps[] = {
    {kStageDefensiveFetch,    &Pipeline::stage_defensive_fetch},
    {kStageFormatValidate,    &Pipeline::stage_format_validate},
    {kStageFitCheck,          &Pipeline::stage_fit_check},
    {kStageRuntimePrepare,    &Pipeline::stage_runtime_prepare},
    {kStageWarmupSmoke,       &Pipeline::stage_warmup_smoke},
    {kStageConformanceOracle, &Pipeline::stage_conformance_oracle},
    {kStageBenchmark,         &Pipeline::stage_benchmark},
    {kStageCleanup,           &Pipeline::stage_cleanup},
    {kStageEmitGuest,         &Pipeline::stage_emit_guest},
  };

  const std::size_t n = sizeof(steps) / sizeof(steps[0]);

  for (std::size_t i = 0; i < n; ++i) {
    if (ctx.is_cancelled && ctx.is_cancelled()) {
      state_ = PipelineState::Cancelled;
      set_error(ErrorCode::Cancelled, "aborted by caller");
      return StageResult<void>::failure(ErrorCode::Cancelled, last_message_);
    }

    current_stage_ = std::string(steps[i].name);
    progress_ = static_cast<double>(i) / static_cast<double>(n);

    if (ctx.log)
      ctx.log(std::string("stage ") + current_stage_);

    auto result = (this->*steps[i].fn)(ctx);
    if (!result.ok) {
      state_ = PipelineState::Failed;
      set_error(result.code, result.message);
      return result;
    }
  }

  progress_ = 1.0;
  state_ = PipelineState::Succeeded;
  return StageResult<void>::success(1.0);
}

StageResult<void> Pipeline::run_stage(std::string_view name, StageContext& ctx) {
  current_stage_ = std::string(name);

  if (name == kStageDefensiveFetch)    return stage_defensive_fetch(ctx);
  if (name == kStageFormatValidate)    return stage_format_validate(ctx);
  if (name == kStageFitCheck)          return stage_fit_check(ctx);
  if (name == kStageRuntimePrepare)    return stage_runtime_prepare(ctx);
  if (name == kStageWarmupSmoke)       return stage_warmup_smoke(ctx);
  if (name == kStageConformanceOracle) return stage_conformance_oracle(ctx);
  if (name == kStageBenchmark)         return stage_benchmark(ctx);
  if (name == kStageCleanup)           return stage_cleanup(ctx);
  if (name == kStageEmitGuest)         return stage_emit_guest(ctx);

  return StageResult<void>::failure(ErrorCode::Unknown, "unknown stage");
}

void Pipeline::destroy() {
  state_ = PipelineState::Idle;
  progress_ = 0.0;
  current_stage_.clear();
}

StageResult<void> Pipeline::stage_benchmark(StageContext&) {
  // Optional — default success
  return StageResult<void>::success();
}

StageResult<void> Pipeline::stage_cleanup(StageContext&) {
  return StageResult<void>::success();
}

StageResult<void> Pipeline::stage_emit_guest(StageContext&) {
  // Optional — default success (no guest image emitted)
  return StageResult<void>::success();
}

} // namespace silica