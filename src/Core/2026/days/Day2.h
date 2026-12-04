#pragma once

#include "Core/BaseDay.h"

namespace year2026
{
	struct Day2 : public Day
	{
	public:
		Day2()
			: Day(2)
		{
		}
	protected:
		const int mapSize = 6;
		void ExecutePart1();
		void ExecutePart2();
		int toId(char c);
	};
}

void year2026::Day2::ExecutePart1()
{
	std::istringstream data = GetInput();

	int pos = 0;
	size_t sum = 0;

	char c;
	while ((data >> c).good())
	{
		int next = toId(c);
		if (next <= pos)
		{
			next += mapSize;
		}

		sum += next - pos;
		pos = next % mapSize;
	}
	std::cout << sum << std::endl;
}

void year2026::Day2::ExecutePart2()
{
	std::istringstream data = GetInput();
	std::unordered_map<int, size_t> amountChar;
	char c;
	while ((data >> c).good())
	{
		amountChar[toId(c)]++;
	}

	size_t sum = 0;
	int pos = 0;
	for (int i = mapSize; i > 0; i--)
	{
		int id = i % mapSize;
		if (amountChar[id] > 0)
		{
			sum += mapSize * (amountChar[id] - 1);

			if (id <= pos)
			{
				id += mapSize;
			}
			sum += id - pos;
			pos = id % mapSize;
		}
	}

	std::cout << sum << std::endl;
}

int year2026::Day2::toId(char c)
{
	const std::string map = "roygbv";
	for (int i = 0; i < map.size(); i++)
	{
		if (map[i] == c)
		{
			return i;
		}
	}
	std::cerr << "invalid character: " << c << std::endl;
	return 0;
}
