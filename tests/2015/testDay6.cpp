#include <testHelper.h>
#include <Core/2015/days/Day6.h>

AOC_DAY_TEST(2015, 6, 1, 1, R"(turn on 0,0 through 999,999)", "1000000");
AOC_DAY_TEST(2015, 6, 1, 2, R"(toggle 0,0 through 999,0)", "1000");
AOC_DAY_TEST(2015, 6, 1, 3, R"(turn on 0,0 through 999,999
turn off 499,499 through 500,500)", "999996");

AOC_DAY_TEST(2015, 6, 2, 1, R"(turn on 0,0 through 0,0)", "1");
AOC_DAY_TEST(2015, 6, 2, 2, R"(toggle 0,0 through 999,999)", "2000000");
