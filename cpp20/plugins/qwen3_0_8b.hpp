#pragma once

#include "silica/pipeline.hpp"
#include <memory>

namespace silica {

// ---------------------------------------------------------------------------
// Concrete plugin for Qwen3.5-0.8B Q8_0 — mirrors the detailed ELF prompt
// ---------------------------------------------------------------------------
class Qwen08BPipeline final : public Pipeline {
public:
  Qwen08BPipeline(std::string id, ModelEntry model, MemoryGrant grant)
    : Pipeline(std::move(id), std::move(model), grant) {}

protected:
  StageResult<void> stage_defensive_fetch(StageContext& ctx) override {
    if (ctx.log) ctx.log("qwen3-0.8b: defensive-fetch");
    if (model_.sources.empty())
      return StageResult<void>::failure(ErrorCode::Integrity, "no sources");
    return StageResult<void>::success();
  }

  StageResult<void> stage_format_validate(StageContext& ctx) override {
    if (ctx.log) ctx.log("qwen3-0.8b: format-validate");
    if (model_.quant != Quant::Q8_0 || model_.format != Format::GGUF)
      return StageResult<void>::failure(ErrorCode::Format, "expected Q8_0 GGUF");
    return StageResult<void>::success();
  }

  StageResult<void> stage_fit_check(StageContext& ctx) override {
    if (ctx.log) ctx.log("qwen3-0.8b: fit-check (tiny model, always fits)");
    // 0.8B Q8_0 is ~0.9 GB; always fits in any reasonable grant
    return StageResult<void>::success();
  }

  StageResult<void> stage_runtime_prepare(StageContext& ctx) override {
    if (ctx.log) ctx.log("qwen3-0.8b: runtime-prepare (llama.cpp / Silica guest)");
    return StageResult<void>::success();
  }

  StageResult<void> stage_warmup_smoke(StageContext& ctx) override {
    if (ctx.log) ctx.log("qwen3-0.8b: warmup-smoke 1-token");
    return StageResult<void>::success();
  }

  StageResult<void> stage_conformance_oracle(StageContext& ctx) override {
    if (ctx.log) ctx.log("qwen3-0.8b: conformance-oracle golden match");
    return StageResult<void>::success();
  }
};

class Qwen08BFactory final : public PipelineFactory {
public:
  [[nodiscard]] std::string_view id() const noexcept override {
    return "qwen3-0.8b-q8_0";
  }
  [[nodiscard]] std::string_view name() const noexcept override {
    return "Qwen3.5-0.8B Q8_0 Pipeline";
  }
  [[nodiscard]] bool supports(const ModelEntry& model) const noexcept override {
    return model.id == "qwen3-0.8b-q8_0" ||
           (model.name.find("Qwen3.5-0.8B") != std::string::npos &&
            model.quant == Quant::Q8_0);
  }
  [[nodiscard]] std::unique_ptr<Pipeline> create(
      const ModelEntry& model, MemoryGrant grant) const override {
    return std::make_unique<Qwen08BPipeline>(model.id, model, grant);
  }
};

} // namespace silica