#pragma once

#include <ROD/ServerCommon/ServiceBase>
#include <memory>

namespace ROD {

class StatusService : public ServiceBase {
public:
    StatusService();
    ~StatusService();

    // ServiceBase interface
    void init() & override;
    void start() & override;
    void stop() & override;
    void deinit() & noexcept override;

private:
    struct Impl;
    std::unique_ptr<Impl> d;
};

}  // namespace ROD
