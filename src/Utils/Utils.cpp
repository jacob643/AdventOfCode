#include "Utils.h"

std::string TimeTest(const std::function<void()>& func)
{
	using namespace std::chrono;

	auto start = high_resolution_clock::now();
	func();
	auto end = high_resolution_clock::now();

	auto microS = duration_cast<microseconds>(end - start).count();
	auto milliS = duration_cast<milliseconds>(end - start).count();
	auto sec = duration_cast<seconds>(end - start).count();
	std::string out;
	if (sec > 0)
	{
		out = std::to_string(sec) + " s";
	}
	else if (milliS > 0)
	{
		out = std::to_string(milliS) + " ms";
	}
	else
	{
		out = std::to_string(microS) + " microseconds";
	}
	return out;
}

std::istringstream GetInput()
{
	std::ostringstream temp;
	temp << std::cin.rdbuf();
	return std::istringstream(std::istringstream(temp.str()));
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
