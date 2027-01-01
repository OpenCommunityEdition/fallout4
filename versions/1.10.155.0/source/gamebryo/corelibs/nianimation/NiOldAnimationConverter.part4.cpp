#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "NiRefObject.h"

// @f4 0x141c30190
// NiOldAnimationConverter::RecurseScene   nioldanimationconverter.cpp:39
namespace f4m_141c301a0 {
struct Type { const char* name; Type* parent; };
extern Type NiAVObject_ms_RTTI, NiRollController_ms_RTTI, NiLookAtController_ms_RTTI, NiPathController_ms_RTTI;
struct Object;
struct Root { virtual void v0(); virtual void v1(); virtual Type* GetType(); virtual void v3(); virtual Object* GetNode(); };
struct Controller:Root { void* fields[7]; Controller* next; void NiOldAnimationConverter_ConvertRollController(); void NiOldAnimationConverter_ConvertLookAtController(); void NiOldAnimationConverter_ConvertPathController(); };
struct Object:Root { void* p8; void* p10; Controller* controller; void* fields[33]; Object** children; unsigned short capacity,end,count,grow; };
inline bool IsKind(Root* object,Type* wanted) { Type* type=object->GetType(); while(type) { if(type==wanted)return true; type=type->parent; } return false; }
struct Context { void NiOldAnimationConverter_RecurseScene(Object* object); };
void Context::NiOldAnimationConverter_RecurseScene(Object* object) {
 if(object && IsKind(object,&NiAVObject_ms_RTTI)) {
  Controller* controller=object->controller;
  while(controller) {
   Controller* next=controller->next;
   if(IsKind(controller,&NiRollController_ms_RTTI))controller->NiOldAnimationConverter_ConvertRollController();
   else if(IsKind(controller,&NiLookAtController_ms_RTTI))controller->NiOldAnimationConverter_ConvertLookAtController();
   else if(IsKind(controller,&NiPathController_ms_RTTI))controller->NiOldAnimationConverter_ConvertPathController();
   controller=next;
  }
  if(object->GetNode())for(unsigned i=0;i<object->end;++i)NiOldAnimationConverter_RecurseScene(object->children[i]);
 }
}
}   // namespace f4m_141c301a0

// @f4 0x141c30b50
// NiOldAnimationConverter::SynchronizeTimeControllers   nioldanimationconverter.cpp:265
namespace f4m_141c30b60 {
class Ctl424
{
  public:
    enum AnimType
    {
        APP_TIME,
        APP_INIT
    };
    enum CycleType
    {
        LOOP,
        REVERSE,
        CLAMP
    };

    void SetField(unsigned short uVal, unsigned short uMask, unsigned short uPos)
    {
        m_uiObjectFlags = (m_uiObjectFlags & ~uMask) | (uVal << uPos);
    }
    unsigned short GetField(unsigned short uMask, unsigned short uPos) const
    {
        return (m_uiObjectFlags & uMask) >> uPos;
    }
    void SetBit(bool bVal, unsigned short uMask)
    {
        if (bVal)
            m_uiObjectFlags |= uMask;
        else
            m_uiObjectFlags &= ~uMask;
    }
    bool GetBit(unsigned short uMask) const
    {
        return (m_uiObjectFlags & uMask) != 0;
    }

    AnimType GetAnimType() const
    {
        return (AnimType)GetField(1, 0);
    }
    void SetAnimType(AnimType eType)
    {
        SetField((unsigned short)eType, 1, 0);
        SetActive(eType == APP_TIME);
    }
    CycleType GetCycleType() const
    {
        return (CycleType)GetField(6, 1);
    }
    void SetCycleType(CycleType eType)
    {
        SetField((unsigned short)eType, 6, 1);
    }
    bool GetActive() const
    {
        return GetBit(8);
    }
    void SetActive(bool b)
    {
        SetBit(b, 8);
    }
    bool GetPlayBackwards() const
    {
        return GetBit(0x10);
    }
    void SetPlayBackwards(bool b)
    {
        SetBit(b, 0x10);
    }

    void* field00;void* field08;
    unsigned short m_uiObjectFlags;
    unsigned short field12;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
};

// Copies animation type, cycle type, playback direction, frequency, key times and active flag from pkSrc to pkDest.
// @fnv 0x00a424e0
void __cdecl NiOldAnimationConverter_SynchronizeTimeControllers(Ctl424* pkSrc, Ctl424* pkDest)
{
    pkDest->SetAnimType(pkSrc->GetAnimType());
    pkDest->SetCycleType(pkSrc->GetCycleType());
    pkDest->SetPlayBackwards(pkSrc->GetPlayBackwards());
    pkDest->m_fFrequency = pkSrc->m_fFrequency;
    pkDest->m_fLoKeyTime = pkSrc->m_fLoKeyTime;
    pkDest->m_fHiKeyTime = pkSrc->m_fHiKeyTime;
    pkDest->SetActive(pkSrc->GetActive());
}
}   // namespace f4m_141c30b60
