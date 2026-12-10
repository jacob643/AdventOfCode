#include <testHelper.h>
#include <Core/2026/days/Day9.h>

AOC_DAY_TEST(2026, 9, 1, 1, R"(..........
.|.F..|...
..|....-..
...L.F-..J
L...#...-.
.....-...|
..7#L..|..
|.........
..||..-.-.
..........)", "1853455");

TEST_CASE("2026day9part2id1", "[2026][day9][part1]")
{
	y2026::Day9 day;
	day.board = {
		"F-7#F7",
		"L.....",
		"F..JF.",
		"L..7..",
		"F.....",
		"L-J#LJ"};
	day.DeduceTilesOnBoard();
	day.FillBoardSingleWire();
	std::string expected =
	"\n""F-7#F7" "\n"
		"L7|FJ|" "\n"
		"FJLJFJ" "\n"
		"L7F7L7" "\n"
		"FJ|L7|" "\n"
		"L-J#LJ" "\n";
	std::string board{ "\n" };
	for (const auto& line : day.board)
	{
		board = board + line + "\n";
	}

	CHECK(board == expected);
}
// F-7#F7
// L7|FJ|
// FJLJFJ
// L7F7L7
// FJF-7|
// L-J#LJ
TEST_CASE("2026day9part1timeCalc1", "[2026][day9][part1]")
{
	y2026::Day9 day;

	day.board = {
		"F-7",
		"|#|",
		"L-J"};
	INFO(
		"board state:" "\n"
		"F-7"          "\n"
		"|#|"          "\n"
		"L-J"          "\n"
	);
	CHECK(day.GetPrintTime() == static_cast<size_t>(50104));
}

TEST_CASE("2026day9part1timeCalc2", "[2026][day9][part1]")
{
	y2026::Day9 day;
	day.board = {
		"F7F-.....7" ,
		"|||F..|L.." ,
		"..||FJL-.." ,
		"...LJF-..J" ,
		"L..7#L..-7" ,
		"F..JF-.F7|" ,
		"|F7#L..|||" ,
		"|||F...JLJ" ,
		"||||..---7" ,
		"LJLJL----J" };

	INFO(
		"board state:""\n"
		"F7F-.....7"  "\n"
		"|||F..|L.."  "\n"
		"..||FJL-.."  "\n"
		"...LJF-..J"  "\n"
		"L..7#L..-7"  "\n"
		"F..JF-.F7|"  "\n"
		"|F7#L..|||"  "\n"
		"|||F...JLJ"  "\n"
		"||||..---7"  "\n"
		"LJLJL----J"  "\n"
);
	CHECK(day.GetPrintTime() == static_cast<size_t>(1853455));
}
