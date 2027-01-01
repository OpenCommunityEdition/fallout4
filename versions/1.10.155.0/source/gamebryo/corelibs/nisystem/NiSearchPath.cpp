#include "gamebryo/corelibs/nisystem/nisearchpath.h"

NiSearchPath::NiSearchPath() {
    m_uiNextPath = 0;
    m_acFilePath[0] = '\0';
    m_acReferencePath[0] = '\0';
}

NiSearchPath::~NiSearchPath() {
}

void NiSearchPath::Reset() {
    m_uiNextPath = 0;
}
