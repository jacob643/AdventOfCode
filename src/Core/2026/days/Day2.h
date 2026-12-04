#pragma once
#include "Core/BaseDay.h"

namespace y2026
{
	struct Day2 : public Day
	{
	public:
		Day2()
			: Day(2)
		{
		}
	protected:
		const int mapSize = 6;
		virtual std::string ExecutePart1(std::istream& data) override;
		virtual std::string ExecutePart2(std::istream& data) override;
		int toId(char c);
	};
}
