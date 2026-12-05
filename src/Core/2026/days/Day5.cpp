#include "Day5.h"

void y2026::Day5::Button::ApplyTo(int& num)
{
	switch (type)
	{
	case 'n':
	{
		NoOp(num);
		return;
	}
	case 'a':
	{
		Append(num);
		return;
	}
	case '*':
	{
		Mul(num);
		return;
	}
	case '/':
	{
		Div(num);
		return;
	}
	case 'r':
	{
		Replace(num);
		return;
	}
	case 'o':
	{
		Octal(num);
		return;
	}
	case 'b':
	{
		Backspace(num);
		return;
	}
	}
}

void y2026::Day5::Button::NoOp(int& num)
{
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
	buttonList.push_back(Button('n'));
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

std::string y2026::Day5::ExecutePart1(std::istream& data)
{
	ReadButtons(data);

	for (int i = 0; i < buttonList.size(); i++)
	{
		// optim: have an undo to do steps along the way instead.
		// actually, remove the noOp, add 0 to the possible num, iterate 3 times on the possibleNums to add a button press.
		for (int j = 0; j < buttonList.size(); j++)
		{
			for (int k = 0; k < buttonList.size(); k++)
			{
				int x = 0;
				buttonList[i].ApplyTo(x);
				buttonList[j].ApplyTo(x);
				buttonList[k].ApplyTo(x);
				possibleNums.insert(x);
			}
		}
	}


	return std::to_string(std::accumulate(possibleNums.begin(), possibleNums.end(), 0, [](int acc, int next) { return acc + next;}));
}

std::string y2026::Day5::ExecutePart2(std::istream& data)
{

	return "";
}


