#include "f4_common.h"
#include <stdint.h>
#include <math.h>
#include "BSTArray.h"
#include <memory>
#include <new>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140b346e0
// FlashHitIndicator::ProcessHUDMessage   hudflashobjects.cpp:39
namespace f4m_140b346f0 {
extern const void* HUDCRC32_HDT_SHOW_HIT_MARKER;

struct UIMessage
{
    const void* unk00;
    const void* unk08;
    const void* unk10;
    const void* type;
};

class FlashHitIndicator
{
public:
    void HUDComponentBase_EnableWidgetDisplay();
    void BSGFxDisplayObject_GotoAndPlay(const char* name);
    bool FlashHitIndicator_ProcessHUDMessage(const UIMessage* message);
};

// Starts the hit indicator animation when the matching message arrives.
bool FlashHitIndicator::FlashHitIndicator_ProcessHUDMessage(const UIMessage* message)
{
    if (message->type == HUDCRC32_HDT_SHOW_HIT_MARKER)
    {
        HUDComponentBase_EnableWidgetDisplay();
        BSGFxDisplayObject_GotoAndPlay("Start");
        return true;
    }
    return false;
}
}   // namespace f4m_140b346f0

// @f4 0x140b34720
// FlashHitIndicator::ShowHitIndicator   hudflashobjects.cpp:54
namespace f4m_140b34730 {
void HUDComponentBase_EnableWidgetDisplay(void*);
void BSGFxDisplayObject_GotoAndPlay(void*, const char*);

void FlashHitIndicator_ShowHitIndicator(void* apArg1)
{
    HUDComponentBase_EnableWidgetDisplay(apArg1);
    BSGFxDisplayObject_GotoAndPlay(apArg1, "Start");
}
}   // namespace f4m_140b34730

// @f4 0x140b34750
// FlashHitIndicator::onAnimationComplete   hudflashobjects.cpp:60
namespace f4m_140b34760 {
// Same code as 0x14019c020 (matched). Original name unknown.
void HUDComponentBase_DisableWidgetDisplay();

void FlashHitIndicator_onAnimationComplete(void)
{
    HUDComponentBase_DisableWidgetDisplay();
    return;
}
}   // namespace f4m_140b34760

// @f4 0x140b34760
// FlashStealth::FlashStealth   hudflashobjects.cpp:66
namespace f4m_140b34770 {
char* nsHUDModes_QStealthMeterModesA();
void HUDComponentBase_ctor(char*, char*, char*, char*);
void HUDComponentBase_DisableWidgetDisplay(char*);
extern char DAT_142d1d3b8[];
extern char DAT_142d1d408[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FlashStealth_ctor(char* arg0, char* arg1, char* arg2)
{
    char* result1 = nsHUDModes_QStealthMeterModesA();
    HUDComponentBase_ctor(arg0, arg1, arg2, result1);
    *reinterpret_cast<char**>(arg0) = DAT_142d1d3b8;
    *reinterpret_cast<char**>((arg0 + 0x50)) = DAT_142d1d408;
    HUDComponentBase_DisableWidgetDisplay(arg0);
    return arg0;
}
}   // namespace f4m_140b34770

// @f4 0x140b34900
// FlashLocationText::FlashLocationText   hudflashobjects.cpp:93
namespace f4m_140b34910 {
// addr: 0x140b34910
// src: public symbol name, PC_PDB_2019 0x140b34910
// FlashLocationText::FlashLocationText(arFlashObject, apMemberName)

struct HUDModeInitParams_140b34910;

class HUDComponentBase_140b34910
{
public:
    void HUDComponentBase_ctor(const void* arFlashObject, const char* apMemberName, const HUDModeInitParams_140b34910* arParams);

    void* vtable;
    char flashObject[0x48];
    void* sinkVtable;
    char pad58[0xa0];
};

struct ManualCountdownTimer_140b34910
{
    // Zeroes the countdown and the running flag in one block.
    void Clear() { memset(this, 0, offsetof(ManualCountdownTimer_140b34910, running) + sizeof(running)); }

    uint64_t remaining;
    bool running;
};

struct BSFixedString_140b34910
{
    void BSFixedString_ctor(); // default constructor

    void* data;
};

class FlashLocationText_140b34910 : public HUDComponentBase_140b34910
{
public:
    FlashLocationText_140b34910* FlashLocationText_ctor(const void* arFlashObject, const char* apMemberName);

    ManualCountdownTimer_140b34910 LocationTextDisplayTimer;
    BSFixedString_140b34910 MostRecentLocationText;
};

extern const HUDModeInitParams_140b34910* nsHUDModes_QLocationTextModesA();
extern void BSGFxObject_SetMemberString(void* object, const char* member, const char* value);
extern bool BSGFxDisplayObject_SetText(FlashLocationText_140b34910* self, const char* text);
extern void* DAT_142d1d428[];
extern void* DAT_142d1d478[];
extern const char DAT_142c50118[];
extern const char DAT_142d149b0[];
extern const char DAT_142c969bc[];

FlashLocationText_140b34910* FlashLocationText_140b34910::FlashLocationText_ctor(const void* arFlashObject, const char* apMemberName)
{
    HUDComponentBase_ctor(arFlashObject, apMemberName, nsHUDModes_QLocationTextModesA());
    vtable = DAT_142d1d428;
    sinkVtable = DAT_142d1d478;
    LocationTextDisplayTimer.Clear();
    MostRecentLocationText.BSFixedString_ctor();
    BSGFxObject_SetMemberString(flashObject, DAT_142d149b0, DAT_142c969bc);
    BSGFxDisplayObject_SetText(this, DAT_142c50118);
    return this;
}
}   // namespace f4m_140b34910

// @f4 0x140b34a30
// FlashLocationText::ShowLocationText   hudflashobjects.cpp:119
namespace f4m_140b34a40 {
uint64_t BSFixedString_op_shift_left(uint64_t);
uint64_t BSGFxDisplayObject_SetText(uint64_t, uint64_t);
uint64_t HUDComponentBase_EnableWidgetDisplay(uint64_t);

extern uint32_t DAT_14376be38;
extern float DAT_142c4b194;

uint32_t FlashLocationText_ShowLocationText(uint64_t arg1, uint64_t arg2)
{
    BSFixedString_op_shift_left((arg1 + 0x108));
    BSGFxDisplayObject_SetText(arg1, arg2);
    HUDComponentBase_EnableWidgetDisplay(arg1);
    const uint32_t value4 = DAT_14376be38;
    *reinterpret_cast<uint8_t*>(arg1 + 0x100) = 1;
    const float value6 = DAT_142c4b194;
    *reinterpret_cast<float*>(arg1 + 0xf8) = (static_cast<float>(static_cast<int64_t>(static_cast<uint64_t>(value4))) * value6);
    *reinterpret_cast<float*>(arg1 + 0xfc) = (static_cast<float>(static_cast<int64_t>(static_cast<uint64_t>(value4))) * value6);
    return value4;
}
}   // namespace f4m_140b34a40

// @f4 0x140b34aa0
// FlashVaultBoyCondition::FlashVaultBoyCondition   hudflashobjects.cpp:130
namespace f4m_140b34ab0 {
uint64_t nsHUDModes_QVaultBoyConditionImageModesA();
uint64_t HUDComponentBase_ctor(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSGFxObject_GetMember(uint64_t, uint64_t, uint64_t);
uint64_t BSGFxDisplayObject_ctor(uint64_t, uint64_t);
uint64_t BSTValueEventSink_ctor(uint64_t);
uint64_t Value_ObjectInterface_ObjectRelease(uint64_t, uint64_t, uint64_t);

extern unsigned char DAT_142d1d4c8[];
extern unsigned char DAT_142d1d518[];
extern unsigned char DAT_142d1d750[];

uint64_t FlashVaultBoyCondition_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint32_t value2;
        uint64_t value3;
    };
    LocalHelperState1 localState1;
    const uint64_t callResult1 = nsHUDModes_QVaultBoyConditionImageModesA();
    HUDComponentBase_ctor(arg1, arg2, arg3, callResult1);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d1d4c8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = reinterpret_cast<uintptr_t>(DAT_142d1d518);
    const uint64_t callResult3 = BSGFxObject_GetMember(arg1 + 0x8, reinterpret_cast<uintptr_t>(&localState1), reinterpret_cast<uintptr_t>(DAT_142d1d750));
    BSGFxDisplayObject_ctor(arg1 + 0xf8, callResult3);
    const uint32_t value7 = localState1.value2;
    if ((static_cast<uint8_t>((value7 >> 6)) & 1) == 0) {
        const uint64_t callResult5 = BSTValueEventSink_ctor(arg1 + 0x148);
        return arg1;
    }
    const uint64_t value8 = localState1.value3;
    const uint64_t value9 = localState1.value1;
    const uint64_t callResult5 = Value_ObjectInterface_ObjectRelease(value9, reinterpret_cast<uintptr_t>(&localState1), value8);
    BSTValueEventSink_ctor(arg1 + 0x148);
    return arg1;
}
}   // namespace f4m_140b34ab0

// @f4 0x140b34fa0
// FlashExplosiveIndicators::ProcessActiveExplosives   hudflashobjects.cpp:214
namespace f4m_140b34fb0 {
// addr: 0x140b34fb0
// src: PC_PDB_2019 0x140b34fb0
// src: public symbol name, PC_PDB_2019 0x140b34fb0
extern const float DAT_142c4cd98;
extern float RAD_TO_DEG_f;
class BSGFxDisplayObject;
class BSGFxDisplayObjectScopedUpdate_140b34fb0 {
public:
    BSGFxDisplayObjectScopedUpdate_140b34fb0(BSGFxDisplayObject& aObj) { BSGFxDisplayObjectScopedUpdate_ctor(aObj); }
    ~BSGFxDisplayObjectScopedUpdate_140b34fb0() { BSGFxDisplayObjectScopedUpdate_dtor(); }
    void SetVisible(bool abVisible) { BSGFxDisplayObjectScopedUpdate_SetVisible(abVisible); }
    void BSGFxDisplayObjectScopedUpdate_ctor(BSGFxDisplayObject& aObj) throw();
    void BSGFxDisplayObjectScopedUpdate_dtor() throw();
    void BSGFxDisplayObjectScopedUpdate_SetVisible(bool abVisible) throw();
    char pad[0x1d0];
};
enum ExplosiveIndicatorType_140b34fb0 { EIT_NONE };
struct HUDExplosiveIndicatorData_140b34fb0 { ExplosiveIndicatorType_140b34fb0 type; int pad; float time; };
struct HUDExplosiveIndicatorDataArray_140b34fb0 { HUDExplosiveIndicatorData_140b34fb0* data; uint32_t cap; uint32_t pad; uint32_t size; };
struct FlashExplosiveIndicators_140b34fb0 {
    struct SingleExplosiveIndicator_140b34fb0 {
        void FlashExplosiveIndicators_SingleExplosiveIndicator_OnExplosiveIndicatorActive(ExplosiveIndicatorType_140b34fb0 aeType, float afTime);
    };
    char pad[0xf8];
    SingleExplosiveIndicator_140b34fb0** indicators;
    uint32_t cap;
    uint32_t pad2;
    uint32_t count;
protected:
    void FlashExplosiveIndicators_ProcessActiveExplosives(const HUDExplosiveIndicatorDataArray_140b34fb0& arActiveExplosives);
};
void FlashExplosiveIndicators_140b34fb0::FlashExplosiveIndicators_ProcessActiveExplosives(const HUDExplosiveIndicatorDataArray_140b34fb0& arActiveExplosives) {
    uint32_t total = count;
    uint32_t n = arActiveExplosives.size;
    if (total < n) n = total;
    uint32_t i = 0;
    if (i < n && n >= 1) {
        float bias = DAT_142c4cd98;
        for (; i < n; i++) {
            const HUDExplosiveIndicatorData_140b34fb0& d = arActiveExplosives.data[i];
            indicators[i]->FlashExplosiveIndicators_SingleExplosiveIndicator_OnExplosiveIndicatorActive(d.type, RAD_TO_DEG_f * d.time - bias);
        }
    }
    for (uint32_t j = n; j < total; j++) {
        BSGFxDisplayObjectScopedUpdate_140b34fb0 u(*(BSGFxDisplayObject*)indicators[j]);
        u.SetVisible(false);
    }
}
}   // namespace f4m_140b34fb0

// @f4 0x140b35200
// FlashExplosiveIndicators::SingleExplosiveIndicator::OnExplosiveIndicatorActive   hudflashobjects.cpp:262
namespace f4m_140b35210 {
namespace Scaleform {
namespace GFx {
class Value {
public:
  void *pObjectInterface;
  unsigned Type;
  void *mValue;
  unsigned __int64 DataAux;
};
} // namespace GFx
} // namespace Scaleform

class BSGFxObject : public Scaleform::GFx::Value {
  char handler[24];
};
class BSGFxDisplayObject : public BSGFxObject {
  BSGFxDisplayObject *pParentDisplayObject;
  unsigned __int64 InitialState;

public:
  virtual ~BSGFxDisplayObject() throw();
};
class BSGFxDisplayObjectScopedUpdate {
  __declspec(align(16)) char displayInfo[464];

public:
  BSGFxDisplayObjectScopedUpdate(BSGFxDisplayObject &) throw();
  ~BSGFxDisplayObjectScopedUpdate() throw();
  void SetVisible(bool) throw();
  void SetAlpha(float) throw();
};
extern void BSGFxDisplayObjectScopedUpdate_SetX(BSGFxDisplayObjectScopedUpdate *self, float x) throw();
extern void BSGFxDisplayObjectScopedUpdate_SetY(BSGFxDisplayObjectScopedUpdate *self, float y) throw();
extern void BSGFxDisplayObjectScopedUpdate_SetRotation(BSGFxDisplayObjectScopedUpdate *self, float rotation) throw();

class BSGFxShaderFXTarget : public BSGFxDisplayObject {
public:
  virtual void Unk08() throw();
  char shaderState[96];
};

extern float DEG_TO_RAD;
extern float DAT_14377dd08;

enum ExplosiveIndicatorType { EIT_GRENADE, EIT_CAR, EIT_MINE };

class FlashExplosiveIndicators {
public:
  class SingleExplosiveIndicator : public BSGFxShaderFXTarget {
  public:
    BSGFxDisplayObject GrenadeIcon_mc;
    BSGFxDisplayObject CarIcon_mc;
    BSGFxDisplayObject MineIcon_mc;
    BSGFxDisplayObject Arrow_mc;
    void OnExplosiveIndicatorActive(ExplosiveIndicatorType aType, float afTheta);
  };
};

// src: PC_PDB_2019 0x140b35210
void FlashExplosiveIndicators::SingleExplosiveIndicator::OnExplosiveIndicatorActive(ExplosiveIndicatorType aType,
                                                                                    float afTheta) {
  BSGFxDisplayObjectScopedUpdate DisplayInfoUpdaterThis(*this);
  DisplayInfoUpdaterThis.SetVisible(true);
  DisplayInfoUpdaterThis.SetAlpha(100.0f);
  BSGFxDisplayObjectScopedUpdate DisplayInfoUpdaterGrenadeIcon(GrenadeIcon_mc);
  BSGFxDisplayObjectScopedUpdate DisplayInfoUpdaterMineIcon(MineIcon_mc);
  BSGFxDisplayObjectScopedUpdate DisplayInfoUpdaterCarIcon(CarIcon_mc);
  BSGFxDisplayObjectScopedUpdate *pActiveUpdater = 0;
  if (aType == EIT_GRENADE)
    pActiveUpdater = &DisplayInfoUpdaterGrenadeIcon;
  else if (aType == EIT_CAR)
    pActiveUpdater = &DisplayInfoUpdaterCarIcon;
  else if (aType == EIT_MINE)
    pActiveUpdater = &DisplayInfoUpdaterMineIcon;
  DisplayInfoUpdaterGrenadeIcon.SetAlpha(aType == EIT_GRENADE ? 100.0f : 0.0f);
  DisplayInfoUpdaterCarIcon.SetAlpha(aType == EIT_CAR ? 100.0f : 0.0f);
  DisplayInfoUpdaterMineIcon.SetAlpha(aType == EIT_MINE ? 100.0f : 0.0f);
  if (pActiveUpdater) {
    BSGFxDisplayObjectScopedUpdate_SetX(pActiveUpdater, -(sinf(DEG_TO_RAD * afTheta) * DAT_14377dd08));
    BSGFxDisplayObjectScopedUpdate_SetY(pActiveUpdater, cosf(DEG_TO_RAD * afTheta) * DAT_14377dd08);
  }
  BSGFxDisplayObjectScopedUpdate DisplayInfoUpdaterArrow(Arrow_mc);
  BSGFxDisplayObjectScopedUpdate_SetRotation(&DisplayInfoUpdaterArrow, afTheta + 90.0f);
}
}   // namespace f4m_140b35210

// @f4 0x140b353e0
// FlashExplosiveIndicators::SingleExplosiveIndicator::OnExplosiveIndicatorInactive   hudflashobjects.cpp:304
namespace f4m_140b353f0 {
extern "C" void BSGFxDisplayObjectScopedUpdate_ctor(void* obj, void* arg);
extern "C" void BSGFxDisplayObjectScopedUpdate_SetVisible(void* obj, uint32_t v);
extern "C" void BSGFxDisplayObjectScopedUpdate_dtor(void* obj);

void FlashExplosiveIndicators_SingleExplosiveIndicator_OnExplosiveIndicatorInactive(void* arg)
{
    uint8_t buffer[0x1d0];
    BSGFxDisplayObjectScopedUpdate_ctor(buffer, arg);
    BSGFxDisplayObjectScopedUpdate_SetVisible(buffer, 0);
    BSGFxDisplayObjectScopedUpdate_dtor(buffer);
}
}   // namespace f4m_140b353f0

// @f4 0x140b35780
// FlashDirectionalHitIndicators::ProcessActiveDirectionalHits   hudflashobjects.cpp:355
namespace f4m_140b35790 {
// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return ((T*)data)[index]; }
};

// src: PC_PDB_2019 (Scaleform display object wrapper, B0 bytes)
class BSGFxDisplayObject
{
public:
    char kValue[0xb0];
};

// src: PC_PDB_2019 (scoped display-object update, stack size from the frame)
class BSGFxDisplayObjectScopedUpdate
{
public:
    BSGFxDisplayObjectScopedUpdate(BSGFxDisplayObject& arObject) throw();
    ~BSGFxDisplayObjectScopedUpdate() throw();
    void SetVisible(bool abVisible) throw();
    void BSGFxDisplayObjectScopedUpdate_SetRotation(float afRotation) throw();   // rotation setter (shares its body with SetXScale)

    char kState[0x1d0];
};

// src: PC_PDB_2019 (HUDDirectionalHitIndicatorData, 0x18 bytes)
struct HUDDirectionalHitIndicatorData
{
    uint64_t uiTarget;   // 00
    float    fAngle;     // 08
    float    fTimer;     // 0C
    float    fAlpha;     // 10
    bool     bNewHit;    // 14
};

// src: PC_PDB_2019
class HUDDirectionalHitIndicatorDataArray
{
public:
    BSTArray<HUDDirectionalHitIndicatorData> ActiveDirectionalHitsA;
};

// GFx value of the indicator's flash clip (GotoAndPlay wrapper)
void BSGFxDisplayObject_GotoAndPlayI(void* apValue, uint32_t auiFrame) throw();

extern const float RAD_TO_DEG_f;   // RAD_TO_DEG
extern float frotateAdjust_f;        // frotateAdjust

// src: PC_PDB_2019 (HUDComponentBase at 0, 0x110 bytes)
class FlashDirectionalHitIndicators
{
public:
    class SingleDirectionalHitIndicator;

    void ProcessActiveDirectionalHits(const HUDDirectionalHitIndicatorDataArray& arActiveDirectionalHits);

    char HUDComponentBase_[0xf8];
    BSTArray<std::unique_ptr<SingleDirectionalHitIndicator> > DirectionalHitIndicatorsA;   // F8
};

// src: PC_PDB_2019 (a BSGFxDisplayObject; flash clip value at B0)
class FlashDirectionalHitIndicators::SingleDirectionalHitIndicator : public BSGFxDisplayObject
{
public:
    char  FlashClip[0x20];   // B0
};

// src: PC_PDB_2019 0x140b35790
void FlashDirectionalHitIndicators::ProcessActiveDirectionalHits(const HUDDirectionalHitIndicatorDataArray& arActiveDirectionalHits)
{
    uint32_t uiIndicators = DirectionalHitIndicatorsA.size;
    uint32_t uiActive = arActiveDirectionalHits.ActiveDirectionalHitsA.size;
    if (uiIndicators < uiActive) {
        uiActive = uiIndicators;
    }
    if (uiActive > 0) {
        for (uint32_t i = 0; i < uiActive; ++i) {
            float fRotation = arActiveDirectionalHits.ActiveDirectionalHitsA[i].fAngle * RAD_TO_DEG_f + frotateAdjust_f;
            SingleDirectionalHitIndicator* pIndicator = DirectionalHitIndicatorsA[i].get();
            bool bNewHit = arActiveDirectionalHits.ActiveDirectionalHitsA[i].bNewHit;
            BSGFxDisplayObjectScopedUpdate kUpdate(*pIndicator);
            kUpdate.SetVisible(true);
            kUpdate.BSGFxDisplayObjectScopedUpdate_SetRotation(fRotation);
            if (bNewHit) {
                BSGFxDisplayObject_GotoAndPlayI(pIndicator->FlashClip, 0);
            }
        }
    }
    for (uint32_t i = uiActive; i < uiIndicators; ++i) {
        BSGFxDisplayObjectScopedUpdate kUpdate(*DirectionalHitIndicatorsA[i]);
        kUpdate.SetVisible(false);
    }
}
}   // namespace f4m_140b35790

// @f4 0x140b358e0
// FlashDirectionalHitIndicators::SingleDirectionalHitIndicator::SingleDirectionalHitIndicator   hudflashobjects.cpp:382
namespace f4m_140b358f0 {
uint64_t BSGFxShaderFXTarget_ctor();
uint64_t BSGFxObject_GetMember(uint64_t, uint64_t, uint64_t);
uint64_t BSGFxDisplayObject_ctor(uint64_t, uint64_t);
uint64_t Value_ObjectInterface_ObjectRelease(uint64_t, uint64_t, uint64_t);

extern unsigned char DAT_142d1d5d0[];
extern unsigned char DAT_142d1d5e8[];
extern unsigned char DAT_142d1d7f0[];

uint64_t FlashDirectionalHitIndicators_SingleDirectionalHitIndicator_ctor(uint64_t arg1)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint32_t value2;
        uint64_t value3;
    };
    LocalHelperState1 localState1;
    BSGFxShaderFXTarget_ctor();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d1d5d0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = reinterpret_cast<uintptr_t>(DAT_142d1d5e8);
    const uint64_t callResult2 = BSGFxObject_GetMember(arg1 + 0x8, reinterpret_cast<uintptr_t>(&localState1), reinterpret_cast<uintptr_t>(DAT_142d1d7f0));
    BSGFxDisplayObject_ctor(arg1 + 0xb0, callResult2);
    const uint32_t value6 = localState1.value2;
    if ((static_cast<uint8_t>((value6 >> 6)) & 1) == 0) {
        return arg1;
    }
    const uint64_t value7 = localState1.value3;
    const uint64_t value8 = localState1.value1;
    Value_ObjectInterface_ObjectRelease(value8, reinterpret_cast<uintptr_t>(&localState1), value7);
    return arg1;
}
}   // namespace f4m_140b358f0

// @f4 0x140b35960
// FlashDirectionalHitIndicators::SingleDirectionalHitIndicator::OnDirectionalHitIndicatorActive   hudflashobjects.cpp:393
namespace f4m_140b35970 {
struct Localm1e8;
struct Object;

struct Localm1e8
{
	char pad00[0x1d0];
};

struct Memberb0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xb0];
	Memberb0_Object kb0;
};

void BSGFxDisplayObjectScopedUpdate_ctor(void*, Object*);
void BSGFxDisplayObjectScopedUpdate_SetVisible(void*, unsigned char);
void BSGFxDisplayObjectScopedUpdate_SetRotation(void*, float);
void BSGFxDisplayObject_GotoAndPlayI(void*, unsigned int);
void BSGFxDisplayObjectScopedUpdate_dtor(void*);

void FlashDirectionalHitIndicators_SingleDirectionalHitIndicator_OnDirectionalHitIndicatorActiv(Object* apThis, float afArg1, unsigned char auiArg2)
{
	Localm1e8 kLocalm1e8;
	BSGFxDisplayObjectScopedUpdate_ctor(&kLocalm1e8, apThis);
	BSGFxDisplayObjectScopedUpdate_SetVisible(&kLocalm1e8, 1);
	BSGFxDisplayObjectScopedUpdate_SetRotation(&kLocalm1e8, afArg1);
	if ((unsigned char)((unsigned char)auiArg2))
	{
	BSGFxDisplayObject_GotoAndPlayI(&apThis->kb0, 0);
	}
	BSGFxDisplayObjectScopedUpdate_dtor(&kLocalm1e8);
}
}   // namespace f4m_140b35970

// @f4 0x140b359e0
// FlashDirectionalHitIndicators::SingleDirectionalHitIndicator::OnDirectionalHitIndicatorInactive   hudflashobjects.cpp:408
namespace f4m_140b359f0 {
extern "C" void BSGFxDisplayObjectScopedUpdate_ctor(void* obj, void* arg);
extern "C" void BSGFxDisplayObjectScopedUpdate_SetVisible(void* obj, uint32_t v);
extern "C" void BSGFxDisplayObjectScopedUpdate_dtor(void* obj);

void FlashDirectionalHitIndicators_SingleDirectionalHitIndicator_OnDirectionalHitIndicatorInact(void* arg)
{
    uint8_t buffer[0x1d0];
    BSGFxDisplayObjectScopedUpdate_ctor(buffer, arg);
    BSGFxDisplayObjectScopedUpdate_SetVisible(buffer, 0);
    BSGFxDisplayObjectScopedUpdate_dtor(buffer);
}
}   // namespace f4m_140b359f0

// @f4 0x140b35a30
// <lambda_66738b21d5007d76dba0be2d66113772>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b35a40 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_66738b21_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b35a40

// @f4 0x140b35ab0
// <lambda_2fc8638cc2713bb6b9086ea5cdcdd6a2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b35ac0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_2fc8638c_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b35ac0

// @f4 0x140b35b40
// <lambda_ae37c29d2534fa87d7df2b080052fd72>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b35b50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ae37c29d_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140b35b50

// @f4 0x140b35b90
// <lambda_ae37c29d2534fa87d7df2b080052fd72>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b35ba0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ae37c29d(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140b35ba0

// @f4 0x140b35c10
// <lambda_0f50ef1f5de4dc15cd1a511c1fce30f2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b35c20 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_0f50ef1f_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b35c20

// @f4 0x140b35c30
// <lambda_0f50ef1f5de4dc15cd1a511c1fce30f2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b35c40 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_0f50ef1f(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b35c40

// @f4 0x140b35c60
// BSTArray<std::unique_ptr<BSGFxFunctionBase,std::default_delete<BSGFxFunctionBase> >,BSTArrayHeapAllocator>::Add<BSTFunction<FlashHitIndicator> *>   bstarray.inl:629
namespace f4m_140b35c70 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140b35c70

// @f4 0x140b35cc0
// BSTArray<BSGFxShaderFXTarget *,BSTArrayHeapAllocator>::Add<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator *>   bstarray.inl:629
namespace f4m_140b35cd0 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_140b35cd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_2(PointerArray_140b35cd0* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140b35cd0

// @f4 0x140b35d20
// BSTArray<std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator,std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator> >,BSTArrayHeapAllocator>::Add<Fl   bstarray.inl:629
namespace f4m_140b35d30 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_140b35d30 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_3(PointerArray_140b35d30* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140b35d30

// @f4 0x140b35d80
// BSTArray<BSGFxShaderFXTarget *,BSTArrayHeapAllocator>::Add<FlashExplosiveIndicators::SingleExplosiveIndicator *>   bstarray.inl:629
namespace f4m_140b35d90 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_140b35d90 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_4(PointerArray_140b35d90* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140b35d90

// @f4 0x140b35de0
// BSTArray<std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator,std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator> >,BSTArrayHeapAllocator>::Add<FlashExplosiveIndicato   bstarray.inl:629
namespace f4m_140b35df0 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_140b35df0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_5(PointerArray_140b35df0* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140b35df0

// @f4 0x140b35f00
// BSGFxDisplayObject::AddChild<BSTArray<std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator,std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator> >,BSTArrayHeapAllocator   bsgfxdisplayobject.h:72
namespace f4m_140b35f10 {
extern "C" char DAT_1438cc980[];          // cbuffer
extern "C" unsigned int DAT_1438cce00;    // initFence

// The engine memory manager.  src: reasoned
class MemoryManager
{
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apuiFence);

public:
    static MemoryManager* Get()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return (MemoryManager*)DAT_1438cc980;
    }

    void* Allocate(unsigned long long auiSize, unsigned int auiAlign, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);
};

// The display object a child is parented to.  src: PC_PDB_2019
class BSGFxDisplayObject
{
public:
    struct DisplayObjectInit
    {
        char m_kDisplayInfo[224];       // 0x00
        char m_kSymbolName[8];          // 0xe0
        char m_kInstanceName[8];        // 0xe8
        int m_iDepth;                   // 0xf0
        char m_pad0f8[0x10];            // 0xf8
        char m_kInitArgs[8];            // 0x108
    };
};

namespace FlashExplosiveIndicators
{
    // src: PC_PDB_2019
    class SingleExplosiveIndicator
    {
    public:
        SingleExplosiveIndicator(BSGFxDisplayObject& arParent,
                                 BSGFxDisplayObject::DisplayObjectInit const& arInit) throw();

        char m_pad[0x1f0];
    };
}

// The array of indicators.  src: PC_PDB_2019
struct IndicatorArray
{
    BSTArrayHeapAllocator m_kAllocator;   // 0x00
    BSTArrayBase m_kBase;                 // 0x10
};

// src: PC_PDB_2019 0x140b35f10
FlashExplosiveIndicators::SingleExplosiveIndicator&
BSGFxDisplayObject_AddChild(BSGFxDisplayObject* pThis, IndicatorArray& arArray,
              BSGFxDisplayObject::DisplayObjectInit const& arInit)
{
    FlashExplosiveIndicators::SingleExplosiveIndicator* pChild;
    void* pMemory = MemoryManager::Get()->Allocate(sizeof(FlashExplosiveIndicators::SingleExplosiveIndicator), 0, false);
    if (pMemory != NULL)
        pChild = new (pMemory) FlashExplosiveIndicators::SingleExplosiveIndicator(*pThis, arInit);
    else
        pChild = NULL;

    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(&arArray.m_kAllocator);
    const unsigned int uiIndex = arArray.m_kBase.AddUninitialized(kFunctor, arArray.m_kAllocator.capacity, 8);
    if (uiIndex != (unsigned int)-1)
    {
        FlashExplosiveIndicators::SingleExplosiveIndicator** ppSlot =
            (FlashExplosiveIndicators::SingleExplosiveIndicator**)arArray.m_kAllocator.data + uiIndex;
        if (ppSlot != NULL)
            *ppSlot = pChild;
    }

    FlashExplosiveIndicators::SingleExplosiveIndicator** ppData =
        (FlashExplosiveIndicators::SingleExplosiveIndicator**)arArray.m_kAllocator.data;
    return *ppData[arArray.m_kBase.size - 1];
}
}   // namespace f4m_140b35f10

// @f4 0x140b361b0
// BSTGlobalEvent::Notify<BSTValueRequestEvent<ConditionBoyEvent> >   bstglobalevent.h:86
namespace f4m_140b361c0 {
struct Manager140b361c0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140b361c0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140b361c0* DAT_145a64370;
extern Source140b361c0* DAT_1458cec18;
extern char DAT_145a64a90[];
Manager140b361c0* BSTGlobalEvent_EventSource_ctor(void* storage, void* source);
void BSTEventSource_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify(void* item)
{
    Manager140b361c0* manager = DAT_145a64370;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor(DAT_145a64a90, DAT_1458cec18->data);
        DAT_145a64370 = manager;
    }
    BSTEventSource_Notify(manager->items, item);
}
}   // namespace f4m_140b361c0

// @f4 0x140b36270
// BSTArray<std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator,std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator> >,BSTArrayHeapAllocator>::BSTArr   bstarray.inl:56
namespace f4m_140b36280 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_ctor(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_140b36280

// @f4 0x140b362d0
// BSTArray<std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator,std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator> >,BSTArrayHeapAllocator>::BSTArray<std::unique_ptr<F   bstarray.inl:56
namespace f4m_140b362e0 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry_140b362e0
{
    void* value;
};

// BSTArray<PointerEntry_140b362e0, BSTArrayHeapAllocator>
struct PointerEntryArray_140b362e0 : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray_140b362e0* BSTArray_ctor_2(PointerEntryArray_140b362e0* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry_140b362e0));
    return array;
}
}   // namespace f4m_140b362e0

// @f4 0x140b36360
// BSTFunction<FlashHitIndicator>::BSTFunction<FlashHitIndicator>   bsgfxfunctionhandler.h:88
namespace f4m_140b36370 {
extern uint8_t DAT_142d1d718[];
void BSGFxFunctionBase_ctor(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t *
BSTFunction_ctor(uint64_t *argument1,int64_t argument2,uint64_t *argument3,uint64_t argument4,
             uint64_t argument5)

{
  int64_t value1;
  
  value1 = argument2;
  if (argument2 != 0) {
    value1 = argument2 + 0x28;
  }
  BSGFxFunctionBase_ctor((uint64_t)(argument1),(uint64_t)(value1),(uint64_t)(argument4),(uint64_t)(argument5));
  *argument1 = (uint64_t)DAT_142d1d718;
  argument1[4] = *argument3;
  argument1[5] = argument3[1];
  argument1[6] = argument2;
  return argument1;
}
}   // namespace f4m_140b36370

// @f4 0x140b363f0
// BSTValueEventSink<ConditionBoyEvent>::BSTValueEventSink<ConditionBoyEvent>   bstvalueevent.h:192
namespace f4m_140b36400 {
// vtable of BSTValueEventSink<ConditionBoyEvent> (src: RTTI)
extern const void* const DAT_142d1d4a8[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140b36400 {
    const void* const* vtable;
    SinkVtableSlot140b36400() : vtable(DAT_142d1d4a8) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140b36400 {
    bool value;
    SinkFlag140b36400() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140b36400 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140b36400() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<ConditionBoyEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_ConditionBoyEvent {
public: // members
    BSTValueEventSink_ConditionBoyEvent();

    SinkVtableSlot140b36400 vtable;
    uint8_t value[8];
    SinkFlag140b36400 hasValue;
    uint8_t pad11[3];
    SinkFlag140b36400 pending;
    uint8_t pad15[3];
    SinkLock140b36400 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a64378;
extern char* DAT_145a64370;
extern uint8_t DAT_145a64b00[];
extern uint8_t DAT_145a64a90[];
extern char* DAT_1458cec18;
char* BSTGlobalEvent_EventSource_ctor_2(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_RegisterSink(void* source, BSTValueEventSink_ConditionBoyEvent* sink);
void BSTEventSource_Notify(void* source, BSTValueEventSink_ConditionBoyEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<ConditionBoyEvent> (registers with the value event source)
BSTValueEventSink_ConditionBoyEvent::BSTValueEventSink_ConditionBoyEvent()
{
    char* source = DAT_145a64378;
    if (!source) {
        source = BSTGlobalEvent_EventSource_ctor_2(DAT_145a64b00, DAT_1458cec18 + 0x10);
        DAT_145a64378 = source;
    }
    BSTEventSource_RegisterSink(source + 0x10, this);
    BSTValueEventSink_ConditionBoyEvent* self = this;
    char* requests = DAT_145a64370;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor(DAT_145a64a90, DAT_1458cec18 + 0x10);
        DAT_145a64370 = requests;
    }
    BSTEventSource_Notify(requests + 0x10, &self);
}
}   // namespace f4m_140b36400

// @f4 0x140b36540
// BSTArray<std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator,std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator> >,BSTArrayHeapAllocator>::~BSTAr   bstarray.inl:155
namespace f4m_140b36550 {
struct Object_140b36550
{
    virtual ~Object_140b36550();
};

void BSTArrayBase_dtor(BSTArrayBase* base);               // destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator); // destructor

// An array of owned objects.
struct Array_140b36550 : BSTArrayHeapAllocator, BSTArrayBase
{
    void BSTArray_dtor();
};

// Destructor: deletes every element and frees the storage.
void Array_140b36550::BSTArray_dtor()
{
    if (data)
    {
        Object_140b36550** element = static_cast<Object_140b36550**>(data);
        uint32_t count = size;
        if (count)
        {
            uint64_t remaining = count;
            do
            {
                if (*element)
                {
                    delete *element;
                }
                ++element;
            } while (--remaining);
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140b36550

// @f4 0x140b365b0
// BSTArray<std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator,std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator> >,BSTArrayHeapAllocator>::~BSTArray<std::unique_ptr<   bstarray.inl:155
namespace f4m_140b365c0 {
// One element of the released array: a heap object with a virtual deleting
// destructor (the loop calls its vtable slot 0 with the delete flag).
// src: reasoned name
struct ArrayElement {
    virtual ~ArrayElement();
};

// The array object: the heap allocator followed by the element count.
// src: reasoned name (layout from the teardown code)
struct ArrayOwner {
    BSTArrayHeapAllocator alloc;  // 0x00
    BSTArrayBase base;            // 0x10
};

// The array base and allocator teardown routines, bound by address.
// src: traced callees
extern "C" void BSTArrayBase_dtor(BSTArrayBase* base);
extern "C" void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* alloc);

// Destroys every element, frees the block, clears the count, then tears down the
// base and the allocator.  src: reasoned name (array teardown at +0xF8 of its owner)
void BSTArray_dtor_2(ArrayOwner* self)
{
    ArrayElement** data = static_cast<ArrayElement**>(self->alloc.data);
    if (data)
    {
        if (self->base.size)
        {
            size_t count = self->base.size;
            do
            {
                if (*data)
                    delete *data;
                ++data;
            } while (--count);
        }
        self->alloc.Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(&self->alloc);
}
}   // namespace f4m_140b365c0

// @f4 0x140b36700
// FlashDirectionalHitIndicators::~FlashDirectionalHitIndicators
namespace f4m_140b36710 {
// FlashDirectionalHitIndicators_dtor: runs BSTArray_dtor on its part at +0xF8, then HUDComponentBase_dtor on itself.
// src: reasoned (name unknown)
struct Inner_140b36710 {
    uint64_t unk00;  // 00

    void BSTArray_dtor();
};

struct Object_140b36710 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    Inner_140b36710 part;  // F8

    void HUDComponentBase_dtor();
    void FlashDirectionalHitIndicators_dtor();
};

void Object_140b36710::FlashDirectionalHitIndicators_dtor()
{
    part.BSTArray_dtor();
    HUDComponentBase_dtor();
}
}   // namespace f4m_140b36710

// @f4 0x140b36730
// FlashExplosiveIndicators::~FlashExplosiveIndicators
namespace f4m_140b36740 {
// FlashExplosiveIndicators_dtor: runs BSTArray_dtor_2 on its part at +0xF8, then HUDComponentBase_dtor on itself.
// src: reasoned (name unknown)
struct Inner_140b36740 {
    uint64_t unk00;  // 00

    void BSTArray_dtor_2();
};

struct Object_140b36740 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    Inner_140b36740 part;  // F8

    void HUDComponentBase_dtor();
    void FlashExplosiveIndicators_dtor();
};

void Object_140b36740::FlashExplosiveIndicators_dtor()
{
    part.BSTArray_dtor_2();
    HUDComponentBase_dtor();
}
}   // namespace f4m_140b36740

// @f4 0x140b36770
// FlashLocationText::~FlashLocationText
namespace f4m_140b36780 {
uint64_t BSFixedString_dtor(uint64_t);
uint64_t HUDComponentBase_dtor(uint64_t);

uint64_t FlashLocationText_dtor(uint64_t arg1)
{
    BSFixedString_dtor((arg1 + 0x108));
    return HUDComponentBase_dtor(arg1);
}
}   // namespace f4m_140b36780

// @f4 0x140b367b0
// FlashVaultBoyCondition::~FlashVaultBoyCondition
namespace f4m_140b367c0 {
extern const unsigned char DAT_142d1d490[];
extern const unsigned char DAT_142d1d4a8[];
extern unsigned __int64 DAT_145a64378;

extern "C" void HUDComponentBase_dtor(void* self);
extern "C" void BSTEventSource_UnregisterSink(void* source, void* sink);
extern "C" void BSGFxDisplayObject_dtor(void* object);

struct HUDComponentBase
{
    virtual ~HUDComponentBase();
    unsigned char data[0xF0];
};

struct BSGFxDisplayObject
{
    unsigned char data[0x50];
};

struct BSTValueEventSink
{
    const unsigned char* vftable;
    unsigned char pad0[8];
    unsigned char hasValue;
    unsigned char pad1[0xF];
};

inline void UnregisterConditionBoy(BSTValueEventSink& sink)
{
    sink.vftable = DAT_142d1d4a8;
    unsigned __int64 source = DAT_145a64378;
    if (source)
        BSTEventSource_UnregisterSink((void*)(source + 0x10), &sink);
    if (sink.hasValue)
        sink.hasValue = 0;
    sink.vftable = DAT_142d1d490;
}

struct __declspec(novtable) FlashVaultBoyCondition : HUDComponentBase
{
    BSGFxDisplayObject ConditionBoy_mc;
    BSTValueEventSink ConditionBoy;
    virtual ~FlashVaultBoyCondition();
};

// src: PC_PDB_2019 0x140b367c0
FlashVaultBoyCondition::~FlashVaultBoyCondition()
{
    UnregisterConditionBoy(ConditionBoy);
    BSGFxDisplayObject_dtor(&ConditionBoy_mc);
}
}   // namespace f4m_140b367c0

// @f4 0x140b36830
// FlashDirectionalHitIndicators::SingleDirectionalHitIndicator::~SingleDirectionalHitIndicator
namespace f4m_140b36840 {
// FlashDirectionalHitIndicators_SingleDirectionalHitIndicator_dtor: runs BSGFxDisplayObject_dtor on its part at +0xB0, then BSGFxShaderFXTarget_dtor on itself.
// src: reasoned (name unknown)
struct Inner_140b36840 {
    uint64_t unk00;  // 00

    void BSGFxDisplayObject_dtor();
};

struct Object_140b36840 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    Inner_140b36840 part;  // B0

    void BSGFxShaderFXTarget_dtor();
    void FlashDirectionalHitIndicators_SingleDirectionalHitIndicator_dtor();
};

void Object_140b36840::FlashDirectionalHitIndicators_SingleDirectionalHitIndicator_dtor()
{
    part.BSGFxDisplayObject_dtor();
    BSGFxShaderFXTarget_dtor();
}
}   // namespace f4m_140b36840

// @f4 0x140b36860
// FlashExplosiveIndicators::SingleExplosiveIndicator::~SingleExplosiveIndicator
namespace f4m_140b36870 {
extern "C" void BSGFxDisplayObject_dtor(void* self);
extern "C" void BSGFxShaderFXTarget_dtor(void* self);

extern "C" void FlashExplosiveIndicators_SingleExplosiveIndicator_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSGFxDisplayObject_dtor(p + 0x1A0);
    BSGFxDisplayObject_dtor(p + 0x150);
    BSGFxDisplayObject_dtor(p + 0x100);
    BSGFxDisplayObject_dtor(p + 0xB0);
    BSGFxShaderFXTarget_dtor(p);
}
}   // namespace f4m_140b36870

// @f4 0x140b36a00
// BSTEventSink<ConditionBoyEvent>::`scalar deleting destructor'
namespace f4m_140b36a10 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ConditionBoyEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@VConditionBoyEvent@@@@)
template <>
class BSTEventSink<ConditionBoyEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ConditionBoyEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ConditionBoyEvent>* object, unsigned int flags)
{
    object->BSTEventSink<ConditionBoyEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b36a10

// @f4 0x140b36a50
// BSTFunction<FlashHitIndicator>::`scalar deleting destructor'
namespace f4m_140b36a60 {
extern const void* const DAT_142d1d718[];
void BSGFxFunctionBase_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTFunctionOfFlashHitIndicator; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTFunctionOfFlashHitIndicator(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d1d718;
    BSGFxFunctionBase_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140b36a60

// @f4 0x140b36ab0
// BSTValueEventSink<ConditionBoyEvent>::`scalar deleting destructor'
namespace f4m_140b36ac0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern Object2* DAT_145a64378;
extern int DAT_1438cce00;
extern unsigned char DAT_142d1d490[];
extern unsigned char DAT_142d1d4a8[];
extern unsigned char DAT_1438cc980[];
void* BSTEventSource_UnregisterSink(void*, void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSink_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d1d4a8;
    if (DAT_145a64378 != 0)
    {
        BSTEventSource_UnregisterSink(&DAT_145a64378->m10, apArg1);
    }
    if (apArg1->m10 != 0)
    {
        apArg1->m10 = 0;
    }
    apArg1->m0 = DAT_142d1d490;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140b36ac0

// @f4 0x140b36b40
// std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator,std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator> >::`scalar deleting destructor'
namespace f4m_140b36b50 {
extern "C" void MemoryManager_UpdateInitState(void* lock, void* threadId);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_140b36b50_Object {
    void** vtable;
};

extern "C" void* std_unique_ptr_scalar_deleting_destructor(FUN_140b36b50_Object* self, int flags)
{
    FUN_140b36b50_Object* obj = *reinterpret_cast<FUN_140b36b50_Object**>(self);
    if (obj != nullptr) {
        typedef void (*VFunc)(FUN_140b36b50_Object*, int);
        VFunc fn = reinterpret_cast<VFunc>(obj->vtable[0]);
        fn(obj, 1);
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140b36b50

// @f4 0x140b36bb0
// std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator,std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator> >::`scalar deleting destructor'
namespace f4m_140b36bc0 {
extern "C" void MemoryManager_UpdateInitState(void* lock, void* threadId);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_140b36b50_Object {
    void** vtable;
};

extern "C" void* std_unique_ptr_scalar_deleting_destructor_2(FUN_140b36b50_Object* self, int flags)
{
    FUN_140b36b50_Object* obj = *reinterpret_cast<FUN_140b36b50_Object**>(self);
    if (obj != nullptr) {
        typedef void (*VFunc)(FUN_140b36b50_Object*, int);
        VFunc fn = reinterpret_cast<VFunc>(obj->vtable[0]);
        fn(obj, 1);
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140b36bc0

// @f4 0x140b36c20
// FlashDirectionalHitIndicators::`scalar deleting destructor'
namespace f4m_140b36c30 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Memberf8
{
	char data[0x8];
};

struct Object
{
	char pad00[0xf8];
	Memberf8 kf8;
};
void BSTArray_dtor(void* apThis);
void HUDComponentBase_dtor(Object* apThis);

Object* FlashDirectionalHitIndicators_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	BSTArray_dtor(&apThis->kf8);
	HUDComponentBase_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140b36c30

// @f4 0x140b36c90
// FlashExplosiveIndicators::`scalar deleting destructor'
namespace f4m_140b36ca0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Memberf8
{
	char data[0x8];
};

struct Object
{
	char pad00[0xf8];
	Memberf8 kf8;
};
void BSTArray_dtor_2(void* apThis);
void HUDComponentBase_dtor(Object* apThis);

Object* FlashExplosiveIndicators_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	BSTArray_dtor_2(&apThis->kf8);
	HUDComponentBase_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140b36ca0

// @f4 0x140b36d00
// FlashHitIndicator::`scalar deleting destructor'
namespace f4m_140b36d10 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class FlashHitIndicator;

void HUDComponentBase_dtor(FlashHitIndicator* object);  // FlashHitIndicator's destructor

// src: RTTI (slot 0 of FlashHitIndicator's vtable, .?AVFlashHitIndicator@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlashHitIndicator* object, unsigned int flags)
{
    HUDComponentBase_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b36d10

// @f4 0x140b36d60
// FlashLocationText::`scalar deleting destructor'
namespace f4m_140b36d70 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);

class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();

    const char* data;
};

class UIElement_FUN_140a04fa0
{
public:
    virtual ~UIElement_FUN_140a04fa0() throw();

    char pad08[0x100];
};

class FlashLocationText : public UIElement_FUN_140a04fa0
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
    }

    void* FlashLocationText_scalar_deleting_destructor(uint32_t flags);

    BSFixedString_FUN_141b41e60 text;    // 0x108
};

void* FlashLocationText::FlashLocationText_scalar_deleting_destructor(uint32_t flags)
{
    this->FlashLocationText::~FlashLocationText();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_140b36d70

// @f4 0x140b36dd0
// FlashStealth::`scalar deleting destructor'
namespace f4m_140b36de0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class FlashStealth;

void HUDComponentBase_dtor(FlashStealth* object);  // FlashStealth's destructor

// src: RTTI (slot 0 of FlashStealth's vtable, .?AVFlashStealth@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlashStealth* object, unsigned int flags)
{
    HUDComponentBase_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b36de0

// @f4 0x140b36e30
// FlashVaultBoyCondition::`scalar deleting destructor'
namespace f4m_140b36e40 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class FlashVaultBoyCondition;

void FlashVaultBoyCondition_dtor(FlashVaultBoyCondition* object);  // FlashVaultBoyCondition's destructor

// src: RTTI (slot 0 of FlashVaultBoyCondition's vtable, .?AVFlashVaultBoyCondition@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlashVaultBoyCondition* object, unsigned int flags)
{
    FlashVaultBoyCondition_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b36e40

// @f4 0x140b36e90
// FlashDirectionalHitIndicators::SingleDirectionalHitIndicator::`scalar deleting destructor'
namespace f4m_140b36ea0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Memberb0
{
	char data[0x8];
};

struct Object
{
	char pad00[0xb0];
	Memberb0 kb0;
};
void BSGFxDisplayObject_dtor(void* apThis);
void BSGFxShaderFXTarget_dtor(Object* apThis);

Object* FlashDirectionalHitIndicators_SingleDirectionalHitIndicator_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	BSGFxDisplayObject_dtor(&apThis->kb0);
	BSGFxShaderFXTarget_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140b36ea0

// @f4 0x140b36f00
// FlashExplosiveIndicators::SingleExplosiveIndicator::`scalar deleting destructor'
namespace f4m_140b36f10 {
extern "C" void BSGFxDisplayObject_dtor(void* self);
extern "C" void BSGFxShaderFXTarget_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void* FlashExplosiveIndicators_SingleExplosiveIndicator_scalar_deleting_destructor(uint8_t* self, uint32_t flags)
{
    BSGFxDisplayObject_dtor(self + 0x1A0);
    BSGFxDisplayObject_dtor(self + 0x150);
    BSGFxDisplayObject_dtor(self + 0x100);
    BSGFxDisplayObject_dtor(self + 0xB0);
    BSGFxShaderFXTarget_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140b36f10

// @f4 0x140b36f90
// BSTArray<std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator,std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator> >,BSTArrayHeapAllocator>::AddUni   bstarray.inl:731
namespace f4m_140b36fa0 {
struct Std_unique_ptrFlashDirectionalHitIndicators_SingleDirectionalHitIndicator;  // std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator>

// BSTArray<std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator>, BSTArrayHeapAllocator>
struct Std_unique_ptrFlashDirectionalHitIndicators_SingleDirectionalHitIndicatorArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Std_unique_ptrFlashDirectionalHitIndicators_SingleDirectionalHitIndicatorArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator>) */);
}
}   // namespace f4m_140b36fa0

// @f4 0x140b36fd0
// BSTArray<std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator,std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator> >,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b36fe0 {
struct Std_unique_ptrFlashExplosiveIndicators_SingleExplosiveIndicator;  // std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator>

// BSTArray<std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator>, BSTArrayHeapAllocator>
struct Std_unique_ptrFlashExplosiveIndicators_SingleExplosiveIndicatorArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Std_unique_ptrFlashExplosiveIndicators_SingleExplosiveIndicatorArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator>) */);
}
}   // namespace f4m_140b36fe0

// @f4 0x140b37010
// BSTFunction<FlashHitIndicator>::CallFlashFunction   bsgfxfunctionhandler.h:98
namespace f4m_140b37020 {
struct VirtualTable_140b37020
{
    void* unk00;   
    void* unk08;   
    void* unk10;   
    void* unk18;   
    void* unk20;   
    int32_t unk28;   
    void* unk30;   
};

void BSTFunction_CallFlashFunction(void* self)
{
    VirtualTable_140b37020* vtable = static_cast<VirtualTable_140b37020*>(self);
    void (*func)(void*) = static_cast<void (*)(void*)>(vtable->unk20);
    func(static_cast<char*>(vtable->unk30) + vtable->unk28);
}
}   // namespace f4m_140b37020

// @f4 0x140b37020
// BSTArray<std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator,std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator> >,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b37030 {
extern "C" void BSTArrayHeapAllocator_Deallocate(void* self);

struct Element_140b37030 {
    void* ptr;
};

struct Array_140b37030 {
    Element_140b37030* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

extern "C" void BSTArray_Clear(Array_140b37030* self, uint8_t freeMemory)
{
    Element_140b37030* data = self->data;
    if (data != nullptr) {
        uint32_t size = self->size;
        if (size != 0) {
            Element_140b37030* p = data;
            for (uint32_t i = 0; i < size; ++i) {
                void* obj = p->ptr;
                if (obj != nullptr) {
                    typedef void (*VFunc)(void*, int);
                    VFunc fn = *reinterpret_cast<VFunc*>(*reinterpret_cast<void**>(obj));
                    fn(obj, 1);
                }
                ++p;
            }
        }
        if (freeMemory != 0) {
            BSTArrayHeapAllocator_Deallocate(self);
        }
        self->size = 0;
    }
}
}   // namespace f4m_140b37030

// @f4 0x140b370a0
// BSTArray<std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator,std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator> >,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b370b0 {
extern "C" void BSTArrayHeapAllocator_Deallocate(void* self);

struct Element_140b37030 {
    void* ptr;
};

struct Array_140b37030 {
    Element_140b37030* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

extern "C" void BSTArray_Clear_2(Array_140b37030* self, uint8_t freeMemory)
{
    Element_140b37030* data = self->data;
    if (data != nullptr) {
        uint32_t size = self->size;
        if (size != 0) {
            Element_140b37030* p = data;
            for (uint32_t i = 0; i < size; ++i) {
                void* obj = p->ptr;
                if (obj != nullptr) {
                    typedef void (*VFunc)(void*, int);
                    VFunc fn = *reinterpret_cast<VFunc*>(*reinterpret_cast<void**>(obj));
                    fn(obj, 1);
                }
                ++p;
            }
        }
        if (freeMemory != 0) {
            BSTArrayHeapAllocator_Deallocate(self);
        }
        self->size = 0;
    }
}
}   // namespace f4m_140b370b0

// @f4 0x140b37120
// BSTValueEventSink<ConditionBoyEvent>::CopyEventData   bstvalueevent.h:238
namespace f4m_140b37130 {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

namespace nsStatsMenuUtils {
class ConditionBoyFunctor {
public:
    uint32_t BodyFlags;
    uint32_t HeadFlags;
};
}

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.AlignedBuffer);
            hasValue = true;
        }
    }
    void Reset()
    {
        if (hasValue) {
            hasValue = false;
        }
    }

    T AlignedBuffer;     // +0x00
    bool hasValue;       // +0x08
};

template <class T>
class BSTValueEvent {
public:
    BSTOptional<T> OptionalValue;
};

class ConditionBoyEvent : public BSTValueEvent<nsStatsMenuUtils::ConditionBoyFunctor> {};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<nsStatsMenuUtils::ConditionBoyFunctor> OptionalValue;     // +0x00
        bool EventReceived;     // +0x0c
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x18
};

// src: PC_PDB_2019 0x140b37130
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<ConditionBoyEvent>::BSTEventValueData
BSTValueEventSink<ConditionBoyEvent>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTEventValueData result(EventDataStruct);
    if (IsActionSet(eActionFlag, kClearEventReceived)) {
        EventDataStruct.EventReceived = false;
    }
    if (IsActionSet(eActionFlag, kClearValue)) {
        EventDataStruct.OptionalValue.Reset();
    }
    return result;
}
}   // namespace f4m_140b37130

// @f4 0x140b371c0
// BSTArray<std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator,std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator> >,BSTArrayHeapAllocator>::Destru   bstarray.inl:1452
namespace f4m_140b371d0 {
struct VirtualObject
{
    virtual void unknown000(int value) = 0;
};

struct PointerArray
{
    VirtualObject** elements;
};

void BSTArray_DestructItems(PointerArray* array, uint32_t index, uint32_t count)
{
    VirtualObject** current = array->elements + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        VirtualObject* object = *current;
        if (object)
            object->unknown000(1);
        ++current;
    }
}
}   // namespace f4m_140b371d0

// @f4 0x140b37210
// BSTArray<std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator,std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator> >,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140b37220 {
struct VirtualObject
{
    virtual void unknown000(int value) = 0;
};

struct PointerArray
{
    VirtualObject** elements;
};

void BSTArray_DestructItems_2(PointerArray* array, uint32_t index, uint32_t count)
{
    VirtualObject** current = array->elements + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        VirtualObject* object = *current;
        if (object)
            object->unknown000(1);
        ++current;
    }
}
}   // namespace f4m_140b37220

// @f4 0x140b37280
// BSTArray<std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator,std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator> >,BSTArrayHeapAllocator>::Initia   bstarray.inl:1486
namespace f4m_140b37290 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 8);
}
}   // namespace f4m_140b37290

// @f4 0x140b372c0
// BSTArray<std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator,std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator> >,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140b372d0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_2(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_2(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 8);
}
}   // namespace f4m_140b372d0

// @f4 0x140b37300
// BSTEventSource<BSTValueRequestEvent<ConditionBoyEvent> >::Notify   bstevent.h:207
namespace f4m_140b37310 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b37310Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140b37310Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140b37310;
class Unknown140b37310;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140b37310 {
public:
    virtual ~UnknownSink140b37310();
    virtual int ProcessEvent(const UnknownEvent140b37310* event, Unknown140b37310* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140b37310 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140b37310*> sinks;
    BSTArray<UnknownSink140b37310*> pendingRegisters;
    BSTArray<UnknownSink140b37310*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140b37310* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140b37310::BSTEventSource_Notify(const UnknownEvent140b37310* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140b37310

// @f4 0x140b37600
// BSTValueEventSink<ConditionBoyEvent>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140b37610 {
// The pointer/flag pair copied between containers.
struct ValueRef {
    void* ptr;       // +0x00
    uint8_t flag;    // +0x08
};

struct Container {
    uint64_t unk00;     // +0x00
    void* valuePtr;     // +0x08
    uint8_t valueFlag;  // +0x10
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t dirty;      // +0x14
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    BSSpinLock lock;    // +0x18
};

// The interlocked helpers operate on long-sized storage.
typedef long Long32;

// Acquires the container's spin lock before touching its value reference.
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t count);

void BSTValueEventSink_OnEventReceived(Container* self, ValueRef* other)
{
    BSSpinLock* lock = &self->lock;
    BSSpinLock_Lock(lock, 0);

    ValueRef* dest = reinterpret_cast<ValueRef*>(&self->valuePtr);
    if (other != dest) {
        if (other->flag) {
            dest->ptr = other->ptr;
            if (!dest->flag)
                dest->flag = 1;
        } else {
            if (dest->flag)
                dest->flag = 0;
        }
    }
    self->dirty = 1;

    if (lock) {
        uint32_t oldCount = lock->lockCount;
        uint32_t nextCount = oldCount - 1;
        if (nextCount == 0) {
            lock->owningThread = nextCount;
            _mm_mfence();
            _InterlockedCompareExchange((Long32*)&lock->lockCount,
                                        static_cast<Long32>(nextCount), static_cast<Long32>(oldCount));
        } else {
            _InterlockedDecrement((Long32*)&lock->lockCount);
        }
    }
}
}   // namespace f4m_140b37610

// @f4 0x140b376a0
// BSTValueEventSink<ConditionBoyEvent>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140b376b0 {
void BSTValueEventSink_OnEventReceived();

int BSTValueEventSink_ProcessEvent()
{
    BSTValueEventSink_OnEventReceived();
    return 0;
}
}   // namespace f4m_140b376b0

// @f4 0x140b37710
// BSTEventSource<ConditionBoyEvent>::RegisterSink   bstevent.h:131
namespace f4m_140b37720 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void BSTEventSource_RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_RegisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140b37720

// @f4 0x140b378d0
// BSTEventSource<ConditionBoyEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140b378e0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140b378e0

// @f4 0x142a84190
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a841a0 {
struct StartupSlot {
    void* value;
    uint32_t reserved;
};

extern StartupSlot DAT_1438cd038[0x200000];

extern "C" void atexit_f(void (*cleanup)());
extern "C" void destroy_HandleEntries();

void init_HandleEntries()
{
    int remaining = 0x1fffff;
    StartupSlot* slot = DAT_1438cd038;
    do {
        --remaining;
        slot->value = nullptr;
        ++slot;
    } while (remaining >= 0);

    atexit_f(&destroy_HandleEntries);
}
}   // namespace f4m_142a841a0

// @f4 0x142a841c0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a841d0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a841d0

// @f4 0x142a841d0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a841e0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a841e0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a841e0

// @f4 0x142a84220
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a84230 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a84230

// @f4 0x142a84230
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a84240 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a84240

// @f4 0x142a84240
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a84250 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a84250

// @f4 0x142a842c0
// HUDNamespace::`dynamic initializer for 'iMaxDirectionalHitIndicators''   hudflashobjects.cpp:27
namespace f4m_142a842d0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting HUDNamespace_iMaxDirectionalHitIndicators;   // INISetting "iMaxDirectionalHitIndicators:Interface"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void HUDNamespace_destroy_iMaxDirectionalHitIndicators();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iMaxDirectionalHitIndicators:Interface": registers it with the INISettingCollection.
// src: STRING "iMaxDirectionalHitIndicators:Interface" (the key of the setting at HUDNamespace_iMaxDirectionalHitIndicators)
void InitINISetting_iMaxDirectionalHitIndicators_Interface()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&HUDNamespace_iMaxDirectionalHitIndicators);
    etMemContextS = uiSaved;
    atexit_f(HUDNamespace_destroy_iMaxDirectionalHitIndicators);
}
}   // namespace f4m_142a842d0

// @f4 0x142a84320
// HUDNamespace::`dynamic initializer for 'iMaxExplosiveIndicators''   hudflashobjects.cpp:26
namespace f4m_142a84330 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting HUDNamespace_iMaxExplosiveIndicators;   // INISetting "iMaxExplosiveIndicators:Interface"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void HUDNamespace_destroy_iMaxExplosiveIndicators();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iMaxExplosiveIndicators:Interface": registers it with the INISettingCollection.
// src: STRING "iMaxExplosiveIndicators:Interface" (the key of the setting at HUDNamespace_iMaxExplosiveIndicators)
void InitINISetting_iMaxExplosiveIndicators_Interface()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&HUDNamespace_iMaxExplosiveIndicators);
    etMemContextS = uiSaved;
    atexit_f(HUDNamespace_destroy_iMaxExplosiveIndicators);
}
}   // namespace f4m_142a84330

// @f4 0x142bcc480
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcc490 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bcc490

// @f4 0x142bcc4e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bcc4f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bcc4f0

// @f4 0x142bcc4f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bcc500 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bcc500

// @f4 0x142bcc500
// `dynamic atexit destructor for 'fExplosiveIndicatorScreenRadius''
namespace f4m_142bcc510 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fExplosiveIndicatorScreenRadius:Interface".
extern SettingT<INISettingCollection> fExplosiveIndicatorScreenRadius_f;

// Exit-time destructor of the INI setting "fExplosiveIndicatorScreenRadius:Interface".  src: STRING "fExplosiveIndicatorScreenRadius:Interface" (the setting's key)
void DestroyINISetting_fExplosiveIndicatorScreenRadius_Interface()
{
    fExplosiveIndicatorScreenRadius_f.~SettingT();
}
}   // namespace f4m_142bcc510

// @f4 0x142bcc540
// HUDNamespace::`dynamic atexit destructor for 'iMaxDirectionalHitIndicators''
namespace f4m_142bcc550 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "iMaxDirectionalHitIndicators:Interface".
extern SettingT<INISettingCollection> HUDNamespace_iMaxDirectionalHitIndicators;

// Exit-time destructor of the INI setting "iMaxDirectionalHitIndicators:Interface".  src: STRING "iMaxDirectionalHitIndicators:Interface" (the setting's key)
void DestroyINISetting_iMaxDirectionalHitIndicators_Interface()
{
    HUDNamespace_iMaxDirectionalHitIndicators.~SettingT();
}
}   // namespace f4m_142bcc550

// @f4 0x142bcc580
// HUDNamespace::`dynamic atexit destructor for 'iMaxExplosiveIndicators''
namespace f4m_142bcc590 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "iMaxExplosiveIndicators:Interface".
extern SettingT<INISettingCollection> HUDNamespace_iMaxExplosiveIndicators;

// Exit-time destructor of the INI setting "iMaxExplosiveIndicators:Interface".  src: STRING "iMaxExplosiveIndicators:Interface" (the setting's key)
void DestroyINISetting_iMaxExplosiveIndicators_Interface()
{
    HUDNamespace_iMaxExplosiveIndicators.~SettingT();
}
}   // namespace f4m_142bcc590
