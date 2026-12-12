#include <testHelper.h>
#include <Core/2026/days/Day11.h>

AOC_DAY_TEST(2026, 11, 1, 1, R"(acc = acc + 0)", "2026");
AOC_DAY_TEST(2026, 11, 1, 2, R"(acc = acc + -26)", "2000");
AOC_DAY_TEST(2026, 11, 1, 3, R"(acc = 3026 - acc)", "1000");
AOC_DAY_TEST(2026, 11, 1, 4, R"(acc = acc + 24 if acc < 3000)", "2050");
AOC_DAY_TEST(2026, 11, 1, 5, R"(acc = acc + 24 if acc > 3000)", "2026");
AOC_DAY_TEST(2026, 11, 1, 6, R"(acc = acc + 48 if acc < 460
acc = 1538 - acc
acc = 2109 - acc if acc > 1055
acc = acc + 513
acc = acc + -8 if acc > 1554
acc = 3937 - acc
acc = 4773 - acc if acc > 2385
acc = acc + 1 if acc > 2380
acc = 4765 - acc if acc < 2382
acc = acc + -1 if acc < 2384
acc = 4769 - acc if acc < 2385
acc = acc + -359)", "3545");

//AOC_DAY_TEST(2026, 11, 2, 1, R"(acc = acc + 10)", "1");
//AOC_DAY_TEST(2026, 11, 2, 2, R"(acc = acc + 5000 if acc > 0)", "0");
//AOC_DAY_TEST(2026, 11, 2, 3, R"(acc = acc + 5000 if acc < 0)", "2");
//AOC_DAY_TEST(2026, 11, 2, 4, R"(acc = acc + -5000 if acc > 0)", "1");
//AOC_DAY_TEST(2026, 11, 2, 5, R"(acc = acc + -5000 if acc < 0)", "1");
//AOC_DAY_TEST(2026, 11, 2, 6, R"(acc = acc + 5000 if acc > 3000)", "1");
//AOC_DAY_TEST(2026, 11, 2, 7, R"(acc = acc + -5000 if acc < 0)", "1");

AOC_DAY_TEST(2026, 11, 2, 10, R"(acc = acc + 48 if acc < 460
acc = 1538 - acc
acc = 2109 - acc if acc > 1055
acc = acc + 513
acc = acc + -8 if acc > 1554
acc = 3937 - acc
acc = 4773 - acc if acc > 2385
acc = acc + 1 if acc > 2380
acc = 4765 - acc if acc < 2382
acc = acc + -1 if acc < 2384
acc = 4769 - acc if acc < 2385
acc = acc + -359)", "40");
