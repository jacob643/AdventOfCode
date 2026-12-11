#pragma once
#include "Core/BaseDay.h"

namespace y2026
{
	struct Day11 : public Day
	{
	public:
		Day11()
			: Day(11)
		{
		}

		struct Operation
		{
			int64_t val{ 0 };

			// t: no cond, always true
			// '<': acc < comp
			// '>': acc > comp
			char cond{ 't' };
			int64_t comp{ 0 };

			// a: add val
			// s: val - acc
			char type{ 'a' };

			int64_t Apply(const int64_t& acc) const;
			std::vector<int64_t> GetPossibleInputs(const std::vector<int64_t>& accList) const;
		protected:
			void GetPossibleInputs(const int64_t& accOut, std::vector<int64_t>& out) const;
		};

		std::vector<Operation> opList{};

	protected:
		virtual std::string ExecutePart1(std::istream& data) override;
		virtual std::string ExecutePart2(std::istream& data) override;
		void Parse(std::istream& data);
	};
}