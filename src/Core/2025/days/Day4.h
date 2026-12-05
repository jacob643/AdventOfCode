#pragma once

#include "Core/BaseDay.h"

namespace y2025
{
	struct Day4 : public Day
	{
	public:
		Day4()
			: Day(4)
		{
		}
	protected:
		virtual std::string ExecutePart1(std::istream& data) override;
		virtual std::string ExecutePart2(std::istream& data) override;
		std::vector<std::string> map;
	};
}
