#include "Day11.h"

std::string y2026::Day11::ExecutePart1(std::istream& data)
{
	Parse(data);
	int64_t acc = 2026;
	for (int i = 0; i < opList.size(); i++)
	{
		acc = opList[i].Apply(acc);
	}

	return std::to_string(acc);
}

std::string y2026::Day11::ExecutePart2(std::istream& data)
{
	Parse(data);
	ComputeRangeListForAllOps();
	return std::to_string(GetRangeAmount(2026));
}

void y2026::Day11::Parse(std::istream& data)
{
	std::string s;
	bool shouldApply = false;
	Operation newOp;
	data >> s; // skip first "acc" not to add empty operation
	while (data >> s)
	{
		if (s == "acc")
		{
			//new line.
			opList.emplace_back();
			std::swap(opList.back(), newOp);
			continue;
		}
		else if (s == "=")
		{
			data >> s;
			if (s == "acc")
			{
				newOp.type = 'a';
				data >> s; assert(s == "+");
				data >> newOp.val;
			}
			else
			{
				newOp.type = 's';
				newOp.val = std::stoll(s);
				data >> s; assert(s == "-");
				data >> s; assert(s == "acc");
			}

			continue;
		}
		else if (s == "if")
		{
			data >> s; assert(s == "acc");
			data >> s;
			data >> newOp.comp;
			newOp.cond = s[0];
		}
	}

	opList.emplace_back();
	std::swap(opList.back(), newOp);
}

void y2026::Day11::ComputeRangeListForAllOps()
{
	for (const auto& op : opList)
	{
		ComputeRangeListForOp(op);
	}
}

void y2026::Day11::ComputeRangeListForOp(const Operation& op)
{
	SplitRangeListForOp(op);
	ApplyRangeListForOp(op);
	SplitRangeListOverlap();
	TryMergeRangeList();
}

void y2026::Day11::SplitRangeListForOp(const Operation& op)
{
	if (op.cond == 't') return;

	for (int i = 0; i < rangeList.size(); i++)
	{
		int64_t splitLPos = rangeList[i].l - 1;
		if (op.cond == '>' && rangeList[i].l <= op.comp && rangeList[i].r > op.comp)
		{
			splitLPos = op.comp;
		}
		else if (op.cond == '<' && rangeList[i].l < op.comp && rangeList[i].r >= op.comp)
		{
			splitLPos = op.comp - 1;
		}
		if (splitLPos == rangeList[i].l - 1)
		{
			continue;
		}
		rangeList.push_back(Range{ splitLPos + 1, rangeList[i].r, rangeList[i].amountOfInput });
		rangeList[i].r = splitLPos;
	}
}

void y2026::Day11::ApplyRangeListForOp(const Operation& op)
{
	for (auto& range : rangeList)
	{
		range.l = op.Apply(range.l);
		range.r = op.Apply(range.r);
		if (range.r < range.l)
		{
			std::swap(range.l, range.r);
		}
	}
}

void y2026::Day11::SplitRangeListOverlap()
{
	for (int i = 0; i < rangeList.size(); i++)
	{
		for (int j = i + 1; j < rangeList.size(); j++)
		{
			if (rangeList[i].l > rangeList[j].r || rangeList[i].r < rangeList[j].l)
			{
				continue;
			}

			// overlap!
			size_t leftIndex = i;
			size_t rightIndex = j;
			if (rangeList[rightIndex].l < rangeList[leftIndex].l)
			{
				std::swap(leftIndex, rightIndex);
			}

			if (rangeList[leftIndex].l != rangeList[rightIndex].l)
			{
				// split the first part.
				rangeList.push_back(Range{ rangeList[leftIndex].l, rangeList[rightIndex].l - 1, rangeList[leftIndex].amountOfInput });
				rangeList[leftIndex].l = rangeList[rightIndex].l;
			}

			if (rangeList[rightIndex].r == rangeList[leftIndex].r)
			{
				rangeList[leftIndex].amountOfInput += rangeList[rightIndex].amountOfInput;
				std::swap(rangeList[rightIndex], rangeList.back());
				rangeList.pop_back();
				j = i;
				continue;
			}

			if (rangeList[rightIndex].r < rangeList[leftIndex].r)
			{
				std::swap(rightIndex, leftIndex);
			}

			rangeList[leftIndex].amountOfInput += rangeList[rightIndex].amountOfInput;
			rangeList[rightIndex].l = rangeList[leftIndex].r + 1;

			j = i;
		}
	}
}

void y2026::Day11::TryMergeRangeList()
{
	for (int i = 0; i < rangeList.size(); i++)
	{
		for (int j = i + 1; j < rangeList.size(); j++)
		{
			if (rangeList[i].amountOfInput != rangeList[j].amountOfInput)
			{
				continue;
			}
			size_t leftIndex = i;
			size_t rightIndex = j;
			if (rangeList[rightIndex].l < rangeList[leftIndex].l)
			{
				std::swap(leftIndex, rightIndex);
			}

			if (rangeList[leftIndex].r + 1 != rangeList[rightIndex].l)
			{
				continue;
			}

			//merge
			rangeList[leftIndex].r = rangeList[rightIndex].r;
			std::swap(rangeList[rightIndex], rangeList.back());
			rangeList.pop_back();
			j = i;
		}
	}
}

int64_t y2026::Day11::GetRangeAmount(const int64_t& output)
{
	for (const auto& range : rangeList)
	{
		if (range.l <= output && range.r >= output)
		{
			return range.amountOfInput;
		}
	}
	return 0;
}

int64_t y2026::Day11::Operation::Apply(const int64_t& acc) const
{
	const bool shouldApply = cond == 't' ||
		(cond == '<' && acc < comp) ||
		(cond == '>' && acc > comp);

	if (!shouldApply)
	{
		return acc;
	}

	int64_t out = acc;

	if (type == 's')
	{
		out *= -1;
	}

	return out + val;
}
