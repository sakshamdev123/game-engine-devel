#pragma once
#include <string>
#include <utility>
#include <variant>
namespace mengine {
enum class ErrorCode { None=0, InvalidArgument, NotInitialized, PlatformFailure, GraphicsFailure, IoFailure, Internal };
struct Error { ErrorCode code{ErrorCode::None}; std::string message; std::string source; explicit operator bool() const noexcept { return code!=ErrorCode::None; } };
template<class T> class Result {
 std::variant<T,Error> value_;
 explicit Result(T v):value_(std::move(v)){} explicit Result(Error e):value_(std::move(e)){}
public:
 static Result success(T v){return Result(std::move(v));} static Result failure(Error e){return Result(std::move(e));}
 bool has_value() const noexcept{return std::holds_alternative<T>(value_);} explicit operator bool()const noexcept{return has_value();}
 T& value(){return std::get<T>(value_);} const T& value()const{return std::get<T>(value_);} const Error& error()const{return std::get<Error>(value_);}
};
template<> class Result<void>{ Error error_{}; public: static Result success(){return {};} static Result failure(Error e){Result r;r.error_=std::move(e);return r;} bool has_value()const noexcept{return !error_;} explicit operator bool()const noexcept{return has_value();} const Error& error()const noexcept{return error_;}};
}
