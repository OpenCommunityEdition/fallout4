#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <atomic>

// @f4 0x140a8a4c0
// HUDQuickContainer::~HUDQuickContainer   hudquickcontainer.cpp:59
namespace f4m_140a8a4d0 {
namespace Scaleform {
namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* pdata) throw();
    };

    ~Value() throw() {
        if ((uint8_t)(type >> 6) & 1) {
            pObjectInterface->ObjectRelease(this, pData);
            pObjectInterface = 0;
        }
        type = 0;
    }

    ObjectInterface* pObjectInterface;
    uint32_t type;
    uint32_t pad0C;
    void* pData;
    uint64_t dataAux;
};
}
}

namespace std {
template <class T>
struct default_delete {};

template <class T, class D = default_delete<T> >
class unique_ptr {
public:
    T* ptr;
};
}

class BSGFxFunctionBase;

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate() throw();

    void* GetBuffer() {
        if (capacity & 0x80000000) {
            return localData;
        }
        return heapPtr;
    }

    uint32_t capacity;
    uint32_t pad04;
    union {
        void* heapPtr;
        uint8_t localData[280];
    };
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
};

extern "C" void BSTArrayBase_dtor(BSTArrayBase* base);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    ~BSTArray() throw();
private:
    void DestructItems(uint32_t start, uint32_t count) throw();
public:
    Allocator allocator;
    BSTArrayBase base;
};

template <>
class BSTArray<std::unique_ptr<BSGFxFunctionBase>, BSTArrayHeapAllocator> {
public:
    ~BSTArray() throw();
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

template <class T>
class BSTArray<T, BSTSmallArrayHeapAllocator<280> > {
public:
    ~BSTArray() throw() {
        if (allocator.GetBuffer() != 0) {
            DestructItems(0, base.size);
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
private:
    void DestructItems(uint32_t start, uint32_t count) throw();
public:
    BSTSmallArrayHeapAllocator<280> allocator;
    BSTArrayBase base;
    uint32_t pad124;
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> > {
};

class BSGFxObject {
public:
    ~BSGFxObject() throw() {}

    Scaleform::GFx::Value val;
    BSTArray<std::unique_ptr<BSGFxFunctionBase>, BSTArrayHeapAllocator> functions;
};

class BSGFxDisplayObject {
public:
    virtual ~BSGFxDisplayObject() throw();
    uint8_t pad08[0x48];
};

struct ApplyColorUpdateEvent {};
class QuickContainerStateEvent {};
class ControlsRemappedEvent {};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() throw() {}
};

template <class T>
class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<T>* sink) throw();
};

class BSTGlobalEvent_ControlsRemappedEvent {
public:
    uint8_t pad00[0x10];
    BSTEventSource<ControlsRemappedEvent> source;
};

extern "C" BSTGlobalEvent_ControlsRemappedEvent* DAT_145a65870;

template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    ~BSTValueEventSink() throw();
    uint8_t pad08[0xd0];
};

template <>
class BSTValueEventSink<ControlsRemappedEvent> : public BSTEventSink<ControlsRemappedEvent> {
public:
    ~BSTValueEventSink() throw() {
        if (DAT_145a65870 != 0) {
            DAT_145a65870->source.UnregisterSink(this);
        }
        if (bRegistered) {
            bRegistered = false;
        }
    }

    uint8_t pad08;
    bool bRegistered;
    uint8_t pad0A[14];
};

class BSGFxShaderFXTarget {
public:
    virtual ~BSGFxShaderFXTarget() throw();
    uint8_t pad08[0xa8];
};

class ButtonHintBar : public BSGFxShaderFXTarget {
public:
    Scaleform::GFx::Value value;
    uint8_t padD0[8];
};

class ButtonHintData {
public:
    ~ButtonHintData() throw();
    uint8_t pad00[0x98];
};

class HUDComponentBase : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    virtual ~HUDComponentBase() throw();
    uint8_t pad58[0xa0];
};

class HUDQuickContainer : public HUDComponentBase {
public:
    virtual ~HUDQuickContainer() throw();

    BSGFxShaderFXTarget ListHeaderAndBracket_mc;
    BSGFxShaderFXTarget BracketPairHolder_mc;
    BSGFxShaderFXTarget ListItems_mc;
    ButtonHintBar ButtonHintbar_mc;
    BSGFxObject ItemDataA;
    ButtonHintData AButton;
    ButtonHintData XButton;
    ButtonHintData YButton;
    BSTSmallArray<BSGFxObject, 5> ItemDataPoolA;
    BSTValueEventSink<QuickContainerStateEvent> QuickContainerState;
    BSTValueEventSink<ControlsRemappedEvent> ControllerRemappedEvent;
};

// src: PC_PDB_2019 0x140a8a4d0
HUDQuickContainer::~HUDQuickContainer() throw() {
}
}   // namespace f4m_140a8a4d0

// @f4 0x140a8a950
// HUDQuickContainer::PopulateItemList   hudquickcontainer.cpp:100
namespace f4m_140a8a960 {
// src: PC_PDB_2019 0x140a8a960
// HUDQuickContainer::PopulateItemList  (667 bytes)

// ---- Scaleform GFx::Value (private stand-in; layout from the executable's Value copy ctor at 0x140a220e0)
namespace Scaleform { namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        void ObjectRelease(Value* apValue, void* apData);
        void ObjectAddRef(Value* apValue, void* apData);
    };

    Value() : pObject(0), uiType(0), uiPad(0) { mData.p = 0; }
    Value(int aiValue) : pObject(0), uiType(3) { mData.I = aiValue; }

    void*    pObject;   // 0x00
    unsigned uiType;    // 0x08
    unsigned uiPad;     // 0x0c
    union Data {
        void*  p;
        double N;
        int    I;
        unsigned U;
        bool   B;
        unsigned __int64 q[2];
    } mData;            // 0x10
};

}} // namespace Scaleform::GFx

// ---- BSFixedStringCS (private stand-in)
class BSFixedStringCS {
public:
    unsigned QLength() const;
    void* m_data;
};

// ---- engine types used by the calls (private stand-ins; sizes from the PDB field spans)
class BSGFxObject : public Scaleform::GFx::Value {
public:
    void SetMemberString(const char* apName, const char* apValue);
    void SetMemberBool(const char* apName, bool abValue);
    void ClearElements();
    void PushBack(const Scaleform::GFx::Value& arValue);
    bool Invoke(const char* apName, Scaleform::GFx::Value* apResult);
    bool Invoke(const char* apName, Scaleform::GFx::Value* apResult, const Scaleform::GFx::Value* apArgs, unsigned auiNumArgs);
    char m_pad[0x18];   // sizeof(BSGFxObject) == 0x38
};

class BSGFxShaderFXTarget {
public:
    void SetToHUDColor(bool abValue);
    void SetBackgroundEnabled(bool abValue);
    char m_pad[0xb0];
};

class ButtonHintBar {
public:
    char m_pad[0xd8];
};

class ButtonHintData {
public:
    void SetButtonText(const BSFixedStringCS& arText);
    char m_pad[0x98];
};

struct InventoryItemDisplayData {
    // {BSTSmallArray<InventoryItemDisplayData,5> item}
    void PopulateFlashObject(Scaleform::GFx::Value& arValue) const;
    char m_pad[0x18];
};

// BSTSmallArray<T,N>: flags dword at +0 (bit 31 = heap), storage union at +8, count after the inline block.
template <class T, int N>
class BSTSmallArray {
public:
    T* data() { return (uiFlags & 0x80000000u) ? (T*)m_storage.m_inline : m_storage.m_heap; }
    const T* data() const { return (uiFlags & 0x80000000u) ? (const T*)m_storage.m_inline : m_storage.m_heap; }
    unsigned size() const { return uiSize; }
    T& operator[](unsigned aiIndex) { return data()[aiIndex]; }
    const T& operator[](unsigned aiIndex) const { return data()[aiIndex]; }

    unsigned uiFlags;
    unsigned uiCapacity;
    union Storage {
        char m_inline[N * sizeof(T)];
        T* m_heap;
    } m_storage;
    unsigned uiSize;
};

struct QuickContainerStateData {
    BSTSmallArray<InventoryItemDisplayData, 5> ItemDataA;   // 0x00
    unsigned hContainerRef;                                 // 0x88
    unsigned hInventoryRef;                                 // 0x8c
    BSFixedStringCS AButtonText;                            // 0x90
    BSFixedString ContainerName;                            // 0x98
    BSFixedStringCS PerkButtonText;                         // 0xa0
    int SelectedClipIndex;                                  // 0xa8
    int eMode;                                              // 0xac
    bool PerkButtonEnabled;                                 // 0xb0
    bool IsNewContainer;                                    // 0xb1
    bool AddedDroppedItems;                                 // 0xb2
    bool IsLocked;                                          // 0xb3
    bool ButtonAEnabled;                                    // 0xb4
    bool ButtonXEnabled;                                    // 0xb5
    bool RefreshContainerSize;                              // 0xb6
    bool ContainerActivated;                                // 0xb7
    bool IsStealingMode() const;
    bool ShouldHideItemList() const;
};

class HUDComponentBase {
public:
    void* m_vptr;              // 0x00
    BSGFxObject m_root;        // 0x08
    char m_pad[0xf8 - 8 - 0x38];
};

class HUDQuickContainer : public HUDComponentBase {
public:
    void PopulateItemList(const QuickContainerStateData& arState);

    BSGFxShaderFXTarget ListHeaderAndBracket_mc;    // 0x0f8
    BSGFxShaderFXTarget BracketPairHolder_mc;       // 0x1a8
    BSGFxShaderFXTarget ListItems_mc;               // 0x258
    ButtonHintBar       ButtonHintbar_mc;           // 0x308
    BSGFxObject         ItemDataA;                  // 0x3e0
    ButtonHintData      AButton;                    // 0x418
    ButtonHintData      XButton;                    // 0x4b0
    ButtonHintData      YButton;                    // 0x548
    BSTSmallArray<BSGFxObject, 5> ItemDataPoolA;    // 0x5e0
};

void ButtonHintData_SetButtonVisible(ButtonHintData* apButton, bool abValue);
void ButtonHintData_SetButtonDisabled(ButtonHintData* apButton, bool abValue);
extern bool DAT_143772a38;

void HUDQuickContainer::PopulateItemList(const QuickContainerStateData& arState)
{
    ListItems_mc.SetToHUDColor(arState.IsStealingMode());

    AButton.SetButtonText(arState.AButtonText);
    ButtonHintData_SetButtonVisible(&AButton, true);
    ButtonHintData_SetButtonDisabled(&AButton, !arState.ButtonAEnabled);

    ButtonHintData_SetButtonVisible(&XButton, true);
    ButtonHintData_SetButtonDisabled(&XButton, !arState.ButtonXEnabled);

    ButtonHintData_SetButtonVisible(&YButton, arState.PerkButtonText.QLength() != 0);
    YButton.SetButtonText(arState.PerkButtonText);
    ButtonHintData_SetButtonDisabled(&YButton, !arState.PerkButtonEnabled);

    m_root.SetMemberString("containerName", arState.ContainerName.QString());
    m_root.SetMemberBool("bracketsVisible", !arState.ShouldHideItemList());

    bool bBackgroundVisible = arState.ItemDataA.size() != 0 && !arState.ShouldHideItemList();
    BracketPairHolder_mc.SetBackgroundEnabled(bBackgroundVisible);

    ItemDataA.ClearElements();

    const unsigned count = arState.ItemDataA.size();
    {
        for (unsigned i = 0; i < count; ++i) {
            const InventoryItemDisplayData& rItem = arState.ItemDataA[i];
            BSGFxObject& rFlashObject = ItemDataPoolA[i];
            rItem.PopulateFlashObject(rFlashObject);
            ItemDataA.PushBack(rFlashObject);
        }
    }

    if (DAT_143772a38 || arState.IsNewContainer || arState.RefreshContainerSize)
        m_root.Invoke("UpdateComponentPositions", 0);

    Scaleform::GFx::Value kClipIndex(arState.SelectedClipIndex);
    m_root.Invoke("UpdateList", 0, &kClipIndex, 1);
    bool bManaged = ((kClipIndex.uiType >> 6) & 1) != 0;
    if (bManaged)
        ((Scaleform::GFx::Value::ObjectInterface*)kClipIndex.pObject)->ObjectRelease(&kClipIndex, kClipIndex.mData.p);
}
}   // namespace f4m_140a8a960

// @f4 0x140a8ac00
// HUDQuickContainer::RefreshRolloverIconsFromMappings   hudquickcontainer.cpp:151
namespace f4m_140a8ac10 {
struct Object2_140a8ac10
{
    const char* text;                 
};

struct ActionTemp_140a8ac10
{
    uint64_t unk00;                    
};

struct Object_140a8ac10
{
    uint64_t unk00;                    
    uint64_t unk08;                    
    uint64_t unk10;                    
    uint64_t unk18;                    
    uint64_t unk20;                    
    uint64_t unk28;                    
    uint64_t unk30;                    
    uint64_t unk38;                    
    uint64_t unk40;                    
    uint64_t unk48;                    
    uint64_t unk50;                    
    uint64_t unk58;                    
    uint64_t unk60;                    
    uint64_t unk68;                    
    uint64_t unk70;                    
    uint64_t unk78;                    
    uint64_t unk80;                    
    uint64_t unk88;                    
    uint64_t unk90;                    
    uint64_t unk98;                    
    uint64_t unkA0;                    
    uint64_t unkA8;                    
    uint64_t unkB0;                    
    uint64_t unkB8;                    
    uint64_t unkC0;                    
    uint64_t unkC8;                    
    uint64_t unkD0;                    
    uint64_t unkD8;                    
    uint64_t unkE0;                    
    uint64_t unkE8;                    
    uint64_t unkF0;                    
    uint64_t unkF8;                    
    uint64_t unk100;                   
    uint64_t unk108;                   
    uint64_t unk110;                   
    uint64_t unk118;                   
    uint64_t unk120;                   
    uint64_t unk128;                   
    uint64_t unk130;                   
    uint64_t unk138;                   
    uint64_t unk140;                   
    uint64_t unk148;                   
    uint64_t unk150;                   
    uint64_t unk158;                   
    uint64_t unk160;                   
    uint64_t unk168;                   
    uint64_t unk170;                   
    uint64_t unk178;                   
    uint64_t unk180;                   
    uint64_t unk188;                   
    uint64_t unk190;                   
    uint64_t unk198;                   
    uint64_t unk1A0;                   
    uint64_t unk1A8;                   
    uint64_t unk1B0;                   
    uint64_t unk1B8;                   
    uint64_t unk1C0;                   
    uint64_t unk1C8;                   
    uint64_t unk1D0;                   
    uint64_t unk1D8;                   
    uint64_t unk1E0;                   
    uint64_t unk1E8;                   
    uint64_t unk1F0;                   
    uint64_t unk1F8;                   
    uint64_t unk200;                   
    uint64_t unk208;                   
    uint64_t unk210;                   
    uint64_t unk218;                   
    uint64_t unk220;                   
    uint64_t unk228;                   
    uint64_t unk230;                   
    uint64_t unk238;                   
    uint64_t unk240;                   
    uint64_t unk248;                   
    uint64_t unk250;                   
    uint64_t unk258;                   
    uint64_t unk260;                   
    uint64_t unk268;                   
    uint64_t unk270;                   
    uint64_t unk278;                   
    uint64_t unk280;                   
    uint64_t unk288;                   
    uint64_t unk290;                   
    uint64_t unk298;                   
    uint64_t unk2A0;                   
    uint64_t unk2A8;                   
    uint64_t unk2B0;                   
    uint64_t unk2B8;                   
    uint64_t unk2C0;                   
    uint64_t unk2C8;                   
    uint64_t unk2D0;                   
    uint64_t unk2D8;                   
    uint64_t unk2E0;                   
    uint64_t unk2E8;                   
    uint64_t unk2F0;                   
    uint64_t unk2F8;                   
    uint64_t unk300;                   
    uint64_t unk308;                   
    uint64_t unk310;                   
    uint64_t unk318;                   
    uint64_t unk320;                   
    uint64_t unk328;                   
    uint64_t unk330;                   
    uint64_t unk338;                   
    uint64_t unk340;                   
    uint64_t unk348;                   
    uint64_t unk350;                   
    uint64_t unk358;                   
    uint64_t unk360;                   
    uint64_t unk368;                   
    uint64_t unk370;                   
    uint64_t unk378;                   
    uint64_t unk380;                   
    uint64_t unk388;                   
    uint64_t unk390;                   
    uint64_t unk398;                   
    uint64_t unk3A0;                   
    uint64_t unk3A8;                   
    uint64_t unk3B0;                   
    uint64_t unk3B8;                   
    uint64_t unk3C0;                   
    uint64_t unk3C8;                   
    uint64_t unk3D0;                   
    uint64_t unk3D8;                   
    uint64_t unk3E0;                   
    uint64_t unk3E8;                   
    uint64_t unk3F0;                   
    uint64_t unk3F8;                   
    uint64_t unk400;                   
    uint64_t unk408;                   
    uint64_t unk410;                   
    uint64_t activate;                 
    uint64_t unk420;                   
    uint64_t unk428;                   
    uint64_t unk430;                   
    uint64_t unk438;                   
    uint64_t unk440;                   
    uint64_t unk448;                   
    uint64_t unk450;                   
    uint64_t unk458;                   
    uint64_t unk460;                   
    uint64_t unk468;                   
    uint64_t unk470;                   
    uint64_t unk478;                   
    uint64_t unk480;                   
    uint64_t unk488;                   
    uint64_t unk490;                   
    uint64_t unk498;                   
    uint64_t unk4A0;                   
    uint64_t unk4A8;                   
    uint64_t readyWeapon;              
    uint64_t unk4B8;                   
    uint64_t unk4C0;                   
    uint64_t unk4C8;                   
    uint64_t unk4D0;                   
    uint64_t unk4D8;                   
    uint64_t unk4E0;                   
    uint64_t unk4E8;                   
    uint64_t unk4F0;                   
    uint64_t unk4F8;                   
    uint64_t unk500;                   
    uint64_t unk508;                   
    uint64_t unk510;                   
    uint64_t unk518;                   
    uint64_t unk520;                   
    uint64_t unk528;                   
    uint64_t unk530;                   
    uint64_t unk538;                   
    uint64_t unk540;                   
    uint64_t jump;                     
};

extern Object2_140a8ac10 DAT_145a65830;
extern uint32_t DAT_145a65838;
extern Object2_140a8ac10 DAT_145a65840;
extern uint32_t DAT_145a65848;
extern Object2_140a8ac10 DAT_145a65850;
extern uint32_t DAT_145a65858;
extern uint8_t QActivate_2_destroy_ActivateStr;
extern uint8_t QJump_2_destroy_JumpStr;
extern uint8_t QReadyWeapon_2_destroy_ReadyWeaponStr;
extern char DAT_142cb0560;
extern char DAT_142d18520;
extern char DAT_142cbd274;

void BSFixedString_ctor(Object2_140a8ac10* self, const char* text);
void BSFixedStringCS_ctor(ActionTemp_140a8ac10* temp);
void BSFixedStringCS_dtor(ActionTemp_140a8ac10* temp);
void UIUtils_GetAllButtonsForUserEvent(Object2_140a8ac10* name, ActionTemp_140a8ac10* out1, ActionTemp_140a8ac10* out2);
void ButtonHintData_SetButtonIcons(void* slot, ActionTemp_140a8ac10* arg1, ActionTemp_140a8ac10* arg2, ActionTemp_140a8ac10* arg3);
void atexit_f(void* registry);

static inline void InitActionName_140a8ac10(uint32_t* flag, Object2_140a8ac10* name, const char* text, void* registry)
{
    uint32_t bits = *flag;
    if ((bits & 1) == 0)
    {
        *flag = bits | 1;
        BSFixedString_ctor(name, text);
        atexit_f(registry);
    }
}

void HUDQuickContainer_RefreshRolloverIconsFromMappings(Object_140a8ac10* object)
{
    ActionTemp_140a8ac10 temp38;
    ActionTemp_140a8ac10 temp30;

    BSFixedStringCS_ctor(&temp38);
    BSFixedStringCS_ctor(&temp30);

    InitActionName_140a8ac10(&DAT_145a65838, &DAT_145a65830, &DAT_142cb0560, &QActivate_2_destroy_ActivateStr);
    UIUtils_GetAllButtonsForUserEvent(&DAT_145a65830, &temp38, &temp30);
    ButtonHintData_SetButtonIcons(&object->activate, &temp38, &temp30, &temp30);

    InitActionName_140a8ac10(&DAT_145a65858, &DAT_145a65850, &DAT_142d18520, &QReadyWeapon_2_destroy_ReadyWeaponStr);
    UIUtils_GetAllButtonsForUserEvent(&DAT_145a65850, &temp38, &temp30);
    ButtonHintData_SetButtonIcons(&object->readyWeapon, &temp38, &temp30, &temp30);

    InitActionName_140a8ac10(&DAT_145a65848, &DAT_145a65840, &DAT_142cbd274, &QJump_2_destroy_JumpStr);
    UIUtils_GetAllButtonsForUserEvent(&DAT_145a65840, &temp38, &temp30);
    ButtonHintData_SetButtonIcons(&object->jump, &temp38, &temp30, &temp30);

    BSFixedStringCS_dtor(&temp30);
    BSFixedStringCS_dtor(&temp38);
}
}   // namespace f4m_140a8ac10

// @f4 0x140a8ae00
// <lambda_145fdcd0f8e0e6335f69add1cf9b3db2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a8ae10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_145fdcd0_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a8ae10

// @f4 0x140a8af60
// <lambda_78d1ef32f8a8b8ee50ef6a669863c73f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a8af70 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_78d1ef32_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a8af70

// @f4 0x140a8af80
// <lambda_78d1ef32f8a8b8ee50ef6a669863c73f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a8af90 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_78d1ef32(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a8af90

// @f4 0x140a8b220
// BSTArray<BSGFxObject,BSTSmallArrayHeapAllocator<280> >::ConstructItems<Scaleform::GFx::Value>   bstarray.inl:1352
namespace f4m_140a8b230 {
// addr: 0x140a8b230
// src: public PC_PDB_2019 0x140a8b230
extern "C" void BSGFxObject_ctor(void*, const void*);
extern "C" void Value_ObjectInterface_ObjectRelease(void*, void*, void*);
struct Arr_140a8b230 { unsigned int flags; char pad[4]; void* data; };
struct Val_140a8b230 { void* obj; unsigned int type; unsigned int pad; void* extra; };
void BSTArray_ConstructItems(Arr_140a8b230* self, unsigned int idx, unsigned int n, Val_140a8b230* v) {
    char* base = (self->flags & 0x80000000) ? (char*)self + 8 : (char*)self->data;
    char* p = base + (unsigned long long)idx * 0x38;
    if (n) {
        unsigned long long i = n;
        do {
            if (p) BSGFxObject_ctor(p, v);
            p += 0x38;
        } while (--i);
    }
    unsigned int t = v->type >> 6;
    if ((unsigned char)t & 1) {
        Value_ObjectInterface_ObjectRelease(v->obj, v, v->extra);
        v->obj = 0;
    }
    v->type = 0;
}
}   // namespace f4m_140a8b230

// @f4 0x140a8cbe0
// BSTSmallArray<BSGFxObject,5>::~BSTSmallArray<BSGFxObject,5>
namespace f4m_140a8cbf0 {
struct ShapeRecord {
    void* shape;
    uint32_t ownership;
    void* shapeContext;
    void* material;
    void** children;
    uint32_t childCapacity;
    uint32_t childGrowth;
    uint32_t childCount;
    uint32_t childFlags;
};

struct ShapeStorage {
    uint32_t capacityFlags;
    union {
        ShapeRecord* heapRecords;
        ShapeRecord inlineRecords[5];
    };

    ShapeRecord* entries() {
        return capacityFlags & 0x80000000u ? inlineRecords : heapRecords;
    }
};

struct ArraySize {
    uint32_t count;
    void BSTArrayBase_dtor();
};

extern void BSTArray_DestructItems(ShapeStorage* storage, uint32_t first, uint32_t count);
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(ShapeStorage* storage);

struct SmallShapeArray {
    ShapeStorage storage;
    ArraySize size;

    void BSTSmallArray_dtor();
};

void SmallShapeArray::BSTSmallArray_dtor() {
    if (storage.entries()) {
        BSTArray_DestructItems(&storage, 0, size.count);
        BSTSmallArrayHeapAllocatorCore_Deallocate(&storage);
        size.count = 0;
    }
    size.BSTArrayBase_dtor();
}
}   // namespace f4m_140a8cbf0

// @f4 0x140a8ce40
// ButtonHintData::~ButtonHintData
namespace f4m_140a8ce50 {
struct GFxObjectInterface;

struct GFxValue
{
    GFxObjectInterface* objectInterface;
    uint32_t type;
    void* managedData;
    uintptr_t auxiliaryData;
};

struct MovieCallback;

struct MovieCallbackList
{
    MovieCallback** entries;
    uint32_t capacity;
    uint32_t count;
    uint32_t nextIndex;
};

struct ScaleformString
{
    uintptr_t data;
};

struct MovieBindings
{
    GFxValue target;
    MovieCallbackList callbacks;
    ScaleformString propertyNames[7];
    void* bindingContext;
    ScaleformString eventNames[3];
};

void BSFixedStringCS_dtor(ScaleformString* string);
void BSTArray_dtor_7(MovieCallbackList* callbacks);
void Value_ObjectInterface_ObjectRelease(GFxObjectInterface* objectInterface, GFxValue* value, void* managedData);

void ButtonHintData_dtor(MovieBindings* bindings)
{
    BSFixedStringCS_dtor(&bindings->eventNames[2]);
    BSFixedStringCS_dtor(&bindings->eventNames[1]);
    BSFixedStringCS_dtor(&bindings->eventNames[0]);
    BSFixedStringCS_dtor(&bindings->propertyNames[6]);
    BSFixedStringCS_dtor(&bindings->propertyNames[5]);
    BSFixedStringCS_dtor(&bindings->propertyNames[4]);
    BSFixedStringCS_dtor(&bindings->propertyNames[3]);
    BSFixedStringCS_dtor(&bindings->propertyNames[2]);
    BSFixedStringCS_dtor(&bindings->propertyNames[1]);
    BSFixedStringCS_dtor(&bindings->propertyNames[0]);
    BSTArray_dtor_7(&bindings->callbacks);

    GFxValue& value = bindings->target;
    const bool managed = (static_cast<uint8_t>(value.type >> 6) & 1) ? true : false;
    if (managed)
    {
        Value_ObjectInterface_ObjectRelease(value.objectInterface, &value, value.managedData);
        value.objectInterface = 0;
    }
    value.type = 0;
}
}   // namespace f4m_140a8ce50

// @f4 0x140a8d540
// HUDQuickContainer::`scalar deleting destructor'
namespace f4m_140a8d550 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDQuickContainer_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDQuickContainer_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDQuickContainer_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a8d550

// @f4 0x140a8db60
// BSTValueEventSink<ControlsRemappedEvent>::CopyEventData   bstvalueevent.h:238
namespace f4m_140a8db70 {
// BSSpinLock::Lock  // src: PDB 1.10.155
extern void BSSpinLock_Lock(BSSpinLock* apLock, const char* apId);

struct BSTOptionalBool {
    char value;
    bool hasValue;
};

struct BSTEventValueData {
    BSTOptionalBool OptionalValue;
    bool EventReceived;
};

// BSTValueEventSink_140a8db70<PlayerWeaponReloadEvent>  // src: PDB 1.10.155
struct BSTValueEventSink_140a8db70 {
    void* vftable;
    BSTEventValueData EventDataStruct;
    BSSpinLock DataLock;

    BSTEventValueData* CopyEventData(BSTEventValueData* result, int eActionFlag);
};

BSTEventValueData* BSTValueEventSink_140a8db70::CopyEventData(BSTEventValueData* result, int eActionFlag)
{
    BSSpinLock* p_DataLock = &DataLock;
    BSSpinLock_Lock(p_DataLock, nullptr);
    result->OptionalValue.hasValue = false;
    if (EventDataStruct.OptionalValue.hasValue)
    {
        result->OptionalValue.value = EventDataStruct.OptionalValue.value;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        result->OptionalValue.hasValue = true;
    }
    result->EventReceived = EventDataStruct.EventReceived;
    if (0 != (eActionFlag & 1))
        EventDataStruct.EventReceived = false;
    if (0 != (eActionFlag & 2) && EventDataStruct.OptionalValue.hasValue)
        EventDataStruct.OptionalValue.hasValue = false;
    if (p_DataLock != nullptr)
    {
        long lockCount = (long)p_DataLock->lockCount;
        long last = lockCount - 1;
        if (last == 0)
        {
            p_DataLock->owningThread = (unsigned)last;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&p_DataLock->lockCount, last, lockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&p_DataLock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140a8db70

// @f4 0x140a8de80
// BSTArray<BSGFxObject,BSTSmallArrayHeapAllocator<280> >::DestructItems   bstarray.inl:1452
namespace f4m_140a8de90 {
struct VObject {
    virtual void Unk_00(int);
};

void BSTArrayBase_dtor(__int64);
void BSTArrayHeapAllocator_Deallocate(__int64);
void BSTArrayHeapAllocator_dtor(__int64);
void Value_ObjectInterface_ObjectRelease(__int64, __int64, __int64);

void BSTArray_DestructItems(__int64 obj, int value, int value2)
{
    __int64 value3;
    __int64 count;
    __int64 cursor2;
    __int64 cursor3;
    unsigned int value4;
    __int64 count2;
    __int64 ptr;
    if ((*(int*)obj & (-2147483647 - 1)) != 0) {
        value3 = obj + 8;
    } else {
        value3 = *(__int64*)((char*)obj + 8);
    }
    __int64 cursor = (__int64)(unsigned int)value * 56 + value3;
    if (value2 != (unsigned int)0) {
        count = (unsigned int)value2;
        cursor2 = cursor + 32;
        do {
            cursor3 = *(__int64*)cursor2;
            if (cursor3 != 0) {
                value4 = *(int*)((char*)cursor2 + 0x10);
                if (value4 != 0) {
                    count2 = value4;
                    do {
                        ptr = *(__int64*)cursor3;
                        if (ptr != 0) {
                            ((VObject*)ptr)->Unk_00(1);
                        }
                        cursor3 += 8;
                        --count2;
                    } while (count2 != 0);
                }
                BSTArrayHeapAllocator_Deallocate(cursor2);
                *(int*)((char*)cursor2 + 0x10) = (unsigned int)(__int64)(unsigned int)0;
            }
            BSTArrayBase_dtor(cursor2 + 16);
            BSTArrayHeapAllocator_dtor(cursor2);
            if (((unsigned char)((unsigned int)*(int*)((char*)cursor2 - 0x18) >> 6) & 1) != 0) {
                Value_ObjectInterface_ObjectRelease(*(__int64*)cursor, cursor, *(__int64*)((char*)cursor2 - 0x10));
                *(__int64*)cursor = 0;
            }
            *(int*)((char*)cursor2 - 0x18) = (unsigned int)(__int64)(unsigned int)0;
            cursor2 += 56;
            cursor += 56;
            --count;
        } while (count != 0);
    }
}
}   // namespace f4m_140a8de90

// @f4 0x140a8ead0
// UserEvents::QActivate   usereventdefines.h:101
namespace f4m_140a8eae0 {
extern int DAT_145a65838;
extern unsigned char DAT_145a65830[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QActivate_2_destroy_ActivateStr_2();

void* UserEvents_QActivate()
{
    if ((DAT_145a65838 & 1) == 0)
    {
        DAT_145a65838 = DAT_145a65838 | 1;
        BSFixedString_ctor(DAT_145a65830, "Activate");
        atexit_f(QActivate_2_destroy_ActivateStr_2);
    }
    return DAT_145a65830;
}
}   // namespace f4m_140a8eae0

// @f4 0x140a8ed50
// UserEvents::QJump   usereventdefines.h:125
namespace f4m_140a8ed60 {
extern int DAT_145a65848;
extern unsigned char DAT_145a65840[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QJump_2_destroy_JumpStr_2();

void* UserEvents_QJump()
{
    if ((DAT_145a65848 & 1) == 0)
    {
        DAT_145a65848 = DAT_145a65848 | 1;
        BSFixedString_ctor(DAT_145a65840, "Jump");
        atexit_f(QJump_2_destroy_JumpStr_2);
    }
    return DAT_145a65840;
}
}   // namespace f4m_140a8ed60

// @f4 0x140a8edb0
// UserEvents::QReadyWeapon   usereventdefines.h:188
namespace f4m_140a8edc0 {
extern int DAT_145a65858;
extern unsigned char DAT_145a65850[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QReadyWeapon_2_destroy_ReadyWeaponStr_2();

void* UserEvents_QReadyWeapon()
{
    if ((DAT_145a65858 & 1) == 0)
    {
        DAT_145a65858 = DAT_145a65858 | 1;
        BSFixedString_ctor(DAT_145a65850, "ReadyWeapon");
        atexit_f(QReadyWeapon_2_destroy_ReadyWeaponStr_2);
    }
    return DAT_145a65850;
}
}   // namespace f4m_140a8edc0

// @f4 0x142a80820
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a80830 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a80830

// @f4 0x142a80850
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a80860 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a80860

// @f4 0x142a80860
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a80870 {
union FUN_142a80870_Row {
    float f[4];
    uint64_t q[2];
};

extern FUN_142a80870_Row Render_Matrix3x4_Identity[3];

// Static initializer: sets the global 3x4 matrix to the identity.
void init_Identity()
{
    Render_Matrix3x4_Identity[0].q[0] = 0;
    Render_Matrix3x4_Identity[1].q[0] = 0;
    Render_Matrix3x4_Identity[2].q[1] = 0;
    Render_Matrix3x4_Identity[0].f[0] = 1.0f;
    Render_Matrix3x4_Identity[1].f[1] = 1.0f;
    Render_Matrix3x4_Identity[2].f[2] = 1.0f;
    Render_Matrix3x4_Identity[0].q[1] = 0;
    Render_Matrix3x4_Identity[1].q[1] = 0;
    Render_Matrix3x4_Identity[2].q[0] = 0;
}
}   // namespace f4m_142a80870

// @f4 0x142a808d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a808e0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a808e0

// @f4 0x142a80990
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a809a0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a809a0

// @f4 0x142a809b0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a809c0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a809c0

// @f4 0x142a809d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a809e0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a809e0

// @f4 0x142a809f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a80a00 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a80a00

// @f4 0x142a80a10
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a80a20 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a65824;
extern float DAT_145a65828;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a65824 = fBS2HkScaleSC_f;
    DAT_145a65828 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a80a20

// @f4 0x142a80a40
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a80a50 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a65814;
extern float DAT_145a65818;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a65814 = fHk2BSScaleSC;
    DAT_145a65818 = fHk2BSScaleSC;
}
}   // namespace f4m_142a80a50

// @f4 0x142bca980
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bca990 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bca990() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bca990

// @f4 0x142bcaa00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bcaa10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bcaa10

// @f4 0x142bcaa10
// `UserEvents::QActivate'::`2'::`dynamic atexit destructor for 'ActivateStr''
namespace f4m_142bcaa20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a65830;
void BSFixedString_dtor(void *object);

void QActivate_2_destroy_ActivateStr_2() { BSFixedString_dtor(&DAT_145a65830); }
}   // namespace f4m_142bcaa20

// @f4 0x142bcaa20
// `UserEvents::QJump'::`2'::`dynamic atexit destructor for 'JumpStr''
namespace f4m_142bcaa30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a65840;
void BSFixedString_dtor(void *object);

void QJump_2_destroy_JumpStr_2() { BSFixedString_dtor(&DAT_145a65840); }
}   // namespace f4m_142bcaa30

// @f4 0x142bcaa30
// `UserEvents::QReadyWeapon'::`2'::`dynamic atexit destructor for 'ReadyWeaponStr''
namespace f4m_142bcaa40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a65850;
void BSFixedString_dtor(void *object);

void QReadyWeapon_2_destroy_ReadyWeaponStr_2() { BSFixedString_dtor(&DAT_145a65850); }
}   // namespace f4m_142bcaa40
