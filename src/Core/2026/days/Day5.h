#pragma once

#include "Core/BaseDay.h"

namespace y2026
{
	struct Day5 : public Day
	{
	public:
		Day5()
			: Day(5)
		{}

		struct Button
		{
			Button(char type, int A = 0, int B = 0)
				: type(type)
				, A(A)
				, B(B)
			{}

			void ApplyTo(int& num);
			const char type;
			const int A;
			const int B;
		private:
			void NoOp(int& num);
			void Append(int& num);
			void Mul(int& num);
			void Div(int& num);
			void Replace(int& num);
			void Octal(int& num);
			void Backspace(int& num);
		};

	protected:
		virtual std::string ExecutePart1(std::istream& data) override;
		virtual std::string ExecutePart2(std::istream& data) override;
		void ReadButtons(std::istream& data);
		std::vector<Button> buttonList;
		std::unordered_set<int> possibleNums;
	};
}