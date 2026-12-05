#pragma once

#include "Core/BaseDay.h"

namespace y2025
{
	struct Day2 : public Day
	{
	public:
		Day2()
			: Day(2)
			, min_range(0)
			, max_range(0)
		{
		}
	protected:
		virtual std::string ExecutePart1(std::istream& data) override;
		virtual std::string ExecutePart2(std::istream& data) override;
		size_t min_range;
		size_t max_range;
	};
}
