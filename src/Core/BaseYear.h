#pragma once
#include <iostream>

struct Year
{
	Year(int year)
		: year(year)
	{}

	virtual ~Year()
	{}

	virtual void Execute(int day, int part) = 0;

protected:
	int year;
};