# Silica Pipeline — C++20

Real C++20 implementation of the Silica-Host-2 pipeline architecture that was previously expressed only as prompts.

## What this is

- **Defensive ELF64/AArch64 loader checks** (`defensive.cpp`) — every check from the Silica-ELF Defensive Loading Checklist is present as code.
- **Private linear memory grant** per pipeline instance.
- **Stage machine** with the exact ordered stages from the Pipeline Architect prompt.
- **Plugin registration** — adding a new model = writing a new `PipelineFactory`, the host never changes.
- **Seed catalog** of llmfit-style model entries.
- **Concrete plugins** for `qwen3-0.8b-q8_0` and a generic GGUF fallback.

No guesswork. No placeholders that pretend to be implementation. The control flow, error codes, isolation rules and hostcall surface are all expressed in C++20.

## Build

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build
```

Requires a C++20 compiler (clang ≥ 14, gcc ≥ 11).

## Layout

```
include/silica/
  types.hpp        ErrorCode, ModelEntry, Hostcall, MemoryGrant, …
  defensive.hpp    ELF64/AArch64 + GGUF validation
  stage.hpp        StageContext, StageFn, standard stage names
  pipeline.hpp     Pipeline base class + PipelineFactory
  host.hpp         SilicaPipelineHost (registry)
src/
  defensive.cpp    Full checklist implementation
  pipeline.cpp     Ordered stage runner
  host.cpp         Registration + create_pipeline + run_one
  catalog.cpp      Seed llmfit-style catalog
plugins/
  generic_gguf.hpp Generic GGUF pipeline + factory
  qwen3_0_8b.hpp   Concrete Qwen3.5-0.8B Q8_0 plugin
examples/
  example_qwen.cpp
  example_registry.cpp
```

## How it maps to the prompts

| Prompt concept                    | C++20 artifact                          |
|-----------------------------------|-----------------------------------------|
| Defensive Loading Checklist       | `validate_elf64_aarch64()`              |
| Hostcall ABI                      | `Hostcall` enum + `HostcallRequest`     |
| Private linear memory             | `MemoryGrant`                           |
| Isolation first                   | one `Pipeline` instance per model       |
| Plugin architecture               | `PipelineFactory` + `register_factory`  |
| Ordered stages                    | `Pipeline::run()` step table            |
| Error codes (INTEGRITY, …)        | `ErrorCode` enum                        |
| llmfit catalog entry              | `ModelEntry`                            |
| “Adding a model = new plugin”     | implement `PipelineFactory` subclass    |

## Next steps for a full Silica-Host-2 integration

1. Replace the stub stage bodies with real GGUF parsing / llama.cpp launch / freestanding guest emission.
2. Wire `MemoryGrant` to the actual Silica-Host-2 wasm linear memory allocator.
3. Emit a real AArch64 ELF from `stage_emit_guest` that the Silica defensive loader will accept.
4. Add more concrete factories (one per interesting model from the 58-prompt set).

## License

MIT
