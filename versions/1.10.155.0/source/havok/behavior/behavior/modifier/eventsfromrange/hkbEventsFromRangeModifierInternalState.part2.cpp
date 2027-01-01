#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <cstddef>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fcbae0
// hkbEventsFromRangeModifier::getInternalState   hkbeventsfromrangemodifierinternalstate.cpp:21
namespace f4m_141fcbaf0 {
class hkbEventsFromRangeModifierInternalState : public hkReferencedObject {
public:
    hkArray<hkBool> m_wasActive;
};
class hkbEventsFromRangeModifier : public hkReferencedObject {
public:
    char pad[0x68 - sizeof(hkReferencedObject)];
    hkArray<hkBool> m_wasActive;
    virtual void getInternalState(hkReferencedObject& internalStateOut) const;
};

// src: PC_PDB_2019 0x141fcbaf0
void hkbEventsFromRangeModifier::getInternalState(hkReferencedObject& internalStateOut) const
{
    hkbEventsFromRangeModifierInternalState& state = static_cast<hkbEventsFromRangeModifierInternalState&>(internalStateOut);
    state.m_wasActive = m_wasActive;
}
}   // namespace f4m_141fcbaf0

// @f4 0x141fcbb90
// hkbEventsFromRangeModifier::setInternalState   hkbeventsfromrangemodifierinternalstate.cpp:28
namespace f4m_141fcbba0 {
// src: PC_PDB_2019 0x141fcbba0
struct Allocator_14382a4d0
{
    struct VTable
    {
        void* slots[3];
        void* (*bufAlloc)(Allocator_14382a4d0* self, int& reqNumBytesInOut);   // +0x18
        void (*bufFree)(Allocator_14382a4d0* self, void* p, int numBytes);      // +0x20
    };
    VTable* vtbl;
};
extern Allocator_14382a4d0 hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc

struct hkBool { char m_bool; };

template <class T> class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    int getCapacity() const { return m_capacityAndFlags & 0x3FFFFFFF; }
    __forceinline hkArray& operator=(const hkArray& a)
    {
        if (getCapacity() < a.m_size)
        {
            if (m_capacityAndFlags >= 0)
                hkContainerHeapAllocator_s_alloc.vtbl->bufFree(&hkContainerHeapAllocator_s_alloc, m_data, getCapacity() * sizeof(T));
            int numBytes = a.m_size * sizeof(T);
            m_data = (T*)hkContainerHeapAllocator_s_alloc.vtbl->bufAlloc(&hkContainerHeapAllocator_s_alloc, numBytes);
            m_capacityAndFlags = numBytes / sizeof(T);
        }
        int n = a.m_size;
        m_size = n;
        copy(m_data, a.m_data, n);
        return *this;
    }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    unsigned int m_memSizeAndRefCount;
};

class hkbEventsFromRangeModifierInternalState : public hkReferencedObject
{
public:
    hkArray<hkBool> m_wasActiveInPreviousFrame; // +0x10
};

class hkbModifier : public hkReferencedObject
{
public:
    char pad10[0x58];
};

class hkbEventsFromRangeModifier : public hkbModifier
{
public:
    virtual void setInternalState(const hkReferencedObject& internalStateIn);
    hkArray<hkBool> m_wasActiveInPreviousFrame; // +0x68
};

void hkbEventsFromRangeModifier::setInternalState(const hkReferencedObject& internalStateIn)
{
    const hkbEventsFromRangeModifierInternalState& internalState = (const hkbEventsFromRangeModifierInternalState&)internalStateIn;
    m_wasActiveInPreviousFrame = internalState.m_wasActiveInPreviousFrame;
}
}   // namespace f4m_141fcbba0
