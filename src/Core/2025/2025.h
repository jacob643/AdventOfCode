#pragma once
#include <Core/BaseYear.h>

struct Year2025 : public Year
{
	Year2025() : Year(2025) {}

	virtual void Execute(int day, int part) override;
};