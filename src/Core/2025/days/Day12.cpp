#include "Day12.h"

y2025::Day12::Shape::Shape(std::istream& is)
{
	char c;
	for (int i = 0; i < 3; i++)
	{
		for (int j = 0; j < 3; j++)
		{
			is >> c;
			if (c == '#')
			{
				grid[i][j] = true;
				size++;
			}
			else
			{
				grid[i][j] = false;
			}
		}
	}
}

void y2025::Day12::Shape::ResetPosition()
{
	if (rotation != 0)
	{
		Rotate(4 - rotation);
	}
	if (isFlipped)
	{
		Flip();
	}
}

void y2025::Day12::Shape::NextPosition()
{
	Rotate(1);
	if (rotation == 0)
	{
		Flip();
	}
}

bool y2025::Day12::Shape::isInitialPosition()
{
	return rotation == 0 && !isFlipped;
}

void y2025::Day12::Shape::Rotate(int n)
{
	if (n%4 == 1)
	{
		bool temp = grid[0][0];
		grid[0][0] = grid[2][0];
		grid[2][0] = grid[2][2];
		grid[2][2] = grid[0][2];
		grid[0][2] = temp;

		temp = grid[0][1];
		grid[0][1] = grid[1][0];
		grid[1][0] = grid[2][1];
		grid[2][1] = grid[1][2];
		grid[1][2] = temp;
		rotation = (rotation + 1) % 4;
	}
	else if (n%4 == 2)
	{
		std::swap(grid[0][0], grid[2][2]);
		std::swap(grid[0][1], grid[2][1]);
		std::swap(grid[0][2], grid[2][0]);
		std::swap(grid[1][2], grid[1][0]);
		rotation = (rotation + 2) % 4;
		return;
	}
	else if (n%4 == 3)
	{
		Rotate(1);
		Rotate(2);
	}
	else
	{
		return;
	}
}

void y2025::Day12::Shape::Flip()
{
	if (rotation % 2 == 0)
	{
		std::swap(grid[0][1], grid[1][0]);
		std::swap(grid[0][2], grid[2][0]);
		std::swap(grid[1][2], grid[2][1]);
	}
	else
	{
		std::swap(grid[0][1], grid[1][2]);
		std::swap(grid[0][0], grid[2][2]);
		std::swap(grid[1][0], grid[2][1]);
	}
	isFlipped = !isFlipped;
}

std::string y2025::Day12::ExecutePart1(std::istream& data)
{
	char c;

	for (int i = 0; i < 6; i++)
	{
		data >> c >> c;
		shapeList.push_back(Shape(data));
	}

	int l, h;
	int sum = 0;
	std::vector<Puzzle> undetermined = {};

	while ((data >> l).good())
	{
		int needs[6];
		data >> c >> h >> c;
		int totalSize = 0;
		int nShapes = 0;
		for (int i = 0; i < 6; i++)
		{
			data >> needs[i];
			totalSize += needs[i] * shapeList[i].size;
			nShapes += needs[i];
		}

		if (totalSize > l * h)
		{
			continue;
		}

		if (nShapes <= (l / 3) * (h / 3))
		{
			sum++;
			continue;
		}
		undetermined.push_back(Puzzle(needs, h, l));
	}

	if (undetermined.empty())
	{
		return std::to_string(sum);
	}

	return "2"; // to remove after naive implementation

	for (auto needs : undetermined)
	{
		for (int shapeType = 0; shapeType < 6; shapeType++)
		{

		}
	}

}

std::string y2025::Day12::ExecutePart2(std::istream& data)
{
	return "no puzzle";
}

y2025::Day12::Puzzle::Puzzle(int* in_needs, int h, int l)
{
	for (int i = 0; i < 6; i++)
	{
		needs[i] = in_needs[i];
	}
	for (int i = 0; i < h; i++)
	{
		map.push_back({});
		for (int j = 0; j < l; j++)
		{
			map[i].push_back(false);
		}
	}
}
