#pragma once

#include "Core/BaseDay.h"

namespace y2025
{
	struct Day12 : public Day
	{
	public:
		Day12()
			: Day(12)
		{
		}

		struct Shape
		{
			Shape(std::istream& is);

			void ResetPosition();
			void NextPosition();
			bool isInitialPosition();


			bool grid[3][3];
			int size = 0;

		private:
			void Rotate(int n);
			void Flip();
			int rotation = 0;
			bool isFlipped = false;
		};

		struct Puzzle
		{
			Puzzle(int* needs, int h, int l);

			int needs[6];
			std::vector<std::vector<bool>> map;
		};

	protected:
		virtual std::string ExecutePart1(std::istream& data) override;
		virtual std::string ExecutePart2(std::istream& data) override;
		std::vector<Shape> shapeList;
	};
}
