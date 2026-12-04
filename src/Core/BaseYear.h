#pragma once
#include <iostream>

struct Year
{
	Year(int year)
		: year(year)
	{}

	virtual ~Year()
	{}

	virtual std::string Execute(int day, int part) = 0; // get implemented here somehow

protected:
	int year;
};