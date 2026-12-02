#pragma once

#include "Utils/BaseDay.h"

namespace AoC2026
{
	constexpr int DAY2 = 2;

	struct Day2 : public BaseDay
	{
	public:
		Day2() : BaseDay(YEAR, DAY2, 23, 103) {}

	private:
		const int mapSize = 6;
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
			sum += mapSize * (amountChar[id]-1);

			if (id <= pos)
			{
				id += mapSize;
			}
			sum += id - pos;
			pos = id % mapSize;
		}
	}

	return sum;
}
