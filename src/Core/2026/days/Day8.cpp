#include "Day8.h"

std::string y2026::Day8::ExecutePart1(std::istream& data)
{
	Parse(data);
	return FindPass();
}

std::string y2026::Day8::ExecutePart2(std::istream& data)
{
	Parse(data);
	passLength += 100;
	return FindPass();
}

void y2026::Day8::Parse(std::istream& data)
{
	std::string s;
	data >> s;
	data >> seed;
	data >> s;
	data >> s;
	data >> passStart;
	data >> s;
	data >> s;
	data >> passLength;

	passStart--; // we want regular index, not char position.
}

std::string y2026::Day8::FindPass()
{
	return "";
}
