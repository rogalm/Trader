set(TRADER_TEST_TARGET "${TRADER_TARGET}_tests")
set(TRADER_CORE_TARGET "${TRADER_TARGET}_core")

find_package(Catch2 REQUIRED CONFIG)

add_executable(${TRADER_TEST_TARGET}
        src/LogTests.cpp
)

target_link_libraries(${TRADER_TEST_TARGET} PRIVATE
        ${TRADER_CORE_TARGET}
        Catch2::Catch2WithMain
)

include(Catch)
catch_discover_tests(${TRADER_TEST_TARGET})


