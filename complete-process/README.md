# Silica Complete Process

End-to-end materials for **isolated, defensive, Silica-Host-2 compatible LLM pipelines** driven by the llmfit catalog.

This repository packages everything needed to:

1. Generate isolated ELF-level prompts (Silica ELF-LLM Prompt Factory)
2. Design full model pipelines (Silica-Pipeline Architect – Silica-Host-2 edition)
3. Keep every model in its own private instance with defensive loading, clear ABI, time-sliced execution, and verification oracles

## Quick start

### A. Generate or use an isolated ELF prompt

```bash
# Use any file under prompts/ as a system message
# Then talk to the agent with the User Prompt Templates inside that file
```

### B. Design a full pipeline for a model

1. Copy the contents of `meta/PIPELINE-ARCHITECT.md` into a new chat as the **system message**.
2. Say one of:
   - `Generate the pipeline for Qwen/Qwen3.5-0.8B Q8_0 GGUF`
   - `Create changed pipelines for the top 5 coding models that fit on 24 GB VRAM`
   - `Next model from the llmfit catalog`
   - `Do every model that has an unsloth GGUF source`

### C. Generate more ELF prompts

1. Copy `meta/FACTORY.md` as the system message.
2. Say `next 6` / `do all small dense` / list specific models.

## Layout

```
silica-complete-process/
├── README.md
├── LICENSE
├── meta/
│   ├── PIPELINE-ARCHITECT.md   ← combined Silica-Host-2 pipeline system prompt
│   └── FACTORY.md              ← ELF-LLM Prompt Factory
├── docs/
│   └── PHILOSOPHY.md
├── prompts/                    ← 58 full isolated Silica-ELF prompts
│   ├── 01-small-dense/
│   ├── 02-embedding/
│   ├── 03-multimodal/
│   ├── 04-moe/
│   ├── 05-large-dense/
│   ├── 06-helpers/
│   └── index.md
└── examples/
    └── example-pipeline-qwen3-0.8b.md
```

## Relation to Silica-Host-2

https://github.com/ljrseals-dev/Silica-Host-2

These materials are designed so that a finished pipeline can later emit a verified freestanding AArch64 guest image that a Silica-Host-2 Instance can load under private linear memory, time-sliced execution, and the documented hostcall ABI.

## License

MIT
