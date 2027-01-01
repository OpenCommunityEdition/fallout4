#pragma once

namespace WildCard {

enum FLAGS {
    CASEON = 1,
    PATHON,
    EXTON = 4,
    SKIPLEADSPACE = 8,
    INCLUDEESCAPES = 16,
    ALL = 6,
};

bool Match(const char *apString, const char *apPattern, unsigned int aFlags);

inline bool IsWildChar(char acChar) {
    switch (acChar) {
        case '*':
        case '?':
        case '[':
        case ']':
        case '^':
            return true;
    }

    return false;
}

}
