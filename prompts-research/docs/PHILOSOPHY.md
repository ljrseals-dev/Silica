# Silica-Host-2 Rules (never violated by any prompt in this repo)

1. Every ELF gets its own private, isolated prompt instance.
2. Treat every ELF as untrusted bare-metal input (exactly like Silica’s defensive ELF64/AArch64 loader).
3. Each prompt assumes the ELF will be loaded and executed under a Silica-style host (private linear memory, time-sliced run loop, clear hostcall ABI, breakpoints, multi-instance).
4. Prefer freestanding, zero-dependency, AArch64 ELF thinking.
5. Every prompt includes explicit validation, failure modes, and a conformance/oracle section.
6. Keep each generated prompt self-contained so it can be copied into its own chat or agent.
7. Never assume Linux, glibc, or any OS services.
8. Conversation stays focused on registers, memory, breakpoints, hostcalls, and bare-metal behaviour.