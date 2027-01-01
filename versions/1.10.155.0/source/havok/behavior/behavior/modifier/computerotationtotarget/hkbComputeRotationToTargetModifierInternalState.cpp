#include "f4_common.h"
#include <new>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141fcab40
// hkbComputeRotationToTargetModifier::createInternalState   hkbcomputerotationtotargetmodifierinternalstate.cpp:16
namespace f4m_141fcab50 {
// src: PC_PDB_2019 0x141fcab50 hkbComputeRotationToTargetModifierInternalState allocation helper (heap blockAlloc + placement construct)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
class hkMemoryAllocator {
public:
  virtual void v0();
  virtual void* blockAlloc(int numBytes);
};
class hkbComputeRotationToTargetModifierInternalState {
public:
  virtual ~hkbComputeRotationToTargetModifierInternalState();
  unsigned int m_memSizeAndRefCount;
  hkbComputeRotationToTargetModifierInternalState() : m_memSizeAndRefCount(0xffff0001) {}
};
hkbComputeRotationToTargetModifierInternalState* hkbComputeRotationToTargetModifier_createInternalState()
{
  char* tls = (char*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
  hkMemoryAllocator* heap = *(hkMemoryAllocator**)(tls + 0x58);
  void* p = heap->blockAlloc(0x20);
  hkbComputeRotationToTargetModifierInternalState* r = 0;
  if (p) r = new (p) hkbComputeRotationToTargetModifierInternalState();
  return r;
}
}   // namespace f4m_141fcab50

// @f4 0x141fcab90
// hkbComputeRotationToTargetModifier::getInternalState   hkbcomputerotationtotargetmodifierinternalstate.cpp:21
namespace f4m_141fcaba0 {
struct Source_141fcaba0
{
    uint8_t unk00[0x60];   
    __m128 value;          
};

struct Dest_141fcaba0
{
    uint8_t unk00[0x10];   
    __m128 value;          
};

void hkbComputeRotationToTargetModifier_getInternalState(Source_141fcaba0* src, Dest_141fcaba0* dst)
{
    dst->value = src->value;
}
}   // namespace f4m_141fcaba0

// @f4 0x141fcaba0
// hkbComputeRotationToTargetModifier::setInternalState   hkbcomputerotationtotargetmodifierinternalstate.cpp:28
namespace f4m_141fcabb0 {
// A quaternion: the four floats as one 16-byte, 16-byte-aligned unit, the way the runtime holds it.
struct __declspec(align(16)) hkQuaternionf {
    __m128 m_quad;
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    unsigned int m_memSizeAndRefCount;   // +0x08
};

// The internal state of the rotation-to-target modifier: the reference-counted base, then the
// rotation the modifier publishes.
class hkbComputeRotationToTargetModifierInternalState : public hkReferencedObject {
public:
    hkQuaternionf m_rotationOut;   // +0x10
};

class hkbComputeRotationToTargetModifier {
public:
    virtual void setInternalState(hkReferencedObject const& internalStateIn);

private:
    unsigned char m_modifierState[0x58];
    hkQuaternionf m_rotationOut;   // +0x60
};

// src: PC_PDB_2019 0x141fcabb0
void hkbComputeRotationToTargetModifier::setInternalState(hkReferencedObject const& internalStateIn)
{
    const hkbComputeRotationToTargetModifierInternalState& state =
        static_cast<const hkbComputeRotationToTargetModifierInternalState&>(internalStateIn);
    *(__m128*)&m_rotationOut = *(__m128*)&state.m_rotationOut;
}
}   // namespace f4m_141fcabb0

// @f4 0x141fcabb0
// hkbComputeRotationToTargetModifierInternalState::hkbComputeRotationToTargetModifierInternalState   hkbcomputerotationtotargetmodifierinternalstate.h:26
namespace f4m_141fcabc0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142e4d8e8[];

Object* hkbComputeRotationToTargetModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e4d8e8;
    return apArg1;
}
}   // namespace f4m_141fcabc0

// @f4 0x141fcabd0
// hkbComputeRotationToTargetModifierInternalState::operator new   hkbcomputerotationtotargetmodifierinternalstate.h:24
namespace f4m_141fcabe0 {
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

void hkbComputeRotationToTargetModifierInternalState_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141fcabe0
