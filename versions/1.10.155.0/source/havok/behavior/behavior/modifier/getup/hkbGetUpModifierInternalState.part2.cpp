#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <cstddef>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fcbe50
// hkbGetUpModifier::createInternalState   hkbgetupmodifierinternalstate.cpp:16
namespace f4m_141fcbe60 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* allocate(int numBytes);
};

class hkThreadMemory
{
public:
    unsigned char m_padding00_58[0x58];
    hkMemoryAllocator* m_allocator;
};

inline void* hkMalloc(int numBytes)
{
    hkThreadMemory* threadMemory = reinterpret_cast<hkThreadMemory*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return threadMemory->m_allocator->allocate(numBytes);
}

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    hkReferencedObject()
    {
        m_memSizeAndRefCount = 0xffff0001;
    }

    void* operator new(size_t size) throw()
    {
        return hkMalloc(static_cast<int>(size));
    }

    unsigned int m_memSizeAndRefCount;
    unsigned char m_padding0C_10[0x10 - 0x0c];
};

class hkbGetUpModifierInternalState : public hkReferencedObject
{
public:
    hkbGetUpModifierInternalState()
    {
    }

    unsigned char m_padding10_20[0x20 - 0x10];
};

class hkbGetUpModifier
{
public:
    virtual hkReferencedObject* createInternalState();
};

// src: PC_PDB_2019 0x141fcbe60
hkReferencedObject* hkbGetUpModifier::createInternalState()
{
    hkbGetUpModifierInternalState* state = new hkbGetUpModifierInternalState();
    return state;
}
}   // namespace f4m_141fcbe60

// @f4 0x141fcbea0
// hkbGetUpModifier::getInternalState   hkbgetupmodifierinternalstate.cpp:21
namespace f4m_141fcbeb0 {
void hkbGetUpModifier_getInternalState(int64_t argument1,int64_t argument2)
{
  *(uint32_t *)(argument2 + 0x10) = *(uint32_t *)(argument1 + 0x80);
  *(uint32_t *)(argument2 + 0x14) = *(uint32_t *)(argument1 + 0x84);
  *(uint8_t *)(argument2 + 0x18) = *(uint8_t *)(argument1 + 0x88);
  return;
}
}   // namespace f4m_141fcbeb0

// @f4 0x141fcbed0
// hkbGetUpModifier::setInternalState   hkbgetupmodifierinternalstate.cpp:30
namespace f4m_141fcbee0 {
void hkbGetUpModifier_setInternalState(int64_t argument1,int64_t argument2)
{
  *(uint32_t *)(argument1 + 0x80) = *(uint32_t *)(argument2 + 0x10);
  *(uint32_t *)(argument1 + 0x84) = *(uint32_t *)(argument2 + 0x14);
  *(uint8_t *)(argument1 + 0x88) = *(uint8_t *)(argument2 + 0x18);
  return;
}
}   // namespace f4m_141fcbee0
