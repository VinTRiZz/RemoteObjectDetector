#pragma once

#include <array>
#include <cstddef>
#include <stdexcept>
#include <type_traits>
#include <new>

#include <ROD/ServerCommon/ServiceBase>

namespace ROD
{

/**
 * @brief The ServiceArena class    Service arena for static allocation
 */
template <std::size_t ServiceAmount, std::size_t ArenaCapacity>
class ServiceArena {
public:
    static_assert(ServiceAmount < ArenaCapacity, "Service amount must not be more than capacity");

    ServiceArena() = default;
    ServiceArena(const ServiceArena&) = delete;
    ServiceArena& operator=(const ServiceArena&) = delete;

    template <typename ServiceT, typename... Args>
    ServiceT& addService(Args&&... args) noexcept(false) {
        if (m_currentItemNo + 1 > ServiceAmount) {
            throw std::runtime_error("Cannot create service: invalid total service amount");
        }

        static_assert(std::is_base_of_v<ServiceBase, ServiceT>, "ServiceT must inherit ServiceBase");
        auto alignedPtr = std::align(alignof(ServiceT), sizeof(ServiceT), m_pCurrent, m_freeSpace);
        if (!alignedPtr) { throw std::bad_alloc(); }

        auto&& obj = new (alignedPtr) ServiceT(std::forward<Args>(args)...);

        m_pCurrent = static_cast<std::byte*>(alignedPtr) + sizeof(ServiceT);
        m_freeSpace -= sizeof(ServiceT);

        m_services[m_currentItemNo] = obj;
        ++m_currentItemNo;
        return *obj;
    }

    ~ServiceArena() {
        for (auto&& pService : m_services) {
            if (!pService) { break; } // No anything allocated else
            std::destroy_at(pService);
        }
    }

    ServiceBase* getService(std::size_t idx) & {
        if (idx >= m_currentItemNo) { return {}; }
        return m_services[idx];
    }

    const std::array<ServiceBase*, ServiceAmount>& getServices() const & {
        return m_services;
    }

private:
    alignas(std::max_align_t) std::array<std::byte, ArenaCapacity> m_buffer{};
    void* m_pCurrent = m_buffer.data();
    std::size_t m_freeSpace = ArenaCapacity;
    std::size_t m_currentItemNo {};
    std::array<ServiceBase*, ServiceAmount> m_services {};
};

/**
 * @brief determineArenaSize    Determine size of arena to init it
 * @return
 */
template <typename... Ts>
consteval std::size_t determineArenaSize() {
    return ((sizeof(Ts) + alignof(Ts)) + ...);
}

}