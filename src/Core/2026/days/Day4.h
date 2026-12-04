#pragma once

#include "Core/BaseDay.h"

namespace year2026
{
	struct Day4 : public Day
	{
	public:
		Day4()
			: Day(4)
		{
		}
	protected:
		void ExecutePart1();
		void ExecutePart2();
		int GetMinimumInstructions(const std::string& code);
		bool HasCollisions(const std::string& code, int minInstr);
	};
}

bool year2026::Day4::HasCollisions(const std::string& code, int minInstr)
{
	for (int i = 0; i < minInstr; i++)
	{
		char c = '?';
		for (int j = i; j < code.size(); j += minInstr)
		{
			char next = code[j];
			if (c == next)
			{
				continue;
			}

			if (c == '?')
			{
				c = next;
				continue;
			}

			if (next == '?')
			{
				continue;
			}

			return true;
		}
	}

	return false;
}

int year2026::Day4::GetMinimumInstructions(const std::string& code)
{
	int minInstr = 1;

	for (;HasCollisions(code, minInstr) && minInstr < code.size(); minInstr++)
	{
	}

	return minInstr;
}

void year2026::Day4::ExecutePart1()
{
	std::istringstream data = GetInput();
	std::string s;
	size_t sum = 0;

	while (std::getline(data, s))
	{
		sum += GetMinimumInstructions(s);
	}
	std::cout << sum << std::endl;
}

void year2026::Day4::ExecutePart2()
{
	std::istringstream data = GetInput();
	std::string s = data.str();
	std::erase(s, '\n');

	std::cout << GetMinimumInstructions(s) << std::endl;
}
