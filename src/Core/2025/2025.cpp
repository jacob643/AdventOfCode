#include "2025.h"
#include "Utils/Utils.h"
#include "Core/2025/days/day1.h"
#include "Core/2025/days/day2.h"
#include "Core/2025/days/day3.h"
#include "Core/2025/days/day4.h"
#include "Core/2025/days/day5.h"
#include "Core/2025/days/day6.h"
#include "Core/2025/days/day7.h"
#include "Core/2025/days/day8.h"
#include "Core/2025/days/day9.h"
#include "Core/2025/days/day10.h"
#include "Core/2025/days/day11.h"
#include "Core/2025/days/day12.h"

std::string Year2025::Execute(int day, int part)
{
	std::istringstream data = GetInput();
	switch (day)
	{
	case 1: return y2025::Day1().Execute(part);
	case 2: return y2025::Day2().Execute(part);
	case 3: return y2025::Day3().Execute(part);
	case 4: return y2025::Day4().Execute(part);
	case 5: return y2025::Day5().Execute(part);
	case 6: return y2025::Day6().Execute(part);
	case 7: return y2025::Day7().Execute(part);
	case 8: return y2025::Day8().Execute(part);
	case 9: return y2025::Day9().Execute(part);
	case 10: return y2025::Day10().Execute(part);
	case 11: return y2025::Day11().Execute(part);
	case 12: return y2025::Day12().Execute(part);
	default:
		std::cerr << "Unimplemented day: " << year << " " << day << std::endl;
		return "";
	}
}
