#pragma once

namespace ROD {

class ServiceInterface
{
public:
    ServiceInterface() {}

private:
    std::string m_name;
};

class ServiceManager
{
public:
    ServiceManager();
};

} // namespace ROD
