#include "bssystem/filefinder.h"

bool FileFinder::SearchCWD(int aiFlags, int __formal) {
    return !(static_cast<unsigned int>(aiFlags) >> 1 &1);
}

bool FileFinder::SearchAlternateSubdirectories(int aiFlags, int __formal) {
    return !(static_cast<unsigned int>(aiFlags) >> 2 &1);
}
