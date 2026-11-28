#include "statusservice.hpp"

#include <Components/Network/ClientHTTP.h>
#include <Components/Network/ServerHTTP.h>

#include <boost/asio/io_context.hpp>

#include <memory>
#include <new>

#include <Components/Logger/Logger.h>

namespace ROD {

struct StatusService::Impl
{
    boost::asio::io_context ctx {2}; // Must be enough
    HTTP::Client m_client {ctx};
    HTTP::Server m_apiServer {"Status Service"};

    std::optional<uint16_t> m_port;
};


StatusService::StatusService() :
                               ServiceBase("Status Service"),
                               d{new (m_implStaticBuffer.data()) Impl }
{

}

StatusService::~StatusService() {
    std::destroy_at(d);
}

void StatusService::init() &
{
    setStatus(ServiceStatus::InitStage | ServiceStatus::Failure);

    // TODO: Get port of control unit to connect

    setStatus(ServiceStatus::InitStage | ServiceStatus::Ok);
}

void StatusService::start() &
{
    setStatus(ServiceStatus::WorkStage | ServiceStatus::Ok);
    // d->m_apiServer.start(d->m_port, d->ctx);
}

void StatusService::stop() &
{
    d->m_apiServer.stop();
}

void StatusService::deinit() & noexcept
{
    // TODO: Deinit service
}

void StatusService::checkImplCorrectness()
{
    constexpr auto STATUS_SERVICE_IMPL_ALIGNMENT {alignof(StatusService::Impl)};
    static_assert(STATUS_SERVICE_IMPL_ALIGNMENT <= IMPL_ALIGNMENT, "Invalid alignment of StatusService::Impl (requires value update)");

    constexpr auto STATUS_SERVICE_IMPL_SIZE {sizeof(StatusService::Impl)};
    static_assert(STATUS_SERVICE_IMPL_SIZE <= IMPL_SIZE, "Invalid size of StatusService::Impl (requires value update)");
}

}  // namespace ROD
