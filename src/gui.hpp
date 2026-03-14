#ifndef GUI_HPP
#define GUI_HPP

#include <string>
#include <vector>
#include <utility>

namespace GUI {
    void init();
    bool shouldClose();
    void render(
        const std::vector<std::pair<std::string, std::string>>& outputMetrics,
        const std::vector<std::pair<std::string, std::string>>& inputMetrics
    );
    void shutdown();
}


#endif // GUI_HPP