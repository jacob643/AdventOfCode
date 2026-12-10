#include "Day10.h"
#include "Day10.h"

std::string y2026::Day10::ExecutePart1(std::istream& data)
{
	Parse(data);
	size_t mul = 1;
	for (auto& region : boardList)
	{
		mul *= GetRegionMinInstructions(region);
	}
	return std::to_string(mul);
}

std::string y2026::Day10::ExecutePart2(std::istream& data)
{
	Parse(data);
	return "unimplemented";
}

void y2026::Day10::Parse(std::istream& data)
{
	boardList.push_back({});
	std::string line;
	while (std::getline(data, line))
	{
		if (line.empty())
		{
			boardList.push_back({});
			continue;
		}
		std::vector<Tile> tileLine;
		tileLine.reserve(line.size());
		for (auto c : line)
		{
			tileLine.push_back({ c });
		}
		boardList.back().push_back(std::move(tileLine));
	}
}

size_t y2026::Day10::GetRegionMinInstructions(std::vector<std::vector<Tile>>& board)
{
	size_t sum = 0;
	int mazeSize = static_cast<int>(board[0].size()) - 1;
	for (int j = 2; j < board[1].size(); j++)
	{
		if (board[1][j].val == '@')
		{
			mazeSize = j - 1;
			break;
		}
	}

	int mazeAmount = (static_cast<int>(board[0].size()) - 1) / mazeSize;

	for (int i = 0; i < mazeAmount; i++)
	{
		sum += GetRobotMinInstructions(board, 1, 1 + (i * mazeSize));
	}

	return sum;
}

size_t y2026::Day10::GetRobotMinInstructions(std::vector<std::vector<Tile>>& board, int i, int j)
{
	std::vector<std::pair<int, int>> coordList;
	coordList.push_back({i, j});
	board[i][j].distFromRobot = 0;

	while (!coordList.empty())
	{
		auto coord = GetNextCoordToCheck(board, coordList);
		auto& tile = board[coord.first][coord.second];
		tile.confirmed = true;
		if (tile.val == 'S')
		{
			return tile.distFromRobot;
		}

		// update neighbor tiles distFromRobot and add to queue if not confirmed
		std::pair<int, int> dir = { 1, 0 };
		auto rotate = [&]()
		{
			std::swap(dir.first, dir.second);
			dir.first *= -1;
		};

		for (int dirCount = 0; dirCount < 4; dirCount++)
		{
			Tile& neighbor = board[coord.first + dir.first][coord.second + dir.second];
			if (neighbor.val != '#' &&
				!neighbor.confirmed &&
				neighbor.distFromRobot > tile.distFromRobot + 1)
			{
				neighbor.distFromRobot = tile.distFromRobot + 1;
				coordList.push_back({ coord.first + dir.first, coord.second + dir.second });
			}

			rotate();
		}
	}
	return size_t();
}

std::pair<int, int> y2026::Day10::GetNextCoordToCheck(const std::vector<std::vector<Tile>>& board, std::vector<std::pair<int, int>>& coordList)
{
	size_t minDist = INT_MAX;
	size_t minIndex = 0;
	for (size_t i = 0; i < coordList.size(); i++)
	{
		while (board[coordList[i].first][coordList[i].second].confirmed)
		{
			std::swap(coordList[i], coordList.back());
			coordList.pop_back();
		}

		const auto& tile = board[coordList[i].first][coordList[i].second];
		if (tile.distFromRobot > minDist)
		{
			continue;
		}
		minDist = tile.distFromRobot;
		minIndex = i;
	}
	assert(minDist != INT_MAX);
	auto coord = coordList[minIndex];
	std::swap(coordList[minIndex], coordList.back());
	coordList.pop_back();
	return coord;
}
