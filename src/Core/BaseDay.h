#pragma once

#include "Utils/Utils.h"

struct Day
{
public:
	Day(int dayNumber)
		: dayNumber(dayNumber)
	{}

	virtual ~Day() = default;

	virtual std::string Execute(int part, std::istream& data)
	{
		switch (part)
		{
		case 1:
			return ExecutePart1(data);
		case 2:
			return ExecutePart2(data);
		default:
			std::cerr << "Invalid part " << part << std::endl;
			return "invalid part " + std::to_string(part);
		}
	}

protected:
	const int dayNumber;

	virtual std::string ExecutePart1(std::istream& data) = 0;
	virtual std::string ExecutePart2(std::istream& data) = 0;
};
