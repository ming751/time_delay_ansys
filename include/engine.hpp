#pragma once

#include "data.hpp"
#include <cmath>
#include <algorithm>
#include <memory>

using data_ptr = std::shared_ptr<mysim::Sim_data>;

namespace mysim {
    class Sim_engine{
    public:
    Sim_engine() = default;
    ~Sim_engine() = default;

    void step();






};

}
