#include "silica/host.hpp"
#include <stdexcept>

namespace silica {

SilicaPipelineHost::SilicaPipelineHost(std::uint64_t default_memory_bytes)
  : default_memory_bytes_(default_memory_bytes)
  , catalog_(seed_catalog())
{}

void SilicaPipelineHost::register_factory(std::unique_ptr<PipelineFactory> factory) {
  const auto id = std::string(factory->id());
  if (factories_.count(id))
    throw std::runtime_error("pipeline plugin already registered: " + id);
  factories_.emplace(id, std::move(factory));
}

std::vector<std::string> SilicaPipelineHost::plugins() const {
  std::vector<std::string> out;
  out.reserve(factories_.size());
  for (const auto& [k, _] : factories_)
    out.push_back(k);
  return out;
}

void SilicaPipelineHost::set_catalog(std::vector<ModelEntry> catalog) {
  catalog_ = std::move(catalog);
}

const std::vector<ModelEntry>& SilicaPipelineHost::catalog() const noexcept {
  return catalog_;
}

std::unique_ptr<Pipeline> SilicaPipelineHost::create_pipeline(std::string_view model_id) {
  const ModelEntry* model = nullptr;
  for (const auto& m : catalog_) {
    if (m.id == model_id) {
      model = &m;
      break;
    }
  }
  if (!model)
    throw std::runtime_error("model not found in catalog: " + std::string(model_id));

  // Prefer exact-id factory, then any that claims support
  PipelineFactory* chosen = nullptr;
  if (auto it = factories_.find(model->id); it != factories_.end())
    chosen = it->second.get();
  else {
    for (const auto& [_, f] : factories_) {
      if (f->supports(*model)) {
        chosen = f.get();
        break;
      }
    }
  }

  if (!chosen)
    throw std::runtime_error("no registered pipeline plugin supports model: " + std::string(model_id));

  MemoryGrant grant{
    .base = 0x1000,
    .size = default_memory_bytes_,
    .used = 0
  };

  return chosen->create(*model, grant);
}

StageResult<void> SilicaPipelineHost::run_one(std::string_view model_id) {
  auto pipeline = create_pipeline(model_id);

  StageContext ctx;
  ctx.workspace = "/tmp/silica-" + pipeline->id();
  ctx.is_cancelled = [] { return false; };
  ctx.log = [](std::string_view msg) {
    // In production this would be instance-private
    (void)msg;
  };
  ctx.memory = {0x1000, 1ull << 30, 0};

  return pipeline->run(ctx);
}

} // namespace silica