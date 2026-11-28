#include <Components/Logger/Logger.h>
#include <Components/Ecosystem/DirectoryManager.h>
#include <Components/Ecosystem/ApplicationSettings.h>

#include <ROD/ServerCommon/ServiceManager>
#include <ROD/ServerCommon/ServiceArena>
#include <ROD/ServerCommon/CommonServices/StatusService>

#include <boost/program_options.hpp>

namespace bpo = boost::program_options;

#define APP_EXITCODE_OK                   0
#define APP_EXITCODE_CONFIGURATION_ERROR  1
#define APP_EXITCODE_FAILURE              2
#define APP_EXITCODE_EXCEPTION            3
#define APP_EXITCODE_UNKNOWN_EXCEPTION    4

int main(int argc, char* argv[]) {
    // Address and ports
    std::string serverAddress {};
    int64_t eventPortLL     {};
    int64_t streamingPortLL {};

    // Program options setup
    bpo::options_description desc;
    desc.add_options()
            ("host,-h",         bpo::value(&serverAddress),     "Address of a server in IPv4 format. In config value: address")
            ("event-port,-e",   bpo::value(&eventPortLL),       "WSS device event port. In config value: address")
            ("stream-port,-s",  bpo::value(&streamingPortLL),   "UDP streaming port. In config value: address")
            ("debug,-d",                                        "Start in debug mode (send test data insead of camera)")
            ;

    // Harvest settings
    bpo::variables_map vm;
    try {
        auto options = bpo::parse_command_line(argc, argv, desc, bpo::command_line_style::unix_style);
        bpo::store(options, vm);
        bpo::notify(vm);
    } catch (bpo::error& er) {
        std::cerr << er.what() << std::endl;
        desc.print(std::cerr);
        std::cerr << std::endl;
        return APP_EXITCODE_CONFIGURATION_ERROR;
    }

    // Configure directory manager
    auto& dirManager = Common::DirectoryManager::getInstance();
    dirManager.setRootPath(CCR_APP_TARGET_NAME);
    COMPLOG_SET_LOGSDIR(dirManager.getDirectory(Common::Logs));

    constexpr auto serviceTotalSize = ROD::determineArenaSize<ROD::StatusService>();
    ROD::ServiceArena<1, serviceTotalSize> serviceArena;

    serviceArena.addService<ROD::StatusService>();
    // TODO: Add services

    ROD::ServiceManager serviceManager;
    serviceManager.imbueArena(serviceArena);

    // Get existing settings
    auto& appSettings = Common::ApplicationSettings::getInstance();
    appSettings.loadSettings(dirManager.getDirectory(Common::DirectoryType::Config) / "config.ini");
    serviceManager.init();
    appSettings.saveSettings(); // For creating empty config file

    try {
        serviceManager.start();
    } catch (const std::exception& ex) {
        serviceManager.stop();
        std::cerr << "CRITICAL: EXCEPTION: " << ex.what() << std::endl;
        return APP_EXITCODE_EXCEPTION;
    } catch (...) {
        std::cerr << "CRITICAL: UNKNOWN EXCEPTION" << std::endl;
        return APP_EXITCODE_UNKNOWN_EXCEPTION;
    }
    return APP_EXITCODE_OK;
}
