#include "Day6.h"

std::string y2025::Day6::ExecutePart1(std::istream& data)
{
	std::vector<std::vector<std::string>> homework = { {""} };
	char c;
	data >> c;
	for (; c != '\n'; data.get(c))
	{
		if (c < '0' || c > '9')
		{
			if (!homework[0].back().empty())
			{
				homework[0].push_back("");
			}
			continue;
		}

		homework[0].back() += c;
	}

	while (homework[0].back().empty())
	{
		homework[0].pop_back();
	}

	while (data.good())
	{
		homework.push_back({});

		// we assume there will be the same amount of number for each rows.
		for (int i = 0; i < homework[0].size(); i++)
		{
			homework.back().push_back("");
			data >> homework.back().back();
		}

		while (data.peek() == ' ')
		{
			data.get(c);
		}
	}

	size_t sum = 0;

	for (int j = 0; j < homework[0].size(); j++)
	{

		if (homework.back()[j] == "+")
		{
			for (int i = 0; i < homework.size() - 1; i++)
			{
				sum += std::stoull(homework[i][j]);
			}
		}
		else
		{
			size_t mul = 1;
			for (int i = 0; i < homework.size() - 1; i++)
			{
				mul *= std::stoull(homework[i][j]);
			}
			sum += mul;
		}
	}

	return std::to_string(sum);
}

std::string y2025::Day6::ExecutePart2(std::istream& data)
{
	size_t sum = 0;

	std::vector<std::string> hw;
	while (data.good())
	{
		hw.push_back("");
		std::getline(data, hw.back());
	}

	size_t mul = 0;
	for (int j = 0; j < hw[0].size(); j++)
	{
		if (hw.back()[j] == '*')
		{
			if (mul != 0)
			{
				sum += mul;
			}
			mul = 1;
		}
		else if (hw.back()[j] == '+')
		{
			if (mul != 0)
			{
				sum += mul;
			}
			mul = 0;
		}

		size_t num = 0;
		for (int i = 0; i < hw.size() - 1; i++)
		{
			if (hw[i][j] < '0' || hw[i][j] > '9')
			{
				continue;
			}
			num *= 10;
			num += hw[i][j] - '0';
		}
		if (num == 0)
		{
			continue;
		}

		if (mul == 0)
		{
			sum += num;
		}
		else
		{
			mul *= num;
		}
	}

	return std::to_string(sum);
}
