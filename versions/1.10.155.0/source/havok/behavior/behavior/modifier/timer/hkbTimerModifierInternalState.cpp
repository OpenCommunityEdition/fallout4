#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141fd43c0
// hkbTimerModifier::createInternalState   hkbtimermodifierinternalstate.cpp:16
namespace f4m_141fd43d0 {
// src: PC_PDB_2019 0x141fd43d0 hkbTimerModifierInternalState allocation helper (heap blockAlloc + placement construct)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
class hkMemoryAllocator {
public:
  virtual void v0();
  virtual void* blockAlloc(int numBytes);
};
class hkbTimerModifierInternalState {
public:
  virtual ~hkbTimerModifierInternalState();
  unsigned int m_memSizeAndRefCount;
  hkbTimerModifierInternalState() : m_memSizeAndRefCount(0xffff0001) {}
};
hkbTimerModifierInternalState* hkbTimerModifier_createInternalState()
{
  char* tls = (char*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
  hkMemoryAllocator* heap = *(hkMemoryAllocator**)(tls + 0x58);
  void* p = heap->blockAlloc(0x18);
  hkbTimerModifierInternalState* r = 0;
  if (p) r = new (p) hkbTimerModifierInternalState();
  return r;
}
}   // namespace f4m_141fd43d0

// @f4 0x141fd4410
// hkbTimerModifier::getInternalState   hkbtimermodifierinternalstate.cpp:21
namespace f4m_141fd4420 {
// hkbTimerModifier virtual function slot 17. Copies a 32-bit field to the event output.
struct OutputEvent {
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int value;
};

struct TimerModifier {
    int unk00[28];
    int unk70;
};

void hkbTimerModifier_getInternalState(TimerModifier* self, OutputEvent* out) {
    out->value = self->unk70;
}
}   // namespace f4m_141fd4420

// @f4 0x141fd4420
// hkbTimerModifier::setInternalState   hkbtimermodifierinternalstate.cpp:28
namespace f4m_141fd4430 {
// hkbTimerModifier::setInternalState(hkReferencedObject const& internalStateIn)
// Copies the elapsed-time field from the internal state object into the modifier.
// src: PC_PDB_2019 0x141fd4430
void hkbTimerModifier_setInternalState(void* this_ptr, const void* internalStateIn)
{
    *(int32_t*)((char*)this_ptr + 0x70) = *(const int32_t*)((const char*)internalStateIn + 0x10);
}
}   // namespace f4m_141fd4430

// @f4 0x141fd4430
// hkbTimerModifierInternalState::hkbTimerModifierInternalState   hkbtimermodifierinternalstate.h:26
namespace f4m_141fd4440 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142e5e750[];

Object* hkbTimerModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e5e750;
    return apArg1;
}
}   // namespace f4m_141fd4440

// @f4 0x141fd4450
// hkbTimerModifierInternalState::operator new   hkbtimermodifierinternalstate.h:24
namespace f4m_141fd4460 {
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

void hkbTimerModifierInternalState_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141fd4460
