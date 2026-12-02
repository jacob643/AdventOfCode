#include "Utils/Utils.h"
#include "2015/2015.h"
#include "2025/2025.h"
#include "2026/2026.h"

static void Day(int year, int day)
{
	switch (year)
	{
	case 2015:
		AoC2015::Day(day);
		break;
	case 2025:
		AoC2025::Day(day);
		break;
	case 2026:
		AoC2026::Day(day);
		break;
	default:
		std::cerr << "Year not implemented" << std::endl;
		break;
	}
}

int main()
{
	Day(2026, 2);
}
