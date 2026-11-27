#pragma once

#include <memory>
#include <stdint.h>

#include <string>
#include <string_view>

#include <atomic>

namespace ROD {

class ServiceBase;
using ServicePtr = ServiceBase*; // Assume using inside ServiceArena

/**
 * @brief createService Service creating function for centralization
 * @param args
 * @return
 */
template <typename ServiceT, typename... Args>
ServicePtr createService(Args&&... args) {
    return std::make_shared<ServiceT>(std::forward<Args>(args)...);
}


/**
 * @brief The ServiceBase class Base for internal services inside server
 */
class ServiceBase : private std::enable_shared_from_this<ServiceBase>
{
protected:
    explicit ServiceBase(std::string&& serviceName);

public:

    /**
     * @brief ServiceBase   Strongly not recommended to use outside of initial buffer
     * @note Only for std::array class
     */
    ServiceBase() = default;


    /**
     * @brief The ServiceStatus enum    Service statuses to determine what's up with service
     */
    enum ServiceStatus : uint8_t
    {
       // Used with other status flag
        Ok      = 0b0,  // Indicates no error occured in operation
        Failure = 0b1,  // Indicates that operation got a error

        // Stages to determine operation (current or failed)
        InitStage       = 0b10,
        WorkStage       = 0b100,
        ProcessingStage = 0b1000,
        DeinitStage     = 0b10000,
    };

    virtual ~ServiceBase() = default;

    // Basic methods
    std::string_view getName() const & noexcept;
    int getStatus() const & noexcept;

    // Service lifecycle. It's expected to set status on every stage
    virtual void init() & { };
    virtual void start() & { };
    virtual void stop() & { };
    virtual void deinit() & noexcept { };

    bool isRunning() const & noexcept;
    bool isBusy() const & noexcept;

private:
    std::string     m_name {};
    std::atomic_int m_status {ServiceStatus::InitStage | ServiceStatus::Failure};

protected:
    void setStatus(int status);
};

} // namespace ROD
