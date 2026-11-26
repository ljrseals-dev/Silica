#include "silica/defensive.hpp"
#include <cstring>

namespace silica {

DefensiveResult validate_elf64_aarch64(
    std::span<const std::uint8_t> image,
    std::uint64_t private_memory_limit) noexcept
{
  DefensiveResult r;

  if (image.size() < sizeof(Elf64Ehdr)) {
    r.code = ErrorCode::Size;
    r.message = "image smaller than ELF64 header";
    return r;
  }

  Elf64Ehdr hdr{};
  std::memcpy(&hdr, image.data(), sizeof(hdr));

  // Magic
  if (hdr.e_ident[0] != ELFMAG0 || hdr.e_ident[1] != ELFMAG1 ||
      hdr.e_ident[2] != ELFMAG2 || hdr.e_ident[3] != ELFMAG3) {
    r.code = ErrorCode::Format;
    r.message = "bad ELF magic";
    return r;
  }

  // Class, data, version
  if (hdr.e_ident[4] != ELFCLASS64) {
    r.code = ErrorCode::Architecture;
    r.message = "not ELFCLASS64";
    return r;
  }
  if (hdr.e_ident[5] != ELFDATA2LSB) {
    r.code = ErrorCode::Architecture;
    r.message = "not little-endian";
    return r;
  }
  if (hdr.e_ident[6] != EV_CURRENT) {
    r.code = ErrorCode::Format;
    r.message = "unsupported ELF version";
    return r;
  }

  // Machine
  if (hdr.e_machine != EM_AARCH64) {
    r.code = ErrorCode::Architecture;
    r.message = "not EM_AARCH64";
    return r;
  }

  // Type
  if (hdr.e_type != ET_EXEC && hdr.e_type != ET_DYN) {
    r.code = ErrorCode::Format;
    r.message = "type must be ET_EXEC or ET_DYN";
    return r;
  }

  // Program headers
  if (hdr.e_phoff == 0 || hdr.e_phnum == 0) {
    r.code = ErrorCode::Format;
    r.message = "no program headers";
    return r;
  }
  if (hdr.e_phentsize != sizeof(Elf64Phdr)) {
    r.code = ErrorCode::Format;
    r.message = "unexpected program header size";
    return r;
  }

  const std::uint64_t ph_end = hdr.e_phoff + static_cast<std::uint64_t>(hdr.e_phnum) * hdr.e_phentsize;
  if (ph_end > image.size()) {
    r.code = ErrorCode::Size;
    r.message = "program headers out of image bounds";
    return r;
  }

  bool entry_in_x = false;
  std::uint64_t max_vaddr = 0;

  for (std::uint16_t i = 0; i < hdr.e_phnum; ++i) {
    Elf64Phdr ph{};
    const auto off = hdr.e_phoff + static_cast<std::uint64_t>(i) * hdr.e_phentsize;
    std::memcpy(&ph, image.data() + off, sizeof(ph));

    // Reject PT_INTERP and PT_DYNAMIC that would require external libs
    if (ph.p_type == PT_INTERP) {
      r.code = ErrorCode::Format;
      r.message = "PT_INTERP present — not freestanding";
      return r;
    }
    if (ph.p_type == PT_DYNAMIC) {
      // Soft reject for now; a more sophisticated check could allow pure static PIE
      r.code = ErrorCode::Format;
      r.message = "PT_DYNAMIC present — external libraries not allowed";
      return r;
    }

    if (ph.p_type != PT_LOAD) continue;

    // W^X
    if ((ph.p_flags & PF_W) && (ph.p_flags & PF_X)) {
      r.code = ErrorCode::Format;
      r.message = "W+X segment forbidden";
      return r;
    }

    // Bounds
    if (ph.p_offset + ph.p_filesz > image.size()) {
      r.code = ErrorCode::Size;
      r.message = "PT_LOAD filesz out of image bounds";
      return r;
    }
    if (ph.p_vaddr + ph.p_memsz > private_memory_limit) {
      r.code = ErrorCode::Memory;
      r.message = "PT_LOAD exceeds private memory grant";
      return r;
    }

    if (ph.p_vaddr + ph.p_memsz > max_vaddr)
      max_vaddr = ph.p_vaddr + ph.p_memsz;

    // Entry must be inside an executable LOAD
    if ((ph.p_flags & PF_X) &&
        hdr.e_entry >= ph.p_vaddr &&
        hdr.e_entry < ph.p_vaddr + ph.p_memsz) {
      entry_in_x = true;
    }
  }

  if (!entry_in_x) {
    r.code = ErrorCode::Format;
    r.message = "entry point not inside an executable PT_LOAD";
    return r;
  }

  r.ok = true;
  r.code = ErrorCode::Ok;
  r.entry = hdr.e_entry;
  r.image_size = max_vaddr;
  r.message = "ELF64 AArch64 validation passed";
  return r;
}

DefensiveResult validate_gguf_header(std::span<const std::uint8_t> image) noexcept {
  DefensiveResult r;
  if (image.size() < 8) {
    r.code = ErrorCode::Size;
    r.message = "image too small for GGUF header";
    return r;
  }
  // Magic "GGUF"
  if (image[0] != 'G' || image[1] != 'G' || image[2] != 'U' || image[3] != 'F') {
    r.code = ErrorCode::Format;
    r.message = "bad GGUF magic";
    return r;
  }
  r.ok = true;
  r.code = ErrorCode::Ok;
  r.message = "GGUF magic ok";
  return r;
}

} // namespace silica