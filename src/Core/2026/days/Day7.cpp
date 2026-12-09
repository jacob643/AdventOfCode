#include "Day7.h"

std::string y2026::Day7::ExecutePart1(std::istream& data)
{
	Parse(data);
	//PrintLinks(Encode("SHOVEL"));
	auto coord = FindCoord(Encode("SHOVEL"));
	if (!coord.has_value())
	{
		return "coordinates not found! :(";
	}
	return std::to_string(coord.value().first) + "," + std::to_string(coord.value().second);
}

std::string y2026::Day7::ExecutePart2(std::istream& data)
{
	Parse(data);
	//PrintLinks(Encode("X"));

	auto coord = FindCoord(Encode("X"));
	if (!coord.has_value())
	{
		return "coordinates not found! :(";
	}
	return std::to_string(coord.value().first) + "," + std::to_string(coord.value().second);
}

void y2026::Day7::Parse(std::istream& data)
{
	std::string s;
	char c;
	while (data >> s)
	{
		size_t src = Encode(s);
		data >> s; // is
		data >> c;
		if (c == 'b') // between
		{
			size_t A, B;
			data >> s;
			data >> s;
			A = Encode(s);
			data >> s;
			data >> s;
			B = Encode(s);
			linkMap[src].push_back(Link::MakeBetween(A, B));
			linkMap[A].push_back(Link::MakeNotMain(src));
			linkMap[B].push_back(Link::MakeNotMain(src));
		}
		else if (c == 'a') // at coord
		{
			int x, y;
			data >> s;
			data >> x;
			data >> c;
			data >> y;
			linkMap[src].push_back(Link::MakeCoord(x, y));
		}
		else // +/- refference
		{
			int x, y;
			data >> x;
			if (c == '-')
			{
				x *= -1;
			}
			data >> c;
			data >> y;
			data >> s;
			data >> s;
			size_t A = Encode(s);
			linkMap[src].push_back(Link::MakeRef(x, y, Encode(s)));
			linkMap[A].push_back(Link::MakeNotMain(src));
		}
	}
}

size_t y2026::Day7::Encode(const std::string& str)
{
	assert(str.size() < 8);
	size_t out = 0;
	for (const char& c : str)
	{
		out *= 26;
		out += (c - 'A' + 1);
	}
	return out;
}

std::string y2026::Day7::Decode(size_t item)
{
	std::string out = "";
	while (item > 0)
	{
		out = "a" + out;
		out[0] = ('A' - 1 + (item % 26));
		item /= 26;
	}
	return out;
}

y2026::Day7::Link y2026::Day7::Link::MakeCoord(int x, int y)
{
	Link out;
	out.type = Type::COORD;
	out.val = { x, y };
	return out;
}

y2026::Day7::Link y2026::Day7::Link::MakeRef(int dx, int dy, size_t A)
{
	Link out;
	out.type = Type::REF;
	out.val = { dx, dy };
	out.A = A;
	return out;
}

y2026::Day7::Link y2026::Day7::Link::MakeBetween(size_t A, size_t B)
{
	Link out;
	out.type = Type::BETWEEN;
	out.A = A;
	out.B = B;
	return out;
}

y2026::Day7::Link y2026::Day7::Link::MakeNotMain(size_t src)
{
	Link out;
	out.type = Type::NOTMAIN;
	out.A = src;
	return out;
}

std::optional<std::pair<int, int>> y2026::Day7::FindCoord(size_t src)
{
	std::unordered_set<size_t> workingSet;
	return FindCoord(src, workingSet);
}

std::optional<std::pair<int, int>> y2026::Day7::FindCoord(size_t src, std::unordered_set<size_t>& workingSet)
{
	if (workingSet.find(src) != workingSet.end())
	{
		return {};
	}

	workingSet.insert(src);
	for (const Link& link : linkMap[src])
	{
		if (link.type == Link::Type::COORD)
		{
			workingSet.erase(src);
			return link.val;
		}
	}

	for (Link& link : linkMap[src])
	{
		switch (link.type)
		{
		case Link::Type::INVALID:
		{
			assert(false); //invalid link inserted to the linkMap
			break;
		}
		case Link::Type::COORD:
		{
			workingSet.erase(src);
			return link.val;
		}
		case Link::Type::REF:
		{
			auto Acoord = FindCoord(link.A, workingSet);
			if (!Acoord)
			{
				continue;
			}

			link.val.first += Acoord.value().first;
			link.val.second += Acoord.value().second;
			link.type = Link::Type::COORD;
			workingSet.erase(src);
			return link.val;
		}
		case Link::Type::BETWEEN:
		{
			auto Acoord = FindCoord(link.A, workingSet);
			auto Bcoord = FindCoord(link.B, workingSet);
			if (!Acoord || !Bcoord)
			{
				continue;
			}
			link.val.first  = (Acoord.value().first + Bcoord.value().first) / 2;
			link.val.second = (Acoord.value().second + Bcoord.value().second ) / 2;
			link.type = Link::Type::COORD;
			workingSet.erase(src);
			return link.val;
			break;
		}
		case Link::Type::NOTMAIN:
		{
			auto Acoord = FindCoord(link.A, workingSet);
			if (!Acoord)
			{
				continue;
			}
			//reverse operation to now find src

			for (const Link& Alink : linkMap[link.A])
			{
				if (Alink.type == Link::Type::REF && Alink.A == src)
				{
					link.val.first = Acoord.value().first - Alink.val.first;
					link.val.second = Acoord.value().second - Alink.val.second;
					link.type = Link::Type::COORD;
					break;
				}
				else if (Alink.type == Link::Type::BETWEEN && (Alink.A == src || Alink.B == src))
				{
					const size_t& B = Alink.A == src ? Alink.B : Alink.A;
					auto Bcoord = FindCoord(B, workingSet);
					if (!Bcoord)
					{
						continue;
					}

					link.val.first = Acoord.value().first + (Acoord.value().first - Bcoord.value().first);
					link.val.second = Acoord.value().second + (Acoord.value().second - Bcoord.value().second);
					link.type = Link::Type::COORD;
					break;
				}
			}

			if (link.type != Link::Type::COORD)
			{
				break;
			}

			workingSet.erase(src);
			return link.val;
		}
		default:
		{
			assert(false); // unimplemented link type
		}
		}
	}

	return {};
}


void y2026::Day7::PrintLinks(size_t root)
{
	std::unordered_set<size_t> workingSet;
	std::vector<size_t> queue{ root };
	std::vector<size_t> next;

	std::cout << "printing refs of root: " << Decode(root) << std::endl;
	for (int i = 0;!queue.empty(); i++)
	{
		std::cout << "~~~~~~ layer " << i << " ~~~~~~" << std::endl;
		for (auto item : queue)
		{
			if (workingSet.find(item) != workingSet.end())
			{
				continue;
			}
			workingSet.insert(item);
			std::cout << Decode(item);
			for (const auto& link : linkMap[item])
			{
				if (link.type == Link::Type::COORD)
				{
					std::cout << "*";
				}
				else if (link.type == Link::Type::NOTMAIN || link.type == Link::Type::REF)
				{
					next.push_back(link.A);
				}
				else if (link.type == Link::Type::BETWEEN)
				{
					next.push_back(link.A);
					next.push_back(link.B);
				}
			}
			std::cout << ", ";
		}
		std::cout << std::endl;
		queue.clear();
		std::swap(next, queue);
	}
}
