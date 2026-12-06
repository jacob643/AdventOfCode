#include "Day5.h"

void y2026::Day5::Button::ApplyTo(int& num)
{
	int prev = num;
	switch (type)
	{
	case 'a':
	{
		Append(num);
		break;
	}
	case '*':
	{
		Mul(num);
		break;
	}
	case '/':
	{
		Div(num);
		break;
	}
	case 'r':
	{
		Replace(num);
		break;
	}
	case 'o':
	{
		Octal(num);
		break;
	}
	case 'b':
	{
		Backspace(num);
		break;
	}
	}

	if (num >= 10000)
	{
		num = prev;
	}
}

void y2026::Day5::Button::Append(int& num)
{
	num = num * 10 + A;
}

void y2026::Day5::Button::Mul(int& num)
{
	num *= A;
}

void y2026::Day5::Button::Div(int& num)
{
	num /= A;
}

void y2026::Day5::Button::Replace(int& num)
{
	char a = A + '0';
	char b = B + '0';
	auto s = std::to_string(num);

	for (char& c : s)
	{
		if (c == a)
		{
			c = b;
		}
	}

	num = std::stoi(s);
}

void y2026::Day5::Button::Octal(int& num)
{
	if (num == 0)
	{
		return;
	}

	std::string oct = "";

	while (num != 0)
	{
		oct = std::to_string(num % 8) + oct;
		num /= 8;
	}

	num = std::stoi(oct);
}

void y2026::Day5::Button::Backspace(int& num)
{
	num /= 10;
}

void y2026::Day5::ReadButtons(std::istream& data)
{
	char c;
	while ((data >> c).good())
	{
		assert(c == '[');
		data >> c;
		if (c == '*')
		{
			int a;
			data >> a;
			buttonList.push_back(Button(c, a));
			data >> c;
			continue;
		}
		else if (c == '/')
		{
			int a;
			data >> a;
			buttonList.push_back(Button(c, a));
			data >> c;
			continue;
		}
		else if (c == 'o')
		{
			buttonList.push_back(Button(c));
			data >> c >> c >> c;
			continue;
		}
		else if (c == 'b')
		{
			buttonList.push_back(Button(c));
			data >> c >> c >> c >> c;
			continue;
		}
		int a = c - '0';
		data >> c;
		if (c == ']')
		{
			buttonList.push_back(Button('a', a));
			continue;
		}
		else // c == '-'
		{
			data >> c;
			int b;
			data >> b;
			buttonList.push_back(Button('r', a, b));
			data >> c;
			continue;
		}
	}
}

void y2026::Day5::AddButtonPress()
{
	std::unordered_set<int> newNums;
	for (const int val : possibleNums)
	{
		for (Button button : buttonList)
		{
			int num = val;
			button.ApplyTo(num);
			newNums.insert(num);
		}
	}
	for (int newNum : newNums)
	{
		possibleNums.insert(newNum);
	}
}

std::string y2026::Day5::GetOutput()
{
	return std::to_string(std::accumulate(possibleNums.begin(), possibleNums.end(), 0, [](int acc, int next) { return acc + next;}));
}

std::string y2026::Day5::ExecutePart1(std::istream& data)
{
	ReadButtons(data);

	for (int i = 0; i < 3; i++)
	{
		AddButtonPress();
	}

	return GetOutput();
}

std::string y2026::Day5::ExecutePart2(std::istream& data)
{
	ReadButtons(data);
	size_t prevAmount = 0;
	while (prevAmount != possibleNums.size())
	{
		prevAmount = possibleNums.size();
		AddButtonPress();
	}

	return GetOutput();
}


