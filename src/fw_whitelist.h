#ifndef FW_WHITELIST_H
#define FW_WHITELIST_H

#include <string>
#include <vector>
#include <unordered_map>

struct DeviceInfo {
    std::string device_id;
    std::string model;
    std::string product;
    std::string firmware_version;
    bool bm_test_passed;
    bool unit_test_passed;
};

class FwWhitelist {
public:
    bool add_device(const DeviceInfo& device);
    bool remove_device(const std::string& device_id);
    bool is_whitelisted(const std::string& device_id) const;
    std::vector<std::string> get_whitelisted_devices() const;
    size_t size() const;

private:
    std::unordered_map<std::string, DeviceInfo> devices_;
};

#endif
