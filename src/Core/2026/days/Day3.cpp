#include "Day3.h"

bool y2026::Day3::isTree(int i, int j)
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

std::string y2026::Day3::ExecutePart1(std::istream& data)
{
	map.clear();

	for (int i = 0; i < nLines; i++)
	{
		std::string temp;
		data >> temp;
		map.push_back(temp);
		if (i == 0)
		{
			nLines = static_cast<int>(map[i].size());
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

			for (int k = 1; i + k < nLines && j + k < nLines; k++)// optim for not checking outside map goal: under 118s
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

	return std::to_string(sum);
}

std::string y2026::Day3::ExecutePart2(std::istream& data)
{
	map.clear();

	for (int i = 0; i < nLines; i++)
	{
		std::string temp;
		data >> temp;
		map.push_back(temp);
		if (i == 0)
		{
			nLines = static_cast<int>(map[i].size());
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

	return std::to_string(sum);
}
