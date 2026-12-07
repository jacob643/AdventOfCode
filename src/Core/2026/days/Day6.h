#pragma once
#include "Core/BaseDay.h"

namespace y2026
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

		void ReadConnections(std::istream& data);
		std::vector<int> GetCornerPieces();
		std::vector<int> GetSidePieces();
		int GetNextContourPiece(const std::vector<int>& from, int edge, int excluding = -1);
		int FindNextPiece(const std::vector<int>& links, int excluding = -1);
		void FillGrid();

		void AddConnection(int a, int b);
		bool HasConnection(int a, const std::vector<int>& b);

		std::map<int, std::unordered_set<int>> connections{};
		std::vector<std::vector<int>> grid{};
	};
}