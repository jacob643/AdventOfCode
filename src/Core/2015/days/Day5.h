#pragma once

#include "Core/BaseDay.h"

namespace y2015
{
	struct Day5 : public Day
	{
	public:
		Day5()
			: Day(5)
		{}

	protected:
		virtual std::string ExecutePart1(std::istream& data) override;
		virtual std::string ExecutePart2(std::istream& data) override;

	};
}