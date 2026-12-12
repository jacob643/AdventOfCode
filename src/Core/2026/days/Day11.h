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
		protected:
		};

		struct Range
		{
			int64_t l{ 0 }; // inclusive
			int64_t r{ 0 }; // inclusive
			int64_t amountOfInput{ 0 };
		};

		std::vector<Operation> opList{};
		std::vector<Range> rangeList{ Range{INT64_MIN/4, INT64_MAX/4, 1} };
	protected:
		virtual std::string ExecutePart1(std::istream& data) override;
		virtual std::string ExecutePart2(std::istream& data) override;
		void Parse(std::istream& data);
		void ComputeRangeListForAllOps();
		void ComputeRangeListForOp(const Operation& op);
		void SplitRangeListForOp(const Operation& op);
		void ApplyRangeListForOp(const Operation& op);
		void SplitRangeListOverlap();
		void TryMergeRangeList(); // merge end-to-ends

		int64_t GetRangeAmount(const int64_t& output);
	};
}