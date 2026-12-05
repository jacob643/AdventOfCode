#include "Day1.h"

std::string y2025::Day1::ExecutePart1(std::istream& data)
{
	int arrow = 50;
	char c;
	int move = 0;
	int password = 0;

	while (data.good())
	{
		data >> c;
		data >> move;
		if (c == 'L')
		{
			arrow -= move;
		}
		if (c == 'R')
		{
			arrow += move;
		}
		arrow %= 100;
		if (arrow == 0)
		{
			password++;
		}
	}
	return std::to_string(password);
	//Password1: 1105
}

std::string y2025::Day1::ExecutePart2(std::istream& data)
{
	int arrow = 50;
	char c;
	int move = 0;
	int password = 0;

	while (data.good())
	{
		data >> c;
		data >> move;

		if (arrow == 0 && c == 'L')
		{
			password--;
		}

		arrow += (c == 'R') ? move : -move;

		int div = arrow / 100;

		if (arrow < 1)
		{
			div = -div + 1;
		}

		arrow %= 100;
		if (arrow < 0)
		{
			arrow += 100;
		}

		password += div;
	}

	return std::to_string(password);
	//Password2: 6599
}
