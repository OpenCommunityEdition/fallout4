#include <string.h>
#include "gamebryo/corelibs/nisystem/nipath.h"
#include "gamebryo/corelibs/nisystem/nisearchpath.h"

NiSearchPath::NiSearchPath() {
    m_uiNextPath = 0;
    m_acFilePath[0] = '\0';
    m_acReferencePath[0] = '\0';
}

NiSearchPath::~NiSearchPath() {
}

void NiSearchPath::SetFilePath(const char *pcFilePath) {
    if (pcFilePath) {
        char iValue = *pcFilePath;
        if (iValue) {
            strncpy_s(m_acFilePath, 260, pcFilePath, 259);
            NiPath::Standardize(&m_acFilePath[0]);
            return;
        }
        m_acFilePath[0] = '\0';
        return;
    }
    m_acFilePath[0] = '\0';
}

void NiSearchPath::Reset() {
    m_uiNextPath = 0;
}
