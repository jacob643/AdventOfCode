#pragma once
#include "Core/BaseDay.h"

namespace y2026
{
	struct Day7 : public Day
	{
	public:
		Day7()
			: Day(7)
		{
		}

		struct Link
		{
			enum class Type
			{
				INVALID,
				COORD,
				REF,
				BETWEEN,
				NOTMAIN,
			};

			static Link MakeCoord(int x, int y);
			static Link MakeRef(int dx, int dy, size_t A);
			static Link MakeBetween(size_t A, size_t B);
			static Link MakeNotMain(size_t src);

			Type type{ Type::INVALID };
			std::pair<int, int> val{ 0,0 };
			size_t A{ 0 };
			size_t B{ 0 };
		};


	protected:
		virtual std::string ExecutePart1(std::istream& data) override;
		virtual std::string ExecutePart2(std::istream& data) override;
		void Parse(std::istream& data);

		size_t Encode(const std::string& str);
		std::string Decode(size_t item);

		std::optional<std::pair<int, int>> FindCoord(size_t src);
		std::optional<std::pair<int, int>> FindCoord(size_t src, std::unordered_set<size_t>& workingSet);
		void PrintLinks(size_t root);

		std::map<size_t, std::vector<Link>> linkMap;
	};
}