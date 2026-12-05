#include "Day5.h"

std::string y2025::Day5::ExecutePart1(std::istream& data)
{
	char c;
	while (data.good())
	{
		if (data.peek() == '\n' || data.peek() == '\r')
		{
			break;
		}

		rangeList.push_back({ 0, 0 });
		data >> rangeList.back()[0] >> c >> rangeList.back()[1];
		data.get(c);//skip the next \n

		//merge overlapping or side-by-side ranges with last range:
		bool rangeMerged;
		do
		{
			rangeMerged = false;
			for (size_t i = 0; i < rangeList.size() - 1; i++)
			{
				std::vector<size_t>& range = rangeList[i];
				std::vector<size_t>& last = rangeList.back();

				if (last[0] > range[1] + 1 || range[0] > last[1] + 1)
				{
					continue;
				}

				range[0] = (last[0] < range[0]) ? last[0] : range[0];
				range[1] = (last[1] > range[1]) ? last[1] : range[1];
				rangeList.pop_back();
				rangeMerged = true;
				if (i == rangeList.size() - 1)
				{
					rangeMerged = false; //skip a full iteration because we merged with last range, so no other merges to do
				}
				else
				{
					std::swap(rangeList[i], rangeList.back()); // so the modified range should be checked to be merged with the other ranges
				}
				break;
			}
		} while (rangeMerged);
	}

	size_t id;
	size_t sum = 0;
	while (data.good())
	{
		data >> id;
		for (const std::vector<size_t>& range : rangeList)
		{
			if (id >= range[0] && id <= range[1])
			{
				sum++;
				break;
			}
		}
	}

	return std::to_string(sum);
}

std::string y2025::Day5::ExecutePart2(std::istream& data)
{
	size_t sum = 0;
	ExecutePart1(data); // populate rangeList

	for (const std::vector<size_t>& range : rangeList)
	{
		sum += range[1] - range[0] + 1;
	}
	return std::to_string(sum);
}
