#pragma once

#include "Core/BaseDay.h"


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

	void ExecutePart1();
	void ExecutePart2();
	bool isTree(int i, int j);
};

bool Day3::isTree(int i, int j)
{
	if (i < 0 ||
		j < 0 ||
		nLines < i ||
		nLines < j)
	{
		return false;
	}

	return map[i][j] == '#';
}

void Day3::ExecutePart1()
{
	map.clear();
	std::istringstream data = GetInput();

	for (int i = 0; i < nLines; i++)
	{
		std::string temp;
		data >> temp;
		map.push_back(temp);
		if (i == 0)
		{
			nLines = map[i].size();
		}
	}

	size_t sum = 0;

	for (int i = 0; i < nLines; i++)
	{
		for (int j = 0; j < nLines; j++)
		{
			if (!isTree(i, j))
			{
				continue;
			}

			for (int k = 1; i + k < nLines && j + k < nLines; k++)
			{
				if (!isTree(i + k, j) ||
					!isTree(i, j + k) ||
					!isTree(i + k, j + k))
				{
					continue;
				}
				sum++;
			}
		}
	}

	std::cout << sum << std::endl;
}

void Day3::ExecutePart2()
{
	map.clear();
	std::istringstream data = GetInput();

	for (int i = 0; i < nLines; i++)
	{
		std::string temp;
		data >> temp;
		map.push_back(temp);
		if (i == 0)
		{
			nLines = map[i].size();
		}
	}

	size_t sum = 0;

	for (int i = 0; i < nLines - 1; i++)
	{
		for (int j = 0; j < nLines - 1; j++)
		{
			if (!isTree(i, j))
			{
				continue;
			}

			for (int k = 1; i + k < nLines; k++)
			{
				for (int l = 0; l < k; l++)
				{
					bool botLeft = isTree(i + k - l, j - l);
					bool topRight = isTree(i + l, j + k - l);
					bool botRight = isTree(i + k, j + k - (2 * l));
					if (!botLeft ||
						!topRight ||
						!botRight)
					{
						continue;
					}
					sum++;
				}
			}
		}
	}

	std::cout << sum << std::endl;
}
//..#..#.
//.......
//.......
//..#..#.
//.......
//.......
//.......
//
//..#....
//....#..
//.#.....
//...#...
//.......
//.......
//.......
//
//..#....
//#......
//...#...
//.#.....
//.......
//.......
//.......