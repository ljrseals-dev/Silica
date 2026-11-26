#include "silica/host.hpp"
#include "../plugins/generic_gguf.hpp"
#include <iostream>
#include <memory>

int main() {
  using namespace silica;

  SilicaPipelineHost host;

  host.register_factory(std::make_unique<GenericGGUFFactory>());

  std::cout << "Plugins: ";
  for (const auto& p : host.plugins())
    std::cout << p << " ";
  std::cout << "\n";

  // Create isolated instances for every GGUF model in the seed catalog
  for (const auto& m : host.catalog()) {
    if (m.format != Format::GGUF) continue;
    try {
      auto pipe = host.create_pipeline(m.id);
      std::cout << "Created isolated pipeline for " << pipe->id()
                << "  state=" << to_string(pipe->state()) << "\n";
    } catch (const std::exception& e) {
      std::cout << "Skip " << m.id << ": " << e.what() << "\n";
    }
  }
  return 0;
}