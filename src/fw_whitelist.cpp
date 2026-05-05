#include "fw_whitelist.h"
#include <algorithm>

bool FwWhitelist::add_device(const DeviceInfo& device) {
    if (device.device_id.empty()) return false;
    if (!device.bm_test_passed || !device.unit_test_passed) return false;
    devices_[device.device_id] = device;
    return true;
}

bool FwWhitelist::remove_device(const std::string& device_id) {
    return devices_.erase(device_id) > 0;
}

bool FwWhitelist::is_whitelisted(const std::string& device_id) const {
    return devices_.find(device_id) != devices_.end();
}

std::vector<std::string> FwWhitelist::get_whitelisted_devices() const {
    std::vector<std::string> ids;
    ids.reserve(devices_.size());
    for (const auto& [id, _] : devices_) {
        ids.push_back(id);
    }
    std::sort(ids.begin(), ids.end());
    return ids;
}

size_t FwWhitelist::size() const {
    return devices_.size();
}
