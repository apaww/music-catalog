add_executable(tests test_catalog_item.cpp test_music_catalog.cpp test_storage.cpp)

target_link_libraries(tests PRIVATE musiccatalogl GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(tests)
