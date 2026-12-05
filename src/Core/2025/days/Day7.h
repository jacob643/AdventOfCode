#pragma once

#include "Core/BaseDay.h"

namespace y2025
{
	struct Day7 : public Day
	{
	public:
		Day7()
			: Day(7)
		{
		}
	protected:
		virtual std::string ExecutePart1(std::istream& data) override;
		virtual std::string ExecutePart2(std::istream& data) override;

		std::string beams;
		std::vector<size_t> qBeams;
	};
}
