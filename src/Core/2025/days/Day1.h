#pragma once

#include "Core/BaseDay.h"

namespace year2025
{
	struct Day1 : public Day
	{
	public:
		Day1()
			: Day(1)
		{}
	protected:
		void ExecutePart1();
		void ExecutePart2();
	};
}

void year2025::Day1::ExecutePart1()
{
	std::cout << "Executing Day 1" << std::endl;
	std::istringstream data = GetInput();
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
	std::cout << "Password1: " << password << std::endl;
}

void year2025::Day1::ExecutePart2()
{
	std::istringstream data = GetInput();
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
	std::cout << "Password2: " << password << std::endl;
	//Password1: 1105
	//Password2: 6599
}
