add_executable(TestAccounts testAccounts.cpp)
target_link_libraries(TestAccounts
  PRIVATE
  Accounts
  GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(TestAccounts)
