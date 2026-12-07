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
		auto secstr = std::to_string(sec);
		if (secstr.size() < 3)
		{
			auto millistr = std::to_string(milliS);
			millistr.resize(3 - secstr.size());
			secstr += "." + millistr;
		}
		out = secstr + " s";
	}
	else if (milliS > 0)
	{
		auto millistr = std::to_string(milliS);
		if (millistr.size() < 3)
		{
			auto microstr = std::to_string(microS);
			microstr.resize(3 - millistr.size());
			millistr += "." + microstr;
		}
		out = millistr + " ms";
	}
	else
	{
		out = std::to_string(microS) + " microseconds";
	}
	return out;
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
