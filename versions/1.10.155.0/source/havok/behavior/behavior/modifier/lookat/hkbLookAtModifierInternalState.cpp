#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x141fd1ad0
// hkbLookAtModifier::createInternalState   hkblookatmodifierinternalstate.cpp:16
namespace f4m_141fd1ae0 {
// src: PC_PDB_2019 0x141fd1ae0 hkbLookAtModifierInternalState allocation helper (heap blockAlloc + placement construct)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
class hkMemoryAllocator {
public:
  virtual void v0();
  virtual void* blockAlloc(int numBytes);
};
class hkbLookAtModifierInternalState {
public:
  virtual ~hkbLookAtModifierInternalState();
  unsigned int m_memSizeAndRefCount;
  hkbLookAtModifierInternalState() : m_memSizeAndRefCount(0xffff0001) {}
};
hkbLookAtModifierInternalState* hkbLookAtModifier_createInternalState()
{
  char* tls = (char*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
  hkMemoryAllocator* heap = *(hkMemoryAllocator**)(tls + 0x58);
  void* p = heap->blockAlloc(0x30);
  hkbLookAtModifierInternalState* r = 0;
  if (p) r = new (p) hkbLookAtModifierInternalState();
  return r;
}
}   // namespace f4m_141fd1ae0

// @f4 0x141fd1b20
// hkbLookAtModifier::getInternalState   hkblookatmodifierinternalstate.cpp:21
namespace f4m_141fd1b30 {
struct Source_141fd1b30
{
    uint8_t unk00[0xd6];      
    uint8_t unkD6;            
    uint8_t unkD7[0xe0 - 0xd7]; 
    uint8_t unkE0[0x10];      
    uint32_t unkF0;           
};

struct Dest_141fd1b30
{
    uint8_t unk00[0x10];      
    uint8_t unk10[0x10];      
    uint32_t unk20;           
    uint8_t unk24;            
};

void hkbLookAtModifier_getInternalState(Source_141fd1b30* src, Dest_141fd1b30* dest)
{
    __m128 v = _mm_load_ps((const float*)&src->unkE0[0]);
    _mm_store_ps((float*)&dest->unk10[0], v);
    dest->unk20 = src->unkF0;
    dest->unk24 = src->unkD6;
}
}   // namespace f4m_141fd1b30

// @f4 0x141fd1b50
// hkbLookAtModifier::setInternalState   hkblookatmodifierinternalstate.cpp:30
namespace f4m_141fd1b60 {
struct Source_141fd1b60
{
    uint8_t unk00[0x10];   
    uint8_t unk10[0x10];   
    uint32_t unk20;        
    uint8_t unk24;         
};

struct Dest_141fd1b60
{
    uint8_t unk00[0xd6];   
    uint8_t unkD6;         
    uint8_t unkD7[0x09];   
    uint8_t unkE0[0x10];   
    uint32_t unkF0;        
};

void hkbLookAtModifier_setInternalState(Dest_141fd1b60* dest, Source_141fd1b60* src)
{
    __m128 v = *(__m128*)&src->unk10[0];
    *(__m128*)&dest->unkE0[0] = v;
    dest->unkF0 = src->unk20;
    dest->unkD6 = src->unk24;
}
}   // namespace f4m_141fd1b60

// @f4 0x141fd1b70
// hkbLookAtModifierInternalState::hkbLookAtModifierInternalState   hkblookatmodifierinternalstate.h:26
namespace f4m_141fd1b80 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142e58500[];

Object* hkbLookAtModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e58500;
    return apArg1;
}
}   // namespace f4m_141fd1b80

// @f4 0x141fd1b90
// hkbLookAtModifierInternalState::operator new   hkblookatmodifierinternalstate.h:24
namespace f4m_141fd1ba0 {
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

void hkbLookAtModifierInternalState_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141fd1ba0
