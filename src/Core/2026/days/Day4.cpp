#include "Day4.h"

bool y2026::Day4::HasCollisions(const std::string& code, int minInstr)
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

int y2026::Day4::GetMinimumInstructions(const std::string& code)
{
	int minInstr = 1;

	for (;HasCollisions(code, minInstr) && minInstr < code.size(); minInstr++)
	{
	}

	return minInstr;
}

std::string y2026::Day4::ExecutePart1(std::istream& data)
{
	std::string s;
	size_t sum = 0;

	while (std::getline(data, s))
	{
		sum += GetMinimumInstructions(s);
	}

	return std::to_string(sum);
}

std::string y2026::Day4::ExecutePart2(std::istream& data)
{
	std::string s;
	std::string temp;
	while (std::getline(data, temp))
	{
		s += temp;
	}

	return std::to_string(GetMinimumInstructions(s));
}
