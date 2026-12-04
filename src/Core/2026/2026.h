#pragma once
#include <Core/BaseYear.h>

struct Year2026 : public Year
{
	Year2026() : Year(2026) {}

	virtual std::string Execute(int day, int part) override;
};