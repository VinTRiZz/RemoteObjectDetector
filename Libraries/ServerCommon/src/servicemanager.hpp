#pragma once

#include "servicebase.hpp"
#include "servicearena.hpp"

#include <unordered_map>

namespace ROD {

/**
 * @brief The ServiceManager class  Used to hold and manipulate services in one place
 */
class ServiceManager
{
public:
    ServiceManager();
    ~ServiceManager();

    // Services lifecycle
    bool init();
    bool start(); // One thread per service. Locks caller
    bool stop();
    bool deinit();

    // Services listed edit
    void        addService(const ServicePtr& pService) &;
    void        removeService(std::string_view serviceName) &;
    ServicePtr  getService(std::string_view serviceName) const &;

    /**
     * @brief imbueArena    Insert all services from arena
     * @param arena         Source arena to work with
     */
    template <std::size_t Capacity, std::size_t ServiceAmount>
    void imbueArena(ServiceArena<Capacity, ServiceAmount>& arena) {
        for (auto&& pService : arena.getServices()) {
            addService(pService);
        }
    }

private:
    std::unordered_map<std::string_view, ServicePtr> m_services;
};

} // namespace ROD
