#include "2026.h"
#include "Utils/Utils.h"
#include "2026/days/day1.h"
#include "2026/days/day2.h"

namespace AoC2026
{
	void Day(int n)
	{
		switch (n)
		{
		case 1: Day1().Execute(); break;
		case 2: Day2().Execute(); break;
		default:
			std::cerr << "Unimplemented day: " << n << std::endl;
			return;
		}
	}
}