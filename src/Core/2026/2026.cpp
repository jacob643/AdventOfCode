#include "2026.h"
#include "Utils/Utils.h"
#include "Core/2026/days/day1.h"
#include "Core/2026/days/day2.h"
#include "Core/2026/days/day3.h"
#include "Core/2026/days/day4.h"

using namespace year2026;

void Year2026::Execute(int day, int part)
{
	switch (day)
	{
	case 1: Day1().Execute(part); break;
	case 2: Day2().Execute(part); break;
	case 3: Day3().Execute(part); break;
	case 4: Day4().Execute(part); break;
	default:
		std::cerr << "Unimplemented day: " << year << " " << day << std::endl;
		return;
	}
}
