// SPDX-License-Identifier: Apache-2.0
#ifndef GPVIEW_WORKFLOW_PARAMETERS_H
#define GPVIEW_WORKFLOW_PARAMETERS_H

#include <cmath>
#include <fstream>
#include <iomanip>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>

// Workflow inputs are explicit: missing scientific parameters have no defaults.
class WorkflowParameters {
public:
    explicit WorkflowParameters(const std::string& filename) {
        std::ifstream input(filename);
        if (!input)
            throw std::runtime_error("Cannot open parameter file: " + filename);
        const std::map<std::string, std::string> aliases = {
            {"basis", "basischo"}, {"cpu", "node"}, {"g09_log", "loginfile"},
            {"g09_gjf", "gjfoutfile"}, {"g09_chk", "rwfchkfile"},
            {"n_atoms", "natoms"}, {"n_ex_state", "nstates"},
            {"ini_root", "root"}, {"md_dt", "dt"}
        };
        std::string line;
        unsigned line_number = 0;
        while (std::getline(input, line)) {
            ++line_number;
            std::istringstream fields(line);
            std::string key, value, extra;
            if (!(fields >> key) || key[0] == '#')
                continue;
            if (key.back() != '$' || !(fields >> std::quoted(value)) || value.empty())
                throw std::runtime_error("Expected key$ value at line " + std::to_string(line_number));
            if ((fields >> extra) && extra[0] != '#')
                throw std::runtime_error("Unexpected value at line " + std::to_string(line_number));
            key.pop_back();
            const auto alias = aliases.find(key);
            if (alias != aliases.end())
                key = alias->second;
            if (!values.emplace(key, value).second)
                throw std::runtime_error("Duplicate parameter: " + key + "$");
        }
    }

    template<typename T> T require(const std::string& key) const {
        const auto entry = values.find(key);
        if (entry == values.end())
            throw std::runtime_error("Missing required parameter: " + key + "$");
        if constexpr (std::is_same_v<T, std::string>) {
            return entry->second;
        } else {
            std::istringstream input(entry->second);
            T value;
            if (!(input >> value) || !(input >> std::ws).eof())
                throw std::runtime_error("Invalid numeric parameter: " + key + "$");
            if constexpr (std::is_floating_point_v<T>) {
                if (!std::isfinite(value))
                    throw std::runtime_error("Non-finite parameter: " + key + "$");
            }
            return value;
        }
    }

private:
    std::map<std::string, std::string> values;
};

#endif
