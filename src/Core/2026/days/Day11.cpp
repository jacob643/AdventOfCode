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
	std::vector<int64_t> outs = { 2026 };
	for (size_t i = 0; i < 80; i++)
	{
		outs = opList[opList.size() - 1 - i].GetPossibleInputs(outs);
	}
	return "only 80 last steps of " + std::to_string(opList.size()) + ": " + std::to_string(outs.size());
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

std::vector<int64_t> y2026::Day11::Operation::GetPossibleInputs(const std::vector<int64_t>& accList) const
{
	std::vector<int64_t> out;
	out.reserve(accList.size() * 2);
	for (const auto& acc: accList)
	{
		GetPossibleInputs(acc, out);
	}
	return out;
}

void y2026::Day11::Operation::GetPossibleInputs(const int64_t& accOut, std::vector<int64_t>& out) const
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
		out.push_back(accWithOp);
		return;
	}

	if (cond == '>' && accWithOp > comp)
	{
		out.push_back(accWithOp);
	}
	if (cond == '>' && accNoOp <= comp)
	{
		out.push_back(accNoOp);
	}
	if (cond == '<' && accWithOp < comp)
	{
		out.push_back(accWithOp);
	}
	if (cond == '<' && accNoOp >= comp)
	{
		out.push_back(accNoOp);
	}
}
