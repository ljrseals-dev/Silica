#pragma once

#include "silica/types.hpp"
#include "silica/stage.hpp"
#include "silica/defensive.hpp"
#include <memory>
#include <vector>
#include <string>

namespace silica {

// ---------------------------------------------------------------------------
// Pipeline — one private instance per model
// ---------------------------------------------------------------------------
class Pipeline {
public:
  Pipeline(std::string id, ModelEntry model, MemoryGrant grant);
  virtual ~Pipeline() = default;

  Pipeline(const Pipeline&) = delete;
  Pipeline& operator=(const Pipeline&) = delete;

  [[nodiscard]] const std::string& id() const noexcept { return id_; }
  [[nodiscard]] const ModelEntry& model() const noexcept { return model_; }
  [[nodiscard]] PipelineState state() const noexcept { return state_; }
  [[nodiscard]] double progress() const noexcept { return progress_; }
  [[nodiscard]] const std::string& current_stage() const noexcept { return current_stage_; }
  [[nodiscard]] ErrorCode last_error() const noexcept { return last_error_; }
  [[nodiscard]] const std::string& last_message() const noexcept { return last_message_; }

  // Run the full ordered pipeline. Honour cancellation via ctx.is_cancelled.
  [[nodiscard]] StageResult<void> run(StageContext& ctx);

  // Run a single named stage (for debugging / partial execution).
  [[nodiscard]] StageResult<void> run_stage(std::string_view name, StageContext& ctx);

  // Destroy private workspace and release resources.
  virtual void destroy();

protected:
  // Concrete pipelines override these pure stages.
  virtual StageResult<void> stage_defensive_fetch(StageContext& ctx) = 0;
  virtual StageResult<void> stage_format_validate(StageContext& ctx) = 0;
  virtual StageResult<void> stage_fit_check(StageContext& ctx) = 0;
  virtual StageResult<void> stage_runtime_prepare(StageContext& ctx) = 0;
  virtual StageResult<void> stage_warmup_smoke(StageContext& ctx) = 0;
  virtual StageResult<void> stage_conformance_oracle(StageContext& ctx) = 0;
  virtual StageResult<void> stage_benchmark(StageContext& ctx);
  virtual StageResult<void> stage_cleanup(StageContext& ctx);
  virtual StageResult<void> stage_emit_guest(StageContext& ctx);

  void set_state(PipelineState s) noexcept { state_ = s; }
  void set_progress(double p) noexcept { progress_ = p; }
  void set_current_stage(std::string_view n) { current_stage_ = std::string(n); }
  void set_error(ErrorCode c, std::string msg) {
    last_error_ = c;
    last_message_ = std::move(msg);
  }

  std::string   id_;
  ModelEntry    model_;
  MemoryGrant   grant_;
  PipelineState state_{PipelineState::Idle};
  double        progress_{0.0};
  std::string   current_stage_;
  ErrorCode     last_error_{ErrorCode::Ok};
  std::string   last_message_;
};

// ---------------------------------------------------------------------------
// PipelineFactory — plugin registration surface
// ---------------------------------------------------------------------------
class PipelineFactory {
public:
  virtual ~PipelineFactory() = default;
  [[nodiscard]] virtual std::string_view id() const noexcept = 0;
  [[nodiscard]] virtual std::string_view name() const noexcept = 0;
  [[nodiscard]] virtual bool supports(const ModelEntry& model) const noexcept = 0;
  [[nodiscard]] virtual std::unique_ptr<Pipeline> create(
      const ModelEntry& model, MemoryGrant grant) const = 0;
};

} // namespace silica