#pragma once

#include "Core/BaseDay.h"

namespace y2025
{
	struct Day3 : public Day
	{
	public:
		Day3()
			: Day(3)
		{
		}
	protected:
		virtual std::string ExecutePart1(std::istream& data) override;
		virtual std::string ExecutePart2(std::istream& data) override;
	};
}
