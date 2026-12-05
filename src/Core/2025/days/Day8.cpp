#include "Day8.h"

std::string y2025::Day8::ExecutePart1(std::istream& data)
{
	char c;
	for (size_t i = 0; data.good(); i++)
	{
		circuitList.push_back(i);
		posList.push_back({ 0, 0, 0 });
		data >> posList.back()[0] >> c >> posList.back()[1] >> c >> posList.back()[2];
	}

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

	circuitSize.resize(posList.size(), 1);

	for (int i = 0; i < nJunctions; i++)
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

	return std::to_string(mul);
	// 67488 (6.5s compute) --> 2.7s compute
}

std::string y2025::Day8::ExecutePart2(std::istream& data)
{
	ExecutePart1(data);
	//continue until there's only 1 big circuit with all positions.
	for (int i = nJunctions; i < junctionList.size(); i++)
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
			// last posx multiplied to get 1 big circuit
			return std::to_string(mul);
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
	return "";
}
