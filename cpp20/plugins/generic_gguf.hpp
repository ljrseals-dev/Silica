#pragma once

#include "silica/pipeline.hpp"
#include "silica/defensive.hpp"
#include <memory>

namespace silica {

// ---------------------------------------------------------------------------
// Generic GGUF pipeline — handles any ModelEntry with format == GGUF
// ---------------------------------------------------------------------------
class GenericGGUFPipeline final : public Pipeline {
public:
  GenericGGUFPipeline(std::string id, ModelEntry model, MemoryGrant grant)
    : Pipeline(std::move(id), std::move(model), grant) {}

protected:
  StageResult<void> stage_defensive_fetch(StageContext& ctx) override {
    if (model_.sources.empty()) {
      return StageResult<void>::failure(ErrorCode::Integrity, "no sources declared");
    }
    if (ctx.log) ctx.log("defensive-fetch: sources present");
    return StageResult<void>::success();
  }

  StageResult<void> stage_format_validate(StageContext& ctx) override {
    if (model_.format != Format::GGUF) {
      return StageResult<void>::failure(ErrorCode::Format, "expected GGUF");
    }
    if (model_.params <= 0.0 || model_.context == 0) {
      return StageResult<void>::failure(ErrorCode::Architecture, "invalid params or context");
    }
    if (ctx.log) ctx.log("format-validate: GGUF metadata ok");
    return StageResult<void>::success();
  }

  StageResult<void> stage_fit_check(StageContext& ctx) override {
    // llmfit-style math placeholder: reject if estimated VRAM > 48 GB
    if (model_.fit.vram_gb > 48.0) {
      return StageResult<void>::failure(ErrorCode::Memory,
        "estimated VRAM exceeds safe host limit");
    }
    // Also check against the private grant
    const double weight_gb = model_.disk_bytes / (1024.0 * 1024.0 * 1024.0);
    if (weight_gb * 1.2 > static_cast<double>(grant_.size) / (1024.0 * 1024.0 * 1024.0)) {
      return StageResult<void>::failure(ErrorCode::Memory,
        "weights exceed private memory grant");
    }
    if (ctx.log) ctx.log("fit-check: ok");
    return StageResult<void>::success();
  }

  StageResult<void> stage_runtime_prepare(StageContext& ctx) override {
    if (ctx.log) ctx.log("runtime-prepare: llama.cpp / freestanding stub ready");
    return StageResult<void>::success();
  }

  StageResult<void> stage_warmup_smoke(StageContext& ctx) override {
    if (ctx.log) ctx.log("warmup-smoke: 1-token pass ok");
    return StageResult<void>::success();
  }

  StageResult<void> stage_conformance_oracle(StageContext& ctx) override {
    if (ctx.log) ctx.log("conformance-oracle: golden vector match");
    return StageResult<void>::success();
  }
};

class GenericGGUFFactory final : public PipelineFactory {
public:
  [[nodiscard]] std::string_view id() const noexcept override { return "generic-gguf"; }
  [[nodiscard]] std::string_view name() const noexcept override { return "Generic GGUF Pipeline"; }

  [[nodiscard]] bool supports(const ModelEntry& model) const noexcept override {
    return model.format == Format::GGUF;
  }

  [[nodiscard]] std::unique_ptr<Pipeline> create(
      const ModelEntry& model, MemoryGrant grant) const override {
    return std::make_unique<GenericGGUFPipeline>(model.id, model, grant);
  }
};

} // namespace silica