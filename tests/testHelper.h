#pragma once

#include <catch2/catch_test_macros.hpp>
#include <Utils/Utils.h>

// template
// AOC_DAY_TEST(2026, 2, 1, 1, R"(obbvb)", "16");
#define AOC_DAY_TEST(year, day, part, id, in, out) \
TEST_CASE((#year "day" #day "part" #part "test" #id), ("[" #year "][day" #day "][part" #part "]")) \
{ \
	INFO("input:\n" << in);\
	std::istringstream data(in);\
	CHECK(y##year::Day##day().Execute(part, data) == out);\
}
