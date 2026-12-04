#pragma once

#include "Core/BaseDay.h"


namespace year2026
{

	struct Day1 : public Day
	{
	public:
		Day1()
			: Day(1)
		{
		}
	protected:
		void ExecutePart1();
		void ExecutePart2();
	};
}
void year2026::Day1::ExecutePart1()
{
	std::istringstream data = GetInput();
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

	std::cout << max[0] * max[1] * max[2] << std::endl;
}

void year2026::Day1::ExecutePart2()
{
	std::istringstream data = GetInput();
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

	std::cout << min[0] * min[1] * min[2] << std::endl;
}
