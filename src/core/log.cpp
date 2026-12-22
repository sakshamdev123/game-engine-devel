#include "mengine/log.hpp"
#include <chrono>
#include <cstdio>
#include <mutex>
#include <vector>
namespace mengine { namespace { std::mutex mutex; LogLevel threshold=LogLevel::Info; std::vector<LogSink> sinks; const char* name(LogLevel l){switch(l){case LogLevel::Trace:return"TRACE";case LogLevel::Debug:return"DEBUG";case LogLevel::Info:return"INFO";case LogLevel::Warning:return"WARN";case LogLevel::Error:return"ERROR";case LogLevel::Critical:return"CRITICAL";default:return"OFF";}} }
void set_log_level(LogLevel l) noexcept {std::lock_guard lock(mutex);threshold=l;}
void add_log_sink(LogSink s){std::lock_guard lock(mutex);sinks.push_back(std::move(s));}
void log(LogLevel l,std::string_view c,std::string_view m,std::string_view f,int line) noexcept {try{std::lock_guard lock(mutex);if(l<threshold||threshold==LogLevel::Off)return;LogRecord r{l,c,m,f,line};std::fprintf(stderr,"[%s] [%.*s] %.*s (%.*s:%d)\n",name(l),(int)c.size(),c.data(),(int)m.size(),m.data(),(int)f.size(),f.data(),line);for(auto& sink:sinks)sink(r);}catch(...){}}
}
