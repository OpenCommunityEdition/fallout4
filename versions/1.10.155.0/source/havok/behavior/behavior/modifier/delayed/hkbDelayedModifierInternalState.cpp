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

// @f4 0x141fcb310
// hkbDelayedModifierInternalState::hkbDelayedModifierInternalState   hkbdelayedmodifierinternalstate.h:26
namespace f4m_141fcb320 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142e4e788[];

Object* hkbDelayedModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e4e788;
    return apArg1;
}
}   // namespace f4m_141fcb320

// @f4 0x141fcb330
// hkbDelayedModifierInternalState::operator new   hkbdelayedmodifierinternalstate.h:24
namespace f4m_141fcb340 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbDelayedModifierInternalState_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141fcb340
