#include "Day4.h"

std::string y2025::Day4::ExecutePart1(std::istream& data)
{
	while (data.good())
	{
		map.push_back("");
		std::getline(data, map.back());
	}
	size_t sum = 0;

	for (int i = 0; i < map.size(); i++)
	{
		for (int j = 0; j < map[i].size(); j++)
		{
			if (map[i][j] != '@')
			{
				continue;
			}
			int neighbors = 0;
			for (int k = -1; k <= 1; k++)
			{
				for (int l = -1; l <= 1; l++)
				{
					if (k == 0 && l == 0)
					{
						continue;
					}

					size_t ni = i + k;
					size_t nj = j + l;
					if (ni < 0 || ni >= map.size() || nj < 0 || nj >= map[i].size())
					{
						continue;
					}

					if (map[ni][nj] == '@')
					{
						neighbors++;
						if (neighbors >= 4)
						{
							break;
						}
					}
				}
				if (neighbors >= 4)
				{
					break;
				}
			}
			if (neighbors < 4)
			{
				sum++;
			}
		}
	}

	return std::to_string(sum);
}

std::string y2025::Day4::ExecutePart2(std::istream& data)
{
	ExecutePart1(data);
	size_t sum = 0;
	bool removed;
	do
	{
		removed = false;
		for (int i = 0; i < map.size(); i++)
		{
			for (int j = 0; j < map[i].size(); j++)
			{
				if (map[i][j] != '@')
				{
					continue;
				}
				int neighbors = 0;
				for (int k = -1; k <= 1; k++)
				{
					for (int l = -1; l <= 1; l++)
					{
						if (k == 0 && l == 0)
						{
							continue;
						}

						size_t ni = i + k;
						size_t nj = j + l;
						if (ni < 0 || ni >= map.size() || nj < 0 || nj >= map[i].size())
						{
							continue;
						}

						if (map[ni][nj] == '@')
						{
							neighbors++;
							if (neighbors >= 4)
							{
								break;
							}
						}
					}
					if (neighbors >= 4)
					{
						break;
					}
				}
				if (neighbors < 4)
				{
					sum++;
					map[i][j] = '.';
					removed = true;
				}
			}
		}
	} while (removed);

	return std::to_string(sum);
}
