#pragma once

#include "mengine/rendering/device.hpp"
#include "mengine/rendering/execution.hpp"

#include <cstdint>
#include <vector>

namespace mengine::rendering {

class IQueueTopology : public IDeviceExtension {
public:
    [[nodiscard]] virtual const std::vector<QueueDescription>& queues() const noexcept = 0;
    [[nodiscard]] virtual bool can_submit_independently(std::uint32_t first_logical_queue,
                                                        std::uint32_t second_logical_queue) const noexcept = 0;
};

class IAsyncTransferQueue : public IDeviceExtension {
public:
    [[nodiscard]] virtual std::uint32_t transfer_queue_id() const noexcept = 0;
    [[nodiscard]] virtual RhiResult<std::shared_ptr<ICompletionToken>> submit_transfer(
        const CommandSubmissionDesc& submission) = 0;
};

struct TimestampQuerySupport {
    bool supported{};
    std::uint32_t valid_bits{};
    double period_nanoseconds{};
};

class IGpuTimestampQueries : public IDeviceExtension {
public:
    [[nodiscard]] virtual TimestampQuerySupport timestamp_support(QueueIntent queue) const noexcept = 0;
};

class IComputeCommands : public IDeviceExtension {
public:
    [[nodiscard]] virtual RhiResult<void> dispatch(std::uint32_t group_x,
                                                   std::uint32_t group_y,
                                                   std::uint32_t group_z) = 0;
};

struct NativeHandleLease {
    BackendId backend{BackendId::Unknown};
    std::uint32_t object_type{};
    std::uintptr_t opaque_handle{};
    std::uint64_t device_epoch{};
    bool valid{};
};

class INativeBackendAccess : public IDeviceExtension {
public:
    [[nodiscard]] virtual RhiResult<NativeHandleLease> acquire_native_device_lease() = 0;
    [[nodiscard]] virtual RhiResult<void> reconcile_external_state() = 0;
};

class IExternalMemoryInterop : public IDeviceExtension {
public:
    [[nodiscard]] virtual bool supports_import() const noexcept = 0;
    [[nodiscard]] virtual bool supports_export() const noexcept = 0;
};

} // namespace mengine::rendering
