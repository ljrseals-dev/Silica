#pragma once

#include "silica/types.hpp"
#include <functional>
#include <string>
#include <vector>

namespace silica {

// ---------------------------------------------------------------------------
// Stage context — private workspace + cancellation + logging
// ---------------------------------------------------------------------------
struct StageContext {
  std::string workspace;                          // private directory / handle
  std::function<bool()> is_cancelled;             // cooperative cancellation
  std::function<void(std::string_view)> log;      // never writes outside instance
  MemoryGrant memory;                             // private linear grant
};

// ---------------------------------------------------------------------------
// Stage function signature
// ---------------------------------------------------------------------------
using StageFn = std::function<StageResult<void>(StageContext&)>;

struct Stage {
  std::string name;
  std::string responsibility;   // one sentence
  StageFn     fn;
};

// ---------------------------------------------------------------------------
// Standard ordered stage names (from the Pipeline Architect prompt)
// ---------------------------------------------------------------------------
inline constexpr std::string_view kStageDefensiveFetch     = "defensive-fetch";
inline constexpr std::string_view kStageFormatValidate     = "format-validate";
inline constexpr std::string_view kStageFitCheck           = "fit-check";
inline constexpr std::string_view kStageRuntimePrepare     = "runtime-prepare";
inline constexpr std::string_view kStageWarmupSmoke        = "warmup-smoke";
inline constexpr std::string_view kStageConformanceOracle  = "conformance-oracle";
inline constexpr std::string_view kStageBenchmark          = "optional-benchmark";
inline constexpr std::string_view kStageCleanup            = "cleanup";
inline constexpr std::string_view kStageEmitGuest          = "emit-guest-image";

} // namespace silica