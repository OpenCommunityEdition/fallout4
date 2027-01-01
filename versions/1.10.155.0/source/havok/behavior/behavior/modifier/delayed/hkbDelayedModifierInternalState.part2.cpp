#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <cstddef>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fcb290
// hkbDelayedModifier::createInternalState   hkbdelayedmodifierinternalstate.cpp:16
namespace f4m_141fcb2a0 {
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

class hkbDelayedModifierInternalState : public hkReferencedObject
{
public:
    hkbDelayedModifierInternalState()
    {
    }

    unsigned char m_padding10_18[0x18 - 0x10];
};

class hkbDelayedModifier
{
public:
    virtual hkReferencedObject* createInternalState();
};

// src: PC_PDB_2019 0x141fcb2a0
hkReferencedObject* hkbDelayedModifier::createInternalState()
{
    hkbDelayedModifierInternalState* state = new hkbDelayedModifierInternalState();
    return state;
}
}   // namespace f4m_141fcb2a0

// @f4 0x141fcb2e0
// hkbDelayedModifier::getInternalState   hkbdelayedmodifierinternalstate.cpp:21
namespace f4m_141fcb2f0 {
struct Source_141fcb2f0
{
    uint8_t unk00[0x68];   
    uint32_t value;        
    uint8_t flag;          
};

struct Dest_141fcb2f0
{
    uint8_t unk00[0x10];   
    uint32_t value;        
    uint8_t flag;          
};

void hkbDelayedModifier_getInternalState(const Source_141fcb2f0* source, Dest_141fcb2f0* dest)
{
    dest->value = source->value;
    dest->flag = source->flag;
}
}   // namespace f4m_141fcb2f0

// @f4 0x141fcb300
// hkbDelayedModifier::setInternalState   hkbdelayedmodifierinternalstate.cpp:29
namespace f4m_141fcb310 {
struct Source_141fcb310
{
    uint8_t unk00[0x10];
    uint32_t value;      
    uint8_t flag;        
};

struct Dest_141fcb310
{
    uint8_t unk00[0x68];
    uint32_t value;      
    uint8_t flag;        
};

void hkbDelayedModifier_setInternalState(Dest_141fcb310* dest, const Source_141fcb310* source)
{
    dest->value = source->value;
    dest->flag = source->flag;
}
}   // namespace f4m_141fcb310
