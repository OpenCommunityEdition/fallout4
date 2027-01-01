#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "TESForm.h"
#include "BSExtraData.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <pshpack1.h>
#include <poppack.h>
#include <float.h>
#include <stddef.h>
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSSimpleList.h"
#include <cstdint>
#include <xmmintrin.h>
#include <atomic>
#include <math.h>
#include "NiObject.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <stdlib.h>
#include "BSScrapArray.h"
#include "ActorValueOwner.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include <new>
#include "BSIntrusiveRefCounted.h"
#include "BSPointerHandle.h"
#include "BaseFormComponent.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include <utility>
#include <stdarg.h>
#include <stdio.h>

// @f4 0x1403ee080
// TESObjectREFR::MoveToEditorLocation   tesobjectrefr.cpp:2393
namespace f4m_1403ee090 {
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;

class TESForm {
public:
  virtual void FormMethod0();
  virtual void FormMethod1();
  virtual void FormMethod2();
  virtual void FormMethod3();
  virtual void FormMethod4();
  virtual void FormMethod5();
  virtual void FormMethod6();
  virtual void FormMethod7();
  virtual void FormMethod8();
  virtual void FormMethod9();
  virtual void FormMethod10();
  virtual void FormMethod11();
  virtual void FormMethod12();
  virtual void FormMethod13();
  virtual void FormMethod14();
  virtual void FormMethod15();
  virtual void FormMethod16();
  virtual void FormMethod17();
  virtual void FormMethod18();
  virtual void FormMethod19();
  virtual void FormMethod20();
  virtual void FormMethod21();
  virtual void FormMethod22();
  virtual void FormMethod23();
  virtual void FormMethod24();
  virtual void FormMethod25();
  virtual void FormMethod26();
  virtual void FormMethod27();
  virtual void FormMethod28();
  virtual void FormMethod29();
  virtual void FormMethod30();
  virtual void FormMethod31();
  virtual void FormMethod32();
  virtual void FormMethod33();
  virtual void FormMethod34();
  virtual void FormMethod35();
  virtual void FormMethod36();
  virtual void FormMethod37();
  virtual void FormMethod38();
  virtual void FormMethod39();
  virtual void FormMethod40();
  virtual void FormMethod41();
  virtual void FormMethod42();
  virtual void FormMethod43();
  virtual void FormMethod44();
  virtual void FormMethod45();
  virtual void FormMethod46();
  virtual void FormMethod47();
  virtual void FormMethod48();
  virtual void FormMethod49();
  virtual void FormMethod50();
  virtual void FormMethod51();
  virtual void FormMethod52();
  virtual void FormMethod53();
  virtual void FormMethod54();
  virtual void FormMethod55();
  virtual void FormMethod56();
  virtual void FormMethod57();
  virtual void FormMethod58();
  virtual void FormMethod59();
  virtual void FormMethod60();
  virtual void FormMethod61();
  virtual void FormMethod62();
  virtual void FormMethod63();
  virtual void FormMethod64();
  virtual void FormMethod65();
  virtual void FormMethod66();
  virtual void FormMethod67();
  virtual void FormMethod68();
  virtual void FormMethod69();
  virtual void FormMethod70();
  virtual void FormMethod71();
  virtual void FormMethod72();
  virtual void FormMethod73();
  char data[0x10 - 0x8];
  unsigned uiFormFlags;
  unsigned uiFormID;
  unsigned short usInGameFormFlags;
  unsigned char cFormType;
  bool GetFormFlag(unsigned bit) const { return (uiFormFlags >> bit) & 1; }
};

class TESWorldSpace : public TESForm {
public:
  TESObjectCELL *GetCellFromWorldCoord(const NiPoint3 &aCoord) const;
  void RemoveFromSky(TESObjectREFR *apRef);
};

class TESObjectCELL : public TESForm {
public:
  char data2[0x40 - 0x20];
  unsigned char cCellFlags;
  bool IsInterior() const { return (cCellFlags & 1) != 0; }
};

class Actor;
class TESObjectREFR : public TESForm {
public:
  virtual void RefMethod74();
  virtual void RefMethod75();
  virtual void RefMethod76();
  virtual bool GetEditorLocation(NiPoint3 &arLocation, NiPoint3 &arAngle, TESForm *&arpLocationForm, TESForm *apIgnore);
  virtual void RefMethod78();
  virtual void RefMethod79();
  virtual void Update3DPosition(bool abWarp);
  char referenceData[0xb8 - 0x20];
  TESObjectCELL *pParentCell;
  TESWorldSpace *GetWorldspace();
  void SetLocationOnReference(const NiPoint3 &arPoint);
  void SetAngleOnReference(const NiPoint3 &arPoint);
  static void MoveRefToNewSpace(TESObjectREFR *apRef, TESObjectCELL *apInterior,
                                TESWorldSpace *apWorld);
  bool MoveToEditorLocation(TESForm *apLocationForm, bool abAllowUnloadedMove);
};

class Actor : public TESObjectREFR {};
inline Actor *AsActor(TESForm *apForm) {
  return apForm->cFormType == 0x41 ? static_cast<Actor *>(apForm) : 0;
}

class TES {
public:
  bool IsCellLoaded(TESObjectCELL *apCell, bool abIgnorebuffered);
};
extern TES *tes_f;

extern bool GetLocationCellOrWorld(TESForm *apLocation, TESObjectCELL *&arpCell,
                                   TESWorldSpace *&arpWorld);

// src: PC_PDB_2019 0x1403ee090
bool TESObjectREFR::MoveToEditorLocation(TESForm *apLocationForm,
                                         bool abAllowUnloadedMove) {
  NiPoint3 editorLoc;
  NiPoint3 editorAngle;
  TESForm *peditorLocationForm = 0;
  if (GetEditorLocation(editorLoc, editorAngle, peditorLocationForm,
                        apLocationForm)) {
    TESObjectCELL *pcell = 0;
    TESWorldSpace *pworld = 0;
    GetLocationCellOrWorld(peditorLocationForm, pcell, pworld);
    if (pworld)
      pcell = pworld->GetCellFromWorldCoord(editorLoc);
    if (abAllowUnloadedMove || GetFormFlag(10) ||
        (pcell && tes_f->IsCellLoaded(pcell, false))) {
      SetLocationOnReference(editorLoc);
      SetAngleOnReference(editorAngle);
      if (pParentCell ? pParentCell->GetFormFlag(13) : false) {
        Actor *pActor = AsActor(this);
        if (pActor) {
          TESWorldSpace *pCurrentWorld = GetWorldspace();
          if (pCurrentWorld)
            pCurrentWorld->RemoveFromSky(this);
        }
      }
      if (pcell && pcell->IsInterior())
        MoveRefToNewSpace(this, pcell, 0);
      else
        MoveRefToNewSpace(this, 0, pworld);
      Update3DPosition(true);
      return true;
    }
  }
  return false;
}
}   // namespace f4m_1403ee090

// @f4 0x1403f6cd0
// TESObjectREFR::GetLookAtNode   tesobjectrefr.cpp:16614
namespace f4m_1403f6ce0 {
extern "C" void* FixedStrings_strLookAtNode;
extern "C" void BSUtilities_GetObjectByName(void* self, void* name, uint8_t flag, uint8_t flag2);

extern "C" void TESObjectREFR_GetLookAtNode(void* self)
{
    void* result = reinterpret_cast<void*(*)(void*)>((*reinterpret_cast<void***>(self))[0x460 / 8])(self);
    if (result != nullptr) {
        BSUtilities_GetObjectByName(result, &FixedStrings_strLookAtNode, 1, 1);
    }
}
}   // namespace f4m_1403f6ce0

// @f4 0x1403f8c30
// TESObjectREFR::SetLightState   tesobjectrefr.cpp:9842
namespace f4m_1403f8c40 {
struct NiAVObject;
struct BSFadeNode;

// Scene-graph object; vtable slot 6 is IsFadeNode, slot 45 is SetAppCulled.
struct NiAVObject
{
    virtual void unknownVirtual00() {}
    virtual void unknownVirtual01() {}
    virtual void unknownVirtual02() {}
    virtual void unknownVirtual03() {}
    virtual void unknownVirtual04() {}
    virtual void unknownVirtual05() {}
    virtual BSFadeNode* IsFadeNode() { return nullptr; }   // src: PDB 1.10.155
    virtual void unknownVirtual07() {}
    virtual void unknownVirtual08() {}
    virtual void unknownVirtual09() {}
    virtual void unknownVirtual10() {}
    virtual void unknownVirtual11() {}
    virtual void unknownVirtual12() {}
    virtual void unknownVirtual13() {}
    virtual void unknownVirtual14() {}
    virtual void unknownVirtual15() {}
    virtual void unknownVirtual16() {}
    virtual void unknownVirtual17() {}
    virtual void unknownVirtual18() {}
    virtual void unknownVirtual19() {}
    virtual void unknownVirtual20() {}
    virtual void unknownVirtual21() {}
    virtual void unknownVirtual22() {}
    virtual void unknownVirtual23() {}
    virtual void unknownVirtual24() {}
    virtual void unknownVirtual25() {}
    virtual void unknownVirtual26() {}
    virtual void unknownVirtual27() {}
    virtual void unknownVirtual28() {}
    virtual void unknownVirtual29() {}
    virtual void unknownVirtual30() {}
    virtual void unknownVirtual31() {}
    virtual void unknownVirtual32() {}
    virtual void unknownVirtual33() {}
    virtual void unknownVirtual34() {}
    virtual void unknownVirtual35() {}
    virtual void unknownVirtual36() {}
    virtual void unknownVirtual37() {}
    virtual void unknownVirtual38() {}
    virtual void unknownVirtual39() {}
    virtual void unknownVirtual40() {}
    virtual void unknownVirtual41() {}
    virtual void unknownVirtual42() {}
    virtual void unknownVirtual43() {}
    virtual void unknownVirtual44() {}
    virtual void SetAppCulled(bool) {}                      // src: PDB 1.10.155

    char reserved[0x100];
    struct FlagsBlock
    {
        unsigned __int64 Flags;
    } m_uFlags;                                             // src: PDB 1.10.155
};

struct BSFadeNode : NiAVObject
{
};

struct TESObjectREFR
{
    void SetLightState(NiAVObject* apObj, bool abStateOn);   // src: PDB 1.10.155
};

extern "C" NiAVObject* BSUtilities_GetObjectByName(NiAVObject* object, const char* name, bool traverse, bool search);
extern "C" void BSFadeNode_UpdateGeomArray(BSFadeNode* node, int updateFlags);

extern const char FixedStrings_strLightOff[];   // "LightOff"
extern const char FixedStrings_strLightOn[];   // "LightOn"

void TESObjectREFR::SetLightState(NiAVObject* apObj, bool abStateOn)
{
    if (apObj == nullptr)
        return;

    if (NiAVObject* lightOff = BSUtilities_GetObjectByName(apObj, FixedStrings_strLightOff, true, true))
        lightOff->SetAppCulled(abStateOn);

    if (NiAVObject* lightOn = BSUtilities_GetObjectByName(apObj, FixedStrings_strLightOn, true, true))
        lightOn->SetAppCulled(!abStateOn);

    if (((unsigned char)(apObj->m_uFlags.Flags >> 14) & 1) != 0)
    {
        if (BSFadeNode* fadeNode = apObj->IsFadeNode())
            BSFadeNode_UpdateGeomArray(fadeNode, -1);
    }
}
}   // namespace f4m_1403f8c40
