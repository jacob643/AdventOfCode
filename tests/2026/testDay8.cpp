#include <testHelper.h>
#include <Core/2026/days/Day8.h>

AOC_DAY_TEST(2026, 8, 1, 1, R"(Seed: abc
Password start: 1
Password length: 1)", "a");

AOC_DAY_TEST(2026, 8, 1, 2, R"(Seed: abc
Password start: 2
Password length: 1)", "b");

AOC_DAY_TEST(2026, 8, 1, 3, R"(Seed: abc
Password start: 3
Password length: 1)", "c");

AOC_DAY_TEST(2026, 8, 1, 4, R"(Seed: abc
Password start: 4
Password length: 1)", "a");

AOC_DAY_TEST(2026, 8, 1, 5, R"(Seed: abc
Password start: 5
Password length: 1)", "c");

AOC_DAY_TEST(2026, 8, 1, 6, R"(Seed: abc
Password start: 6
Password length: 1)", "b");

AOC_DAY_TEST(2026, 8, 1, 7, R"(Seed: abc
Password start: 7
Password length: 1)", "c");

AOC_DAY_TEST(2026, 8, 1, 8, R"(Seed: abc
Password start: 8
Password length: 1)", "a");

AOC_DAY_TEST(2026, 8, 1, 9, R"(Seed: abc
Password start: 6
Password length: 1)", "c");

AOC_DAY_TEST(2026, 8, 1, 10, R"(Seed: abcde
Password start: 60
Password length: 8)", "dceacbed");
