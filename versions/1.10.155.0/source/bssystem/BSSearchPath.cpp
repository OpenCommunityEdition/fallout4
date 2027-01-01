#include <string.h>
#include "bssystem/bssearchpath.h"
#include "gamebryo/corelibs/nisystem/nisearchpath.h"

bool BSSearchPath::GetNextSearchPath(char *apPath, unsigned int __formal) {
    if (m_uiNextPath != 0)
        return false;
    strcpy_s(apPath, 260, m_acFilePath);
    ++m_uiNextPath;
    return true;
}

bool BSSearchPath::Access(char *__formal) {
    return true;
}
