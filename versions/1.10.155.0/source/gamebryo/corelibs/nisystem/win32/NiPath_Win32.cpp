#include <ctype.h>
#include <string.h>
#include "gamebryo/corelibs/nisystem/nipath.h"

bool NiPath::IsRelative(const char *pcPath) {
    if (strlen(pcPath) < 2)
        return true;
    char c1stChar = *pcPath;
    if (c1stChar == '\\' || c1stChar == '/')
        return false;
    int upper = toupper(c1stChar);
    if (pcPath[1] == ':' && static_cast<unsigned char>(upper - 65) <= 25)
        return false;
    return true;
}
