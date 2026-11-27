// SPDX-License-Identifier: Apache-2.0
#include "ReadG09Cube.h"
#include "WriteG09Cube.h"
#include <stdexcept>

namespace {
void check_values(const std::vector<double>& actual, const std::vector<double>& expected)
{
    if (actual.size() != expected.size())
        throw std::runtime_error("Unexpected cube field length");
    for (size_t i = 0; i < actual.size(); ++i)
        if (!std::isfinite(actual[i]) || std::abs(actual[i] - expected[i]) > 1e-10)
            throw std::runtime_error("Unexpected scalar at voxel " + std::to_string(i));
}
}

int main(int argc, char** argv)
{
    if (argc != 2)
        return 2;
    WriteGaussianCube writer;
    writer.natoms = 1;
    writer.iflag = 1;
    writer.NMOs = 1;
    writer.N1sign = 1;
    writer.atn = {1};
    writer.charge = {1.0};
    writer.xx = {0.0};
    writer.yy = {0.0};
    writer.zz = {0.0};
    writer.griddim = {2, 2, 2};
    writer.center = {0.25, -0.5, 1.0};
    writer.IX = {0.5, 0.125, 0.0};
    writer.IY = {0.0, 0.25, 0.125};
    writer.IZ = {0.0, 0.0, 1.0};
    writer.keywords = {"density", "test"};
    writer.outputinform = "Synthetic scalar cube regression fixture";
    std::vector<double> field = {-2, -1, -0.5, 0, 0.5, 1, 1.5, 2};
    std::vector<double> reference(8, 1.0);
    const auto verify = [&](const std::vector<double>& expected) {
        ReadGaussianCube reader;
        reader.LoadFile(writer.FileName);
        std::vector<double> actual, origin, ix, iy, iz;
        std::vector<int> dimensions;
        reader.GetGridNumberPoints(dimensions);
        if (dimensions != writer.griddim || reader.GetNumberofAtoms() != 1)
            throw std::runtime_error("Cube geometry changed");
        reader.GetCenter(origin);
        reader.GetIncreasement(ix, iy, iz);
        check_values(origin, writer.center);
        check_values(ix, writer.IX);
        check_values(iy, writer.IY);
        check_values(iz, writer.IZ);
        reader.GetOribital(1, actual);
        check_values(actual, expected);
    };

    writer.FileName = std::string(argv[1]) + "/scaled.cube";
    writer.WriteCubeFile(3, field, 0.25);
    verify({-0.5, -0.25, -0.125, 0, 0.125, 0.25, 0.375, 0.5});
    writer.FileName = std::string(argv[1]) + "/squared.cube";
    writer.WriteCubeFile(2, field, 1.0);
    verify({4, 1, 0.25, 0, 0.25, 1, 2.25, 4});
    writer.FileName = std::string(argv[1]) + "/sum.cube";
    writer.WriteOperaCubesFile(1, field, reference);
    verify({-1, 0, 0.5, 1, 1.5, 2, 2.5, 3});
    writer.FileName = std::string(argv[1]) + "/difference.cube";
    writer.WriteOperaCubesFile(0, field, reference);
    verify({-3, -2, -1.5, -1, -0.5, 0, 0.5, 1});
}
