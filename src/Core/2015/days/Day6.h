#pragma once

#include "Core/BaseDay.h"

namespace y2015
{
	struct Day6 : public Day
	{
	public:
		Day6()
			: Day(6)
		{}

	protected:
		virtual std::string ExecutePart1(std::istream& data) override;
		virtual std::string ExecutePart2(std::istream& data) override;

		int lightsLevels[1000][1000];
		bool lights[1000][1000];
	};
}