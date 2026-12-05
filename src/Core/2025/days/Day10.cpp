#include "Day10.h"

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

void GetLightsAndJolts(std::istream& data, size_t& lightSum, size_t& joltageSum)
{
	std::vector<bool> lightTarget;
	std::vector<std::vector<int>> buttonSerie;
	std::vector<int> joltageTarget;

	lightSum = 0;
	joltageSum = 0;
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
		joltageSum += JoltageVerification(joltageTarget, buttonSerie, jolts);
	}
}

std::string y2025::Day10::ExecutePart1(std::istream& data)
{
	size_t lightSum;
	size_t joltSum;
	GetLightsAndJolts(data, lightSum, joltSum);
	return std::to_string(lightSum);
}

std::string y2025::Day10::ExecutePart2(std::istream& data)
{
	size_t lightSum;
	size_t joltSum;
	GetLightsAndJolts(data, lightSum, joltSum);
	return std::to_string(joltSum);
}
