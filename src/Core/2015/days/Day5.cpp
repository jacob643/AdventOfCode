#include "Day5.h"

std::string y2015::Day5::ExecutePart1(std::istream& data)
{
	std::string item;
	int sum = 0;
	while (data.good())
	{
		int vowelamount = 0;
		bool doubleLetter = false;
		bool containsBadStr = true;
		std::vector<std::string> forbiddenstrings =
		{
			"ab",
			"cd",
			"pq",
			"xy"
		};
		std::string vowels = "aeiou";
		data >> item;

		for (int i = 0; i < item.size(); i++)
		{
			containsBadStr = [&]() mutable
			{
				for (const std::string& badStr : forbiddenstrings)
				{
					if (i + badStr.size() > item.size())
					{
						continue;
					}

					bool areSame = true;
					for (int j = 0; j < badStr.size(); j++)
					{
						if (item[i + j] != badStr[j])
						{
							areSame = false;
							break;
						}
					}
					if (areSame)
					{
						return true;
					}
				}
				return false;
			}();
			if (containsBadStr)
			{
				break;
			}

			if (item.size() > i + 1)
			{
				if (item[i] == item[i + 1])
				{
					doubleLetter = true;
				}
			}

			for (char vowel : vowels)
			{
				if (item[i] == vowel)
				{
					vowelamount++;
					break;
				}
			}

		}

		if (!containsBadStr && doubleLetter && vowelamount >= 3)
		{
			sum++;
		}
	}
	return std::to_string(sum);
}

std::string y2015::Day5::ExecutePart2(std::istream& data)
{
	std::string item;
	int sum = 0;
	while (data.good())
	{
		data >> item;

		bool doubleLetter = false;
		bool doublePair = false;

		for (int i = 0; i < item.size(); i++)
		{
			if (!doubleLetter && i + 2 < item.size() && item[i] == item[i + 2])
			{
				doubleLetter = true;
			}

			for (int j = i + 2; !doublePair && j + 1 < item.size(); j++)
			{
				doublePair = (item[i] == item[j] && item[i + 1] == item[j + 1]);
			}

			if (doubleLetter && doublePair)
			{
				sum += 1;
				break;
			}
		}
	}

	return std::to_string(sum);
}


