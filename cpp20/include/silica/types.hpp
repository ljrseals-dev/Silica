#pragma once

#include <cstdint>
#include <cstddef>
#include <string>
#include <string_view>
#include <vector>
#include <optional>
#include <span>
#include <functional>
#include <memory>
#include <chrono>

namespace silica {

// ---------------------------------------------------------------------------
// Error codes — machine-readable, mirror the prompt “Failure modes”
// ---------------------------------------------------------------------------
enum class ErrorCode : std::uint16_t {
  Ok = 0,
  Integrity,
  Format,
  Architecture,
  Size,
  Memory,
  Runtime,
  Smoke,
  Oracle,
  Cancelled,
  Emit,
  Unknown
};

[[nodiscard]] constexpr std::string_view to_string(ErrorCode c) noexcept {
  switch (c) {
    case ErrorCode::Ok:            return "OK";
    case ErrorCode::Integrity:     return "INTEGRITY";
    case ErrorCode::Format:        return "FORMAT";
    case ErrorCode::Architecture:  return "ARCHITECTURE";
    case ErrorCode::Size:          return "SIZE";
    case ErrorCode::Memory:        return "MEMORY";
    case ErrorCode::Runtime:       return "RUNTIME";
    case ErrorCode::Smoke:         return "SMOKE";
    case ErrorCode::Oracle:        return "ORACLE";
    case ErrorCode::Cancelled:     return "CANCELLED";
    case ErrorCode::Emit:          return "EMIT";
    default:                       return "UNKNOWN";
  }
}

// ---------------------------------------------------------------------------
// Stage result — the only way stages communicate
// ---------------------------------------------------------------------------
template <typename T = void>
struct StageResult {
  bool ok{false};
  ErrorCode code{ErrorCode::Unknown};
  std::string message;
  std::optional<T> data;
  double progress{0.0};   // 0..1

  static StageResult success(T value, double p = 1.0) {
    return {true, ErrorCode::Ok, {}, std::move(value), p};
  }
  static StageResult failure(ErrorCode c, std::string msg) {
    return {false, c, std::move(msg), std::nullopt, 0.0};
  }
};

template <>
struct StageResult<void> {
  bool ok{false};
  ErrorCode code{ErrorCode::Unknown};
  std::string message;
  double progress{0.0};

  static StageResult success(double p = 1.0) {
    return {true, ErrorCode::Ok, {}, p};
  }
  static StageResult failure(ErrorCode c, std::string msg) {
    return {false, c, std::move(msg), 0.0};
  }
};

// ---------------------------------------------------------------------------
// Model identity — llmfit-style
// ---------------------------------------------------------------------------
enum class Quant : std::uint8_t {
  Q8_0, Q6_K, Q5_K_M, Q5_K_S, Q4_K_M, Q4_K_S,
  Q3_K_M, Q3_K_S, Q2_K, IQ4_XS, IQ3_XXS,
  FP16, BF16, FP32, AWQ, GPTQ, EXL2, MLX, Unknown
};

enum class Format : std::uint8_t {
  GGUF, AWQ, GPTQ, EXL2, MLX, Safetensors, ONNX, ELF, Unknown
};

struct FitHint {
  double vram_gb{0.0};
  double ram_gb{0.0};
  double tok_per_sec{0.0};
};

struct ModelEntry {
  std::string id;                 // stable unique id
  std::string name;               // display name
  std::string provider;
  double      params{0.0};        // total parameters (billions or absolute)
  Quant       quant{Quant::Unknown};
  Format      format{Format::Unknown};
  std::uint32_t context{0};
  bool        moe{false};
  std::uint64_t disk_bytes{0};
  std::vector<std::string> sources;
  std::vector<std::string> tags;
  FitHint     fit;
};

// ---------------------------------------------------------------------------
// Hostcall surface — the only side-effect channel a guest may use
// ---------------------------------------------------------------------------
enum class Hostcall : std::uint16_t {
  Alloc = 1,
  Free,
  MapReadonly,
  CopyIn,
  CopyOut,
  GetCycleCounter,
  Log,
  Yield,
  GetRandom
};

struct HostcallRequest {
  Hostcall op;
  std::uint64_t arg0{0};
  std::uint64_t arg1{0};
  std::uint64_t arg2{0};
};

struct HostcallResult {
  bool ok{false};
  std::uint64_t value{0};
  ErrorCode code{ErrorCode::Unknown};
};

// ---------------------------------------------------------------------------
// Private linear memory grant
// ---------------------------------------------------------------------------
struct MemoryGrant {
  std::uint64_t base{0};          // guest virtual base
  std::uint64_t size{0};          // bytes
  std::uint64_t used{0};          // currently allocated
};

// ---------------------------------------------------------------------------
// Pipeline state machine
// ---------------------------------------------------------------------------
enum class PipelineState : std::uint8_t {
  Idle,
  Running,
  Paused,
  Succeeded,
  Failed,
  Cancelled
};

[[nodiscard]] constexpr std::string_view to_string(PipelineState s) noexcept {
  switch (s) {
    case PipelineState::Idle:       return "idle";
    case PipelineState::Running:    return "running";
    case PipelineState::Paused:     return "paused";
    case PipelineState::Succeeded:  return "succeeded";
    case PipelineState::Failed:     return "failed";
    case PipelineState::Cancelled:  return "cancelled";
    default:                        return "unknown";
  }
}

} // namespace silica