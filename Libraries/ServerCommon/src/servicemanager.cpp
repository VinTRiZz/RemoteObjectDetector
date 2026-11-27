#include "servicemanager.hpp"

#include <Components/Logger/Logger.h>


#include <thread>
#include <vector>

namespace ROD {

ServiceManager::ServiceManager()
{

}

ServiceManager::~ServiceManager()
{
    stop();
    deinit();
}

bool ServiceManager::init()
{
    COMPLOG_SYNC_INFO("ServiceManager: Init started");
    for (auto& [_, pService] : m_services) {
        pService->init();
        if (ServiceBase::ServiceStatus::InitStage != pService->getStatus()) {
            COMPLOG_SYNC_ERROR("ServiceManager: Init failed for service:", pService->getName());
            return false;
        }
    }
    COMPLOG_SYNC_OK("ServiceManager: Init complete");
    return true;
}

bool ServiceManager::start()
{
    COMPLOG_SYNC_INFO("ServiceManager: Starting services...");
    std::vector<std::jthread> serviceThreads (m_services.size());
    auto serviceStarter = [this](auto&& pService){
        pService->start();
        if (!pService->isRunning()) {
            COMPLOG_SYNC_ERROR("ServiceManager: Start failed for service:", pService->getName());
        }
    };
    for (auto& [_, pService] : m_services) {
        serviceThreads.emplace_back(std::jthread(serviceStarter, pService));
    }
    COMPLOG_SYNC_OK("ServiceManager: All services started");
    return true;
}

bool ServiceManager::stop()
{
    COMPLOG_SYNC_INFO("ServiceManager: Stopping services...");
    for (auto& [_, pService] : m_services) {
        pService->stop();
        if (pService->isRunning()) {
            COMPLOG_SYNC_ERROR("ServiceManager: Stop failed for service:", pService->getName());
            return false;
        }
    }
    COMPLOG_SYNC_OK("ServiceManager: All services stopped");
    return true;
}

bool ServiceManager::deinit()
{
    COMPLOG_SYNC_INFO("ServiceManager: Deinit started");
    for (auto& [_, pService] : m_services) {
        pService->deinit();
        if (ServiceBase::ServiceStatus::DeinitStage != pService->getStatus()) {
            COMPLOG_SYNC_ERROR("ServiceManager: Deinit failed for service:", pService->getName());
            return false;
        }
    }
    COMPLOG_SYNC_OK("ServiceManager: Deinit complete");
    return true;
}

void ServiceManager::addService(const ServicePtr &pService) &
{
    m_services[pService->getName()] = pService;
}

void ServiceManager::removeService(std::string_view serviceName) &
{
    m_services.erase(serviceName);
}

ServicePtr ServiceManager::getService(std::string_view serviceName) const &
{
    const auto targetIt = m_services.find(serviceName);
    return (targetIt == m_services.end() ? ServicePtr{} : targetIt->second);
}

} // namespace ROD
