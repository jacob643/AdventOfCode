#pragma once

#include "Core/BaseDay.h"

namespace y2026
{
	struct Day3 : public Day
	{
	public:
		Day3()
			: Day(3)
		{
		}
	protected:
		std::vector<std::string> map;
		int nLines = 1;

		virtual std::string ExecutePart1(std::istream& data) override;
		virtual std::string ExecutePart2(std::istream& data) override;
		bool isTree(int i, int j);
	};
}
