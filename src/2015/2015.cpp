#include "2015.h"
#include "Utils/Utils.h"

static void Day1(std::istream& data)
{
	std::cout << "Executing Day 1" << std::endl;

	char c;
	int pos = 0;
	size_t enterBasement = 0;
	for (size_t i = 1; (data >> c).good(); i++)
	{
		if (c == '(')
		{
			pos++;
		}
		else if (c == ')')
		{
			pos--;
		}
		if (enterBasement == 0 && pos == -1)
		{
			enterBasement = i;
		}
	}

	std::cout << "Entered basement at intruction: " << enterBasement << std::endl;
	std::cout << "Final position: " << pos << std::endl;
}

static void Day2(std::istream& data)
{
	std::cout << "Executing Day 2" << std::endl;

	size_t sum = 0;
	size_t extra;
	char c;
	int lwh[3];
	while (data.good())
	{
		data >> lwh[0] >> c >> lwh[1] >> c >> lwh[2];
		int bigger = 0;
		for (int i = 1; i < 3; i++)
		{
			if (lwh[i] > lwh[bigger])
			{
				bigger = i;
			}
		}

		sum += 2 * (lwh[0] * lwh[1] + lwh[1] * lwh[2] + lwh[0] * lwh[2]);
		extra = 1;
		for (int i = 0; i < 3; i++)
		{
			if (i != bigger)
			{
				extra *= lwh[i];
			}
		}

		sum += extra;
	}
	std::cout << "paper: " << sum << std::endl;

	data.seekg(0);
	sum = 0;
	while (data.good())
	{
		data >> lwh[0] >> c >> lwh[1] >> c >> lwh[2];
		int bigger = 0;
		for (int i = 1; i < 3; i++)
		{
			if (lwh[i] > lwh[bigger])
			{
				sum += 2 * lwh[bigger];
				bigger = i;
				continue;
			}
			sum += 2 * lwh[i];

		}

		sum += lwh[0] * lwh[1] * lwh[2];
	}
	std::cout << "ribbon: " << sum << std::endl;
}

static void Day3(std::istream& data)
{
	std::cout << "Executing Day 3" << std::endl;

	std::map<int, std::map<int, int>> map;
	int x = 0;
	int y = 0;
	map[x][y] = 1; //starts giving where he is.
	int sum = 1;
	char c;
	while ((data >> c).good())
	{
		switch (c)
		{
		case '>':
			x++;
			break;
		case '<':
			x--;
			break;
		case '^':
			y++;
			break;
		case 'v':
			y--;
			break;
		default:
			std::cerr << "wrong instruction" << std::endl;
		}

		map[x][y] += 1;
		if (map[x][y] == 1)
		{
			sum++;
		}
	}
	std::cout << "sum 1: " << sum << std::endl;

	data.clear();
	data.seekg(0);
	bool test = data.good();
	map.clear();

	int ogx = 0;
	int ogy = 0;
	int rx = 0;
	int ry = 0;

	map[ogx][ogy] = 2; //starts giving where OG Santa and RobotSanta are.
	sum = 1;

	for (int i = 0; (data >> c).good(); i++)
	{
		int& x = (i % 2 == 0) ? ogx : rx;
		int& y = (i % 2 == 0) ? ogy : ry;
		switch (c)
		{
		case '>':
			x++;
			break;
		case '<':
			x--;
			break;
		case '^':
			y++;
			break;
		case 'v':
			y--;
			break;
		default:
			std::cerr << "wrong instruction" << std::endl;
		}

		map[x][y] += 1;
		if (map[x][y] == 1)
		{
			sum++;
		}
	}
	std::cout << "sum 2: " << sum << std::endl;
}

static void Day4(std::istream& data)
{
	std::cout << "Executing Day 4" << std::endl;
	std::string key;
	data >> key;

	for (int i = 0; i < INT_MAX; i++)
	{

	}
}

static void Day5(std::istream& data)
{
	std::cout << "Executing Day 5" << std::endl;
	std::string item;
	int sum = 0;
	while (data.good())
	{
		int vowelamount = 0;
		bool doubleLetter = false;
		bool containsBadStr = true;
		std::vector<std::string> forbiddenstrings =
		{
			"ab",
			"cd",
			"pq",
			"xy"
		};
		std::string vowels = "aeiou";
		data >> item;

		for (int i = 0; i < item.size(); i++)
		{
			containsBadStr = [&]() mutable
			{
				for (const std::string& badStr : forbiddenstrings)
				{
					if (i + badStr.size() > item.size())
					{
						continue;
					}

					bool areSame = true;
					for (int j = 0; j < badStr.size(); j++)
					{
						if (item[i + j] != badStr[j])
						{
							areSame = false;
							break;
						}
					}
					if (areSame)
					{
						return true;
					}
				}
				return false;
			}();
			if (containsBadStr)
			{
				break;
			}

			if (item.size() > i + 1)
			{
				if (item[i] == item[i + 1])
				{
					doubleLetter = true;
				}
			}

			for (char vowel : vowels)
			{
				if (item[i] == vowel)
				{
					vowelamount++;
					break;
				}
			}

		}

		if (!containsBadStr && doubleLetter && vowelamount >= 3)
		{
			sum++;
		}
	}
	std::cout << "sum 1: " << sum << std::endl;

	data.seekg(0);
	sum = 0;
	while (data.good())
	{
		data >> item;

		bool doubleLetter = false;
		bool doublePair = false;

		for (int i = 0; i < item.size(); i++)
		{
			if (!doubleLetter && i + 2 < item.size() && item[i] == item[i + 2])
			{
				doubleLetter = true;
			}

			for (int j = i + 2; !doublePair && j + 1 < item.size(); j++)
			{
				doublePair = (item[i] == item[j] && item[i + 1] == item[j + 1]);
			}

			if (doubleLetter && doublePair)
			{
				sum += 1;
				break;
			}
		}
	}

	std::cout << "sum 2: " << sum << std::endl;
}

int lightsLevels[1000][1000];
bool lights[1000][1000];

static void Day6(std::istream& data)
{
	std::cout << "Executing Day 6" << std::endl;

	for (bool(& lightRow)[1000] : lights)
	{
		for (bool& light : lightRow)
		{
			light = 0;
		}
	}

	int sum = 0;

	std::string str;
	int val[4];
	char c;

	std::string op;

	while (data.good())
	{
		data >> op;
		if (op != "toggle")
		{
			data >> op;
		}
		data >> val[0] >> c >> val[1] >> str >> val[2] >> c >> val[3];
		if (op == "toggle")
		{
			for (int i = val[0]; i <= val[2]; i++)
			{
				for (int j = val[1]; j <= val[3]; j++)
				{
					lights[i][j] = !lights[i][j];
				}
			}
		}
		else if (op == "on")
		{
			for (int i = val[0]; i <= val[2]; i++)
			{
				for (int j = val[1]; j <= val[3]; j++)
				{
					lights[i][j] = true;
				}
			}
		}
		else // op == "off"
		{
			for (int i = val[0]; i <= val[2]; i++)
			{
				for (int j = val[1]; j <= val[3]; j++)
				{
					lights[i][j] = false;
				}
			}
		}
	}

	for (const bool(&lightRow)[1000] : lights)
	{
		for (const bool& light : lightRow)
		{
			if (light)
			{
				sum++;
			}
		}
	}
	std::cout << "sum1: " << sum << std::endl;

	for (int(&lightRow)[1000] : lightsLevels)
	{
		for (int& light : lightRow)
		{
			light = 0;
		}
	}

	sum = 0;
	data.seekg(0);

	while (data.good())
	{
		data >> op;
		if (op != "toggle")
		{
			data >> op;
		}
		data >> val[0] >> c >> val[1] >> str >> val[2] >> c >> val[3];
		if (op == "toggle")
		{
			for (int i = val[0]; i <= val[2]; i++)
			{
				for (int j = val[1]; j <= val[3]; j++)
				{
					lightsLevels[i][j] += 2;
				}
			}
		}
		else if (op == "on")
		{
			for (int i = val[0]; i <= val[2]; i++)
			{
				for (int j = val[1]; j <= val[3]; j++)
				{
					lightsLevels[i][j]++;
				}
			}
		}
		else // op == "off"
		{
			for (int i = val[0]; i <= val[2]; i++)
			{
				for (int j = val[1]; j <= val[3]; j++)
				{
					if (lightsLevels[i][j] == 0)
					{
						continue;
					}
					lightsLevels[i][j]--;
				}
			}
		}
	}

	for (const int(&lightRow)[1000] : lightsLevels)
	{
		for (const int& light : lightRow)
		{
			sum += light;
		}
	}
	std::cout << "sum2: " << sum << std::endl;
	// 14747699 too low
}

static void Day7(std::istream& data)
{
	std::cout << "Executing Day 7" << std::endl;
}

static void Day8(std::istream& data)
{
	std::cout << "Executing Day 8" << std::endl;
}

static void Day9(std::istream& data)
{
	std::cout << "Executing Day 9" << std::endl;
}

static void Day10(std::istream& data)
{
	std::cout << "Executing Day 10" << std::endl;
}

static void Day11(std::istream& data)
{
	std::cout << "Executing Day 11" << std::endl;
}

static void Day12(std::istream& data)
{
	std::cout << "Executing Day 12" << std::endl;
}

void AoC2015::Day(int n)
{
	std::ifstream data = GetInput(2015, n);
	switch (n)
	{
	case 1: Day1(data); break;
	case 2: Day2(data); break;
	case 3: Day3(data); break;
	case 4: Day4(data); break;
	case 5: Day5(data); break;
	case 6: Day6(data); break;
	case 7: Day7(data); break;
	case 8: Day8(data); break;
	case 9: Day9(data); break;
	case 10: Day10(data); break;
	case 11: Day11(data); break;
	case 12: Day12(data); break;
	default:
		std::cerr << "Invalid day: " << n << std::endl;
		return;
	}
}