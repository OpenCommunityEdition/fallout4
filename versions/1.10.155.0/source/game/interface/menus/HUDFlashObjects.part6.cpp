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
