#include "2025.h"
#include "Utils/Utils.h"

void Day1(std::istream& data)
{
	std::cout << "Executing Day 1" << std::endl;
	int arrow = 50;
	char c;
	int move = 0;
	int password = 0;

	while (data.good())
	{
		data >> c;
		data >> move;
		if (c == 'L')
		{
			arrow -= move;
		}
		if (c == 'R')
		{
			arrow += move;
		}
		arrow %= 100;
		if (arrow == 0)
		{
			password++;
		}
	}
	std::cout << "Password1: " << password << std::endl;

	data.seekg(0);
	arrow = 50;
	move = 0;
	password = 0;

	while (data.good())
	{
		data >> c;
		data >> move;

		if (arrow == 0 && c == 'L')
		{
			password--;
		}

		arrow += (c == 'R') ? move : -move;

		int div = arrow / 100;

		if (arrow < 1)
		{
			div = -div + 1;
		}

		arrow %= 100;
		if (arrow < 0)
		{
			arrow += 100;
		}

		password += div;
	}
	std::cout << "Password2: " << password << std::endl;
	//Password1: 1105
	//Password2: 6599
}

void Day2(std::istream& data)
{
	std::cout << "Executing Day 2" << std::endl;

	size_t min_range, max_range;
	size_t sum = 0;
	char c;

	while (data.good())
	{
		data >> min_range >> c >> max_range;
		if (c != '-')
		{
			std::cerr << "Invalid input format" << std::endl;
			return;
		}
		if (data.good())
		{
			data >> c;
			if (c != ',')
			{
				std::cerr << "Invalid input format" << std::endl;
				return;
			}
		}

		int min_size = static_cast<int>(std::to_string(min_range).size());
		int max_size = static_cast<int>(std::to_string(max_range).size());
		for (size_t i = min_size; i <= max_size; i++)
		{
			if (i % 2 != 0)
			{
				continue;
			}
			const size_t patternMax = static_cast<size_t>(std::pow(10, i / 2));
			for (size_t j = std::max(min_range/patternMax, patternMax/10); j <= max_range/patternMax && j < patternMax; j++)
			{
				size_t num = j * (patternMax + 1);
				if (num >= min_range && num <= max_range)
				{
					sum += num;
				}
			}
		}
	}
	std::cout << "Sum 1: " << sum << std::endl;

	data.seekg(0);
	sum = 0;
	while (data.good())
	{
		data >> min_range >> c >> max_range;
		if (c != '-')
		{
			std::cerr << "Invalid input format" << std::endl;
			return;
		}
		if (data.good())
		{
			data >> c;
			if (c != ',')
			{
				std::cerr << "Invalid input format" << std::endl;
				return;
			}
		}

		int min_size = static_cast<int>(std::to_string(min_range).size());
		int max_size = static_cast<int>(std::to_string(max_range).size());
		for (size_t numSize = min_size; numSize <= max_size; numSize++)
		{
			std::unordered_set<size_t> seenPatterns;
			for (int patternSize = 1; patternSize <= numSize / 2; patternSize++)
			{
				if (numSize % patternSize != 0)
				{
					continue;
				}
				const size_t patternCount = numSize / patternSize;

				const size_t patternMax = static_cast<size_t>(std::pow(10, patternSize));
				for (size_t pattern = std::max(min_range / static_cast<size_t>(std::pow(10, (patternCount - 1) * patternSize)), patternMax / 10); pattern <= max_range / static_cast<size_t>(std::pow(10, (patternCount - 1) * patternSize)) && pattern < patternMax; pattern++)
				{
					size_t num = 0;
					for (int i = 0; i < patternCount; i++)
					{
						num = (num * patternMax) + pattern;
					}

					if (num >= min_range && num <= max_range && seenPatterns.find(num) == seenPatterns.end())
					{
						sum += num;
						seenPatterns.insert(num);
					}
				}
			}
		}
	}
	std::cout << "Sum 2: " << sum << std::endl;

	// Sum 1: 30599400849
	// Sum 2: 46270373595
}

void Day3(std::istream& data)
{
	std::cout << "Executing Day 3" << std::endl;

	std::string line;
	size_t sum = 0;
	while (data.good())
	{
		std::getline(data, line);
		size_t i = line.size() - 1;

		char right = line[i--];
		if (i < 0)
		{
			continue;
		}

		char left = line[i];

		while (i > 0)
		{
			char c = line[--i];
			if (c > left)
			{
				if (left > right)
				{
					right = left;
				}
				left = c;
			}
			else if (c == left && left > right)
			{
				right = left;
			}
		}

		sum += (left - '0') * 10 + (right - '0');
	}
	std::cout << "max joltage 1: " << sum << std::endl;

	sum = 0;
	data.seekg(0);
	while (data.good())
	{
		constexpr int batteryCount = 12;
		std::getline(data, line);
		if (line.size() < batteryCount)
		{
			std::cerr << "Invalid input line" << std::endl;
			continue;
		}

		std::string batteries = line.substr(line.size() - batteryCount, batteryCount);

		for (size_t i = line.size() - batteryCount; i > 0; i--)
		{
			char c = line[i-1];
			for (int j = 0; j < batteryCount; j++)
			{
				if (c < batteries[j])
				{
					break;
				}

				std::swap(batteries[j], c);
			}
		}

		for (int i = 0; i < batteryCount; i++)
		{
			sum += (batteries[batteryCount - i - 1] - '0') * static_cast<size_t>(std::pow(10, i));
		}
	}
	std::cout << "max joltage 2: " << sum << std::endl;
	// max joltage 1: 17263
	// max joltage 2: 170731717900423
}

void Day4(std::istream& data)
{
	std::cout << "Executing Day 4" << std::endl;
	std::vector<std::string> map;

	while (data.good())
	{
		map.push_back("");
		std::getline(data, map.back());
	}
	size_t sum = 0;

	for (int i = 0; i < map.size(); i++)
	{
		for (int j = 0; j < map[i].size(); j++)
		{
			if (map[i][j] != '@')
			{
				continue;
			}
			int neighbors = 0;
			for (int k = -1; k <= 1; k++)
			{
				for (int l = -1; l <= 1; l++)
				{
					if (k == 0 && l == 0)
					{
						continue;
					}

					size_t ni = i + k;
					size_t nj = j + l;
					if (ni < 0 || ni >= map.size() || nj < 0 || nj >= map[i].size())
					{
						continue;
					}

					if (map[ni][nj] == '@')
					{
						neighbors++;
						if (neighbors >= 4)
						{
							break;
						}
					}
				}
				if (neighbors >= 4)
				{
					break;
				}
			}
			if (neighbors < 4)
			{
				sum++;
			}
		}
	}
	std::cout << "Sum 1: " << sum << std::endl;

	sum = 0;
	bool removed;
	do
	{
		removed = false;
		for (int i = 0; i < map.size(); i++)
		{
			for (int j = 0; j < map[i].size(); j++)
			{
				if (map[i][j] != '@')
				{
					continue;
				}
				int neighbors = 0;
				for (int k = -1; k <= 1; k++)
				{
					for (int l = -1; l <= 1; l++)
					{
						if (k == 0 && l == 0)
						{
							continue;
						}

						size_t ni = i + k;
						size_t nj = j + l;
						if (ni < 0 || ni >= map.size() || nj < 0 || nj >= map[i].size())
						{
							continue;
						}

						if (map[ni][nj] == '@')
						{
							neighbors++;
							if (neighbors >= 4)
							{
								break;
							}
						}
					}
					if (neighbors >= 4)
					{
						break;
					}
				}
				if (neighbors < 4)
				{
					sum++;
					map[i][j] = '.';
					removed = true;
				}
			}
		}
	} while (removed);

	std::cout << "Sum 2: " << sum << std::endl;
}

void Day5(std::istream& data)
{
	std::cout << "Executing Day 5" << std::endl;

	std::vector<std::vector<size_t>> rangeList;
	char c;
	while (data.good())
	{
		if (data.peek() == '\n' || data.peek() == '\r')
		{
			break;
		}

		rangeList.push_back({ 0, 0 });
		data >> rangeList.back()[0] >> c >> rangeList.back()[1];
		data.get(c);//skip the next \n

		//merge overlapping or side-by-side ranges with last range:
		bool rangeMerged;
		do
		{
			rangeMerged = false;
			for (size_t i = 0; i < rangeList.size() - 1; i++)
			{
				std::vector<size_t>& range = rangeList[i];
				std::vector<size_t>& last = rangeList.back();

				if (last[0] > range[1] + 1 || range[0] > last[1] + 1)
				{
					continue;
				}

				range[0] = (last[0] < range[0]) ? last[0] : range[0];
				range[1] = (last[1] > range[1]) ? last[1] : range[1];
				rangeList.pop_back();
				rangeMerged = true;
				if (i == rangeList.size() - 1)
				{
					rangeMerged = false; //skip a full iteration because we merged with last range, so no other merges to do
				}
				else
				{
					std::swap(rangeList[i], rangeList.back()); // so the modified range should be checked to be merged with the other ranges
				}
				break;
			}
		} while (rangeMerged);
	}

	size_t id;
	size_t sum = 0;
	while (data.good())
	{
		data >> id;
		for (const std::vector<size_t>& range : rangeList)
		{
			if (id >= range[0] && id <= range[1])
			{
				sum++;
				break;
			}
		}
	}
	std::cout << "sum 1: " << sum << std::endl;

	sum = 0;

	for (const std::vector<size_t>& range : rangeList)
	{
		sum += range[1] - range[0] + 1;
	}
	std::cout << "sum 2: " << sum << std::endl;
}

void Day6(std::istream& data)
{
	std::cout << "Executing Day 6" << std::endl;
	std::vector<std::vector<std::string>> homework = { {""} };
	char c;
	data >> c;
	for (; c != '\n'; data.get(c))
	{
		if (c < '0' || c > '9')
		{
			if (!homework[0].back().empty())
			{
				homework[0].push_back("");
			}
			continue;
		}

		homework[0].back() += c;
	}

	while (homework[0].back().empty())
	{
		homework[0].pop_back();
	}

	while (data.good())
	{
		homework.push_back({});

		// we assume there will be the same amount of number for each rows.
		for (int i = 0; i < homework[0].size(); i++)
		{
			homework.back().push_back("");
			data >> homework.back().back();
		}

		while (data.peek() == ' ')
		{
			data.get(c);
		}
	}

	size_t sum = 0;

	for (int j = 0; j < homework[0].size(); j++)
	{

		if (homework.back()[j] == "+")
		{
			for (int i = 0; i < homework.size() - 1; i++)
			{
				sum += std::stoull(homework[i][j]);
			}
		}
		else
		{
			size_t mul = 1;
			for (int i = 0; i < homework.size() - 1; i++)
			{
				mul *= std::stoull(homework[i][j]);
			}
			sum += mul;
		}
	}

	std::cout << "Sum 1: " << sum << std::endl;

	data.seekg(0);
	sum = 0;

	std::vector<std::string> hw;
	while (data.good())
	{
		hw.push_back("");
		std::getline(data, hw.back());
	}

	size_t mul = 0;
	for (int j = 0; j < hw[0].size(); j++)
	{
		if (hw.back()[j] == '*')
		{
			if (mul != 0)
			{
				sum += mul;
			}
			mul = 1;
		}
		else if (hw.back()[j] == '+')
		{
			if (mul != 0)
			{
				sum += mul;
			}
			mul = 0;
		}

		size_t num = 0;
		for (int i = 0; i < hw.size() - 1; i++)
		{
			if (hw[i][j] < '0' || hw[i][j] > '9')
			{
				continue;
			}
			num *= 10;
			num += hw[i][j] - '0';
		}
		if (num == 0)
		{
			continue;
		}

		if (mul == 0)
		{
			sum += num;
		}
		else
		{
			mul *= num;
		}
	}
	std::cout << "Sum 2: " << sum << std::endl;
}

void Day7(std::istream& data)
{
	std::cout << "Executing Day 7" << std::endl;

	std::string beams;
	std::getline(data, beams);
	for (char& c : beams)
	{
		if (c == 'S')
		{
			c = '|';
			break;
		}
	}
	std::string tach;
	size_t sum = 0;
	while (data.good())
	{
		std::getline(data, tach);
		for (int i = 0; i < tach.size(); i++)
		{
			// there's no side-by-side: "^^"
			if (tach[i] == '^' && beams[i] == '|')
			{
				sum++;
				beams[i] = '.';
				if (i > 0)
				{
					beams[i - 1] = '|';
				}
				if (i < beams.size() - 1)
				{
					beams[i + 1] = '|';
				}
			}
		}
	}
	std::cout << "sum 1: " << sum << std::endl;

	data.seekg(0);
	sum = 0;
	std::vector<size_t> qBeams;
	qBeams.resize(beams.size(), 0);

	while (data.good())
	{
		std::getline(data, tach);
		for (int i = 0; i < tach.size(); i++)
		{
			if (tach[i] == 'S')
			{
				qBeams[i]++;
			}
			if (tach[i] == '^')
			{
				if (i > 0)
				{
					qBeams[i - 1] += qBeams[i];
				}
				if (i < qBeams.size() - 1)
				{
					qBeams[i + 1] += qBeams[i];
				}
				qBeams[i] = 0;
			}
		}
	}

	for (int i = 0; i < qBeams.size(); i++)
	{
		sum += qBeams[i];
	}

	std::cout << "sum 2: " << sum << std::endl;
}

void Day8(std::istream& data)
{
	std::cout << "Executing Day 8" << std::endl;

	std::vector<std::vector<int>> posList; // x, y, z
	std::vector<size_t> circuitList; // index is same index as posList
	char c;
	for (size_t i = 0; data.good(); i++)
	{
		circuitList.push_back(i);
		posList.push_back({ 0, 0, 0 });
		data >> posList.back()[0] >> c >> posList.back()[1] >> c >> posList.back()[2];
	}

	std::vector<std::vector<size_t>> junctionList; // {length, index1, index2} // first is shortest junction
	junctionList.reserve(posList.size() * posList.size() / 2 + 1);

	for (size_t i = 0; i < posList.size(); i++)
	{
		for (size_t j = i + 1; j < posList.size(); j++)
		{
			junctionList.push_back({ static_cast<size_t>(
				std::pow(posList[i][0] - posList[j][0], 2) +
				std::pow(posList[i][1] - posList[j][1], 2) +
				std::pow(posList[i][2] - posList[j][2], 2)), i, j });
		}
	}

	std::sort(junctionList.begin(), junctionList.end(),
		[](const std::vector<size_t>& l, const std::vector<size_t>& r)
	{
		return l[0] < r[0];
	});

	std::vector<int> circuitSize;
	circuitSize.resize(posList.size(), 1);

	for (int i = 0; i < 1000; i++)
	{
		const std::vector<size_t>& junction = junctionList[i];
		if (circuitList[junction[1]] == circuitList[junction[2]])
		{
			continue;
		}

		const int& newCircuit = static_cast<int>(circuitList[junction[1]]);
		const int& oldCircuit = static_cast<int>(circuitList[junction[2]]);

		circuitSize[newCircuit] += circuitSize[oldCircuit];


		for (size_t& circuit : circuitList)
		{
			if (circuit == oldCircuit)
			{
				circuit = newCircuit;
				circuitSize[oldCircuit]--;
			}
			if (circuitSize[oldCircuit] == 0)
			{
				break;
			}
		}
	}

	int circuitMaxes[3];
	circuitMaxes[0] = 0;
	circuitMaxes[1] = 0;
	circuitMaxes[2] = 0;

	for (int i = 0; i < circuitSize.size(); i++)
	{
		if (circuitSize[i] <= circuitMaxes[2])
		{
			continue;
		}
		if (circuitSize[i] <= circuitMaxes[1])
		{
			circuitMaxes[2] = circuitSize[i];
			continue;
		}
		circuitMaxes[2] = circuitMaxes[1];
		if (circuitSize[i] <= circuitMaxes[0])
		{
			circuitMaxes[1] = circuitSize[i];
			continue;
		}
		circuitMaxes[1] = circuitMaxes[0];
		circuitMaxes[0] = circuitSize[i];
	}

	size_t mul = circuitMaxes[0] * circuitMaxes[1] * circuitMaxes[2];
	std::cout << "mul 1: " << mul << std::endl;
	// 67488 (6.5s compute) --> 2.7s compute


	//continue until there's only 1 big circuit with all positions.
	for (int i = 1000; i < junctionList.size(); i++)
	{
		const std::vector<size_t>& junction = junctionList[i];
		if (circuitList[junction[1]] == circuitList[junction[2]])
		{
			continue;
		}

		const int& newCircuit = static_cast<int>(circuitList[junction[1]]);
		const int& oldCircuit = static_cast<int>(circuitList[junction[2]]);

		circuitSize[newCircuit] += circuitSize[oldCircuit];

		if (circuitSize[newCircuit] == circuitList.size())
		{
			size_t mul = static_cast<size_t>(posList[junction[1]][0]) * static_cast<size_t>(posList[junction[2]][0]);
			std::cout << "last posx multiplied to get 1 big circuit: " << mul << std::endl;
			break;
		}

		for (size_t& circuit : circuitList)
		{
			if (circuit == oldCircuit)
			{
				circuit = newCircuit;
				circuitSize[oldCircuit]--;
			}
			if (circuitSize[oldCircuit] == 0)
			{
				break;
			}
		}
	}
}

void Day9(std::istream& data)
{
	std::cout << "Executing Day 9" << std::endl;

	std::vector<std::vector<int>> redList; //x, y
	char c;
	while (data.good())
	{
		redList.push_back({ 0, 0 });
		data >> redList.back()[0] >> c >> redList.back()[1];
	}

	std::vector<std::vector<size_t>> rectList; // size, x, y
	rectList.reserve(redList.size() * redList.size() / 2);

	for (int i = 0; i < redList.size(); i++)
	{
		for (int j = i + 1; j < redList.size(); j++)
		{
			rectList.push_back({ static_cast<size_t>(std::abs(redList[i][0] - redList[j][0]) + 1) *
				static_cast<size_t>(std::abs(redList[i][1] - redList[j][1]) + 1),
				static_cast<size_t>(i),
				static_cast<size_t>(j) });
		}
	}

	std::sort(rectList.begin(), rectList.end(),
		[](const std::vector<size_t>& l, const std::vector<size_t>& r)
	{
		return l[0] > r[0];
	});

	int winner = 0;
	std::cout << "maxVal1: " << rectList[winner][0] << std::endl;

	for (int rectIndex = 0; rectIndex < rectList.size(); rectIndex++)
	{
		const std::vector<size_t>& rect = rectList[rectIndex];
		int rectxmin = std::min(redList[rect[1]][0], redList[rect[2]][0]);
		int rectxmax = std::max(redList[rect[1]][0], redList[rect[2]][0]);
		int rectymin = std::min(redList[rect[1]][1], redList[rect[2]][1]);
		int rectymax = std::max(redList[rect[1]][1], redList[rect[2]][1]);

		int parityxmin = 0;
		int parityxmax = rectxmin + 1;
		int parityymin = rectymin + 1;
		int parityymax = rectymin + 1;

		bool collisionFound = false;
		bool insidePath = false;

		for (int i = 0; i < redList.size(); i++)
		{
			int i2 = (i == redList.size() - 1) ? 0 : i + 1;
			int xmin = std::min(redList[i][0], redList[i2][0]);
			int xmax = std::max(redList[i][0], redList[i2][0]);
			int ymin = std::min(redList[i][1], redList[i2][1]);
			int ymax = std::max(redList[i][1], redList[i2][1]);
			if (xmax > rectxmin && rectxmax > xmin && ymax > rectymin && rectymax > ymin)
			{
				//collision! bad
				collisionFound = true;
				break;
			}
			if (xmax > parityxmin && parityxmax > xmin && ymax > parityymin && parityymax > ymin)
			{
				insidePath = !insidePath;
			}
		}

		if (collisionFound || !insidePath)
		{
			continue;
		}

		winner = rectIndex;
		break;
	}

	std::cout << "maxVal2: " << rectList[winner][0] << std::endl;
}

// begin is the first buttonSerie index we're allowed to press, we need to check if we can match the lightTarget with nPresses remaining presses.
bool LightsVerification(const std::vector<bool>& lightTarget, const std::vector<std::vector<int>>& buttonSerie, std::vector<bool>& lights, const int nPresses, const int begin) //begin is inclusive
{
	if (nPresses <= 0)
	{
		return (lightTarget == lights);
	}

	static const std::function<void(const std::vector<int>& button)> PressButton =
	[&](const std::vector<int>& button)
	{
		for (const int& i : button)
		{
			lights[i] = !lights[i];
		}
	};

	for (int i = begin; i < buttonSerie.size(); i++)
	{
		PressButton(buttonSerie[i]);
		if (LightsVerification(lightTarget, buttonSerie, lights, nPresses - 1, i + 1))
		{
			return true;
		}
		PressButton(buttonSerie[i]);
	}

	return false;
}

// return how many presses to match the jolts to targetJoltage. return -1 if imposible or can't do better than lowestnPresses.
// lowestnPresses is we already found a solution with lowestnPresses, so don't bother returning a solution equal or worse than lowestnPresses. negative lowestnPresses means we didn't found one yet
// begin is the first buttonSerie index we're allowed to press, we need to check if we can match the lightTarget with nPresses remaining presses.
// begin is inclusive
int JoltageVerification(const std::vector<int>& targetJoltage, const std::vector<std::vector<int>>& buttonSerie, std::vector<int>& jolts, int begin = 0, int lowestnPresses = -1)
{
	if (lowestnPresses == 0)
	{
		return -1;
	}

	bool same = true;
	for (int i = 0; i < jolts.size(); i++)
	{
		if (targetJoltage[i] < jolts[i])
		{
			return -1;
		}
		if (targetJoltage[i] > jolts[i])
		{
			same = false;
		}
	}
	if (same)
	{
		return 0;
	}

	if (lowestnPresses == 1)
	{ // if not the same right now, can't beat 1 button press
		return -1;
	}

	static const std::function<void(const std::vector<int>& button, const bool add)> PressButton =
		[&](const std::vector<int>& button, const bool add)
	{
		for (const int& i : button)
		{
			if (add)
			{
				jolts[i]++;
			}
			else
			{
				jolts[i]--;
			}
		}
	};

	for (int i = begin; i < buttonSerie.size(); i++)
	{
		PressButton(buttonSerie[i], true);

		int pressesNeeded = JoltageVerification(targetJoltage, buttonSerie, jolts, i, lowestnPresses - 1);

		PressButton(buttonSerie[i], false);

		if (pressesNeeded == 0)
		{
			return 1;
		}

		if (pressesNeeded >= 0)
		{
			if (lowestnPresses < 0)
			{
				lowestnPresses = pressesNeeded + 1;
			}
			else
			{
				lowestnPresses = std::min(lowestnPresses, pressesNeeded + 1);
			}
		}

	}
	return lowestnPresses;
}

void Day10(std::istream& data)
{
	std::cout << "Executing Day 10" << std::endl;

	std::vector<bool> lightTarget;
	std::vector<std::vector<int>> buttonSerie;
	std::vector<int> joltageTarget;

	int lightSum = 0;
	int joltageSum = 0;
	char c;
	while ((data >> c).good())
	{
		lightTarget.clear();
		buttonSerie.clear();
		joltageTarget.clear();

		assert(c == '[');
		for (data >> c;c != ']'; data >> c)
		{
			lightTarget.push_back(c == '#');
		}

		data >> c;
		while (c != '{')
		{
			assert(c == '(');
			buttonSerie.push_back({});
			while (c != ')')
			{
				buttonSerie.back().push_back(-1);
				data >> buttonSerie.back().back();
				data >> c;
			}
			data >> c;
		}

		while (c != '}')
		{
			joltageTarget.push_back(-1);
			data >> joltageTarget.back();
			data >> c;
		}

		std::vector<bool> lights;
		lights.resize(lightTarget.size(), false);

		for (int nPresses = 0; nPresses < lights.size(); nPresses++)
		{
			if (LightsVerification(lightTarget, buttonSerie, lights, nPresses, 0))
			{
				lightSum += nPresses;
				break;
			}
		}

		std::vector<int> jolts;
		jolts.resize(joltageTarget.size(), 0);
		//joltageSum += JoltageVerification(joltageTarget, buttonSerie, jolts);
		std::cout << '.';
	}
	std::cout << std::endl;
	std::cout << "lightSum 1: " << lightSum << std::endl;
	std::cout << "joltageSum 2: " << joltageSum << std::endl;
}

typedef int Code;

static Code Encode(char a, char b, char c)
{
	return
		(a - 'a' + 1) * 10000 +
		(b - 'a' + 1) * 100 +
		(c - 'a' + 1);
}

static inline Code Encode(const std::string& name)
{
	assert(name.size() == 3);
	return Encode(name[0], name[1], name[2]);
}

struct PathData
{
	size_t directOut = 0;
	size_t withdac = 0;
	size_t withfft = 0;
	size_t withboth = 0;
	bool calculated = false;
};

void Day11(std::istream& data)
{
	std::cout << "Executing Day 11" << std::endl;

	char a, b, c;
	std::map<Code, std::vector<Code>> relationshipMap;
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
	std::map<Code, size_t> waysMap;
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
	std::cout << "Sum1: " << sum << std::endl;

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

	sum = calculateSuperWaysOut(Encode("svr"));
	std::cout << "Sum2: " << sum << std::endl;
}

struct Shape
{
	bool grid[3][3];
	int size = 0;

	Shape(std::istream& is)
	{
		char c;
		for (int i = 0; i < 3; i++)
		{
			for (int j = 0; j < 3; j++)
			{
				is >> c;
				if (c == '#')
				{
					grid[i][j] = true;
					size++;
				}
				else
				{
					grid[i][j] = false;
				}
			}
		}
	}
};

void Day12(std::istream& data)
{

	std::cout << "Executing Day 12" << std::endl;
	char c;
	std::vector<Shape> shapeList;

	for (int i = 0; i < 6; i++)
	{
		data >> c >> c;
		shapeList.push_back(Shape(data));
	}

	int l, h;
	int needs[6];
	int sum = 0;
	int undetermined = 0;

	while ((data >> l).good())
	{
		data >> c >> h >> c;
		int totalSize = 0;
		int nShapes = 0;
		for (int i = 0; i < 6; i++)
		{
			data >> needs[i];
			totalSize += needs[i] * shapeList[i].size;
			nShapes += needs[i];
		}

		if (totalSize > l * h)
		{
			continue;
		}

		if (nShapes <= (l / 3) * (h / 3))
		{
			sum++;
			continue;
		}
		undetermined++;
	}

	std::cout << "sum: " << sum << std::endl;
	std::cout << "undetermined: " << undetermined << std::endl;
}

void AoC2025::Day(int n)
{
	std::ifstream data = GetInput(2025, n);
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