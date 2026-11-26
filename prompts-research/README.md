# Silica ELF-LLM Research Prompts

A curated collection of **isolated, defensive, Silica-Host-2 style prompts** for bare-metal AArch64 ELF artifacts related to LLM inference, tokenization, quantization, embedding, MoE routing, and conformance.

Every prompt treats its target ELF as **untrusted bare-metal input** and forces:

- Private linear memory
- Time-sliced cooperative execution
- Explicit hostcall ABI only
- Full defensive ELF loading (mirroring Silica’s loader)
- Breakpoints / single-step
- Multi-instance isolation
- Verification / known-answer oracles
- Explicit limits

These prompts are designed to be copied into separate agent sessions (one ELF = one private chat) or used as system prompts inside a Silica-Host-2 based research harness.

## Relation to other projects

- **Silica-Host-2** — https://github.com/ljrseals-dev/Silica-Host-2  
  The underlying AArch64 emulator, defensive ELF loader, private memory, and time-sliced host.
- **llmfit** — https://github.com/AlexsJones/llmfit  
  Source of the model catalog that these prompts were generated against.
- **silica-pipeline-api** (companion package)  
  Growable pipeline host that can later consume verified guest images produced under these prompts.

## Layout

```
silica-elf-llm-research/
├── README.md
├── LICENSE
├── meta/
│   └── FACTORY.md                 # the original meta-prompt
├── docs/
│   └── PHILOSOPHY.md              # short Silica-Host-2 rules reminder
└── prompts/
    ├── 01-small-dense/            # ≤ 2 B dense instruct / chat
    ├── 02-embedding/              # embedding-only kernels
    ├── 03-multimodal/             # vision-language models
    ├── 04-moe/                    # Mixture-of-Experts
    ├── 05-large-dense/            # larger dense models
    ├── 06-helpers/                # GGUF parser, quantizer, conformance, etc.
    └── index.md                   # master list of all prompts
```

## How to use a prompt

1. Open any file under `prompts/`.
2. Copy the entire `### System Prompt` section (and optionally the checklist / ABI) into a new agent session.
3. Use the `### User Prompt Templates` as ready-made commands for that isolated session.

## Growing the collection

The original factory meta-prompt lives in `meta/FACTORY.md`.  
Feed it more model names from an llmfit catalog (or any GGUF / AWQ / etc. list) and it will emit new isolated prompts in the same format.

## License

MIT.