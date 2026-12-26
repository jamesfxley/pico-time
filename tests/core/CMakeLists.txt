# SPDX-License-Identifier: MIT
house_cxx_add_module_test(pico_time core
    SOURCES
        ntp_message_test.cpp
        pico_time_test.cpp
        wall_clock_test.cpp
)

# Private core headers and the firmware umbrella need explicit include paths.
target_include_directories(pico_time_core_tests PRIVATE
    ${PROJECT_SOURCE_DIR}/src/core
    ${PROJECT_SOURCE_DIR}/src/include
    ${PROJECT_SOURCE_DIR}/src/time_sync/include
)

# The API's Result and error declarations propagate through the ntp target.
target_link_libraries(pico_time_core_tests PRIVATE pico_time::ntp)

# Direct users of private wall_clock.hpp also need its Published dependency.
target_link_libraries(pico_time_core_tests PRIVATE emb_util::core)

# Host tests compare the header version to CMake's version.
house_cxx_version_definitions(pico_time_core_tests pico_time PRIVATE)

# The fuzz target also needs core's private headers.
house_cxx_add_fuzzer(pico_time_ntp_message_fuzz
    PACKAGE pico_time
    SOURCE ntp_message_fuzz.cpp
    LIBRARIES pico_time::core
)
if(TARGET pico_time_ntp_message_fuzz)
    target_include_directories(pico_time_ntp_message_fuzz PRIVATE
        ${PROJECT_SOURCE_DIR}/src/core)
    # The private wall_clock.hpp header needs emb_util::Published.
    target_link_libraries(pico_time_ntp_message_fuzz PRIVATE emb_util::core)
endif()

# The probe compiles as written in every build. The refusal test builds it with
# PROBE=1, which discards the result (AR-1). Neither needs the firmware
# definition at link time.
add_library(pico_time_refusal_probe OBJECT refusal_probe.cpp)
target_include_directories(pico_time_refusal_probe PRIVATE
    ${PROJECT_SOURCE_DIR}/src/time_sync/include)
target_link_libraries(pico_time_refusal_probe PRIVATE
    pico_time_strict pico_time::ntp)
house_cxx_add_refusal_test(pico_time_refuses_discarded_synchronized
    PACKAGE pico_time SOURCE refusal_probe.cpp DEFINITIONS PROBE=1
    LIBRARIES pico_time::ntp
    EXPECT "nodiscard")
target_include_directories(pico_time_refuses_discarded_synchronized PRIVATE
    ${PROJECT_SOURCE_DIR}/src/time_sync/include)
