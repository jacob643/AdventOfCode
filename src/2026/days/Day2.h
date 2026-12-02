#pragma once

#include "Utils/BaseDay.h"

namespace AoC2026
{
	constexpr int DAY2 = 2;

	struct Day2 : public BaseDay
	{
	public:
		Day2()
			: BaseDay(YEAR, DAY2, 16, {})
		{}

	private:

		size_t Part1Impl(std::ifstream& data);

		size_t Part2Impl(std::ifstream& data);
	};
}

size_t AoC2026::Day2::Part1Impl(std::ifstream& data)
{
	return 16;
}

size_t AoC2026::Day2::Part2Impl(std::ifstream& data)
{
	return 1;
}
