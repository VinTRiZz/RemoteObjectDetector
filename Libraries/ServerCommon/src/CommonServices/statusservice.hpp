#pragma once

#include <ROD/ServerCommon/ServiceBase>
#include <array>

namespace ROD {

/**
 * @brief The StatusService class   Status service, required for every server instance
 */
class StatusService : public ServiceBase {
public:
    StatusService();
    StatusService(StatusService&&) = delete;
    StatusService& operator= (StatusService&&) = delete;
    StatusService(const StatusService&) = delete;
    StatusService& operator= (const StatusService&) = delete;
    ~StatusService();

    // ServiceBase interface
    void init() & override;
    void start() & override;
    void stop() & override;
    void deinit() & noexcept override;

private:
    // For stack pimpl
    constexpr static inline auto IMPL_SIZE {216};
    constexpr static inline auto IMPL_ALIGNMENT {8};
    alignas(IMPL_ALIGNMENT) std::array<std::byte, IMPL_SIZE> m_implStaticBuffer;
    static void checkImplCorrectness(); // for checking purposes

    struct Impl;
    Impl* d {};
};

}  // namespace ROD
