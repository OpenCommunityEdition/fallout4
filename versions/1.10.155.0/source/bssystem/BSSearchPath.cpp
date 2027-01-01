#include <string.h>
#include "bscore/memorymanager.h"
#include "bssystem/bssearchpath.h"
#include "gamebryo/corelibs/nisystem/nisearchpath.h"



bool BSSearchPath::Access(char *apString) {
    return true;
}

NiSearchPath *BSSearchPath::GetBSSearchPath() {
    return new BSSearchPath;
}
