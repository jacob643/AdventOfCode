#include "Day2.h"

std::string y2025::Day2::ExecutePart1(std::istream& data)
{
	size_t sum = 0;
	char c;

	while (data.good())
	{
		data >> min_range >> c >> max_range;
		if (c != '-')
		{
			std::cerr << "Invalid input format" << std::endl;
			return "invalid data";
		}
		if (data.good())
		{
			data >> c;
			if (c != ',')
			{
				std::cerr << "Invalid input format" << std::endl;
				return "invalid data";
			}
		}

		int min_size = static_cast<int>(std::to_string(min_range).size());
		int max_size = static_cast<int>(std::to_string(max_range).size());
		for (size_t i = min_size; i <= max_size; i++)
		{
			if (i % 2 != 0)
			{
				continue;
			}
			const size_t patternMax = static_cast<size_t>(std::pow(10, i / 2));
			for (size_t j = std::max(min_range / patternMax, patternMax / 10); j <= max_range / patternMax && j < patternMax; j++)
			{
				size_t num = j * (patternMax + 1);
				if (num >= min_range && num <= max_range)
				{
					sum += num;
				}
			}
		}
	}

	return std::to_string(sum);
	// Sum 1: 30599400849
}

std::string y2025::Day2::ExecutePart2(std::istream& data)
{
	size_t sum = 0;
	char c;
	while (data.good())
	{
		data >> min_range >> c >> max_range;
		if (c != '-')
		{
			std::cerr << "Invalid input format" << std::endl;
			return "invalid data";
		}
		if (data.good())
		{
			data >> c;
			if (c != ',')
			{
				std::cerr << "Invalid input format" << std::endl;
				return "invalid data";
			}
		}

		int min_size = static_cast<int>(std::to_string(min_range).size());
		int max_size = static_cast<int>(std::to_string(max_range).size());
		for (size_t numSize = min_size; numSize <= max_size; numSize++)
		{
			std::unordered_set<size_t> seenPatterns;
			for (int patternSize = 1; patternSize <= numSize / 2; patternSize++)
			{
				if (numSize % patternSize != 0)
				{
					continue;
				}
				const size_t patternCount = numSize / patternSize;

				const size_t patternMax = static_cast<size_t>(std::pow(10, patternSize));
				for (size_t pattern = std::max(min_range / static_cast<size_t>(std::pow(10, (patternCount - 1) * patternSize)), patternMax / 10); pattern <= max_range / static_cast<size_t>(std::pow(10, (patternCount - 1) * patternSize)) && pattern < patternMax; pattern++)
				{
					size_t num = 0;
					for (int i = 0; i < patternCount; i++)
					{
						num = (num * patternMax) + pattern;
					}

					if (num >= min_range && num <= max_range && seenPatterns.find(num) == seenPatterns.end())
					{
						sum += num;
						seenPatterns.insert(num);
					}
				}
			}
		}
	}

	return std::to_string(sum);
	// Sum 2: 46270373595
}
