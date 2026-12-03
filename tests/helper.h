#pragma once

#include <catch2/catch_test_macros.hpp>
#include <subprocess.hpp>
#include <string>

#define AOCTEST(year, day, part, id, in, out) \
TEST_CASE((#year "day" #day "part" #part "test" #id), ("[" #year "][day" #day "][part" #part "]")) \
{ \
	Test(#year, #day, #part, in, #out); \
}

void Test(std::string year, std::string day, std::string part, std::string input, std::string expectedResult)
{
	subprocess::CompletedProcess process =
		subprocess::RunBuilder({ AOC_EXE, year, day, part })
		.cwd(AOC_DIR)
		.cout(subprocess::PipeOption::pipe)
		.cerr(subprocess::PipeOption::pipe)
		.cin(input)
		.run();

	INFO("input:\n" << input);
	INFO("exit code: " << process.returncode);
	INFO("stdout: " << process.cout);
	INFO("stderr: " << process.cerr);

	std::erase(process.cout, '\r');
	expectedResult += '\n';
	CHECK(process.cout == expectedResult);
}
