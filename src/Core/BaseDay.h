#pragma once

#include "Utils/Utils.h"

struct Day
{
public:
	Day(int dayNumber)
		: dayNumber(dayNumber)
	{}

	virtual ~Day() {}

	virtual void Execute(int part)
	{
		switch (part)
		{
		case 1:
			ExecutePart1();
			break;
		case 2:
			ExecutePart2();
			break;
		default:
			std::cerr << "Invalid part " << part << std::endl;
		}
	}

protected:
	const int dayNumber;

	virtual void ExecutePart1() = 0;
	virtual void ExecutePart2() = 0;
};
