/// @file
/// @ingroup    icst_dsplib
/// @copyright  Copyright (c) 2026, Zurich University of the Arts, Stefano Papetti.
/// @license    BSD 2-Clause License (see LICENSE).

#pragma once

#include "c74_min.h"

#include <mutex>
#include <sstream>
#include <string>

#ifndef ICST_MAX_PKG_VERSION
#define ICST_MAX_PKG_VERSION "0.1.0"
#endif

#ifndef ICST_DSPLIB_VERSION
#define ICST_DSPLIB_VERSION "1.3.1"
#endif

#ifndef ICST_MAX_REPO_URL
#define ICST_MAX_REPO_URL "https://github.com/ZHdK-ICST/icst-dsplib-max"
#endif

namespace icst_max {

/// Prints a one-time startup banner per external class on first real load in Max Console.
/// Must only be called on the control/main thread (never on the audio thread).
template <typename ObjectT>
inline void post_startup_banner(c74::min::logger& log_out, const char* external_name)
{
    if (c74::min::dummy()) {
        return;
    }
    static std::once_flag s_banner_once;
    std::call_once(s_banner_once, [&]() {
        std::ostringstream oss;
        oss << external_name
            << " — ICST DSP Library Max Package v" << ICST_MAX_PKG_VERSION
            << " (icst-dsplib v" << ICST_DSPLIB_VERSION
            << ") | " << ICST_MAX_REPO_URL;
        log_out << oss.str() << c74::min::endl;
    });
}

/// Formats and posts a message to the Max Console on the control thread when @p enabled is true.
/// Never call from operator() (audio thread).
template <typename... Args>
inline void log_verbose(c74::min::logger& log_out, bool enabled, const char* external_name, const Args&... args)
{
    if (!enabled || c74::min::dummy()) {
        return;
    }
    std::ostringstream oss;
    oss << "[" << external_name << "] ";
    (oss << ... << args);
    log_out << oss.str() << c74::min::endl;
}

/// Posts a concise one-line status summary to the Max Console on demand.
/// Never call from operator() (audio thread).
template <typename... Args>
inline void post_status(c74::min::logger& log_out, const char* external_name, const Args&... args)
{
    std::ostringstream oss;
    oss << "[" << external_name << "] ";
    (oss << ... << args);
    log_out << oss.str() << c74::min::endl;
}

} // namespace icst_max
