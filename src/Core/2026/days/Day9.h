#pragma once
#include "Core/BaseDay.h"

namespace y2026
{
	struct Day9 : public Day
	{
	public:
		Day9()
			: Day(9)
		{
		}

		void DeduceTilesOnBoard();
		void FillBoardSingleWire();
		size_t GetPrintTime();
		std::vector<std::string> board;
	protected:
		virtual std::string ExecutePart1(std::istream& data) override;
		virtual std::string ExecutePart2(std::istream& data) override;
		void Parse(std::istream& data);
		bool DeduceTilesOnePass();
		bool DeduceTile(int i, int j);
		char GetTile(int i, int j);
	};
}