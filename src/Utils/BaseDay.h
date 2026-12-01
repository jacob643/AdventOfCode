#pragma once

#include "Utils/Utils.h"

struct BaseDay
{
public:
	BaseDay(int year, int dayNumber, size_t testExpectedPart1, size_t testExpectedPart2)
		: year(year)
		, dayNumber(dayNumber)
		, testExpectedPart1(testExpectedPart1)
		, testExpectedPart2(testExpectedPart2)
	{}

	virtual ~BaseDay() {}

	virtual void Execute()
	{
		std::cout << "Executing Day " << dayNumber << std::endl;
		std::cout << std::endl << "Tests:" << std::endl;
		const bool testResults = Test();
		if (!testResults)
		{
			return;
		}

		std::cout << std::endl << "Results:" << std::endl;
		ExecuteImpl();
	}

private:
	const int year;
	const int dayNumber;
	const size_t testExpectedPart1 = 0;
	const size_t testExpectedPart2 = 0;

	virtual size_t Part1Impl(std::ifstream& data) = 0;

	virtual size_t Part2Impl(std::ifstream& data) = 0;

	virtual bool Test()
	{
		std::ifstream testData = GetTestInput(year, dayNumber);

		testData.seekg(0);
		size_t resultPart1;
		TimeTest([&]() mutable
		{
			resultPart1 = Part1Impl(testData);
			std::cout << "part 1: ";
		});

		if (testExpectedPart1 != resultPart1)
		{
			std::cerr << "part 1 test failed :(" << std::endl;
			return false;
		}

		std::cout << "part 1 test success!" << std::endl;

		testData.seekg(0);
		size_t resultPart2;
		TimeTest([&]() mutable
		{
			resultPart2 = Part2Impl(testData);
			std::cout << "part 2: ";
		});

		if (testExpectedPart2 != resultPart2)
		{
			std::cerr << "part 2 test failed :(" << std::endl;
			return false;
		}

		std::cout << "part 2 test success!" << std::endl;

		return true;
	}

	virtual void ExecuteImpl()
	{
		std::ifstream data = GetInput(year, dayNumber);

		data.seekg(0);
		size_t result1;
		TimeTest([&]() mutable
		{
			result1 = Part1Impl(data);
			std::cout << "part 1: ";
		});
		std::cout << "part 1: " << result1 << std::endl;

		data.seekg(0);
		size_t result2;
		TimeTest([&]() mutable
		{
			result2 = Part2Impl(data);
			std::cout << "part 2: ";
		});
		std::cout << "part 2: " << result2 << std::endl;
	}
};
