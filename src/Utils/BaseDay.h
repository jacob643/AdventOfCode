#pragma once

#include "Utils/Utils.h"

struct BaseDay
{
public:
	BaseDay(int year, int dayNumber, std::optional<size_t> testExpectedPart1, std::optional<size_t> testExpectedPart2)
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
	const std::optional<size_t> testExpectedPart1 = 0;
	const std::optional<size_t> testExpectedPart2 = 0;

	virtual size_t Part1Impl(std::ifstream& data) = 0;

	virtual size_t Part2Impl(std::ifstream& data) = 0;

	virtual bool Test()
	{
		return TestPart1() && TestPart2();
	}

	virtual bool TestPart1()
	{
		if (!testExpectedPart1.has_value())
		{
			std::cout << "part 1: skipped (no expected data)" << std::endl;
			return true;
		}

		std::ifstream testData = GetTestInput(year, dayNumber);

		testData.seekg(0);
		size_t result;
		TimeTest([&]() mutable
		{
			result = Part1Impl(testData);
			std::cout << "part 1: ";
		});

		if (testExpectedPart1 != result)
		{
			std::cerr << "part 1 test failed :( expected: " << testExpectedPart1.value() << ", result: " << result << std::endl;
			return false;
		}

		std::cout << "part 1 test success!" << std::endl;
		return true;
	}

	virtual bool TestPart2()
	{
		if (!testExpectedPart2.has_value())
		{
			std::cout << "part 2: skipped (no expected data)" << std::endl;
			return true;
		}

		std::ifstream testData = GetTestInput(year, dayNumber);

		testData.seekg(0);
		size_t result;
		TimeTest([&]() mutable
		{
			result = Part2Impl(testData);
			std::cout << "part 2: ";
		});

		if (testExpectedPart2 != result)
		{
			std::cerr << "part 2 test failed :( expected: " << testExpectedPart2.value() << ", result: " << result << std::endl;
			return false;
		}

		std::cout << "part 2 test success!" << std::endl;

		return true;
	}

	virtual void ExecuteImpl()
	{
		std::ifstream data = GetInput(year, dayNumber);

		size_t result1;
		TimeTest([&]() mutable
		{
			result1 = Part1Impl(data);
			std::cout << "part 1: ";
		});
		std::cout << "part 1: " << result1 << std::endl;

		data = GetInput(year, dayNumber);
		size_t result2;
		TimeTest([&]() mutable
		{
			result2 = Part2Impl(data);
			std::cout << "part 2: ";
		});
		std::cout << "part 2: " << result2 << std::endl;
	}
};
