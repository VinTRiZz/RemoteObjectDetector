#include "statusservice.hpp"

#include <Components/Network/ClientHTTP.h>
#include <Components/Network/ServerHTTP.h>

#include <boost/asio/io_context.hpp>

#include <Components/Logger/Logger.h>

namespace ROD {

struct StatusService::Impl
{
    boost::asio::io_context ctx {2}; // Must be enough
    HTTP::Client m_client {ctx};
    HTTP::Server m_apiServer {"Status Service"};

    uint16_t m_port;
};

StatusService::StatusService() :
                               ServiceBase("Status Service"),
                               d{std::make_unique<Impl>()}
{

}

StatusService::~StatusService() {}

void StatusService::init() &
{
    setStatus(ServiceStatus::InitStage | ServiceStatus::Failure);

    // TODO: Get port to start on

    setStatus(ServiceStatus::InitStage | ServiceStatus::Ok);
}

void StatusService::start() &
{
    setStatus(ServiceStatus::WorkStage | ServiceStatus::Ok);
    // d->m_apiServer.start(d->m_port, d->ctx);
}

void StatusService::stop() & {}

void StatusService::deinit() & noexcept {}

}  // namespace ROD
