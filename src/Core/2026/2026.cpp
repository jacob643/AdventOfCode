#include "2026.h"
#include "Utils/Utils.h"
#include "Core/2026/days/day1.h"
#include "Core/2026/days/day2.h"
#include "Core/2026/days/day3.h"
#include "Core/2026/days/day4.h"
#include "Core/2026/days/day5.h"

using namespace y2026;

std::string Year2026::Execute(int day, int part)
{
	switch (day)
	{
	case 1: return Day1().Execute(part);
	case 2: return Day2().Execute(part);
	case 3: return Day3().Execute(part);
	case 4: return Day4().Execute(part);
	case 5: return Day5().Execute(part);
	default:
		std::cerr << "Unimplemented day: " << year << " " << day << std::endl;
		return "";
	}
}
