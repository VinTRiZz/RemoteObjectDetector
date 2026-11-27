#include "servicebase.hpp"

namespace ROD {

ServiceBase::ServiceBase(std::string &&serviceName) :
    m_name{std::move(serviceName)}
{

}

std::string_view ServiceBase::getName() const & noexcept
{
    return m_name;
}

bool ServiceBase::isRunning() const & noexcept
{
    return ServiceStatus::WorkStage == getStatus();
}

bool ServiceBase::isBusy() const & noexcept
{
    return ServiceStatus::ProcessingStage & getStatus();
}

int ServiceBase::getStatus() const & noexcept
{
    return m_status.load(std::memory_order_acquire);
}

void ServiceBase::setStatus(int status)
{
    m_status.store(status, std::memory_order_release);
}



} // namespace ROD
