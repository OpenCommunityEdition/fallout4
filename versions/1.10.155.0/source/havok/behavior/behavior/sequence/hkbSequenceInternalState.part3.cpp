#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141a7a440
// hkbSequence::getInternalState   hkbsequenceinternalstate.cpp:21
namespace f4m_141a7a450 {
class hkbSequenceInternalState : public hkReferencedObject
{
public:
    hkArray<int> m_nextSampleEvents;
    hkArray<int> m_nextSampleReals;
    hkArray<int> m_nextSampleBools;
    hkArray<int> m_nextSampleInts;
    hkReal m_time;
    hkBool m_isEnabled;
};

class hkbSequence : public hkReferencedObject
{
public:
    virtual void getInternalState(hkReferencedObject& internalStateOut) const;

    hkUint8 m_modifierAndSequencedData[0xb8 - 0x10];
    hkArray<int> m_nextSampleEvents;
    hkArray<int> m_nextSampleReals;
    hkArray<int> m_nextSampleBools;
    hkArray<int> m_nextSampleInts;
    hkReal m_time;
    hkBool m_isEnabled;
};

// src: PC_PDB_2019 0x141a7a450
void hkbSequence::getInternalState(hkReferencedObject& internalStateOut) const
{
    hkbSequenceInternalState& internalState = static_cast<hkbSequenceInternalState&>(internalStateOut);
    internalState.m_nextSampleEvents = m_nextSampleEvents;
    internalState.m_nextSampleReals = m_nextSampleReals;
    internalState.m_nextSampleBools = m_nextSampleBools;
    internalState.m_nextSampleInts = m_nextSampleInts;
    internalState.m_time = m_time;
    internalState.m_isEnabled = m_isEnabled;
}
}   // namespace f4m_141a7a450

// @f4 0x141a7a700
// hkbSequence::setInternalState   hkbsequenceinternalstate.cpp:33
namespace f4m_141a7a710 {
// The container allocator is reached through its placeholder address; its vtable slots hold bufAlloc and bufFree.
extern unsigned __int64 hkContainerHeapAllocator_s_alloc;

typedef void(__cdecl* BufFreeFn)(void*, void*, int);
typedef void*(__cdecl* BufAllocFn)(void*, int&);

struct SampleArray : hkArray<int>
{
    using hkArrayBase<int>::m_data;
    using hkArrayBase<int>::m_size;
    using hkArrayBase<int>::m_capacityAndFlags;
};

struct hkbSequenceInternalState : hkReferencedObject // src: PDB 1.10.155
{
    SampleArray m_nextSampleEvents; // 0x10
    SampleArray m_nextSampleReals;  // 0x20
    SampleArray m_nextSampleBools;  // 0x30
    SampleArray m_nextSampleInts;   // 0x40
    float m_time;                   // 0x50
    hkBool m_isEnabled;             // 0x54
};

struct hkbSequence : hkReferencedObject // src: PDB 1.10.155
{
    char m_reserved[0xa8];          // 0x10 .. 0xb8
    SampleArray m_nextSampleEvents; // 0xb8
    SampleArray m_nextSampleReals;  // 0xc8
    SampleArray m_nextSampleBools;  // 0xd8
    SampleArray m_nextSampleInts;   // 0xe8
    float m_time;                   // 0xf8
    hkBool m_isEnabled;             // 0xfc

    // src: PC_PDB_2019 0x141a7a710
    virtual void setInternalState(const hkReferencedObject& internalStateIn);
};

void hkbSequence::setInternalState(const hkReferencedObject& internalStateIn)
{
    const hkbSequenceInternalState& state = static_cast<const hkbSequenceInternalState&>(internalStateIn);

    if ((m_nextSampleEvents.m_capacityAndFlags & hkArrayBase<int>::CAPACITY_MASK) < state.m_nextSampleEvents.m_size)
    {
        if (m_nextSampleEvents.m_capacityAndFlags >= 0)
        {
            BufFreeFn freeFn = (BufFreeFn)((unsigned __int64*)*(unsigned __int64*)&hkContainerHeapAllocator_s_alloc)[4];
            freeFn((void*)&hkContainerHeapAllocator_s_alloc, m_nextSampleEvents.m_data,
                   (m_nextSampleEvents.m_capacityAndFlags & hkArrayBase<int>::CAPACITY_MASK) * 4);
        }
        int bytes = state.m_nextSampleEvents.m_size * 4;
        m_nextSampleEvents.m_data = static_cast<int*>(
            ((BufAllocFn)((unsigned __int64*)*(unsigned __int64*)&hkContainerHeapAllocator_s_alloc)[3])((void*)&hkContainerHeapAllocator_s_alloc, bytes));
        m_nextSampleEvents.m_capacityAndFlags = bytes / 4;
    }
    int n1 = state.m_nextSampleEvents.m_size;
    m_nextSampleEvents.m_size = n1;
    {
        int* dst = m_nextSampleEvents.m_data;
        const int* src = state.m_nextSampleEvents.m_data;
        for (int i = 0; i < n1; ++i)
            dst[i] = src[i];
    }

    if ((m_nextSampleReals.m_capacityAndFlags & hkArrayBase<int>::CAPACITY_MASK) < state.m_nextSampleReals.m_size)
    {
        if (m_nextSampleReals.m_capacityAndFlags >= 0)
        {
            BufFreeFn freeFn = (BufFreeFn)((unsigned __int64*)*(unsigned __int64*)&hkContainerHeapAllocator_s_alloc)[4];
            freeFn((void*)&hkContainerHeapAllocator_s_alloc, m_nextSampleReals.m_data,
                   (m_nextSampleReals.m_capacityAndFlags & hkArrayBase<int>::CAPACITY_MASK) * 4);
        }
        int bytes = state.m_nextSampleReals.m_size * 4;
        m_nextSampleReals.m_data = static_cast<int*>(
            ((BufAllocFn)((unsigned __int64*)*(unsigned __int64*)&hkContainerHeapAllocator_s_alloc)[3])((void*)&hkContainerHeapAllocator_s_alloc, bytes));
        m_nextSampleReals.m_capacityAndFlags = bytes / 4;
    }
    int n2 = state.m_nextSampleReals.m_size;
    m_nextSampleReals.m_size = n2;
    {
        int* dst = m_nextSampleReals.m_data;
        const int* src = state.m_nextSampleReals.m_data;
        for (int i = 0; i < n2; ++i)
            dst[i] = src[i];
    }

    if ((m_nextSampleBools.m_capacityAndFlags & hkArrayBase<int>::CAPACITY_MASK) < state.m_nextSampleBools.m_size)
    {
        if (m_nextSampleBools.m_capacityAndFlags >= 0)
        {
            BufFreeFn freeFn = (BufFreeFn)((unsigned __int64*)*(unsigned __int64*)&hkContainerHeapAllocator_s_alloc)[4];
            freeFn((void*)&hkContainerHeapAllocator_s_alloc, m_nextSampleBools.m_data,
                   (m_nextSampleBools.m_capacityAndFlags & hkArrayBase<int>::CAPACITY_MASK) * 4);
        }
        int bytes = state.m_nextSampleBools.m_size * 4;
        m_nextSampleBools.m_data = static_cast<int*>(
            ((BufAllocFn)((unsigned __int64*)*(unsigned __int64*)&hkContainerHeapAllocator_s_alloc)[3])((void*)&hkContainerHeapAllocator_s_alloc, bytes));
        m_nextSampleBools.m_capacityAndFlags = bytes / 4;
    }
    int n3 = state.m_nextSampleBools.m_size;
    m_nextSampleBools.m_size = n3;
    {
        int* dst = m_nextSampleBools.m_data;
        const int* src = state.m_nextSampleBools.m_data;
        for (int i = 0; i < n3; ++i)
            dst[i] = src[i];
    }

    if ((m_nextSampleInts.m_capacityAndFlags & hkArrayBase<int>::CAPACITY_MASK) < state.m_nextSampleInts.m_size)
    {
        if (m_nextSampleInts.m_capacityAndFlags >= 0)
        {
            BufFreeFn freeFn = (BufFreeFn)((unsigned __int64*)*(unsigned __int64*)&hkContainerHeapAllocator_s_alloc)[4];
            freeFn((void*)&hkContainerHeapAllocator_s_alloc, m_nextSampleInts.m_data,
                   (m_nextSampleInts.m_capacityAndFlags & hkArrayBase<int>::CAPACITY_MASK) * 4);
        }
        int bytes = state.m_nextSampleInts.m_size * 4;
        m_nextSampleInts.m_data = static_cast<int*>(
            ((BufAllocFn)((unsigned __int64*)*(unsigned __int64*)&hkContainerHeapAllocator_s_alloc)[3])((void*)&hkContainerHeapAllocator_s_alloc, bytes));
        m_nextSampleInts.m_capacityAndFlags = bytes / 4;
    }
    int n4 = state.m_nextSampleInts.m_size;
    m_nextSampleInts.m_size = n4;
    {
        int* dst = m_nextSampleInts.m_data;
        const int* src = state.m_nextSampleInts.m_data;
        for (int i = 0; i < n4; ++i)
            dst[i] = src[i];
    }

    m_time = state.m_time;
    m_isEnabled = state.m_isEnabled;
}
}   // namespace f4m_141a7a710
