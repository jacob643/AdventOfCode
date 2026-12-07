#pragma once

#include "Core/BaseDay.h"

namespace y2015
{
	struct Day6 : public Day
	{
	public:
		Day6()
			: Day(6)
		{
			lightsLevels.resize(1000, {});
			lights.resize(1000, {});
			for (int i = 0; i < 1000; i++)
			{
				lightsLevels[i].resize(1000, 0);
				lights[i].resize(1000, false);
			}
		}

	protected:
		virtual std::string ExecutePart1(std::istream& data) override;
		virtual std::string ExecutePart2(std::istream& data) override;

		std::vector<std::vector<int>> lightsLevels{};
		std::vector<std::vector<bool>> lights{};
	};
}