#pragma once

#include "silica/types.hpp"
#include <span>
#include <cstdint>

namespace silica {

// ---------------------------------------------------------------------------
// Defensive ELF64 / AArch64 loader checks
// Mirrors the exact checklist from every Silica-ELF prompt.
// ---------------------------------------------------------------------------

struct Elf64Ehdr {
  std::uint8_t  e_ident[16];
  std::uint16_t e_type;
  std::uint16_t e_machine;
  std::uint32_t e_version;
  std::uint64_t e_entry;
  std::uint64_t e_phoff;
  std::uint64_t e_shoff;
  std::uint32_t e_flags;
  std::uint16_t e_ehsize;
  std::uint16_t e_phentsize;
  std::uint16_t e_phnum;
  std::uint16_t e_shentsize;
  std::uint16_t e_shnum;
  std::uint16_t e_shstrndx;
};

struct Elf64Phdr {
  std::uint32_t p_type;
  std::uint32_t p_flags;
  std::uint64_t p_offset;
  std::uint64_t p_vaddr;
  std::uint64_t p_paddr;
  std::uint64_t p_filesz;
  std::uint64_t p_memsz;
  std::uint64_t p_align;
};

// Constants from the System V ABI / AArch64
inline constexpr std::uint8_t  ELFMAG0 = 0x7F;
inline constexpr std::uint8_t  ELFMAG1 = 'E';
inline constexpr std::uint8_t  ELFMAG2 = 'L';
inline constexpr std::uint8_t  ELFMAG3 = 'F';
inline constexpr std::uint8_t  ELFCLASS64 = 2;
inline constexpr std::uint8_t  ELFDATA2LSB = 1;
inline constexpr std::uint8_t  EV_CURRENT = 1;
inline constexpr std::uint16_t EM_AARCH64 = 183;
inline constexpr std::uint16_t ET_EXEC = 2;
inline constexpr std::uint16_t ET_DYN  = 3;
inline constexpr std::uint32_t PT_LOAD    = 1;
inline constexpr std::uint32_t PT_INTERP  = 3;
inline constexpr std::uint32_t PT_DYNAMIC = 2;
inline constexpr std::uint32_t PF_X = 1;
inline constexpr std::uint32_t PF_W = 2;
inline constexpr std::uint32_t PF_R = 4;

struct DefensiveResult {
  bool ok{false};
  ErrorCode code{ErrorCode::Unknown};
  std::string message;
  std::uint64_t entry{0};
  std::uint64_t image_size{0};
};

// Validate a raw byte span as an ELF64 little-endian AArch64 image.
// Performs every check listed in the Silica-ELF Defensive Loading Checklist.
[[nodiscard]] DefensiveResult validate_elf64_aarch64(
    std::span<const std::uint8_t> image,
    std::uint64_t private_memory_limit) noexcept;

// Simple GGUF magic check (first 4 bytes == "GGUF")
[[nodiscard]] DefensiveResult validate_gguf_header(
    std::span<const std::uint8_t> image) noexcept;

} // namespace silica