#pragma once
#include "Core/BaseDay.h"

namespace y2026
{
	struct Day10 : public Day
	{
	public:
		Day10()
			: Day(10)
		{
		}

		struct Tile
		{
			char val{ '#' };
			int distFromRobot{ INT_MAX };
			bool confirmed{ false };
		};

		std::vector<std::vector<std::vector<Tile>>> boardList;

	protected:

		virtual std::string ExecutePart1(std::istream& data) override;
		virtual std::string ExecutePart2(std::istream& data) override;
		size_t GetRegionMinInstructions(std::vector<std::vector<Tile>>& board);
		size_t GetRobotMinInstructions(std::vector<std::vector<Tile>>& board, int i, int j);
		std::pair<int, int> GetNextCoordToCheck(const std::vector<std::vector<Tile>>& board, std::vector<std::pair<int,int>>& coordList);

		void Parse(std::istream& data);
	};
}