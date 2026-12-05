#pragma once

#include "Core/BaseDay.h"

namespace y2025
{
	struct Day8 : public Day
	{
	public:
		Day8()
			: Day(8)
		{
		}

		int nJunctions = 1000;

	protected:
		virtual std::string ExecutePart1(std::istream& data) override;
		virtual std::string ExecutePart2(std::istream& data) override;


		std::vector<std::vector<int>> posList; // x, y, z
		std::vector<size_t> circuitList; // index is same index as posList
		std::vector<int> circuitSize;
		std::vector<std::vector<size_t>> junctionList; // {length, index1, index2} // first is shortest junction
	};
}
