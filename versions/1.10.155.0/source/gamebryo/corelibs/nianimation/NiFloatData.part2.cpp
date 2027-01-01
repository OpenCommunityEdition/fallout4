#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x141c1d540
// NiFloatData::~NiFloatData   nifloatdata.cpp:24
namespace f4m_141c1d550 {
extern volatile long NiRefObject_ms_uiObjects; // NiRefObject's count of live objects
// NiFloatData's key delete functions, indexed by key type
typedef void (*NiKeyDeleteFunction)(void* keys) throw();
extern NiKeyDeleteFunction NiAnimationKey_ms_deletes[];

// src: RTTI (NiRefObject)
class NiRefObject {
public:
    // Counts the object out.
    virtual ~NiRefObject() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }

    uint32_t m_uiRefCount;
};

// src: RTTI (NiFloatData): animation keys of one key type
class NiFloatData : public NiRefObject {
public:
    virtual ~NiFloatData();

    uint32_t m_uiNumKeys;
    void* m_pKeys;
    int32_t m_eType;
};

// src: RTTI (NiFloatData vtable, then NiRefObject's)
NiFloatData::~NiFloatData()
{
    if (m_pKeys)
        NiAnimationKey_ms_deletes[m_eType](m_pKeys);
}
}   // namespace f4m_141c1d550
