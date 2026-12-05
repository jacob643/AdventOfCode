#pragma once

#include "Core/BaseDay.h"

namespace y2025
{
	struct Day6 : public Day
	{
	public:
		Day6()
			: Day(6)
		{
		}
	protected:
		virtual std::string ExecutePart1(std::istream& data) override;
		virtual std::string ExecutePart2(std::istream& data) override;
	};
}
