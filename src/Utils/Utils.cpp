#include "Utils.h"

void TimeTest(const std::function<void()>& func)
{
	using namespace std::chrono;

	auto start = high_resolution_clock::now();
	func();
	auto end = high_resolution_clock::now();

	auto ms = duration_cast<milliseconds>(end - start).count();
	std::cout << ms << " ms" << std::endl;
}

std::ifstream GetInput(int year, int day)
{
	std::ifstream data("data/" + std::to_string(year) + "/day" + std::to_string(day) + ".txt");
	if (!data.is_open())
	{
		std::cerr << "Failed to open input file" << std::endl;
	}
	return data;
}

std::ifstream GetTestInput(int year, int day)
{
	std::ifstream data("data/" + std::to_string(year) + "/testData/day" + std::to_string(day) + ".txt");
	if (!data.is_open())
	{
		std::cerr << "Failed to open test file" << std::endl;
	}
	return data;
}
