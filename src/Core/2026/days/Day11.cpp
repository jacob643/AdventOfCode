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
	std::unordered_set<int64_t> outs = { 2026 };
	for (size_t i = 0; i < 60; i++)
	{
		outs = opList[opList.size() - 1 - i].GetPossibleInputs(outs);
	}
	return "only 60 last steps: " + std::to_string(outs.size());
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

int64_t y2026::Day11::Operation::Apply(int64_t acc)
{
	const bool shouldApply = cond == 't' ||
		(cond == '<' && acc < comp) ||
		(cond == '>' && acc > comp);

	if (!shouldApply)
	{
		return acc;
	}

	if (type == 's')
	{
		acc *= -1;
	}

	return acc + val;
}

std::unordered_set<int64_t> y2026::Day11::Operation::GetPossibleInputs(const std::unordered_set<int64_t>& accList)
{
	std::unordered_set<int64_t> out;
	for (const auto& acc: accList)
	{
		GetPossibleInputs(acc, out);
	}
	return out;
}

void y2026::Day11::Operation::GetPossibleInputs(int64_t accOut, std::unordered_set<int64_t>& out)
{
	int64_t accNoOp = accOut;
	int64_t accWithOp;
	if (type == 's')
	{
		// reverse of accOut = val - accWithOp.
		accWithOp = val - accOut;
	}
	else if (type == 'a')
	{
		// reverse of accOut = accWithOp + val
		accWithOp = accOut - val;
	}
	if (cond == 't')
	{
		out.insert(accWithOp);
		return;
	}

	if (cond == '>' && accWithOp > comp)
	{
		out.insert(accWithOp);
	}
	if (cond == '>' && accNoOp <= comp)
	{
		out.insert(accNoOp);
	}
	if (cond == '<' && accWithOp < comp)
	{
		out.insert(accWithOp);
	}
	if (cond == '<' && accNoOp >= comp)
	{
		out.insert(accNoOp);
	}
}
