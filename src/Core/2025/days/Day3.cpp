#include "Day3.h"

std::string y2025::Day3::ExecutePart1(std::istream& data)
{
	std::string line;
	size_t sum = 0;
	while (data.good())
	{
		std::getline(data, line);
		size_t i = line.size() - 1;

		char right = line[i--];
		if (i < 0)
		{
			continue;
		}

		char left = line[i];

		while (i > 0)
		{
			char c = line[--i];
			if (c > left)
			{
				if (left > right)
				{
					right = left;
				}
				left = c;
			}
			else if (c == left && left > right)
			{
				right = left;
			}
		}

		sum += (left - '0') * 10 + (right - '0');
	}

	return std::to_string(sum);
	// max joltage 1: 17263
}

std::string y2025::Day3::ExecutePart2(std::istream& data)
{
	size_t sum = 0;
	std::string line;
	while (data.good())
	{
		constexpr int batteryCount = 12;
		std::getline(data, line);
		if (line.size() < batteryCount)
		{
			std::cerr << "Invalid input line" << std::endl;
			continue;
		}

		std::string batteries = line.substr(line.size() - batteryCount, batteryCount);

		for (size_t i = line.size() - batteryCount; i > 0; i--)
		{
			char c = line[i - 1];
			for (int j = 0; j < batteryCount; j++)
			{
				if (c < batteries[j])
				{
					break;
				}

				std::swap(batteries[j], c);
			}
		}

		for (int i = 0; i < batteryCount; i++)
		{
			sum += (batteries[batteryCount - i - 1] - '0') * static_cast<size_t>(std::pow(10, i));
		}
	}

	return std::to_string(sum);
	// max joltage 2: 170731717900423
}
