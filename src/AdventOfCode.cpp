#include "AdventOfCode.h"
#include "Utils/Utils.h"
#include "Core/2015/2015.h"
#include "Core/2025/2025.h"
#include "Core/2026/2026.h"

std::unordered_map<int, std::shared_ptr<Year>> GetYearMap()
{
	std::unordered_map<int, std::shared_ptr<Year>> yearMap;
	AOC_INIT_YEAR(2015);
	AOC_INIT_YEAR(2025);
	AOC_INIT_YEAR(2026);
	return yearMap;
}

// expects App.exe <year> <day> <part>
int main(int argc, char* argv[])
{
	Execute(ParseInput(argc, argv));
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
	auto yearMap = GetYearMap();
	auto yearIter = yearMap.find(puzzle.year);
	if (yearIter == yearMap.end())
	{
		std::cerr << "Year not implemented" << std::endl;
		return;
	}

	std::cout << "Executing " << puzzle.year << " day " << puzzle.day << " part " << puzzle.part << std::endl;
	std::string result;
	std::string time = TimeTest([&]()
	{
		result = yearIter->second->Execute(puzzle.day, puzzle.part);
	});

	std::cout << result << " in " << time << std::endl;
}
