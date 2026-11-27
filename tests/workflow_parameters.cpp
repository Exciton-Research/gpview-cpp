// SPDX-License-Identifier: Apache-2.0
#include "WorkflowParameters.h"
#include <functional>

namespace {
void expect_failure(const std::function<void()>& operation)
{
    try {
        operation();
    } catch (const std::runtime_error&) {
        return;
    }
    throw std::runtime_error("Invalid workflow input was accepted");
}
}

int main(int argc, char** argv)
{
    if (argc != 2)
        return 2;
    const std::string path = argv[1];
    const auto write = [&](const std::string& contents) {
        std::ofstream file(path);
        file << contents;
    };
    write("# A synthetic configuration\nn_atoms$ 3\nmd_dt$ 0.25 # comment\nloginfile$ \"path with spaces.log\"\n");
    const WorkflowParameters valid(path);
    if (valid.require<int>("natoms") != 3 || valid.require<double>("dt") != 0.25 ||
        valid.require<std::string>("loginfile") != "path with spaces.log")
        throw std::runtime_error("Workflow values changed during parsing");
    expect_failure([&] { valid.require<int>("nstates"); });
    expect_failure([&] { WorkflowParameters missing(path + ".missing"); });
    write("n_atoms$ 3\nnatoms$ 4\n");
    expect_failure([&] { WorkflowParameters duplicate(path); });
    write("natoms$ 3.5\n");
    expect_failure([&] { WorkflowParameters(path).require<int>("natoms"); });
    write("dt$ nan\n");
    expect_failure([&] { WorkflowParameters(path).require<double>("dt"); });
    write("natoms$ 3 unexpected\n");
    expect_failure([&] { WorkflowParameters malformed(path); });
    write("natoms 3\n");
    expect_failure([&] { WorkflowParameters malformed(path); });
}
