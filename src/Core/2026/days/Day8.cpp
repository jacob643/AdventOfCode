#include "Day8.h"
#include "Day8.h"
#include "Day8.h"
#include "Day8.h"

std::string y2026::Day8::ExecutePart1(std::istream& data)
{
	Parse(data);
	return FindPass();
}

std::string y2026::Day8::ExecutePart2(std::istream& data)
{
	Parse(data);
	passStart += 100'000'000'000'000;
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
	std::string out;
	size_t index = passStart;
	for (size_t i = 0; i < passLength; i++)
	{
		out.push_back(FindChar(index + i));
	}
	return out;
}

char y2026::Day8::FindChar(size_t index)
{
	if (index < seed.size())
	{
		return seed[index];
	}
	return FindChar(GetPreviousIndex(index));
}

size_t y2026::Day8::GetPreviousIndex(size_t index)
{
	size_t S = index - seed.size();

	bool stepSumsExpanded = false;
	while (stepSums.back() - 1 < S)
	{
		stepSumsExpanded = true;
		stepSums.push_back(stepSums.back() + stepSums.size() + 1);
	}
	size_t stepAdded = 0;
	if (stepSumsExpanded)
	{
		stepAdded = stepSums.size() - 1;
	}
	else
	{
		stepAdded = FindStepAdded(S);
	}

	return stepAdded + (stepSums[stepAdded] - S - 1);
}

size_t y2026::Day8::FindStepAdded(size_t S)
{
	//binary search
	size_t stepLeft = 0;
	size_t stepRight = stepSums.size() - 1;
	while (stepRight != stepLeft)
	{
		size_t middle = (stepRight + stepLeft) / 2;
		if (stepSums[middle] - 1 < S)
		{
			stepLeft = middle + 1;
			continue;
		}
		else
		{
			stepRight = middle;
			continue;
		}
		break;
	}
	return stepRight;
}
