#pragma once

#include "SynthEngine.h"

#include <string>
#include <vector>

namespace hz444 {

struct FactoryPreset {
    std::string name;
    std::string category;
    SynthParameters parameters;
};

const std::vector<FactoryPreset>& factoryPresets();

} // namespace hz444

