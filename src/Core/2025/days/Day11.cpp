#include "Day11.h"

y2025::Day11::Code y2025::Day11::Encode(char a, char b, char c)
{
	return
		(a - 'a' + 1) * 10000 +
		(b - 'a' + 1) * 100 +
		(c - 'a' + 1);
}

y2025::Day11::Code y2025::Day11::Encode(const std::string& name)
{
	assert(name.size() == 3);
	return Encode(name[0], name[1], name[2]);
}

std::string y2025::Day11::ExecutePart1(std::istream& data)
{
	char a, b, c;
	while ((data >> a).good())
	{
		std::vector<Code> rel;
		Code node;
		data.get(b);
		data.get(c);
		node = Encode(a, b, c);
		data.get(c);
		assert(c == ':');
		data.get(c);
		while (c == ' ')
		{
			data.get(a);
			data.get(b);
			data.get(c);
			rel.push_back(Encode(a, b, c));
			data.get(c); //' ' or '\n'
		}
		relationshipMap[node] = std::move(rel);
	}
	waysMap[Encode("out")] = 1;

	// we assume there's no loops in the graph, otherwise, there's an infinite ways of reaching the out node

	auto calculateWaysOutDFS = [&](auto&& self, Code node) -> size_t
	{
		if (waysMap[node] == 0)
		{
			for (const Code& next : relationshipMap[node])
			{
				waysMap[node] += self(self, next);
			}
		}

		return waysMap[node];
	};

	std::function<size_t(Code node)> calculateWaysOut = [&](Code node)
	{
		return calculateWaysOutDFS(calculateWaysOutDFS, node);
	};

	size_t sum = calculateWaysOut(Encode("you"));

	return std::to_string(sum);
}

std::string y2025::Day11::ExecutePart2(std::istream& data)
{
	ExecutePart1(data);
	std::map<Code, PathData> superWaysMap;
	superWaysMap[Encode("out")].directOut = 1;
	superWaysMap[Encode("out")].calculated = true;

	auto calculateSuperWaysOutDFS = [&](auto&& self, Code node) -> void
	{
		if (superWaysMap[node].calculated)
		{
			return;
		}

		for (const Code& next : relationshipMap[node])
		{
			self(self, next);
			superWaysMap[node].directOut += superWaysMap[next].directOut;
			superWaysMap[node].withdac += superWaysMap[next].withdac;
			superWaysMap[node].withfft += superWaysMap[next].withfft;
			superWaysMap[node].withboth += superWaysMap[next].withboth;
		}
		if (node == Encode("dac"))
		{

			superWaysMap[node].withdac += superWaysMap[node].directOut;
			superWaysMap[node].withboth += superWaysMap[node].withfft;
			superWaysMap[node].directOut = 0;
			superWaysMap[node].withfft = 0;
		}
		else if (node == Encode("fft"))
		{

			superWaysMap[node].withfft += superWaysMap[node].directOut;
			superWaysMap[node].withboth += superWaysMap[node].withdac;
			superWaysMap[node].directOut = 0;
			superWaysMap[node].withdac = 0;
		}

		superWaysMap[node].calculated = true;
	};

	std::function<size_t(Code node)> calculateSuperWaysOut = [&](Code node) -> size_t
	{
		calculateSuperWaysOutDFS(calculateSuperWaysOutDFS, node);
		return superWaysMap[node].withboth;
	};

	size_t sum = calculateSuperWaysOut(Encode("svr"));
	return std::to_string(sum);
}
