#include "Day6.h"

std::string y2026::Day6::ExecutePart1(std::istream& data)
{
	ReadConnections(data);
	FillGrid();
	return std::to_string(grid[grid.size()/2][grid.size()/2]);
}

std::string y2026::Day6::ExecutePart2(std::istream& data)
{
	return "";
}

void y2026::Day6::ReadConnections(std::istream& data)
{
	std::string line;
	while (data.good())
	{
		std::getline(data, line);
		std::istringstream lineStream(line);

		int a;
		char c;

		lineStream >> a >> c;
		assert(c == '-');
		c = ',';
		while (lineStream)
		{
			int b;
			lineStream >> b;
			AddConnection(a, b);
			lineStream >> c;
		}
	}
}

std::vector<int> y2026::Day6::GetCornerPieces()
{
	// 2 links only
	std::vector<int> out;
	for (const auto& ab : connections)
	{
		if (ab.second.size() != 2)
		{
			continue;
		}

		out.push_back(ab.first);
	}
	return out;
}

std::vector<int> y2026::Day6::GetSidePieces()
{
	// 3 links only
	std::vector<int> out;
	for (const auto& ab : connections)
	{
		if (ab.second.size() != 3)
		{
			continue;
		}

		out.push_back(ab.first);
	}
	return out;
}

int y2026::Day6::GetNextContourPiece(const std::vector<int>& from, int edge, int excluding)
{
	for (int c : from)
	{
		if (c != excluding && HasConnection(edge, { c }))
		{
			return c;
		}
	}
	assert(false, "contour piece not found!");
	return -1;
}

int y2026::Day6::FindNextPiece(const std::vector<int>& links, int excluding)
{
	for (auto ab : connections)
	{
		if (ab.first == excluding)
		{
			continue;
		}

		if (HasConnection(ab.first, links))
		{
			return ab.first;
		}
	}

	assert(false, "next piece not found!");
	return -1;
}

void y2026::Day6::FillGrid()
{
	// untangled way, starting with 1 corner, going around filling the contour.
	std::vector<int> corners = GetCornerPieces();
	std::vector<int> sides = GetSidePieces();

	int size = static_cast<int>(sides.size() / 4) + 2;

	assert(size * size == connections.size());

	grid.resize(size, {});
	for (auto& line : grid)
	{
		line.resize(size, -1);
	}

	grid[0][0] = corners.back();
	corners.pop_back();

	grid[0][1] = GetNextContourPiece(sides, grid[0][0]);
	grid[1][0] = GetNextContourPiece(sides, grid[0][0], grid[0][1]);

	for (int i = 2; i < size - 1; i++)
	{
		grid[0][i] = GetNextContourPiece(sides, grid[0][i - 1], grid[0][i - 2]);
		grid[i][0] = GetNextContourPiece(sides, grid[i - 1][0], grid[i - 2][0]);
	}
	grid[0].back() = GetNextContourPiece(corners, grid[0][size - 2]);
	grid.back()[0] = GetNextContourPiece(corners, grid[size - 2][0]);

	grid[1].back() = GetNextContourPiece(sides, grid[0].back(), grid[0][size - 2]);
	grid.back()[1] = GetNextContourPiece(sides, grid.back()[0], grid[size - 2][0]);

	for (int i = 2; i < size - 1; i++)
	{
		grid[i].back() = GetNextContourPiece(sides, grid[i - 1].back(), grid[i - 2].back());
		grid.back()[i] = GetNextContourPiece(sides, grid.back()[i - 1], grid.back()[i - 2]);
	}

	grid.back().back() = GetNextContourPiece(corners, grid.back()[size - 2], grid.back()[size - 3]);

	// fill the inner lights.
	for (int i = 1; i < size - 1; i++)
	{
		for (int j = 1; j < size - 1; j++)
		{
			grid[i][j] = FindNextPiece({ grid[i - 1][j], grid[i][j - 1] }, grid[i - 1][j - 1]);
		}
	}
}

void y2026::Day6::AddConnection(int a, int b)
{
	// bi-directional link
	connections[a].insert(b);
	connections[b].insert(a);
}

bool y2026::Day6::HasConnection(int a, const std::vector<int>& bList)
{
	for ( int b : bList)
	{
		bool matchOne = false;
		for (int aLink : connections[a])
		{
			matchOne = (aLink == b);
			if (matchOne)
			{
				break;
			}
		}
		if (!matchOne)
		{
			return false;
		}
	}
	return true;
	// a has connections with all b lights
	//return std::accumulate(bList.begin(), bList.end(), true,
	//	[this, a](bool acc, int b)
	//{
	//	if (!acc) return false;
	//	return std::accumulate(connections[a].begin(), connections[a].end(), false,
	//		[this, b](bool acc, int aLink)
	//	{
	//		if (acc) return true;
	//		return b == aLink;
	//	});
	//});
}


