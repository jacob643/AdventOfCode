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
#include <unordered_set>
#include <functional>
#include <math.h>

std::ifstream GetInput(int year, int day);
std::ifstream GetTestInput(int year, int day);
void TimeTest(const std::function<void()>& func);
