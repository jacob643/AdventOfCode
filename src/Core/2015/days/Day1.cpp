#include "Day1.h"



void y2015::Day1::ComputeMovement(std::istream& data)
{
	std::cout << "Executing Day 1" << std::endl;

	char c;
	for (size_t i = 1; (data >> c).good(); i++)
	{
		if (c == '(')
		{
			pos++;
		}
		else if (c == ')')
		{
			pos--;
		}
		if (enterBasement == 0 && pos == -1)
		{
			enterBasement = i;
		}
	}
}

std::string y2015::Day1::ExecutePart1(std::istream& data)
{
	ComputeMovement(data);
	return std::to_string(pos);
}

std::string y2015::Day1::ExecutePart2(std::istream& data)
{
	ComputeMovement(data);
	return std::to_string(enterBasement);
}
