#pragma once

#include <string>

using uint = unsigned int;

struct Grain
{
    uint id, area_px;
    double cx, cy, length_mm, width_mm, mean_r, mean_g, mean_b;
    std::string m_class;
};
