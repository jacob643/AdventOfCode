#pragma once

#include "Utils/BaseDay.h"

namespace AoC2026
{
	constexpr int DAY2 = 2;

	struct Day2 : public BaseDay
	{
	public:
		Day2() : BaseDay(YEAR, DAY2, 11, {}) {}

	private:
		int toId(char c);
		size_t Part1Impl(std::ifstream& data);
		size_t Part2Impl(std::ifstream& data);
	};
}

int AoC2026::Day2::toId(char c)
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

size_t AoC2026::Day2::Part1Impl(std::ifstream& data)
{
	const int mapSize = 6;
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
		pos = next%mapSize;
	}
	return sum;
}

size_t AoC2026::Day2::Part2Impl(std::ifstream& data)
{
	return 1;
}
