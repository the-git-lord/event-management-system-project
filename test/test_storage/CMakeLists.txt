add_executable(TestXMLStorage testXMLStorage.cpp)

target_link_libraries(TestXMLStorage
  PRIVATE
  Storage
  GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(TestXMLStorage
  PROPERTIES RUN_SERIAL TRUE
)