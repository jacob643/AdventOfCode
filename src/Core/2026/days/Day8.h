#pragma once
#include "Core/BaseDay.h"

namespace y2026
{
	struct Day8 : public Day
	{
	public:
		Day8()
			: Day(8)
		{
		}

	protected:
		virtual std::string ExecutePart1(std::istream& data) override;
		virtual std::string ExecutePart2(std::istream& data) override;
		void Parse(std::istream& data);
		std::string FindPass();
		char FindChar(size_t index);
		size_t GetPreviousIndex(size_t index);
		size_t FindStepAdded(size_t S);

		std::string seed{ "" };
		size_t passStart{ 0 };
		int passLength{ 0 };

		//after step x, you added stepSums[x] chars total
		std::vector<size_t> stepSums{ 1 };
	};
}