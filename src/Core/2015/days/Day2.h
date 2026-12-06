#pragma once
#include "Core/BaseDay.h"

namespace y2015
{
	struct Day2 : public Day
	{
	public:
		Day2()
			: Day(2)
		{
		}
	protected:
		virtual std::string ExecutePart1(std::istream& data) override;
		virtual std::string ExecutePart2(std::istream& data) override;
	};
}
