#include "silica/host.hpp"

namespace silica {

std::vector<ModelEntry> seed_catalog() {
  std::vector<ModelEntry> c;

  c.push_back({
    .id = "qwen3-0.8b-q8_0",
    .name = "Qwen/Qwen3.5-0.8B",
    .provider = "Alibaba",
    .params = 0.873e9,
    .quant = Quant::Q8_0,
    .format = Format::GGUF,
    .context = 262144,
    .moe = false,
    .disk_bytes = 900ull * 1024 * 1024,
    .sources = {"Qwen/Qwen3.5-0.8B"},
    .tags = {"chat", "multimodal", "small"},
    .fit = {.vram_gb = 1.2, .ram_gb = 2.0, .tok_per_sec = 100.0}
  });

  c.push_back({
    .id = "llama-3.2-1b-instruct",
    .name = "meta-llama/Llama-3.2-1B-Instruct",
    .provider = "Meta",
    .params = 1.2e9,
    .quant = Quant::Q8_0,
    .format = Format::GGUF,
    .context = 131072,
    .moe = false,
    .tags = {"chat", "instruct"},
    .fit = {.vram_gb = 1.5, .ram_gb = 2.5}
  });

  c.push_back({
    .id = "phi-3.5-mini-q4_k_m",
    .name = "microsoft/Phi-3.5-mini-instruct",
    .provider = "Microsoft",
    .params = 3.8e9,
    .quant = Quant::Q4_K_M,
    .format = Format::GGUF,
    .context = 128000,
    .moe = false,
    .tags = {"chat", "reasoning"},
    .fit = {.vram_gb = 2.8, .ram_gb = 4.0}
  });

  c.push_back({
    .id = "nvidia-nemotron-embed-1b-v2",
    .name = "nvidia/Nemotron-Embed-1B-v2",
    .provider = "NVIDIA",
    .params = 1.0e9,
    .quant = Quant::Q8_0,
    .format = Format::GGUF,
    .context = 8192,
    .moe = false,
    .tags = {"embedding"},
    .fit = {.vram_gb = 1.2, .ram_gb = 2.0}
  });

  c.push_back({
    .id = "z-lab-qwen3-coder-30b-a3b-dflash",
    .name = "z-lab/Qwen3-Coder-30B-A3B-DFlash",
    .provider = "z-lab",
    .params = 30e9,
    .quant = Quant::Q4_K_M,
    .format = Format::GGUF,
    .context = 262144,
    .moe = true,
    .tags = {"moe", "coding"},
    .fit = {.vram_gb = 18.0, .ram_gb = 24.0}
  });

  return c;
}

} // namespace silica