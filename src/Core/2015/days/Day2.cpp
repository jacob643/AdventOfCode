#include "Day2.h"

std::string y2015::Day2::ExecutePart1(std::istream& data)
{
	size_t sum = 0;
	size_t extra;
	char c;
	int lwh[3];
	while (data.good())
	{
		data >> lwh[0] >> c >> lwh[1] >> c >> lwh[2];
		int bigger = 0;
		for (int i = 1; i < 3; i++)
		{
			if (lwh[i] > lwh[bigger])
			{
				bigger = i;
			}
		}

		sum += 2 * (lwh[0] * lwh[1] + lwh[1] * lwh[2] + lwh[0] * lwh[2]);
		extra = 1;
		for (int i = 0; i < 3; i++)
		{
			if (i != bigger)
			{
				extra *= lwh[i];
			}
		}

		sum += extra;
	}

	return std::to_string(sum);
}

std::string y2015::Day2::ExecutePart2(std::istream& data)
{
	size_t sum = 0;
	char c;
	int lwh[3];

	while (data.good())
	{
		data >> lwh[0] >> c >> lwh[1] >> c >> lwh[2];
		int bigger = 0;
		for (int i = 1; i < 3; i++)
		{
			if (lwh[i] > lwh[bigger])
			{
				sum += 2 * lwh[bigger];
				bigger = i;
				continue;
			}
			sum += 2 * lwh[i];

		}

		sum += lwh[0] * lwh[1] * lwh[2];
	}
	return std::to_string(sum);
}
