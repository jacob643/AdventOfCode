#include "Day6.h"

std::string y2015::Day6::ExecutePart1(std::istream& data)
{
	for (bool(&lightRow)[1000] : lights)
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
	return std::to_string(sum);
}

std::string y2015::Day6::ExecutePart2(std::istream& data)
{
	for (int(&lightRow)[1000] : lightsLevels)
	{
		for (int& light : lightRow)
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
	return std::to_string(sum);
}


