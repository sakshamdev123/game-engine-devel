#pragma once

#include "mengine/rendering/backend.hpp"

#include <optional>
#include <string>
#include <utility>
#include <variant>

namespace mengine::rendering {

enum class RhiErrorCode {
    InvalidArgument,
    UnsupportedBackend,
    UnsupportedFeature,
    UnsupportedFormat,
    UnsupportedUsage,
    InvalidResource,
    InvalidState,
    OutOfMemory,
    DeviceLost,
    Timeout,
    PlatformFailure,
    BackendFailure,
    Internal
};

struct RhiError {
    RhiErrorCode code{RhiErrorCode::Internal};
    BackendId backend{BackendId::Unknown};
    std::string operation;
    std::string message;
    std::string diagnostic_id;
    std::int64_t native_code{};
};

template <typename T>
class RhiResult {
public:
    [[nodiscard]] static RhiResult success(T value) {
        return RhiResult(std::move(value));
    }
    [[nodiscard]] static RhiResult failure(RhiError error) {
        return RhiResult(std::move(error));
    }

    [[nodiscard]] bool has_value() const noexcept {
        return std::holds_alternative<T>(value_);
    }
    [[nodiscard]] explicit operator bool() const noexcept { return has_value(); }

    [[nodiscard]] T& value() & { return std::get<T>(value_); }
    [[nodiscard]] const T& value() const& { return std::get<T>(value_); }
    [[nodiscard]] T&& value() && { return std::get<T>(std::move(value_)); }
    [[nodiscard]] const RhiError& error() const& { return std::get<RhiError>(value_); }
    [[nodiscard]] RhiError&& error() && { return std::get<RhiError>(std::move(value_)); }

private:
    explicit RhiResult(T value) : value_(std::move(value)) {}
    explicit RhiResult(RhiError error) : value_(std::move(error)) {}
    std::variant<T, RhiError> value_;
};

template <>
class RhiResult<void> {
public:
    [[nodiscard]] static RhiResult success() { return RhiResult(); }
    [[nodiscard]] static RhiResult failure(RhiError error) { return RhiResult(std::move(error)); }

    [[nodiscard]] bool has_value() const noexcept { return !error_.has_value(); }
    [[nodiscard]] explicit operator bool() const noexcept { return has_value(); }
    [[nodiscard]] const RhiError& error() const& { return error_.value(); }
    [[nodiscard]] RhiError&& error() && { return std::move(error_.value()); }

private:
    RhiResult() = default;
    explicit RhiResult(RhiError error) : error_(std::move(error)) {}
    std::optional<RhiError> error_{};
};

} // namespace mengine::rendering
