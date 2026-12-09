#include <testHelper.h>
#include <Core/2025/days/Day8.h>

TEST_CASE(("2025day8part1test1"), ("[2025][day8][part1]"))
{
	std::string input = R"(162,817,812
57,618,57
906,360,560
592,479,940
352,342,300
466,668,158
542,29,236
431,825,988
739,650,466
52,470,668
216,146,977
819,987,18
117,168,530
805,96,715
346,949,466
970,615,88
941,993,340
862,61,35
984,92,344
425,690,689)";

	INFO("input:\n" << input);
	y2025::Day8 day;
	day.nJunctions = 10;

	std::istringstream data(input);
	CHECK(day.Execute(1, data) == "40");
}

TEST_CASE(("2025day8part2test1"), ("[2025][day8][part2]"))
{
	std::string input = R"(162,817,812
57,618,57
906,360,560
592,479,940
352,342,300
466,668,158
542,29,236
431,825,988
739,650,466
52,470,668
216,146,977
819,987,18
117,168,530
805,96,715
346,949,466
970,615,88
941,993,340
862,61,35
984,92,344
425,690,689)";

	INFO("input:\n" << input);
	y2025::Day8 day;
	day.nJunctions = 10;

	std::istringstream data(input);
	CHECK(day.Execute(2, data) == "25272");
}
