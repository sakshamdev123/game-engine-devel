#pragma once
#include "export.h"
#include <functional>
#include <string>
#include <string_view>
namespace mengine {
enum class LogLevel:int { Trace,Debug,Info,Warning,Error,Critical,Off };
struct LogRecord { LogLevel level; std::string_view category; std::string_view message; std::string_view file; int line; };
using LogSink=std::function<void(const LogRecord&)>;
MENGINE_API void set_log_level(LogLevel) noexcept;
MENGINE_API void add_log_sink(LogSink);
MENGINE_API void log(LogLevel,std::string_view,std::string_view,std::string_view file="",int line=0) noexcept;
}
#define MENGINE_LOG(level, category, message) ::mengine::log((level),(category),(message),__FILE__,__LINE__)
