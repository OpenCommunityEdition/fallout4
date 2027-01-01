#include "f4_common.h"
#include "hkbContext.h"
#include <new>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "havok_base.h"

// @f4 0x141fd3460
// hkbMoveCharacterModifier::createInternalState   hkbmovecharactermodifierinternalstate.cpp:16
namespace f4m_141fd3470 {
// src: PC_PDB_2019 0x141fd3470 hkbMoveCharacterModifierInternalState allocation helper (heap blockAlloc + placement construct)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
class hkMemoryAllocator {
public:
  virtual void v0();
  virtual void* blockAlloc(int numBytes);
};
class hkbMoveCharacterModifierInternalState {
public:
  virtual ~hkbMoveCharacterModifierInternalState();
  unsigned int m_memSizeAndRefCount;
  hkbMoveCharacterModifierInternalState() : m_memSizeAndRefCount(0xffff0001) {}
};
hkbMoveCharacterModifierInternalState* hkbMoveCharacterModifier_createInternalState()
{
  char* tls = (char*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
  hkMemoryAllocator* heap = *(hkMemoryAllocator**)(tls + 0x58);
  void* p = heap->blockAlloc(0x18);
  hkbMoveCharacterModifierInternalState* r = 0;
  if (p) r = new (p) hkbMoveCharacterModifierInternalState();
  return r;
}
}   // namespace f4m_141fd3470

// @f4 0x141fd34b0
// hkbMoveCharacterModifier::getInternalState   hkbmovecharactermodifierinternalstate.cpp:21
namespace f4m_141fd34c0 {
struct Source_141fd34c0 { unsigned __int64 prefix[14]; unsigned int value; };
struct Destination_141fd34c0 { unsigned __int64 prefix[2]; unsigned int value; };
void hkbMoveCharacterModifier_getInternalState(const Source_141fd34c0* source, Destination_141fd34c0* destination) { destination->value = source->value; }
}   // namespace f4m_141fd34c0

// @f4 0x141fd34c0
// hkbMoveCharacterModifier::setInternalState   hkbmovecharactermodifierinternalstate.cpp:28
namespace f4m_141fd34d0 {
class hkReferencedObject { public: unsigned __int64 baseData[2]; };
class hkbMoveCharacterModifierInternalState : public hkReferencedObject { public: unsigned int movementState; };
class hkbMoveCharacterModifier { public: unsigned __int64 prefix[13]; unsigned int movementState; virtual void setInternalState(const hkReferencedObject& internalStateIn); };
// src: PC_PDB_2019 0x141fd34d0
void hkbMoveCharacterModifier::setInternalState(const hkReferencedObject& internalStateIn) {
 movementState = static_cast<const hkbMoveCharacterModifierInternalState&>(internalStateIn).movementState;
}
}   // namespace f4m_141fd34d0
