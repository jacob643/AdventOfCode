#include <testHelper.h>
#include <Core/2026/days/Day6.h>

AOC_DAY_TEST(2026, 6, 1, 1, R"(7-8
6-9,8
1-4,6
5-7,6,2
9-2,4
3-1
8-3)", "6");
//4 9 2
//1 6 5
//3 8 7


AOC_DAY_TEST(2026, 6, 1, 2, R"(1-2,5
6-5,2,10,7
11-10,15,12,7
16-12,15,20,24
3-2,4,7
8-4,7,12,18
9-5,10,13
14-13,10,15,22
21-13,22
17-4,18
23-22,15,24
19-20,12,18
25-24,20)", "11");
//01 02 03 04 17
//05 06 07 08 18
//09 10 11 12 19
//13 14 15 16 20
//21 22 23 24 25

TEST_CASE(("2026day6part2id1"), ("[2026][day6][part2]"))
{
	std::string in(R"(7-8
6-9,8
1-4,6
5-7,6,2
9-2,4
3-1
8-3)");
//4 9 2
//1 6 5
//3 8 7
	INFO("input:\n" << in);
	std::istringstream data(in);
	y2026::Day6 myDay;
	myDay.target = 7;
	myDay.anchorDest = {
	{11, 20}, //1
	{10, 22}, //2
	{12, 20}  //3
	//  20 21 22
	//10 4  9  2
	//11 1  6  5
	//12 3  8  7
	};
	CHECK(myDay.Execute(2, data) == "12,22");
}

TEST_CASE(("2026day6part2id2"), ("[2026][day6][part2]"))
{
	std::string in(R"(7-8
6-9,8
1-4,6
5-7,6,2
9-2,4
3-1
8-3)");
	//4 9 2
	//1 6 5
	//3 8 7
	INFO("input:\n" << in);
	std::istringstream data(in);
	y2026::Day6 myDay;
	myDay.target = 7;
	myDay.anchorDest = {
	{11, 22}, //1
	{10, 20}, //2
	{12, 22}  //3
	//  20 21 22
	//10 2  9  4
	//11 5  6  1
	//12 7  8  3
	};
	CHECK(myDay.Execute(2, data) == "12,20");
}

TEST_CASE(("2026day6part2id3"), ("[2026][day6][part2]"))
{
	std::string in(R"(7-8
6-9,8
1-4,6
5-7,6,2
9-2,4
3-1
8-3)");
	//4 9 2
	//1 6 5
	//3 8 7
	INFO("input:\n" << in);
	std::istringstream data(in);
	y2026::Day6 myDay;
	myDay.target = 7;
	myDay.anchorDest = {
	{10, 21}, //1
	{12, 22}, //2
	{10, 20}  //3
	//  20 21 22
	//10 3  1  4
	//11 8  6  9
	//12 7  5  2
	};
	CHECK(myDay.Execute(2, data) == "12,20");
}
