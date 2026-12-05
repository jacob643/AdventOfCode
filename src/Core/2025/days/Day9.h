#pragma once

#include "Core/BaseDay.h"

namespace y2025
{
	struct Day9 : public Day
	{
	public:
		Day9()
			: Day(9)
		{
		}
	protected:
		virtual std::string ExecutePart1(std::istream& data) override;
		virtual std::string ExecutePart2(std::istream& data) override;

		std::vector<std::vector<int>> redList; //x, y
		std::vector<std::vector<size_t>> rectList; // size, x, y
	};
}
