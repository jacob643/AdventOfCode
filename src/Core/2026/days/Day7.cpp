#include "Day7.h"

std::string y2026::Day7::ExecutePart1(std::istream& data)
{
	Parse(data);
	auto coord = linkMap[Encode("SHOVEL")].FindCoord(linkMap);

	return std::to_string(coord.first) + "," + std::to_string(coord.second);
}

std::string y2026::Day7::ExecutePart2(std::istream& data)
{
	return "";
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
			linkMap[src] = Link::MakeBetween(A, B);
		}
		else if (c == 'a') // at coord
		{
			int x, y;
			data >> s;
			data >> x;
			data >> c;
			data >> y;
			linkMap[src] = Link::MakeCoord(x, y);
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

			linkMap[src] = Link::MakeRef(x, y, Encode(s));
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

std::pair<int, int> y2026::Day7::Link::FindCoord(std::map<size_t, Link>& linkMap)
{
	switch (type)
	{
	case Type::INVALID:
	{
		assert(false); //trying to find coord on uninitiated link
		break;
	}
	case Type::COORD:
	{
		break;
	}
	case Type::REF:
	{
		auto Acoord = linkMap[A].FindCoord(linkMap);
		val.first += Acoord.first;
		val.second += Acoord.second;
		type = Type::COORD;
		break;
	}
	case Type::BETWEEN:
	{
		auto Acoord = linkMap[A].FindCoord(linkMap);
		auto Bcoord = linkMap[B].FindCoord(linkMap);
		val.first = (Acoord.first + Bcoord.first) / 2;
		val.second = (Acoord.second + Bcoord.second ) / 2;
		type = Type::COORD;
		break;
	}
	default:
	{
		assert(false); // unimplemented link type
	}
	}
	return val;
}
