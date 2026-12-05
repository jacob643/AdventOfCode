#pragma once

#include "Core/BaseDay.h"

namespace y2025
{
	struct Day10 : public Day
	{
	public:
		Day10()
			: Day(10)
		{
		}
	protected:
		virtual std::string ExecutePart1(std::istream& data) override;
		virtual std::string ExecutePart2(std::istream& data) override;
	};
}
