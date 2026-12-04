#include "AdventOfCode.h"
#include "Utils/Utils.h"
#include "Core/2015/2015.h"
#include "Core/2025/2025.h"
#include "Core/2026/2026.h"

// expects App.exe <year> <day> <part>
int main(int argc, char* argv[])
{
	Puzzle puzzle = ParseInput(argc, argv);
	Execute(puzzle);
	return 0;
}

Puzzle ParseInput(int argc, char* argv[])
{
	Puzzle out;
	out.year = 2015;
	out.day = 1;
	out.part = 1;

	if (argc > 1)
	{
		out.year = std::stoi(argv[1]);
	}

	if (argc > 2)
	{
		out.day = std::stoi(argv[2]);
	}

	if (argc > 3)
	{
		out.part = std::stoi(argv[3]);
	}

	return out;
}

void Execute(const Puzzle& puzzle)
{
	std::cout << "Executing " << puzzle.year << " day " << puzzle.day << " part " << puzzle.part << std::endl;
	switch (puzzle.year)
	{
	case 2015:
		AoC2015::Day(puzzle.day);
		break;
	case 2025:
		Year2025().Execute(puzzle.day, puzzle.part);
		break;
	case 2026:
	{
		std::string result;
		std::string time = TimeTest([&]()
		{
			result = Year2026().Execute(puzzle.day, puzzle.part);
		});
		std::cout << result << " in " << time << std::endl;
		break;
	}
	default:
		std::cerr << "Year not implemented" << std::endl;
		break;
	}
}
