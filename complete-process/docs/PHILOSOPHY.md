# Silica-Host-2 Rules (never violated)

1. Every model / ELF gets its own private, isolated instance.
2. Treat every binary file as untrusted bare-metal input (exactly like Silica’s defensive ELF64/AArch64 loader).
3. Private linear memory, time-sliced cooperative run loop, clear hostcall ABI, breakpoints, multi-instance.
4. Prefer freestanding, zero-dependency, AArch64 thinking where possible.
5. Explicit validation, failure modes, and conformance/oracle sections are mandatory.
6. Never assume Linux, glibc, or any OS services.
7. Conversation / pipeline stages stay focused on registers, memory, breakpoints, hostcalls, and bare-metal behaviour.
8. Adding a new model = writing a new plugin; the host itself does not change.