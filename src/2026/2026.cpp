#include "2026.h"
#include "Utils/Utils.h"
#include "2026/days/day1.h"

namespace AoC2026
{
	constexpr int YEAR = 2026;
	void Day(int n)
	{
		switch (n)
		{
		case 1: Day1().Execute(); break;
		default:
			std::cerr << "Unimplemented day: " << n << std::endl;
			return;
		}
	}
}