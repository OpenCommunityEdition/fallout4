#include "f4_common.h"
#include <intrin.h>

// @f4 0x141c2fe90
// NiPosData::~NiPosData   niposdata.cpp:24
namespace f4m_141c2fea0 {
extern volatile long NiRefObject_ms_uiObjects; // NiRefObject's count of live objects
// NiPosData's key delete functions, indexed by key type
typedef void (*NiKeyDeleteFunction)(void* keys) throw();
extern NiKeyDeleteFunction DAT_145c0b390[];

// src: RTTI (NiRefObject)
class NiRefObject {
public:
    // Counts the object out.
    virtual ~NiRefObject() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }

    uint32_t m_uiRefCount;
};

// src: RTTI (NiPosData): animation keys of one key type
class NiPosData : public NiRefObject {
public:
    virtual ~NiPosData();

    uint32_t m_uiNumKeys;
    void* m_pKeys;
    int32_t m_eType;
};

// src: RTTI (NiPosData vtable, then NiRefObject's)
NiPosData::~NiPosData()
{
    if (m_pKeys)
        DAT_145c0b390[m_eType](m_pKeys);
}
}   // namespace f4m_141c2fea0
