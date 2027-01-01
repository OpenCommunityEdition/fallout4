#include "gamebryo/corelibs/nimain/niobjectgroup.h"

void * _NiMalloc(unsigned __int64 stSizeInBytes);
void _NiFree(void * pvMem);

NiObjectGroup::NiObjectGroup(unsigned int uiBytes) {
    m_uiSize = uiBytes;
    if (uiBytes != 0)
        m_pvBuffer = _NiMalloc(uiBytes);
    else
        m_pvBuffer = 0;
    void * data = m_pvBuffer;
    m_uiRefCount = 0;
    m_pvFree = data;
}

NiObjectGroup::~NiObjectGroup() {
    _NiFree(m_pvBuffer);
}
