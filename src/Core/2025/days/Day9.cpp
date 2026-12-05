#include "Day9.h"

std::string y2025::Day9::ExecutePart1(std::istream& data)
{
	char c;
	while (data.good())
	{
		redList.push_back({ 0, 0 });
		data >> redList.back()[0] >> c >> redList.back()[1];
	}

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
	return std::to_string(rectList[winner][0]);
}

std::string y2025::Day9::ExecutePart2(std::istream& data)
{
	ExecutePart1(data);
	int winner = 0;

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

	return std::to_string(rectList[winner][0]);
}
