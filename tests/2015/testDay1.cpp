#include <testHelper.h>
#include <Core/2015/days/Day1.h>

AOC_DAY_TEST(2015, 1, 1, 1, R"((()))", "0");
AOC_DAY_TEST(2015, 1, 1, 2, R"(()())", "0");
AOC_DAY_TEST(2015, 1, 1, 3, R"(((()", "3");
AOC_DAY_TEST(2015, 1, 1, 4, R"((()(()()", "3");
AOC_DAY_TEST(2015, 1, 1, 5, R"())((((()", "3");
AOC_DAY_TEST(2015, 1, 1, 6, R"(()))", "-1");
AOC_DAY_TEST(2015, 1, 1, 7, R"())()", "-1");
AOC_DAY_TEST(2015, 1, 1, 8, R"())))", "-3");
AOC_DAY_TEST(2015, 1, 1, 9, R"()())()))", "-3");

AOC_DAY_TEST(2015, 1, 2, 1, R"())", "1");
AOC_DAY_TEST(2015, 1, 2, 2, R"(()()))", "5");
