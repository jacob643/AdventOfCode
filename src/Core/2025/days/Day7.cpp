#include "Day7.h"

std::string y2025::Day7::ExecutePart1(std::istream& data)
{
	std::getline(data, beams);
	for (char& c : beams)
	{
		if (c == 'S')
		{
			c = '|';
			break;
		}
	}
	std::string tach;
	size_t sum = 0;
	while (data.good())
	{
		std::getline(data, tach);
		for (int i = 0; i < tach.size(); i++)
		{
			// there's no side-by-side: "^^"
			if (tach[i] == '^' && beams[i] == '|')
			{
				sum++;
				beams[i] = '.';
				if (i > 0)
				{
					beams[i - 1] = '|';
				}
				if (i < beams.size() - 1)
				{
					beams[i + 1] = '|';
				}
			}
		}
	}

	return std::to_string(sum);
}

std::string y2025::Day7::ExecutePart2(std::istream& data)
{
	size_t sum = 0;
	qBeams.resize(1, 0);
	std::string tach;

	while (data.good())
	{
		std::getline(data, tach);
		if (tach.size() != qBeams.size())
		{
			qBeams.resize(tach.size(), 0);
		}

		for (int i = 0; i < tach.size(); i++)
		{
			if (tach[i] == 'S')
			{
				qBeams[i]++;
			}
			if (tach[i] == '^')
			{
				if (i > 0)
				{
					qBeams[i - 1] += qBeams[i];
				}
				if (i < qBeams.size() - 1)
				{
					qBeams[i + 1] += qBeams[i];
				}
				qBeams[i] = 0;
			}
		}
	}

	for (int i = 0; i < qBeams.size(); i++)
	{
		sum += qBeams[i];
	}

	return std::to_string(sum);
}
