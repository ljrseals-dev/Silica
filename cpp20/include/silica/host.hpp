#pragma once

#include "silica/pipeline.hpp"
#include "silica/types.hpp"
#include <memory>
#include <unordered_map>
#include <vector>
#include <string>

namespace silica {

// ---------------------------------------------------------------------------
// SilicaPipelineHost — the growable registry
// Adding a new model = registering a new PipelineFactory. The host never changes.
// ---------------------------------------------------------------------------
class SilicaPipelineHost {
public:
  explicit SilicaPipelineHost(std::uint64_t default_memory_bytes = 1ull << 30);

  // Register a pipeline plugin. Throws if id already present.
  void register_factory(std::unique_ptr<PipelineFactory> factory);

  // List registered plugin ids.
  [[nodiscard]] std::vector<std::string> plugins() const;

  // Catalog (seed or externally supplied).
  void set_catalog(std::vector<ModelEntry> catalog);
  [[nodiscard]] const std::vector<ModelEntry>& catalog() const noexcept;

  // Create an isolated pipeline instance for a model id.
  // Chooses the most specific registered factory that supports the model.
  [[nodiscard]] std::unique_ptr<Pipeline> create_pipeline(std::string_view model_id);

  // Convenience: create + run + return result.
  [[nodiscard]] StageResult<void> run_one(std::string_view model_id);

private:
  std::uint64_t default_memory_bytes_;
  std::unordered_map<std::string, std::unique_ptr<PipelineFactory>> factories_;
  std::vector<ModelEntry> catalog_;
};

// ---------------------------------------------------------------------------
// Built-in seed catalog (subset of the llmfit models we generated prompts for)
// ---------------------------------------------------------------------------
[[nodiscard]] std::vector<ModelEntry> seed_catalog();

} // namespace silica