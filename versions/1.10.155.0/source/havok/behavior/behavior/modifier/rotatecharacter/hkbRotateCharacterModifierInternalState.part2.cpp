#include "f4_common.h"
#include "hkbContext.h"
#include <new>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "havok_base.h"

// @f4 0x141fd3590
// hkbRotateCharacterModifier::createInternalState   hkbrotatecharactermodifierinternalstate.cpp:16
namespace f4m_141fd35a0 {
// src: PC_PDB_2019 0x141fd35a0 hkbRotateCharacterModifierInternalState allocation helper (heap blockAlloc + placement construct)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
class hkMemoryAllocator {
public:
  virtual void v0();
  virtual void* blockAlloc(int numBytes);
};
class hkbRotateCharacterModifierInternalState {
public:
  virtual ~hkbRotateCharacterModifierInternalState();
  unsigned int m_memSizeAndRefCount;
  hkbRotateCharacterModifierInternalState() : m_memSizeAndRefCount(0xffff0001) {}
};
hkbRotateCharacterModifierInternalState* hkbRotateCharacterModifier_createInternalState()
{
  char* tls = (char*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
  hkMemoryAllocator* heap = *(hkMemoryAllocator**)(tls + 0x58);
  void* p = heap->blockAlloc(0x18);
  hkbRotateCharacterModifierInternalState* r = 0;
  if (p) r = new (p) hkbRotateCharacterModifierInternalState();
  return r;
}
}   // namespace f4m_141fd35a0

// @f4 0x141fd35e0
// hkbRotateCharacterModifier::getInternalState   hkbrotatecharactermodifierinternalstate.cpp:21
namespace f4m_141fd35f0 {
struct hkbRotateCharacterModifier {
    uint8_t pad_00[0x70];
    uint32_t field_70;
};

struct RotateCharacterState {
    uint8_t pad_00[0x10];
    uint32_t field_10;
};

void hkbRotateCharacterModifier_getInternalState(const hkbRotateCharacterModifier* self, RotateCharacterState* out) {
    out->field_10 = self->field_70;
}
}   // namespace f4m_141fd35f0

// @f4 0x141fd35f0
// hkbRotateCharacterModifier::setInternalState   hkbrotatecharactermodifierinternalstate.cpp:28
namespace f4m_141fd3600 {
// src: PC_PDB_2019 0x141fd3600

class hkReferencedObject
{
public:
    void* vfptr;
    unsigned int m_memSizeAndRefCount;
    unsigned int unk0C;
};

class hkbRotateCharacterModifierInternalState : public hkReferencedObject
{
public:
    float m_angle;
};

class hkbRotateCharacterModifier
{
public:
    virtual void setInternalState(hkReferencedObject const& internalStateIn);

    unsigned __int64 unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    unsigned __int64 unk40, unk48, unk50, unk58, unk60, unk68;
    float m_angle;
};

void hkbRotateCharacterModifier::setInternalState(hkReferencedObject const& internalStateIn)
{
    hkbRotateCharacterModifierInternalState const& state =
        static_cast<hkbRotateCharacterModifierInternalState const&>(internalStateIn);
    m_angle = state.m_angle;
}
}   // namespace f4m_141fd3600
