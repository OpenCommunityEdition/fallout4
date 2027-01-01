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

// @f4 0x1413f4d60
// `GameScript::BindTESNPCToScript'::`6'::mem_ActorBase_GetLevelExact::ActorBase_GetLevelExact   bgstesnpcbindings.cpp:97
namespace f4m_1413f4d70 {
struct Record_1413f4d70
{
    unsigned char unknown[0x76];
    unsigned short value;
};

unsigned short f_6_mem_ActorBase_GetLevelExact_ActorBase_GetLevelExact(void*, void*, const Record_1413f4d70* self)
{
    return self->value;
}
}   // namespace f4m_1413f4d70

// @f4 0x1413f4d70
// `GameScript::BindTESNPCToScript'::`7'::mem_ActorBase_GetSex::ActorBase_GetSex   bgstesnpcbindings.cpp:98
namespace f4m_1413f4d80 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void TESActorBase_GetSex(void*, void*, void*);

void f_7_mem_ActorBase_GetSex_ActorBase_GetSex(void* apArg1, void* apArg2, void* apArg3)
{
    TESActorBase_GetSex(apArg3, apArg2, apArg3);
}
}   // namespace f4m_1413f4d80

// @f4 0x1413f4d80
// `GameScript::BindTESNPCToScript'::`8'::mem_ActorBase_IsEssential::ActorBase_IsEssential   bgstesnpcbindings.cpp:100
namespace f4m_1413f4d90 {
namespace BSScript { class IVirtualMachine; }
class TESBoundAnimObject : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60;
};

enum { ACTOR_BASE_ESSENTIAL = 0x2 };

class TESActorBaseData : public BaseFormComponent
{
public:
    virtual void CopyFromTemplateForms();   // slot 7
    virtual bool GetIsGhost() const;        // slot 8
    virtual bool GetInvulnerable() const;   // slot 9
    void SetFlag(unsigned int auiFlag, bool abSet, bool abMarkChanged);

    unsigned int uiActorBaseFlags;   // 0x8
    short sUnk0C;                    // 0xc
    unsigned short usLevel;          // 0xe
};

class TESNPC : public TESBoundAnimObject, public TESActorBaseData
{
public:
};

namespace GameScript {

// src: STRING "IsEssential" (native function of the script class ActorBase)
bool mem_ActorBase_IsEssential(BSScript::IVirtualMachine*, unsigned int, TESNPC* apBase)
{
    return (apBase->uiActorBaseFlags & ACTOR_BASE_ESSENTIAL) ? true : false;
}

}
}   // namespace f4m_1413f4d90

// @f4 0x1413f4d90
// `GameScript::BindTESNPCToScript'::`9'::mem_ActorBase_IsInvulnerable::ActorBase_IsInvulnerable   bgstesnpcbindings.cpp:101
namespace f4m_1413f4da0 {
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

    unsigned int uiActorBaseFlags;   // 0x8
    short sUnk0C;                    // 0xc
    unsigned short usLevel;          // 0xe
};

class TESNPC : public TESBoundAnimObject, public TESActorBaseData
{
public:
};

namespace GameScript {

// src: STRING "IsInvulnerable" (native function of the script class ActorBase)
bool mem_ActorBase_IsInvulnerable(BSScript::IVirtualMachine*, unsigned int, TESNPC* apBase)
{
    return apBase->GetInvulnerable();
}

}
}   // namespace f4m_1413f4da0

// @f4 0x1413f4db0
// `GameScript::BindTESNPCToScript'::`10'::mem_ActorBase_IsProtected::ActorBase_IsProtected   bgstesnpcbindings.cpp:102
namespace f4m_1413f4dc0 {
struct Record_1413f4dc0
{
    unsigned char unknown[0x70];
    unsigned value;
};

unsigned char f_10_mem_ActorBase_IsProtected_ActorBase_IsProtected(void*, void*, const Record_1413f4dc0* self)
{
    return (self->value & 0x800u) != 0;
}
}   // namespace f4m_1413f4dc0
