struct Puzzle
{
	int year = 0;
	int day = 0;
	int part = 0;
};

Puzzle ParseInput(int argc, char* argv[]);
void Execute(const Puzzle& puzzle);
