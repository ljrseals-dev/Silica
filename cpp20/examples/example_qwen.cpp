#include "silica/host.hpp"
#include "../plugins/qwen3_0_8b.hpp"
#include "../plugins/generic_gguf.hpp"
#include <iostream>
#include <memory>

int main() {
  using namespace silica;

  SilicaPipelineHost host(/*default_memory_bytes=*/1ull << 30); // 1 GiB

  // Grow the host by registration only
  host.register_factory(std::make_unique<Qwen08BFactory>());
  host.register_factory(std::make_unique<GenericGGUFFactory>());

  std::cout << "Registered plugins:\n";
  for (const auto& p : host.plugins())
    std::cout << "  " << p << "\n";

  std::cout << "\nCatalog:\n";
  for (const auto& m : host.catalog())
    std::cout << "  " << m.id << "  (" << m.params / 1e9 << "B  "
              << static_cast<int>(m.quant) << ")\n";

  std::cout << "\nRunning pipeline for qwen3-0.8b-q8_0 ...\n";
  auto result = host.run_one("qwen3-0.8b-q8_0");

  if (result.ok) {
    std::cout << "Pipeline SUCCEEDED\n";
    return 0;
  }
  std::cout << "Pipeline FAILED: " << to_string(result.code)
            << " — " << result.message << "\n";
  return 1;
}