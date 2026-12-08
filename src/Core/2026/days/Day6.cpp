#include "Day6.h"

std::string y2026::Day6::ExecutePart1(std::istream& data)
{
	ReadConnections(data);
	FillGrid();
	return std::to_string(grid[grid.size()/2][grid.size()/2]);
}

std::string y2026::Day6::ExecutePart2(std::istream& data)
{
	ReadConnections(data);
	FillGrid();
	FindTargets();

	// flip
	bool anchorSpin = GetSpin(anchorDest);
	bool currentSpin = GetSpin(targetsPos);

	if (anchorSpin != currentSpin)
	{
		//flip up down by giving negative y values to endPos and target coords.
		for (int i = 0; i < 4; i++)
		{
			targetsPos[i][1] *= -1;
		}
	}

	// rotate
	bool anchor12xpos = (anchorDest[1][0] - anchorDest[0][0]) >= 0;
	bool anchor12ypos = (anchorDest[1][1] - anchorDest[0][1]) >= 0;

	auto target12xpos = (targetsPos[1][0] - targetsPos[0][0]) >= 0;
	auto target12ypos = (targetsPos[1][1] - targetsPos[0][1]) >= 0;

	while (anchor12xpos != target12xpos || anchor12ypos != target12ypos)
	{
		for (int i = 0; i < 4; i++)
		{
			auto temp = targetsPos[i][0];
			targetsPos[i][0] = -targetsPos[i][1];
			targetsPos[i][1] = temp;
		}
		target12xpos = (targetsPos[1][0] - targetsPos[0][0]) >= 0;
		target12ypos = (targetsPos[1][1] - targetsPos[0][1]) >= 0;
	}


	//translate
	int transx = anchorDest[0][0] - targetsPos[0][0];
	int transy = anchorDest[0][1] - targetsPos[0][1];

	for (int i = 0; i < 4; i++)
	{
		targetsPos[i][0] += transx;
		targetsPos[i][1] += transy;
	}

	return std::to_string(targetsPos[3][0]) + "," + std::to_string(targetsPos[3][1]);
}

bool y2026::Day6::GetSpin(const std::vector<std::vector<int>>& points123)
{
	std::vector<int> v12{ (points123[1][0] - points123[0][0]), (points123[1][1] - points123[0][1]) };
	std::vector<int> v13{ (points123[2][0] - points123[0][0]), (points123[2][1] - points123[0][1]) };
	return (((float)v12[0] * v13[1]) - ((float)v12[1] * v13[0])) > 0;
}

void y2026::Day6::FindTargets()
{
	targetsPos.resize(4);

	for (int i = 0; i < grid.size(); i++)
	{
		for (int j = 0; j < grid[i].size(); j++)
		{
			if (grid[i][j] == 1)
			{
				targetsPos[0] = { i, j };
			}
			else if (grid[i][j] == 2)
			{
				targetsPos[1] = { i, j };
			}
			else if(grid[i][j] == 3)
			{
				targetsPos[2] = { i, j };
			}
			else if(grid[i][j] == target)
			{
				targetsPos[3] = { i, j };
			}
		}
	}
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
	assert(false); // contour piece not found!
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

	assert(false); // next piece not found!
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
}


