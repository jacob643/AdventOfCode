#pragma once

#include "Utils/BaseDay.h"

namespace AoC2026
{
	constexpr int DAY1 = 1;

	struct Day1 : public BaseDay
	{
	public:
		Day1()
			: BaseDay(YEAR, DAY1, 186276, 193050)
		{}
	private:
		size_t Part1Impl(std::ifstream& data);
		size_t Part2Impl(std::ifstream& data);
	};
}

size_t AoC2026::Day1::Part1Impl(std::ifstream& data)
{
	size_t max[3] = { 0, 0, 0 };
	std::unordered_map<size_t, int> idAmount;
	idAmount[0] = 0;
	size_t id;
	while (data.good())
	{
		data >> id;
		idAmount[id]++;

		if (idAmount[max[2]] < idAmount[id] && id != max[1] && id != max[0])
		{
			max[2] = id;
		}

		// bubble sort one pass.
		for (int i = 1; i < 3; i++)
		{
			int maxId = 3 - i;
			if (idAmount[max[maxId - 1]] < idAmount[max[maxId]])
			{
				std::swap(max[maxId], max[maxId - 1]);
			}
		}
	}

	return max[0] * max[1] * max[2];
}

size_t AoC2026::Day1::Part2Impl(std::ifstream& data)
{
	size_t min[3] = { 0, 0, 0 };
	std::unordered_map<size_t, int> idAmount;
	idAmount[0] = INT_MAX;
	size_t id;
	while (data.good())
	{
		data >> id;
		idAmount[id]++;
	}

	for (auto id : idAmount)
	{
		if (id.second < idAmount[min[2]])
		{
			min[2] = id.first;
		}

		// bubble sort one pass.
		for (int i = 1; i < 3; i++)
		{
			int minId = 3 - i;
			if (idAmount[min[minId - 1]] > idAmount[min[minId]])
			{
				std::swap(min[minId], min[minId - 1]);
			}
		}
	}

	return min[0] * min[1] * min[2];
}
