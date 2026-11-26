# Silica Full Expanded Repository

This is the **fully expanded** tree — nothing is condensed.

```
silica-full-expanded/
│
├── README.md                          ← you are here
│
├── complete-process/                  ← end-to-end package
│   ├── README.md
│   ├── LICENSE
│   ├── meta/
│   │   ├── PIPELINE-ARCHITECT.md      ← combined Silica-Host-2 pipeline system prompt
│   │   └── FACTORY.md                 ← ELF-LLM Prompt Factory
│   ├── docs/
│   │   └── PHILOSOPHY.md
│   ├── examples/
│   │   └── example-pipeline-qwen3-0.8b.md
│   └── prompts/                       ← 58 FULL detailed Silica-ELF prompts
│       ├── index.md
│       ├── 01-small-dense/            (25 prompts)
│       │   ├── qwen3-0.8b-q8_0.md
│       │   ├── llama-3.2-1b-instruct.md
│       │   ├── unsloth-llama-3.2-1b-instruct.md
│       │   ├── ... (all 25 files present)
│       ├── 02-embedding/              (2 prompts)
│       ├── 03-multimodal/             (5 prompts)
│       ├── 04-moe/                    (5 prompts)
│       ├── 05-large-dense/            (11 prompts)
│       └── 06-helpers/                (10 prompts)
│
├── cpp20/                             ← real C++20 implementation
│   ├── CMakeLists.txt
│   ├── README.md
│   ├── LICENSE
│   ├── include/silica/
│   │   ├── types.hpp
│   │   ├── defensive.hpp
│   │   ├── stage.hpp
│   │   ├── pipeline.hpp
│   │   └── host.hpp
│   ├── src/
│   │   ├── defensive.cpp              ← full ELF64/AArch64 checklist
│   │   ├── pipeline.cpp
│   │   ├── host.cpp
│   │   ├── catalog.cpp
│   │   └── stage.cpp
│   ├── plugins/
│   │   ├── generic_gguf.hpp
│   │   └── qwen3_0_8b.hpp
│   └── examples/
│       ├── example_qwen.cpp
│       └── example_registry.cpp
│
└── prompts-research/                  ← original research prompt tree (same 58 prompts)
    ├── README.md
    ├── LICENSE
    ├── meta/FACTORY.md
    ├── docs/PHILOSOPHY.md
    └── prompts/                       (identical content to complete-process/prompts)
```

## Counts

- **58** full, exhaustive Silica-ELF prompt files (every section filled)
- **C++20** library with defensive loader, stage machine, plugin host
- **Pipeline Architect** system prompt (Silica-Host-2 edition)
- **ELF Prompt Factory** meta-prompt
- **Example pipeline** for Qwen3.5-0.8B

## How to use

### 1. Isolated ELF prompt
Open any file under `complete-process/prompts/.../*.md`, copy the System Prompt section into a new chat.

### 2. Design a full pipeline
Copy `complete-process/meta/PIPELINE-ARCHITECT.md` as system message, then ask for a model.

### 3. Build the C++20 code
```bash
cd cpp20
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

## Relation to Silica-Host-2
https://github.com/ljrseals-dev/Silica-Host-2

All materials are designed so a finished pipeline can emit a verified freestanding AArch64 guest image that Silica-Host-2 can load.
