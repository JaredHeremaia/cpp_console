#ifndef GRAPH_RENDERER_H
#define GRAPH_RENDERER_H

#include <string>
#include <utility>
#include <vector>

// IGraphRenderer: abstraction for rendering a small dataset as a graph.
// Only one implementation exists today, but a PieChartRenderer or
// LineGraphRenderer could be added later without changing calling code
// (Open/Closed Principle).
class IGraphRenderer {
public:
    virtual ~IGraphRenderer() = default;
    virtual void render(const std::vector<std::pair<std::string, int>>& data) const = 0;
};

class BarChartRenderer : public IGraphRenderer {
public:
    explicit BarChartRenderer(int maxBarWidth = 40);

    void render(const std::vector<std::pair<std::string, int>>& data) const override;

private:
    int maxBarWidth_;
};

#endif // GRAPH_RENDERER_H
