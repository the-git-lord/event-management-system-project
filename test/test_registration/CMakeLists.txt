add_executable(TestRegistration testRegistration.cpp)

target_link_libraries(TestRegistration
  PRIVATE
  Input
  Event
  User
  GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(TestRegistration)