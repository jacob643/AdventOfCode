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
#include <functional>
#include <math.h>
#include <catch2/catch_test_macros.hpp>

std::ifstream GetInput(int year, int day);
std::istringstream GetInput();
std::string TimeTest(const std::function<void()>& func);

