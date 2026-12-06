#include "Day3.h"

std::string y2015::Day3::ExecutePart1(std::istream& data)
{
	std::map<int, std::map<int, int>> map;
	int x = 0;
	int y = 0;
	map[x][y] = 1; //starts giving where he is.
	int sum = 1;
	char c;
	while ((data >> c).good())
	{
		switch (c)
		{
		case '>':
			x++;
			break;
		case '<':
			x--;
			break;
		case '^':
			y++;
			break;
		case 'v':
			y--;
			break;
		default:
			std::cerr << "wrong instruction" << std::endl;
		}

		map[x][y] += 1;
		if (map[x][y] == 1)
		{
			sum++;
		}
	}

	return std::to_string(sum);
}

std::string y2015::Day3::ExecutePart2(std::istream& data)
{
	std::map<int, std::map<int, int>> map;
	int sum = 0;

	int ogx = 0;
	int ogy = 0;
	int rx = 0;
	int ry = 0;

	map[ogx][ogy] = 2; //starts giving where OG Santa and RobotSanta are.
	sum = 1;

	char c;
	for (int i = 0; (data >> c).good(); i++)
	{
		int& x = (i % 2 == 0) ? ogx : rx;
		int& y = (i % 2 == 0) ? ogy : ry;
		switch (c)
		{
		case '>':
			x++;
			break;
		case '<':
			x--;
			break;
		case '^':
			y++;
			break;
		case 'v':
			y--;
			break;
		default:
			std::cerr << "wrong instruction" << std::endl;
		}

		map[x][y] += 1;
		if (map[x][y] == 1)
		{
			sum++;
		}
	}
	return std::to_string(sum);
}
