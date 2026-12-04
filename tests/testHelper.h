#pragma once

#include <catch2/catch_test_macros.hpp>
#include <Utils/Utils.h>

// template
// AOC_DAY_TEST(2026, 1, 1, 1, y2026::Day1().ExecutePart1, R"(obbvb)", R"(16)")
#define AOC_DAY_TEST(year, day, part, id, in, out) \
TEST_CASE((#year "day" #day "part" #part "test" #id), ("[" #year "][day" #day "][part" #part "]")) \
{ \
	INFO("input:\n" << in);\
	CHECK(y##year::Day##day().Execute(part, in) == out);\
}
