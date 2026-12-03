#include <catch2/catch_test_macros.hpp>
#include <subprocess.hpp>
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
