#pragma once
#include <iostream>
#include <Core/BaseDay.h>

#define AOC_INIT_DAY(day) dayMap[day] = std::make_shared<Day##day>();

struct Year
{
	Year(int year)
		: year(year)
	{}

	virtual ~Year()
	{}

	virtual std::string Execute(int day, int part)
	{
		std::ifstream data = GetInput(year, day);

		auto dayIter = dayMap.find(day);
		if (dayIter == dayMap.end())
		{
			std::cerr << "Unimplemented day: " << year << " " << day << std::endl;
			return "";
		}
		return dayIter->second->Execute(part, data);
	}

protected:
	int year;
	std::unordered_map<int, std::shared_ptr<Day>> dayMap;
};