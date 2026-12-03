#include <catch2/catch_test_macros.hpp>
#include <subprocess.hpp>

TEST_CASE("AoC smoke test")
{
	subprocess::CompletedProcess process =
		subprocess::RunBuilder({AOC_EXE, "2025", "1", "1"})
			.cwd(AOC_DIR)
			.cout(subprocess::PipeOption::pipe)
			.cerr(subprocess::PipeOption::pipe)
			.cin(std::string(R"(input)"))
			.run();

	INFO("exit code: " << process.returncode);
	INFO("stdout: " << process.cout);
	INFO("stderr: " << process.cerr);

	SUCCEED();
}
