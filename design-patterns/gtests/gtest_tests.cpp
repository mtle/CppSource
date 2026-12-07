#include <factory_vehicle.hpp>
#include <gtest/gtest.h>

/*
TEST(factory_method, BasicAssertions)
{
  EXPECT_STRCASEEQ(FACTORY::test, "4-wheel");
}
*/

TEST(factory_method, BasicAssertions)
{
  const std::string vtype{FACTORY::test()};
  EXPECT_STRCASEEQ(vtype.c_str(), "4-wheel");
}
