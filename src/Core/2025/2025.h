#pragma once
#include <Core/BaseYear.h>

struct Year2025 : public Year
{
	Year2025() : Year(2025) {}

	virtual std::string Execute(int day, int part) override;
};