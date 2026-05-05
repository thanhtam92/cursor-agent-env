add_library(fw_whitelist
    fw_whitelist.cpp
)

target_include_directories(fw_whitelist PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(fw_upgrade_service main.cpp)
target_link_libraries(fw_upgrade_service PRIVATE fw_whitelist)
