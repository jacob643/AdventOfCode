#include <testHelper.h>
#include <Core/2025/days/Day11.h>

AOC_DAY_TEST(2025, 11, 1, 1, R"(aaa: you hhh
you: bbb ccc
bbb: ddd eee
ccc: ddd eee fff
ddd: ggg
eee: out
fff: out
ggg: out
hhh: ccc fff iii
iii: out)", "5");

AOC_DAY_TEST(2025, 11, 2, 1, R"(svr: aaa bbb
aaa: fft
fft: ccc
bbb: tty
tty: ccc
ccc: ddd eee
ddd: hub
hub: fff
eee: dac
dac: fff
fff: ggg hhh
ggg: out
hhh: out)", "2");
