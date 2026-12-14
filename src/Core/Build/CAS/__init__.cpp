/*
  
 Creator : Chirag Balakrishna
 Mail : chiragbalakrishna580@gmail.com
 Version : 0.1.2
 Date : 13-12-2026
 License : GPL V3
 
 */

#pragma once

#include <string_view>

namespace buildstream::cas {

enum class CASLogLevel {
    Warning,
    Info,
    Trace
};

constexpr std::string_view to_string(CASLogLevel level)
{
    switch (level) {
    case CASLogLevel::Warning:
        return "warning";
    case CASLogLevel::Info:
        return "info";
    case CASLogLevel::Trace:
        return "trace";
    }
    return "";
}

class CASCache;
class CASDProcessManager;
class CASRemote;

} // namespace buildstream::cas
