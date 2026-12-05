#pragma once

#include "Core/BaseDay.h"

namespace y2025
{
	struct Day11 : public Day
	{
	public:
		Day11()
			: Day(11)
		{
		}

		struct PathData
		{
			size_t directOut = 0;
			size_t withdac = 0;
			size_t withfft = 0;
			size_t withboth = 0;
			bool calculated = false;
		};
		typedef int Code;

		Code Encode(char a, char b, char c);
		inline Code Encode(const std::string& name);

	protected:
		virtual std::string ExecutePart1(std::istream& data) override;
		virtual std::string ExecutePart2(std::istream& data) override;
		std::map<Code, std::vector<Code>> relationshipMap;
		std::map<Code, size_t> waysMap;
	};
}
