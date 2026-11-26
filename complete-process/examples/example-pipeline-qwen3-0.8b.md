# Example Pipeline Output

(What the Silica-Pipeline Architect produces when you ask for a concrete model)

SILICA-PIPELINE v1 — isolated instance ready

### Model
- Name: Qwen/Qwen3.5-0.8B
- Provider: Alibaba
- Parameters: 0.873 B
- Quant: Q8_0
- Format: GGUF
- Context: 262144
- MoE: false
- Sources: typical GGUF mirrors (Unsloth, bartowski, official, etc.)
- Target hardware assumptions: fits comfortably in ≤ 2 GB VRAM / unified memory (Perfect fit on the machine shown in the llmfit screenshot)

### Pipeline Stages (ordered)

1. **Defensive Fetch & Integrity**
   - Responsibility: Download (or locate) the GGUF and verify size + cryptographic hash.
   - Inputs / Outputs: URL or local path → verified file path + hash
   - Isolation: private workspace directory only
   - Failure modes: INTEGRITY, NETWORK, SIZE
   - Verification: hash matches published value

2. **Format & Architecture Validation**
   - Responsibility: Parse GGUF header, confirm architecture, quant, tensor list, no corruption.
   - Inputs / Outputs: verified file → validated metadata struct
   - Isolation: read-only mapping of the file
   - Failure modes: FORMAT, ARCHITECTURE, CORRUPT
   - Verification: magic, version, tensor count, known key-values

3. **Memory Footprint & Fit Check**
   - Responsibility: Compute weight + KV size at target context using llmfit-style math; reject if it exceeds granted private memory.
   - Inputs / Outputs: metadata + desired context → fit decision + required bytes
   - Isolation: pure function, no side effects
   - Failure modes: MEMORY
   - Verification: numbers match independent calculator

4. **Runtime Environment Preparation**
   - Responsibility: Prepare llama.cpp (or freestanding AArch64 guest image) with the correct model path, ngl, context, etc.
   - Inputs / Outputs: validated metadata → ready-to-run command line or Silica guest image
   - Isolation: private process / private Silica instance
   - Failure modes: RUNTIME
   - Verification: process starts and reports model loaded

5. **Warm-up + Smoke Test**
   - Responsibility: Run a 1-token generation and confirm non-empty, well-formed output.
   - Inputs / Outputs: ready runtime → smoke result
   - Isolation: same private instance
   - Failure modes: SMOKE
   - Verification: output length > 0 and no crash

6. **Conformance / Known-Answer Suite**
   - Responsibility: Run a fixed prompt and compare logits or text against a golden vector.
   - Inputs / Outputs: ready runtime → pass/fail + diff
   - Isolation: same private instance
   - Failure modes: ORACLE
   - Verification: exact or tolerance match to golden

7. **Optional Benchmark & Share**
   - Responsibility: Measure tok/s under the time-sliced loop and optionally emit a shareable result.
   - Inputs / Outputs: ready runtime → tok/s, cycles, host_yield count
   - Isolation: same private instance
   - Failure modes: none (best-effort)
   - Verification: numbers are finite and within expected range

8. **Cleanup / Snapshot**
   - Responsibility: Tear down temporary files or keep a verified snapshot for later Silica-Host-2 loading.
   - Inputs / Outputs: workspace state → clean or snapshot path
   - Isolation: private workspace only
   - Failure modes: none critical
   - Verification: workspace is either empty or contains only the declared snapshot

9. **(Optional) Emit Silica-Host-2 compatible guest image**
   - Responsibility: Package a minimal freestanding AArch64 ELF (or verified weight mapping descriptor) that a Silica-Host-2 Instance can load under private linear memory.
   - Inputs / Outputs: validated model → guest image path + hostcall surface description
   - Isolation: the guest image is itself treated as untrusted input by Silica-Host-2
   - Failure modes: EMIT
   - Verification: Silica defensive loader accepts the image

### Host Integration
- Register as a SilicaPipeline plugin with a unique id (e.g. `qwen3-0.8b-q8_0`).
- On `createInstance` the host grants a private linear memory region sized according to the fit-check stage.
- The time-sliced scheduler runs the guest (or the llama.cpp process) in ≤ 8 ms quanta with cooperative `host_yield`.
- Breakpoints and single-step are available if the guest is a real AArch64 ELF.
- Allowed hostcalls: alloc, free, map_readonly, copy_in/out, cycle counter, log, yield, random.

### Minimal Implementation Sketch
- Language: TypeScript or Python for the pipeline orchestrator; optional C for a freestanding guest stub.
- Key idea: each stage is a pure-ish async function returning `{ ok, code, data }`.
- Keep the whole orchestrator under a few hundred lines; model-specific knowledge lives in a tiny plugin file.
- Final optional stage can write a Silica-compatible ELF or a descriptor that Silica-Host-2’s defensive loader will accept.

### Limits & Honesty
- This pipeline does not claim to run the model if the fit-check stage says the private memory grant is insufficient.
- It does not provide networking, filesystems, or any OS service inside a freestanding guest.
- Long-context (262 k) will only be attempted if the remaining private memory after weights allows it; otherwise the pipeline reports the actual achievable context.
- No guarantee of bit-exact match to every possible upstream quantisation tool; the oracle uses a fixed golden vector for the chosen quant.
