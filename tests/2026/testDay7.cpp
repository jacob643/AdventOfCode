#include <testHelper.h>
#include <Core/2026/days/Day7.h>

AOC_DAY_TEST(2026, 7, 1, 1, R"(A is at 10606,13707
B is +17,-161 from A
C is -91,+60 from D
E is at 10379,13888
G is +0,-0 from H
SHOVEL is between F and C
F is at 9960,13817
D is between E and B)", "10185,13797");

AOC_DAY_TEST(2026, 7, 2, 1, R"(A is at 10606,13707
B is +17,-161 from A
C is -91,+60 from D
E is at 10379,13888
SHOVEL is +185,+797 from X
G is +0,-0 from H
SHOVEL is between F and C
F is at 9960,13817
D is between E and B)", "10000,13000");

AOC_DAY_TEST(2026, 7, 2, 2, R"(A is at 10606,13707
B is +17,-161 from A
C is -91,+60 from D
E is at 10379,13888
SHOVEL is +185,+797 from I
G is +0,-0 from H
SHOVEL is between F and C
F is at 9960,13817
D is between E and B
I is between X and J
J is at 12000,15000)", "8000,11000");

AOC_DAY_TEST(2026, 7, 2, 3, R"(A is at 100,100
B is at 200,200
A is between X and Y
B is between C and X
B is between C and Y)", "100,100");
// C -- B -- A and A = Y = X



AOC_DAY_TEST(2026, 7, 2, 4, R"(
C is at 0,150
B is at 200,0
A is at 100, 125
A is between X and Z
B is between Y and Z
C is between X and Y)", "0,300");
// X
// | \
// C   A
// |     \
// Y - B - Z