#include "gamebryo/corelibs/nimain/niobjectgroup.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

NiObjectGroup::NiObjectGroup(unsigned int uiBytes) {
    m_uiSize = uiBytes;
    if (uiBytes)
        m_pvBuffer = _NiMalloc(uiBytes);
    else
        m_pvBuffer = 0;
    void *data = m_pvBuffer;
    m_uiRefCount = 0;
    m_pvFree = data;
}

NiObjectGroup::~NiObjectGroup() {
    _NiFree(m_pvBuffer);
}
