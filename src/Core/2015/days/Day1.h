#pragma once
#include "Core/BaseDay.h"

namespace y2015
{
	struct Day1 : public Day
	{
	public:
		Day1()
			: Day(1)
		{
		}
	protected:
		virtual std::string ExecutePart1(std::istream& data) override;
		virtual std::string ExecutePart2(std::istream& data) override;
		void ComputeMovement(std::istream& data);
		size_t enterBasement = 0;
		int pos = 0;
	};
}
