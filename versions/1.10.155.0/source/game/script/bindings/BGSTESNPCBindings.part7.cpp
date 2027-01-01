#include "f4_common.h"
#include "TESForm.h"
#include "BSScript_IVirtualMachine.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new>
#include <utility>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <cstdint>

// @f4 0x1413f4140
// GameScript::`anonymous namespace'::mem_ActorBase_GetUniqueActor   bgstesnpcbindings.cpp:44
namespace f4m_1413f4150 {
extern uint8_t DAT_142da59f0;
uint32_t TESNPC_GetUniqueActor(void *object);
void GameScript_LogFormError(void *object, void *data, void *first, uint32_t second,
                   int mode);

uint32_t GameScript_mem_ActorBase_GetUniqueActor(void *first, uint32_t second, void *third) {
  uint32_t flags =
      *reinterpret_cast<uint32_t *>(static_cast<char *>(third) + 0x70);
  bool enabled = static_cast<bool>((flags >> 5) & 1);
  if (enabled) {
    return TESNPC_GetUniqueActor(third);
  }
  GameScript_LogFormError(third, &DAT_142da59f0, first, second, 2);
  return 0;
}
}   // namespace f4m_1413f4150

// @f4 0x1413f4dc0
// `GameScript::BindTESNPCToScript'::`11'::mem_ActorBase_IsUnique::ActorBase_IsUnique   bgstesnpcbindings.cpp:103
namespace f4m_1413f4dd0 {
struct Record_1413f4dd0
{
    unsigned char unknown[0x70];
    unsigned value;
};

unsigned char f_11_mem_ActorBase_IsUnique_ActorBase_IsUnique(void*, void*, const Record_1413f4dd0* self)
{
    return (self->value & 0x20u) != 0;
}
}   // namespace f4m_1413f4dd0

// @f4 0x1413f4dd0
// `GameScript::BindTESNPCToScript'::`12'::mem_ActorBase_SetEssential::ActorBase_SetEssential   bgstesnpcbindings.cpp:104
namespace f4m_1413f4de0 {
// Updates the mask in the object's flags word.  src: reasoned name
extern "C" void TESActorBaseData_SetFlagBit(void* aObject, unsigned int aMask,
                              unsigned char aValue, bool aFlag);

// Sets or clears the two option bits on the object's flags word.
// src: reasoned name
void f_12_mem_ActorBase_SetEssential_ActorBase_SetEssential(void* aUnused, void* aUnused2, char* aObject, unsigned char aFlag)
{
    void* flags = aObject + 0x68;

    if (aFlag)
        TESActorBaseData_SetFlagBit(flags, 0x800, 0, true);

    return TESActorBaseData_SetFlagBit(flags, 2, aFlag, true);
}
}   // namespace f4m_1413f4de0

// @f4 0x1413f4e20
// `GameScript::BindTESNPCToScript'::`13'::mem_ActorBase_SetInvulnerable::ActorBase_SetInvulnerable   bgstesnpcbindings.cpp:105
namespace f4m_1413f4e30 {
namespace BSScript { class IVirtualMachine; }
class TESBoundAnimObject : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60;
};

class TESActorBaseData : public BaseFormComponent
{
public:
    virtual void CopyFromTemplateForms();   // slot 7
    virtual bool GetIsGhost() const;        // slot 8
    virtual bool GetInvulnerable() const;   // slot 9
    void SetFlag(unsigned int auiFlag, bool abSet, bool abMarkChanged);
    void SetInvulnerable(bool abInvulnerable) { SetFlag(0x80000000, abInvulnerable, true); }

    unsigned int uiActorBaseFlags;   // 0x8
    short sUnk0C;                    // 0xc
    unsigned short usLevel;          // 0xe
};

class TESNPC : public TESBoundAnimObject, public TESActorBaseData
{
public:
};

namespace GameScript {

// src: STRING "SetInvulnerable" (native function of the script class ActorBase)
void mem_ActorBase_SetInvulnerable(BSScript::IVirtualMachine*, unsigned int, TESNPC* apBase, bool abInvulnerable)
{
    apBase->SetInvulnerable(abInvulnerable);
}

}
}   // namespace f4m_1413f4e30

// @f4 0x1413f4e40
// `GameScript::BindTESNPCToScript'::`14'::mem_ActorBase_SetProtected::ActorBase_SetProtected   bgstesnpcbindings.cpp:106
namespace f4m_1413f4e50 {
// The flag update.  src: traced callee
extern "C" void TESActorBaseData_SetFlagBit(void* sub, uint32_t mask, bool value, bool force);

// The owner.  src: reasoned name
struct Self {
    uint8_t m_pad000[0x68];
    uint8_t m_sub68;   // +0x68
};

// Updates the sub-object flags, twice when forced.  src: reasoned name
void f_14_mem_ActorBase_SetProtected_ActorBase_SetProtected(void* a1, void* a2, Self* self, bool force)
{
    void* sub = &self->m_sub68;

    if (force)
        TESActorBaseData_SetFlagBit(sub, 2, false, true);

    TESActorBaseData_SetFlagBit(sub, 0x800, force, true);
}
}   // namespace f4m_1413f4e50
