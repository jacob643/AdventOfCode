#include "Day9.h"

std::string y2026::Day9::ExecutePart1(std::istream& data)
{
	Parse(data);
	DeduceTilesOnBoard();
	return std::to_string(GetPrintTime());
}

std::string y2026::Day9::ExecutePart2(std::istream& data)
{
	return "unimplemented";
}

void y2026::Day9::Parse(std::istream& data)
{
	board.push_back({});
	while (std::getline(data, board.back()))
	{
		board.push_back({});
	}
	board.pop_back();
}

void y2026::Day9::DeduceTilesOnBoard()
{
	while (DeduceTilesOnePass());
}

void y2026::Day9::FillBoardSingleWire()
{
	// starting with:
	// F-7#F7
	// L.....
	// F..JF.
	// L..7..
	// F.....
	// L-J#LJ

	// after checking for next-spot ownership

	// F-7#F7
	// L7....
	// FJ.JF.
	// L7.7.. <-- next step is here, if we go |, we're forced down to our own line.
	// FJ...|
	// L-J#LJ

	//after propagating ownership check:
	// F-7#F7
	// L7|FJ|
	// FJLJFJ
	// L7F7L7
	// FJ|L7|
	// L-J#LJ

	// propagation should probably be done with search with back-tracking
}

bool y2026::Day9::DeduceTilesOnePass()
{
	bool tileChanged = false;
	for (int i = 0; i < board.size(); i++)
	{
		for (int j = 0; j < board[i].size(); j++)
		{
			tileChanged |= DeduceTile(i, j);
		}
	}
	return tileChanged;
}

bool y2026::Day9::DeduceTile(int i, int j)
{
	if (GetTile(i, j) != '.')
	{
		return false;
	}
	char u = GetTile(i - 1, j);
	char d = GetTile(i + 1, j);
	char l = GetTile(i, j - 1);
	char r = GetTile(i, j + 1);
	// this would probably be possible to implement with bit flags
	// which would be much more optimized

	bool isUForced = u == '|' || u == 'F' || u == '7';
	bool isDForced = d == '|' || d == 'L' || d == 'J';
	bool isLForced = l == '-' || l == 'L' || l == 'F';
	bool isRForced = r == '-' || r == '7' || r == 'J';

	const bool isUAvailable = (u == '.');
	const bool isDAvailable = (d == '.');
	const bool isLAvailable = (l == '.');
	const bool isRAvailable = (r == '.');

	int nAvailable = 0;
	int nForced = 0;
	if (isUAvailable) nAvailable++;
	if (isDAvailable) nAvailable++;
	if (isLAvailable) nAvailable++;
	if (isRAvailable) nAvailable++;
	if (isUForced) nForced++;
	if (isDForced) nForced++;
	if (isLForced) nForced++;
	if (isRForced) nForced++;

	if (nAvailable + nForced == 2)
	{
		isUForced |= isUAvailable;
		isDForced |= isDAvailable;
		isLForced |= isLAvailable;
		isRForced |= isRAvailable;
	}

	if (isUForced && isDForced)
	{
		board[i][j] = '|';
		return true;
	}
	if (isUForced && isLForced)
	{
		board[i][j] = 'J';
		return true;
	}
	if (isUForced && isRForced)
	{
		board[i][j] = 'L';
		return true;
	}
	if (isDForced && isLForced)
	{
		board[i][j] = '7';
		return true;
	}
	if (isDForced && isRForced)
	{
		board[i][j] = 'F';
		return true;
	}
	if (isLForced && isRForced)
	{
		board[i][j] = '-';
		return true;
	}
}

char y2026::Day9::GetTile(int i, int j)
{
	if (i < 0 || j < 0 || i >= board.size() || j >= board.size())
	{
		return '#';
	}
	return board[i][j];
}

size_t y2026::Day9::GetPrintTime()
{
	static std::unordered_map<char, size_t> baseTime
	{
		{'|', 2},
		{'-', 3},
		{'F', 5},
		{'7', 7},
		{'L', 11},
		{'J', 13}
	};

	size_t sum{ 0 };

	for (int i = 0; i < board.size(); i++)
	{
		for (int j = 0; j < board[i].size(); j++)
		{
			sum += (baseTime[board[i][j]] * (1 + i + 1000 * j));
		}
	}

	return sum;
}
