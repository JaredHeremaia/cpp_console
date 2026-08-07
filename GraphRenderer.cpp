#include "GraphRenderer.h"

#include <algorithm>
#include <iomanip>
#include <iostream>

BarChartRenderer::BarChartRenderer(int maxBarWidth) : maxBarWidth_(maxBarWidth) {}

void BarChartRenderer::render(const std::vector<std::pair<std::string, int>>& data) const {
    if (data.empty()) return;

    size_t labelWidth = 0;
    int maxValue = 1;
    for (const auto& entry : data) {
        labelWidth = std::max(labelWidth, entry.first.size());
        maxValue = std::max(maxValue, entry.second);
    }

    for (const auto& entry : data) {
        int barLength = static_cast<int>(
            (static_cast<double>(entry.second) / maxValue) * maxBarWidth_);
        barLength = std::max(barLength, entry.second > 0 ? 1 : 0);

        std::cout << std::left << std::setw(static_cast<int>(labelWidth) + 2) << entry.first
                  << " | " << std::string(barLength, '#')
                  << " (" << entry.second << ")\n";
    }
}
