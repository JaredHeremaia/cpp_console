#include "StringUtil.h"
#include <algorithm>
#include <cctype>

namespace strutil {
    std::string toLower(const std::string& s) {
        std::string out = s;
        std::transform(out.begin(), out.end(), out.begin(),
                        [](unsigned char c) { return std::tolower(c); });
        return out;
    }
}
