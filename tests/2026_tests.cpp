#include "helper.h"

// template:
// AOCTEST(2026, day, part, testId, std::string(R"(input)"), output);

AOCTEST(2026, 1, 1, 1, std::string(R"(57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76)"), 186276);

AOCTEST(2026, 1, 2, 1, std::string(R"(57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76)"), 193050);

AOCTEST(2026, 2, 1, 1, std::string(R"(obbvb)"), 16);
AOCTEST(2026, 2, 1, 2, std::string(R"(roygbv)"), 11);
AOCTEST(2026, 2, 1, 3, std::string(R"(vbgyor)"), 30);
AOCTEST(2026, 2, 1, 4, std::string(R"(vvvvvv)"), 35);

AOCTEST(2026, 2, 2, 1, std::string(R"(rybryb)"), 32);
AOCTEST(2026, 2, 2, 2, std::string(R"(vrvbvg)"), 33);
AOCTEST(2026, 2, 2, 3, std::string(R"(groovyyoyo)"), 55);
AOCTEST(2026, 2, 2, 4, std::string(R"(roygbvroygbvroygbv)"), 103);

AOCTEST(2026, 3, 1, 1, std::string(R"(#...#
.....
.....
.....
#...#)"), 1);

AOCTEST(2026, 3, 1, 2, std::string(R"(.#..#
.....
.....
.#..#
.....)"), 1);
AOCTEST(2026, 3, 1, 3, std::string(R"(.....
.....
.##..
.##..
.....)"), 1);
AOCTEST(2026, 3, 1, 4, std::string(R"(#.###
.##.#
##.##
.#.#.
.##.#)"), 1);

AOCTEST(2026, 3, 1, 5, std::string(R"(#..#
.##.
.##.
#..#)"), 2);
AOCTEST(2026, 3, 1, 6, std::string(R"(#...#
.....
..#.#
.....
#.#.#)"), 2);
AOCTEST(2026, 3, 1, 7, std::string(R"(#...#..
.......
..#...#
.......
#...#..
.......
..#...#)"), 2);
AOCTEST(2026, 3, 1, 8, std::string(R"(.##..
.##.#
.....
#.##.
..##.)"), 2);

AOCTEST(2026, 3, 1, 9, std::string(R"(#.#.#
.....
#.#.#
.....
#.#.#)"), 5);
AOCTEST(2026, 3, 1, 10, std::string(R"(#####
#####
#####
#####
#####)"), 30);

AOCTEST(2026, 3, 2, 1, std::string(R"(#...#
.....
.....
.....
#...#)"), 1);
AOCTEST(2026, 3, 2, 2, std::string(R"(.#...
....#
.....
#....
...#.)"), 1);
AOCTEST(2026, 3, 2, 3, std::string(R"(..#..
.....
#...#
.....
..#..)"), 1);
AOCTEST(2026, 3, 2, 4, std::string(R"(....#..
.......
#......
.......
......#
.......
..#....)"), 1);
AOCTEST(2026, 3, 2, 5, std::string(R"(#..#..#
.......
.......
#..#..#
.......
.......
#..#..#)"), 6);
AOCTEST(2026, 3, 2, 6, std::string(R"(..#....
....#..
.#....#
...#...
#....#.
..#....
....#..)"), 6);
AOCTEST(2026, 3, 2, 7, std::string(R"(#.###
.##.#
##.##
.#.#.
.##.#)"), 5);
AOCTEST(2026, 3, 2, 8, std::string(R"(#######
#######
#######
#######
#######
#######
#######)"), 196);

AOCTEST(2026, 4, 1, 1, std::string(R"(rgbrgbrgbr)"), 3);
AOCTEST(2026, 4, 1, 2, std::string(R"(?rv)"), 2);
AOCTEST(2026, 4, 1, 3, std::string(R"(o??v???y)"), 5);
AOCTEST(2026, 4, 1, 4, std::string(R"(??bg?v??)"), 4);
AOCTEST(2026, 4, 1, 5, std::string(R"(??b?????)"), 1);
AOCTEST(2026, 4, 1, 6, std::string(R"(???)"), 1);
AOCTEST(2026, 4, 1, 7, std::string(R"(rgbrgbrgbr
?rv
o??v???y
??bg?v??
??b?????
???)"), 16);

AOCTEST(2026, 4, 2, 1, std::string(R"(rro??
?g
?g???
??r?????
??g?
??
yy?v?o
???v
b?g??
?y??v?or
????r?o
??
?????
?r??v?r)"), 16);
