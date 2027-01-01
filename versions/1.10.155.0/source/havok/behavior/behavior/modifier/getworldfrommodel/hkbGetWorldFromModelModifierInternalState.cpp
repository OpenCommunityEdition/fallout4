#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <cstddef>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fcbf40
// hkbGetWorldFromModelModifier::createInternalState   hkbgetworldfrommodelmodifierinternalstate.cpp:16
namespace f4m_141fcbf50 {
// src: PC_PDB_2019 0x141fcbf50 hkbGetWorldFromModelModifierInternalState allocation helper (heap blockAlloc + placement construct)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
class hkMemoryAllocator {
public:
  virtual void v0();
  virtual void* blockAlloc(int numBytes);
};
class hkbGetWorldFromModelModifierInternalState {
public:
  virtual ~hkbGetWorldFromModelModifierInternalState();
  unsigned int m_memSizeAndRefCount;
  hkbGetWorldFromModelModifierInternalState() : m_memSizeAndRefCount(0xffff0001) {}
};
hkbGetWorldFromModelModifierInternalState* hkbGetWorldFromModelModifier_createInternalState()
{
  char* tls = (char*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
  hkMemoryAllocator* heap = *(hkMemoryAllocator**)(tls + 0x58);
  void* p = heap->blockAlloc(0x30);
  hkbGetWorldFromModelModifierInternalState* r = 0;
  if (p) r = new (p) hkbGetWorldFromModelModifierInternalState();
  return r;
}
}   // namespace f4m_141fcbf50

// @f4 0x141fcbf90
// hkbGetWorldFromModelModifier::getInternalState   hkbgetworldfrommodelmodifierinternalstate.cpp:21
namespace f4m_141fcbfa0 {
class CopySource
{
public:
    uint8_t m_unk000[0x60];  // 0x000
    __m128  m_v060;          // 0x060
    __m128  m_v070;          // 0x070
};

class CopyTarget
{
public:
    uint8_t m_unk000[0x10];  // 0x000
    __m128  m_v010;          // 0x010
    __m128  m_v020;          // 0x020
};

void hkbGetWorldFromModelModifier_getInternalState(const CopySource* pSource, CopyTarget* pTarget)
{
    pTarget->m_v010 = pSource->m_v060;
    pTarget->m_v020 = pSource->m_v070;
}
}   // namespace f4m_141fcbfa0

// @f4 0x141fcbfb0
// hkbGetWorldFromModelModifier::setInternalState   hkbgetworldfrommodelmodifierinternalstate.cpp:29
namespace f4m_141fcbfc0 {
class hkVector4f {
public:
    hkVector4f& operator=(const hkVector4f& other)
    {
        m_quad = other.m_quad;
        return *this;
    }

    __m128 m_quad;
};

class hkQuaternionf {
public:
    hkVector4f m_vec;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject {
public:
    unsigned int m_memSizeAndRefCount; // +0x08
};

class hkbModifier : public hkReferencedObject {
public:
    uint8_t unk10[0x60 - 0x10];
};

class hkbGetWorldFromModelModifierInternalState : public hkReferencedObject {
public:
    hkVector4f m_translationOut; // +0x10
    hkQuaternionf m_rotationOut; // +0x20
};

class hkbGetWorldFromModelModifier : public hkbModifier {
public:
    virtual void setInternalState(const hkReferencedObject& internalStateIn);

    hkVector4f m_translationOut; // +0x60
    hkQuaternionf m_rotationOut; // +0x70
};

// Restores the modifier's outputs from a saved internal state object.
void hkbGetWorldFromModelModifier::setInternalState(const hkReferencedObject& internalStateIn)
// src: PC_PDB_2019 0x141fcbfc0
{
    const hkbGetWorldFromModelModifierInternalState& internalState =
        static_cast<const hkbGetWorldFromModelModifierInternalState&>(internalStateIn);
    m_translationOut = internalState.m_translationOut;
    m_rotationOut = internalState.m_rotationOut;
}
}   // namespace f4m_141fcbfc0

// @f4 0x141fcbfd0
// hkbGetWorldFromModelModifierInternalState::hkbGetWorldFromModelModifierInternalState   hkbgetworldfrommodelmodifierinternalstate.h:26
namespace f4m_141fcbfe0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142e54968[];

Object* hkbGetWorldFromModelModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e54968;
    return apArg1;
}
}   // namespace f4m_141fcbfe0

// @f4 0x141fcbff0
// hkbGetWorldFromModelModifierInternalState::operator new   hkbgetworldfrommodelmodifierinternalstate.h:24
namespace f4m_141fcc000 {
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

void hkbGetWorldFromModelModifierInternalState_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141fcc000
