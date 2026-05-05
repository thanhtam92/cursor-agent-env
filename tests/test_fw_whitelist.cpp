#include "fw_whitelist.h"
#include <cassert>
#include <iostream>

void test_add_valid_device() {
    FwWhitelist wl;
    DeviceInfo dev = {"DEV-001", "ModelA", "ProductX", "1.0.0", true, true};
    assert(wl.add_device(dev));
    assert(wl.size() == 1);
    assert(wl.is_whitelisted("DEV-001"));
    std::cout << "[PASS] test_add_valid_device" << std::endl;
}

void test_reject_failed_bm_test() {
    FwWhitelist wl;
    DeviceInfo dev = {"DEV-002", "ModelB", "ProductY", "1.0.0", false, true};
    assert(!wl.add_device(dev));
    assert(wl.size() == 0);
    std::cout << "[PASS] test_reject_failed_bm_test" << std::endl;
}

void test_reject_failed_unit_test() {
    FwWhitelist wl;
    DeviceInfo dev = {"DEV-003", "ModelC", "ProductZ", "1.0.0", true, false};
    assert(!wl.add_device(dev));
    assert(wl.size() == 0);
    std::cout << "[PASS] test_reject_failed_unit_test" << std::endl;
}

void test_reject_empty_id() {
    FwWhitelist wl;
    DeviceInfo dev = {"", "ModelD", "ProductW", "1.0.0", true, true};
    assert(!wl.add_device(dev));
    assert(wl.size() == 0);
    std::cout << "[PASS] test_reject_empty_id" << std::endl;
}

void test_remove_device() {
    FwWhitelist wl;
    DeviceInfo dev = {"DEV-001", "ModelA", "ProductX", "1.0.0", true, true};
    wl.add_device(dev);
    assert(wl.remove_device("DEV-001"));
    assert(!wl.is_whitelisted("DEV-001"));
    assert(wl.size() == 0);
    std::cout << "[PASS] test_remove_device" << std::endl;
}

void test_remove_nonexistent() {
    FwWhitelist wl;
    assert(!wl.remove_device("NOPE"));
    std::cout << "[PASS] test_remove_nonexistent" << std::endl;
}

void test_get_whitelisted_sorted() {
    FwWhitelist wl;
    wl.add_device({"DEV-003", "M", "P", "1.0", true, true});
    wl.add_device({"DEV-001", "M", "P", "1.0", true, true});
    wl.add_device({"DEV-002", "M", "P", "1.0", true, true});
    auto ids = wl.get_whitelisted_devices();
    assert(ids.size() == 3);
    assert(ids[0] == "DEV-001");
    assert(ids[1] == "DEV-002");
    assert(ids[2] == "DEV-003");
    std::cout << "[PASS] test_get_whitelisted_sorted" << std::endl;
}

int main() {
    std::cout << "=== FW Whitelist Unit Tests ===" << std::endl;
    test_add_valid_device();
    test_reject_failed_bm_test();
    test_reject_failed_unit_test();
    test_reject_empty_id();
    test_remove_device();
    test_remove_nonexistent();
    test_get_whitelisted_sorted();
    std::cout << std::endl << "All tests passed!" << std::endl;
    return 0;
}
