#pragma once

#include "Utils/BaseDay.h"

namespace AoC2026
{
	constexpr int DAY1 = 1;

	struct Day1 : public BaseDay
	{
	public:
		Day1()
			: BaseDay(YEAR, DAY1, 186276, 0)
		{}

	private:

		size_t Part1Impl(std::ifstream& data)
		{
			//char c;
			//while ((data >> c).good())
			//{
			//	// work
			//}

			return 1;
		}

		size_t Part2Impl(std::ifstream& data)
		{
			return 1;
		}
	};
}
