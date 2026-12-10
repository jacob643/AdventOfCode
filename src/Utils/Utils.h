#pragma once
#include <cmath>
#include <chrono>
#include <iomanip>
#include <cstdio>
#include <vector>
#include <map>
#include <deque>
#include <iostream>
#include <fstream>
#include <algorithm>
#include <string>
#include <sstream>
#include <assert.h>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <numeric>
#include <unordered_set>
#include <queue>
#include <functional>
#include <math.h>
#include <catch2/catch_test_macros.hpp>

std::ifstream GetInput(int year, int day);
std::string TimeTest(const std::function<void()>& func);

#define AOC_INIT_DAY(day) dayMap[day] = std::make_shared<Day##day>();
#define AOC_INIT_YEAR(year) yearMap[year] = std::make_shared<Year##year>();
