set(TRADER_TEST_TARGET "${TRADER_TARGET}_tests")
set(TRADER_CORE_TARGET "${TRADER_TARGET}_core")

find_package(Catch2 REQUIRED CONFIG)

add_executable(${TRADER_TEST_TARGET}
        src/LogTests.cpp
        src/StorageMigrationTests.cpp
        src/StorageBackendTests.cpp
        src/TransactionRepositoryTests.cpp
)

target_link_libraries(${TRADER_TEST_TARGET} PRIVATE
        ${TRADER_CORE_TARGET}
        Catch2::Catch2WithMain
)

# Make the real migrations directory available to the tests.
target_compile_definitions(${TRADER_TEST_TARGET} PRIVATE
        TRADER_MIGRATIONS_DIR="${PROJECT_SOURCE_DIR}/db/migrations"
)

include(Catch)
catch_discover_tests(${TRADER_TEST_TARGET})


