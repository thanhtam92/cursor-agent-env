#include "fw_whitelist.h"
#include <iostream>

int main() {
    FwWhitelist whitelist;

    DeviceInfo dev1 = {"DEV-001", "ModelA", "ProductX", "1.0.0", true, true};
    DeviceInfo dev2 = {"DEV-002", "ModelB", "ProductY", "2.1.0", true, true};
    DeviceInfo dev3 = {"DEV-003", "ModelC", "ProductZ", "0.5.0", true, false};

    std::cout << "=== FW Upgrade Service - Whitelist Manager ===" << std::endl;
    std::cout << std::endl;

    std::cout << "Adding DEV-001 (all tests passed): "
              << (whitelist.add_device(dev1) ? "OK" : "REJECTED") << std::endl;
    std::cout << "Adding DEV-002 (all tests passed): "
              << (whitelist.add_device(dev2) ? "OK" : "REJECTED") << std::endl;
    std::cout << "Adding DEV-003 (unit test failed): "
              << (whitelist.add_device(dev3) ? "OK" : "REJECTED") << std::endl;

    std::cout << std::endl;
    std::cout << "Whitelisted devices (" << whitelist.size() << "):" << std::endl;
    for (const auto& id : whitelist.get_whitelisted_devices()) {
        std::cout << "  - " << id << std::endl;
    }

    std::cout << std::endl;
    std::cout << "DEV-001 whitelisted: " << (whitelist.is_whitelisted("DEV-001") ? "YES" : "NO") << std::endl;
    std::cout << "DEV-003 whitelisted: " << (whitelist.is_whitelisted("DEV-003") ? "YES" : "NO") << std::endl;

    return 0;
}
