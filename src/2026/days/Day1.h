#pragma once

#include "Utils/BaseDay.h"

namespace AoC2026
{
	struct Day1 : public BaseDay
	{
	public:
		Day1()
			: BaseDay(2026, 1, 1, 0)
		{}

	private:
		size_t Part1Impl(std::ifstream& data)
		{
			//char c;
			//while (data.good())
			//{
			//	data >> c;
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
