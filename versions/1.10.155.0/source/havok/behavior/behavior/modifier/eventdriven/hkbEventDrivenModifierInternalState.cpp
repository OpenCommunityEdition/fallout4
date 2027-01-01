#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <cstddef>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fcb9c0
// hkbEventDrivenModifier::createInternalState   hkbeventdrivenmodifierinternalstate.cpp:16
namespace f4m_141fcb9d0 {
// src: PC_PDB_2019 0x141fcb9d0 hkbEventDrivenModifierInternalState allocation helper (heap blockAlloc + placement construct)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
class hkMemoryAllocator {
public:
  virtual void v0();
  virtual void* blockAlloc(int numBytes);
};
class hkbEventDrivenModifierInternalState {
public:
  virtual ~hkbEventDrivenModifierInternalState();
  unsigned int m_memSizeAndRefCount;
  hkbEventDrivenModifierInternalState() : m_memSizeAndRefCount(0xffff0001) {}
};
hkbEventDrivenModifierInternalState* hkbEventDrivenModifier_createInternalState()
{
  char* tls = (char*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
  hkMemoryAllocator* heap = *(hkMemoryAllocator**)(tls + 0x58);
  void* p = heap->blockAlloc(0x18);
  hkbEventDrivenModifierInternalState* r = 0;
  if (p) r = new (p) hkbEventDrivenModifierInternalState();
  return r;
}
}   // namespace f4m_141fcb9d0

// @f4 0x141fcba10
// hkbEventDrivenModifier::getInternalState   hkbeventdrivenmodifierinternalstate.cpp:21
namespace f4m_141fcba20 {
// hkbEventDrivenModifier: copies the modifier's one-byte setting at 0x69 into the record's byte at +0x10.
struct hkbEventDrivenModifierRecord
{
    char pad00[0x10];
    unsigned char value;
};

struct hkbEventDrivenModifier
{
    char pad00[0x69];
    unsigned char value;

    void hkbEventDrivenModifier_getInternalState(hkbEventDrivenModifierRecord* out) const;
};

void hkbEventDrivenModifier::hkbEventDrivenModifier_getInternalState(hkbEventDrivenModifierRecord* out) const
{
    out->value = value;
}
}   // namespace f4m_141fcba20

// @f4 0x141fcba20
// hkbEventDrivenModifier::setInternalState   hkbeventdrivenmodifierinternalstate.cpp:28
namespace f4m_141fcba30 {
// hkbEventDrivenModifier: loads the modifier's one-byte setting at 0x69 from the record's byte at +0x10.
struct hkbEventDrivenModifierRecord
{
    char pad00[0x10];
    unsigned char value;
};

struct hkbEventDrivenModifier
{
    char pad00[0x69];
    unsigned char value;

    void hkbEventDrivenModifier_setInternalState(const hkbEventDrivenModifierRecord* in);
};

void hkbEventDrivenModifier::hkbEventDrivenModifier_setInternalState(const hkbEventDrivenModifierRecord* in)
{
    value = in->value;
}
}   // namespace f4m_141fcba30

// @f4 0x141fcba30
// hkbEventDrivenModifierInternalState::hkbEventDrivenModifierInternalState   hkbeventdrivenmodifierinternalstate.h:26
namespace f4m_141fcba40 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142e502f0[];

Object* hkbEventDrivenModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e502f0;
    return apArg1;
}
}   // namespace f4m_141fcba40

// @f4 0x141fcba50
// hkbEventDrivenModifierInternalState::operator new   hkbeventdrivenmodifierinternalstate.h:24
namespace f4m_141fcba60 {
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

void hkbEventDrivenModifierInternalState_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141fcba60
