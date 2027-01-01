#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <new>
#include "NiObject.h"

// @f4 0x140b81cf0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b81d00 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b81d00

// @f4 0x140b81d40
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b81d50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140b81d50

// @f4 0x140b81d90
// HolotapeDataManager::HolotapeDataManager   holotapemenu.cpp:53
namespace f4m_140b81da0 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();

// The array's heap block, set up by the engine's constructor for it.
struct HeapBlock : BSTArrayHeapAllocator {
    HeapBlock() throw() { BSTArrayHeapAllocator_ctor(this); }
};

// The array's element count, set up by the engine's constructor for it.
struct ElementCount : BSTArrayBase {
    ElementCount() throw() { BSTArrayBase_ctor(this); }
};

// The engine's dynamic array, as far as its construction goes.
struct Array : HeapBlock, ElementCount {};

class HolotapeDataManager;

// The one instance of the manager.
extern HolotapeDataManager* DAT_145a67e60;

// Makes a class keep a pointer to its single instance.  src: modding community (BSTSingletonSDM)
template <class T>
struct BSTSingletonSDM {
    BSTSingletonSDM() throw() { DAT_145a67e60 = static_cast<T*>(this); }

    uint8_t unk00;
};

// Keeps the data of the holotapes.  src: RTTI
class HolotapeDataManager : public BSTSingletonSDM<HolotapeDataManager> {
public:
    HolotapeDataManager() throw();
    virtual void Unk00() throw();

    Array unk10;
};

// Registers itself as the single instance and starts out with an empty array.
HolotapeDataManager::HolotapeDataManager() throw()
{
}
}   // namespace f4m_140b81da0

// @f4 0x140b81df0
// HolotapeDataManager::~HolotapeDataManager   holotapemenu.cpp:58
namespace f4m_140b81e00 {
void BSTArray_dtor(char*);
extern char DAT_142d21970[];
extern char* DAT_145a67e60;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void HolotapeDataManager_dtor(char* p0)
{
    *reinterpret_cast<char**>(((p0 + 0x10) - 0x10)) = DAT_142d21970;
    BSTArray_dtor((p0 + 0x10));
    DAT_145a67e60 = 0;
}
}   // namespace f4m_140b81e00

// @f4 0x140b81e20
// HolotapeDataManager::QueryHolotapeData   holotapemenu.cpp:63
namespace f4m_140b81e30 {
struct Tag {};

struct HolotapeDataManager;
struct Object2;
struct Object3;
struct Object4;

struct HolotapeDataManager
{
    uint8_t pad0[0x10];
    Object4* m10;
    uint8_t pad18[0x8];
    int m20;
};

struct Object2
{
    void* m0;
};

struct Object3
{
    void* m0;
};

struct Object4
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

extern "C" void BSFixedString_op_assign(void*, void*);

bool HolotapeDataManager_QueryHolotapeData(HolotapeDataManager* apThis, Object2* astrKey, void* val, Tag)
{
    int value;
    Object4* value2;
    void* value3;
    int cur = 0;
    Object3* cur2;
    value = apThis->m20;
    if (value != 0)
    {
        value2 = apThis->m10;
        value3 = astrKey->m0;
        cur2 = (Object3*)value2;
        do
        {
            if ((void*)cur2->m0 == (void*)value3)
            {
                goto L_37;
            }
            cur = cur + 1;
            cur2 = (Object3*)((uint8_t*)cur2 + 0x10);
        } while (((unsigned int)(cur)) < (unsigned int)value);
    }
    return false;
    L_37: ;
    BSFixedString_op_assign(val, (uint8_t*)&value2->m8 + (((unsigned __int64)(unsigned int)cur) << 4));
    return true;
}
}   // namespace f4m_140b81e30

// @f4 0x140b81fa0
// HolotapeDataManager::SaveGame   holotapemenu.cpp:115
namespace f4m_140b81fb0 {
// addr: 0x140b81fb0

class BSFixedString_140b81fb0
{
public:
    const char* BSFixedString_QString() const;   // QString
    void* pData;
};

struct HolotapeSaveData_140b81fb0
{
    BSFixedString_140b81fb0 name;
    BSFixedString_140b81fb0 value;
};

class BGSSaveGameBuffer_140b81fb0
{
public:
    void* pUnk00;
    char* pBuffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
    void BGSSaveGameBuffer_ExpandBuffer(uint32_t auiSize);   // ExpandBuffer
    void BGSSaveGameBuffer_SaveString(const char* apString, uint32_t auiFlags);   // SaveString
    void FUN_140d09d10(const void* apData, uint32_t auiSize, uint32_t auiType, uint32_t auiMeta);   // SaveDataEndian
    template <class T>
    void Put(T aValue, uint32_t auiSize)
    {
        uint32_t uiNewPos = iBufferPosition + auiSize;
        if (uiNewPos > iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(uiNewPos);
        *reinterpret_cast<T*>(pBuffer + iBufferPosition) = aValue;
        iBufferPosition = uiNewPos;
    }
    void SaveData(const void* apData, uint32_t auiSize, uint32_t auiType, uint32_t auiMeta)
    {
        if (auiSize == 4)
            Put(*static_cast<const uint32_t*>(apData), auiSize);
        else
            FUN_140d09d10(apData, auiSize, auiType, auiMeta);
    }
};

class HolotapeDataManager_140b81fb0
{
public:
    uint8_t pad00[16];
    HolotapeSaveData_140b81fb0* pHolotapesData;
    uint32_t uiCapacity;
    uint32_t uiPad1c;
    uint32_t uiSize;
    void HolotapeDataManager_SaveGame(BGSSaveGameBuffer_140b81fb0* apSaveGameBuffer);
};

// src: public symbol name, PC_PDB_2019 0x140b81fb0 HolotapeDataManager::SaveGame
void HolotapeDataManager_140b81fb0::HolotapeDataManager_SaveGame(BGSSaveGameBuffer_140b81fb0* apSaveGameBuffer)
{
    uint32_t uiNum = uiSize;
    apSaveGameBuffer->SaveData(&uiNum, 4, 1, 0);
    for (uint32_t i = 0; i < uiNum; ++i)
    {
        apSaveGameBuffer->BGSSaveGameBuffer_SaveString(pHolotapesData[i].name.BSFixedString_QString(), 0);
        apSaveGameBuffer->BGSSaveGameBuffer_SaveString(pHolotapesData[i].value.BSFixedString_QString(), 0);
    }
}
}   // namespace f4m_140b81fb0

// @f4 0x140b82220
// HolotapeDataManager::Revert   holotapemenu.cpp:126
namespace f4m_140b82230 {
class BSFixedString
{
public:
    ~BSFixedString() throw();
    const char* data;
};

struct Pair_140b82230
{
    BSFixedString first;        // 0x00
    BSFixedString second;       // 0x08
};

struct PairArray_140b82230 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;          // 0x10

    void Clear();
};

void PairArray_140b82230::Clear()
{
    if (data)
    {
        uint32_t count = base.size;
        if (count)
        {
            Pair_140b82230* p = (Pair_140b82230*)data;
            for (uint32_t i = 0; i < count; ++i)
            {
                p[i].second.~BSFixedString();
                p[i].first.~BSFixedString();
            }
        }
        Deallocate();
        base.size = 0;
    }
}

struct Owner_140b82230
{
    char pad00[0x10];
    PairArray_140b82230 array;      // 0x10

    void HolotapeDataManager_Revert();
};

void Owner_140b82230::HolotapeDataManager_Revert()
{
    array.Clear();
}
}   // namespace f4m_140b82230

// @f4 0x140b824e0
// HolotapeMenu::~HolotapeMenu   holotapemenu.cpp:205
namespace f4m_140b824f0 {
extern const void* DAT_142d21988[];   // HolotapeMenu, SWFToCodeFunctionHandler part
extern const void* DAT_142d21a48[];   // HolotapeMenu, BSInputEventUser part
extern const void* DAT_142d21a98[];   // HolotapeMenu, menu open/close sink part
extern const void* DAT_142cb9d28[];   // BSTEventSink<MenuOpenCloseEvent>

// The menu open/close event source inside UI.
struct MenuEventSource {
    void BSTEventSource_UnregisterSink(void* sink);
};

struct UIStandIn {
    void* unk00;
    void* unk08;
    void* unk10;
    MenuEventSource menuOpenCloseEventSource;   // 0x18
};

class MenuCursor {
public:
    void UnregisterCursor();
};

extern UIStandIn* DAT_1458d0898;
extern MenuCursor* DAT_145a67210;

// Sound handle array: heap block and count.
struct SoundHandleArray {
    BSTArrayHeapAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x10

    void Destroy()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    static void BSTArrayBase_dtor(BSTArrayBase* array);
    static void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
};

class HolotapeMenu;
void GameMenuBase_dtor(HolotapeMenu* menu);

class HolotapeMenu {
public:
    const void* const* vtable;            // 0x00
    void* unk08;
    const void* const* inputVtable;       // 0x10
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    const void* const* sinkVtable;        // 0xE0
    SoundHandleArray RegisteredSoundsA;   // 0xE8
    bool bUseOwnCursor;                   // 0x100
    bool bIsMinigame;                     // 0x101

    void HolotapeMenu_dtor();

protected:
    void ClearSounds();
};

// Destroys the holotape menu: stops its sounds, leaves the menu event source and releases the cursor.
void HolotapeMenu::HolotapeMenu_dtor()
{
    vtable = DAT_142d21988;
    inputVtable = DAT_142d21a48;
    sinkVtable = DAT_142d21a98;
    ClearSounds();
    DAT_1458d0898->menuOpenCloseEventSource.BSTEventSource_UnregisterSink(&sinkVtable);
    if (bUseOwnCursor)
        DAT_145a67210->UnregisterCursor();
    RegisteredSoundsA.Destroy();
    sinkVtable = DAT_142cb9d28;
    GameMenuBase_dtor(this);
}
}   // namespace f4m_140b824f0

// @f4 0x140b825b0
// HolotapeMenu::OnButtonEventRelease   holotapemenu.cpp:473
namespace f4m_140b825c0 {
class BSFixedString {
public:
    explicit BSFixedString(const char* apStr) throw();
    BSFixedString(const BSFixedString& arRhs);
    ~BSFixedString();

    void* pData;
};


namespace Scaleform {
namespace GFx {

class Movie;

class Value {
public:
    enum ValueType : uint32_t {
        VT_Undefined = 0x00,
        VT_Null = 0x01,
        VT_Boolean = 0x02,
        VT_Int = 0x03,
        VT_UInt = 0x04,
        VT_Number = 0x05,
        VT_String = 0x06,
        VT_StringW = 0x07,
        VT_Object = 0x08,
        VT_Array = 0x09,
        VT_DisplayObject = 0x0A,
        VT_Closure = 0x0B,
        VT_TypeMask = 0x8F,
        VT_ManagedBit = 0x40
    };

    union ValueUnion {
        long IValue;
        unsigned long UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        const wchar_t* pStringW;
        void* pData;
    };

    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* pobj) throw();
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj) throw();
        bool RemoveElements(void* pdata, uint32_t idx, int count);
    };

    __forceinline Value() throw() : pObjectInterface(nullptr), Type(VT_Undefined) {}
    __forceinline Value(uint32_t v) : pObjectInterface(nullptr), Type(VT_UInt) { mValue.UIValue = v; }
    __forceinline Value(bool v) : pObjectInterface(nullptr), Type(VT_Boolean) { mValue.BValue = v; }
    __forceinline Value(double v) : pObjectInterface(nullptr), Type(VT_Number) { mValue.NValue = v; }

    __forceinline ~Value() throw() {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    __forceinline bool IsManagedValue() const throw() {
        return (Type & VT_ManagedBit) != 0;
    }

    __forceinline bool IsDisplayObject() const throw() {
        return (Type & VT_TypeMask) == VT_DisplayObject;
    }

    __forceinline void ReleaseManagedValue() throw() {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = nullptr;
    }

    __forceinline void SetBoolean(bool v) throw() {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    __forceinline void SetUInt(uint32_t v) throw() {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_UInt;
        mValue.UIValue = v;
    }

    __forceinline void SetNumber(double v) throw() {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }

    __forceinline void SetString(const char* p) throw() {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_String;
        mValue.pString = p;
    }

    __forceinline bool GetBool() const throw() { return mValue.BValue; }
    __forceinline int32_t GetInt() const throw() { return mValue.IValue; }
    __forceinline uint32_t GetUInt() const throw() { return mValue.UIValue; }
    __forceinline double GetNumber() const throw() { return mValue.NValue; }

    __forceinline bool GetMember(const char* name, Value* pval) const throw() {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }

    __forceinline bool SetMember(const char* name, const Value& val) throw() {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }

    __forceinline bool Invoke(const char* name, Value* presult, const Value* pargs, size_t nargs) throw() {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }

    __forceinline bool ClearElements() throw() {
        return pObjectInterface->RemoveElements(mValue.pData, 0, -1);
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

class FunctionHandler {
public:
    struct Params {
        Value* pRetVal;
        Movie* pMovie;
        Value* pThis;
        Value* pArgsWithThisRef;
        Value* pArgs;
        uint32_t ArgCount;
        void* pUserData;
    };

    virtual ~FunctionHandler();
    virtual void Call(const Params& aParams) = 0;

    uint32_t RefCount;
};

}
}


class HolotapeMenu {
public:
    virtual ~HolotapeMenu();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual bool OnButtonEventRelease(const BSFixedString& arEventName) throw();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Close() throw();
    char pad0[0x18];
    Scaleform::GFx::Value uiMovie;
    char pad1[0x101 - 0x40];
    bool bIsMinigame;
};

extern BSFixedString DAT_145a66d70;
extern int DAT_145a66d78;
extern void QCancel_2_destroy_CancelStr();
int atexit(void (*)());

// src: PC_PDB_2019 0x140b825c0
bool HolotapeMenu::OnButtonEventRelease(const BSFixedString& arEventName) throw()
{
    bool bhandledVal = false;
    if (!(DAT_145a66d78 & 1)) {
        DAT_145a66d78 |= 1;
        new (&DAT_145a66d70) BSFixedString("Cancel");
        atexit(QCancel_2_destroy_CancelStr);
    }
    if (arEventName.pData == DAT_145a66d70.pData) {
        if (bIsMinigame) {
            uiMovie.Invoke("ConfirmQuit", 0, 0, 0);
        } else {
            Scaleform::GFx::Value result;
            if (uiMovie.IsDisplayObject()) {
                uiMovie.Invoke("HandleCancelPress", &result, 0, 0);
            }
            if (!((result.Type & Scaleform::GFx::Value::VT_TypeMask) == Scaleform::GFx::Value::VT_Boolean && result.GetBool())) {
                Close();
                bhandledVal = true;
            }
        }
    }
    return bhandledVal;
}
}   // namespace f4m_140b825c0

// @f4 0x140b82710
// HolotapeMenu::MapCodeObjectFunctions   holotapemenu.cpp:219
namespace f4m_140b82720 {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(char*, const char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void HolotapeMenu_MapCodeObjectFunctions(char* arg0)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "executeCommand", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "notifyScripts", 1);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "closeHolotape", 2);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "playSound", 3);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "registerSound", 4);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "playRegisteredSound", 5);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "pauseRegisteredSound", 6);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "stopRegisteredSound", 7);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "getTextReplaceID", 8);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "getTextReplaceValue", 9);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "getHighscore", 0xA);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "setHighscore", 0xB);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "getSaveData", 0xC);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "setSaveData", 0xD);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "playActionAnim", 0xE);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "playLeftAnim", 0xF);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "playRightAnim", 0x10);
}
}   // namespace f4m_140b82720

// @f4 0x140b831c0
// HolotapeMenu::ShowHolotapeInPipboy   holotapemenu.cpp:458
namespace f4m_140b831d0 {
extern void* DAT_1458d0ac8;
extern unsigned char HolotapeMenu_strHolotapePath[];

void BSFixedString_op_assign(void*, void*);
void* InterfaceStrings_QPipboyHolotapeMenu();
void UIMessageQueue_AddMessage(void*, void*, int);

void HolotapeMenu_ShowHolotapeInPipboy(void* object)
{
    BSFixedString_op_assign(HolotapeMenu_strHolotapePath, object);
    void* value = DAT_1458d0ac8;
    UIMessageQueue_AddMessage(value, InterfaceStrings_QPipboyHolotapeMenu(), 1);
}
}   // namespace f4m_140b831d0

// @f4 0x140b83200
// HolotapeMenu::ShowHolotapeInTerminal   holotapemenu.cpp:466
namespace f4m_140b83210 {
extern void* DAT_1458d0ac8;
extern unsigned char HolotapeMenu_strHolotapePath[];

void BSFixedString_op_assign(void*, void*);
void* InterfaceStrings_QTerminalHolotapeMenu();
void UIMessageQueue_AddMessage(void*, void*, int);

void HolotapeMenu_ShowHolotapeInTerminal(void* object)
{
    BSFixedString_op_assign(HolotapeMenu_strHolotapePath, object);
    void* value = DAT_1458d0ac8;
    UIMessageQueue_AddMessage(value, InterfaceStrings_QTerminalHolotapeMenu(), 1);
}
}   // namespace f4m_140b83210

// @f4 0x140b83240
// HolotapeMenu::CanHandleWhenDisabled   holotapemenu.cpp:502
namespace f4m_140b83250 {
extern "C" void BSFixedString_ctor(void* self, const char* str);
extern "C" void atexit_f(void* self);

extern "C" uint32_t DAT_145a65848;
extern "C" uint64_t DAT_145a65840;
extern "C" uint8_t QJump_2_destroy_JumpStr;

extern "C" bool HolotapeMenu_CanHandleWhenDisabled(void* unused, void* obj)
{
    if ((DAT_145a65848 & 1U) == 0) {
        DAT_145a65848 |= 1U;
        BSFixedString_ctor(&DAT_145a65840, "Jump");
        atexit_f(&QJump_2_destroy_JumpStr);
    }
    return *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(obj) + 0x28) == DAT_145a65840;
}
}   // namespace f4m_140b83250

// @f4 0x140b833c0
// HolotapeMenu::ShouldHandleEvent   holotapemenu.cpp:515
namespace f4m_140b833d0 {
extern "C" bool IMenu_ShouldHandleEvent(void* self, void* param);

extern "C" bool HolotapeMenu_ShouldHandleEvent(uint8_t* self, uint8_t* param)
{
    if (self[0xF1] == 0 || self[0xF0] == 0 || *reinterpret_cast<uint32_t*>(param + 0x10) != 4) {
        if (!IMenu_ShouldHandleEvent(self, param)) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_140b833d0

// @f4 0x140b834c0
// HolotapeMenu::ClearSounds   holotapemenu.cpp:400
namespace f4m_140b834d0 {
// src: PC_PDB_2019 0x140b834d0
// HolotapeMenu::ClearSounds
// Releases every registered sound handle and frees the menu's sound list.

class MenuOpenCloseEvent;

// One entry of the menu's sound list.
class BSSoundHandle
{
public:
	bool Release(bool a_fadeOut);

	uint32_t m_handle;   // 0x0
	bool m_playing;      // 0x4
};

// The menu's sound list: element storage from the heap allocator, count in the base.
template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSink
{
public:
	virtual ~BSTEventSink();
	virtual void Receive(const Event* a_event);
};

// The menu base: nothing here is used by the sound list, only its extent matters.
class GameMenuBase
{
private:
	unsigned char m_state[224];
};

class HolotapeMenu : public GameMenuBase, public BSTEventSink<MenuOpenCloseEvent>
{
protected:
	void ClearSounds();

	BSTArray<BSSoundHandle, BSTArrayHeapAllocator> RegisteredSoundsA;   // 0xe8
	bool bUseOwnCursor;                                                 // 0x100
	bool bIsMinigame;                                                   // 0x101
};

void HolotapeMenu::ClearSounds()
{
	BSTArray<BSSoundHandle, BSTArrayHeapAllocator>& sounds = RegisteredSoundsA;
	BSSoundHandle* pSound = sounds.size == 0 ? 0 : static_cast<BSSoundHandle*>(sounds.data);
	BSSoundHandle* pEnd = sounds.size == 0 ? 0 : static_cast<BSSoundHandle*>(sounds.data) + sounds.size;
	while (pSound != pEnd)
	{
		pSound->Release(false);
		++pSound;
	}
	if (sounds.data)
	{
		sounds.Deallocate();
		sounds.size = 0;
	}
}
}   // namespace f4m_140b834d0

// @f4 0x140b835c0
// HolotapeMenu::GetTextReplaceFormID   holotapemenu.cpp:443
namespace f4m_140b835d0 {
class TESFile;

class TESForm {
public:
    virtual ~TESForm();
    TESFile* GetFile(int index);
    uint64_t unk08;
    uint32_t flags;
    uint32_t formID;
};

struct MovieValue {
    void* objects;
    uint32_t type;
    union {
        uint32_t number;
        void* data;
    } value;
};

void Value_ObjectInterface_ObjectRelease(void* objects, MovieValue* value, void* data);
TESForm* HolotapeMenu_GetTextReplaceForm(void* a, void* b);
bool TESFile_GetSmallFile(TESFile* file);

void HolotapeMenu_GetTextReplaceFormID(void* a, void* b, MovieValue* out)
{
    TESForm* form = HolotapeMenu_GetTextReplaceForm(a, b);
    if (form) {
        TESFile* file = form->GetFile(0);
        uint32_t mask;
        if (file && TESFile_GetSmallFile(file))
            mask = 0xfff;
        else
            mask = 0xffffff;
        uint32_t id = form->formID & mask;
        if ((bool)((out->type >> 6) & 1)) {
            Value_ObjectInterface_ObjectRelease(out->objects, out, out->value.data);
            out->objects = 0;
        }
        out->type = 4;
        out->value.number = id;
    }
}
}   // namespace f4m_140b835d0

// @f4 0x140b83730
// <lambda_1992e45b2cb3b08831b2ef326c5a9232>::operator()   bgsbasealias.h:166
namespace f4m_140b83740 {
class Object_140b83740
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Update();      // 0x30
};

struct Visitor_140b83740
{
    uint32_t lambda_1992e45b_op_call(Object_140b83740* object);
};

// Visit callback: updates the object (if any) and continues (1).
uint32_t Visitor_140b83740::lambda_1992e45b_op_call(Object_140b83740* object)
{
    if (object)
        object->Update();
    return 1;
}
}   // namespace f4m_140b83740

// @f4 0x140b83760
// <lambda_1992e45b2cb3b08831b2ef326c5a9232>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_140b83770 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_1992e45b(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140b83770

// @f4 0x140b837b0
// <lambda_ea6bc415b72ed76184c974e4708e51b1>::operator()   holotapemenu.cpp:263
namespace f4m_140b837c0 {
void ExtraDataList_GetUniqueID(char*, char*, char*);
char* ExtraDataList_GetOriginalReference(char*, uint64_t*);
void BSPointerHandleManagerInterface_GetSmartPointer(char*, char*);
extern char* pPlayer;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_ea6bc415_op_call(char* arg0, char* arg1)
{
    uint64_t out1;
    char* value1 = pPlayer;
    char* value2 = *reinterpret_cast<char**>((value1 + 0xA40));
    char* value3 = *reinterpret_cast<char**>(arg1);
    if (value3 == value2) {
        char* value4 = *reinterpret_cast<char**>((arg1 + 0x8));
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        char* value6 = *reinterpret_cast<char**>(arg0);
        char* value7 = *reinterpret_cast<char**>((value4 + 0x18));
        ExtraDataList_GetUniqueID(value7, value6, value5);
        char* value9 = *reinterpret_cast<char**>((arg1 + 0x8));
        char* value10 = *reinterpret_cast<char**>((value9 + 0x18));
        char* result11 = ExtraDataList_GetOriginalReference(value10, &out1);
        char* value12 = *reinterpret_cast<char**>((arg0 + 0x10));
        BSPointerHandleManagerInterface_GetSmartPointer(result11, value12);
    }
    char* value15 = *reinterpret_cast<char**>(arg0);
    uint16_t value16 = *reinterpret_cast<uint16_t*>(value15);
    bool value17 = value16 == 0;
    return value17;
}
}   // namespace f4m_140b837c0

// @f4 0x140b83840
// <lambda_c18c960f03743e3179b3a62ab2f549bf>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b83850 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c18c960f_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b83850

// @f4 0x140b838c0
// <lambda_024f705e1175b575f33c3a314609698f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b838d0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_024f705e_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b838d0

// @f4 0x140b83940
// <lambda_0a2d529af0efe555d6929433eaeda347>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b83950 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_0a2d529a_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b83950

// @f4 0x140b839c0
// <lambda_b00bfedc81bef0f8450ae38e0909222a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b839d0 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_4(void* apList, void* apObject, unsigned int auiValue);

bool lambda_b00bfedc_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_4(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b839d0

// @f4 0x140b83a40
// <lambda_f4c58d944bd97a6d7c088e991dbd2052>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b83a50 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_5(void* apList, void* apObject, unsigned int auiValue);

bool lambda_f4c58d94_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_5(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b83a50

// @f4 0x140b83ad0
// <lambda_ed6d6aa6d9d7d169d8a2485a98d860f1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b83ae0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ed6d6aa6_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140b83ae0

// @f4 0x140b83b20
// <lambda_ed6d6aa6d9d7d169d8a2485a98d860f1>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b83b30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ed6d6aa6(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140b83b30

// @f4 0x140b83ba0
// <lambda_9145afbe124330b592b006f44716cb98>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b83bb0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_9145afbe_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b83bb0

// @f4 0x140b83bc0
// <lambda_9145afbe124330b592b006f44716cb98>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b83bd0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_9145afbe(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b83bd0

// @f4 0x140b83c10
// <lambda_a70a734542a69f50f11cfae19a2d4800>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b83c20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a70a7345_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140b83c20

// @f4 0x140b83c60
// <lambda_a70a734542a69f50f11cfae19a2d4800>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b83c70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a70a7345(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140b83c70

// @f4 0x140b83cc0
// <lambda_5e11f94344638d3900db2be368c12fba>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b83cd0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_5e11f943_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140b83cd0

// @f4 0x140b83ce0
// <lambda_5e11f94344638d3900db2be368c12fba>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b83cf0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458d0800;
void BSResource_EntryDB_Force_2(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_5e11f943(EventSink* sink)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, sink);
    return true;
}
}   // namespace f4m_140b83cf0

// @f4 0x140b83d10
// <lambda_ba16328c62f348a7679fe3e00dc1bd87>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b83d20 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_ba16328c_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140b83d20

// @f4 0x140b83d30
// <lambda_ba16328c62f348a7679fe3e00dc1bd87>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b83d40 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void BSResource_EntryDB_Force_3(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_ba16328c(EventSink* sink)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140b83d40

// @f4 0x140b83e20
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_ea6bc415b72ed76184c974e4708e51b1> >   bstarray.h:712
namespace f4m_140b83e30 {
class TESObjectREFR;
class TESBoundObject;
class HandleManager;

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : m_kHandle(other.m_kHandle) {}

    Handle m_kHandle;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

class ExtraDataList
{
public:
    void GetUniqueID(unsigned short& arUniqueID, unsigned int& arBaseID) const;
    BSPointerHandle<TESObjectREFR> GetOriginalReference() const;
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        void* unk00;
        uint32_t uiRefCount;
        Stack* pNextStack;
        BSTSmartPointer<ExtraDataList> pExtra;
    };

    TESBoundObject* pObject;
    Stack* pStackData;
};

struct DefaultObjectData_140b83e30
{
    TESBoundObject* GetHolotapeObject() const { return *reinterpret_cast<TESBoundObject* const*>(reinterpret_cast<const uint8_t*>(this) + 0xa40); }
};

extern DefaultObjectData_140b83e30* pPlayer;

struct HolotapeFinder_140b83e30
{
    unsigned short& uniqueID;
    unsigned int& baseID;
    NiPointer<TESObjectREFR>& reference;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& item) const
    {
        if (item.pObject == pPlayer->GetHolotapeObject())
        {
            item.pStackData->pExtra->GetUniqueID(uniqueID, baseID);
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(item.pStackData->pExtra->GetOriginalReference(), reference);
        }
        return static_cast<BSContainer::ForEachResult>(uniqueID == 0);
    }
};

struct InventoryItemArray_140b83e30 : BSTArrayHeapAllocator, BSTArrayBase
{
    const BGSInventoryItem* begin() const { return size == 0 ? 0 : static_cast<const BGSInventoryItem*>(data); }
    const BGSInventoryItem* end() const { return size == 0 ? 0 : static_cast<const BGSInventoryItem*>(data) + size; }

    BSContainer::ForEachResult BSTArray_ForEach(const HolotapeFinder_140b83e30& functor) const;
};


// src: PC_PDB_2019 0x140b83e30
BSContainer::ForEachResult InventoryItemArray_140b83e30::BSTArray_ForEach(const HolotapeFinder_140b83e30& functor) const
{
    const BGSInventoryItem* it = begin();
    const BGSInventoryItem* last = end();
    if (it != last)
    {
        BSContainer::ForEachResult result;
        do
        {
            result = functor(*it);
            if (result != BSContainer::kContinue)
                break;
            ++it;
        } while (it != last);
        return result;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140b83e30

// @f4 0x140b83ef0
// BGSInventoryList::ForEach<<lambda_ea6bc415b72ed76184c974e4708e51b1> >   bgsinventorylist.h:151
namespace f4m_140b83f00 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140b83f00 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140b83f00* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140b83f00* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140b83f00 {
    explicit ReadLockGuard140b83f00(ReadWriteLock140b83f00* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140b83f00() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140b83f00* lock;
};

struct Collection140b83f00 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140b83f00 lock;  // 78

    void BGSInventoryList_ForEach(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach(void* items, void* argument) throw();

// Run BSTArray_ForEach on the items under the read lock.
void Collection140b83f00::BGSInventoryList_ForEach(void* argument)
{
    ReadLockGuard140b83f00 guard(&lock);
    BSTArray_ForEach(items, argument);
}
}   // namespace f4m_140b83f00

// @f4 0x140b83f40
// TESContainer::ForEachContainerObject<<lambda_34c92a667274eb1602739241884cb969> >   tescontainer.h:183
namespace f4m_140b83f50 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESBoundObject {};
class BGSNote : public TESBoundObject {};
class TESObjectREFR;
template <class T> class NiPointer;
class HandleManager;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle&);
    unsigned int iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>&, NiPointer<T>&);
};

class ExtraDataList {
public:
    void GetUniqueID(unsigned short&, unsigned int&) const;
    BSPointerHandle<TESObjectREFR> GetOriginalReference() const;
};

class BSIntrusiveRefCounted {
public:
    unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* ptr;
    T* operator->() const { return ptr; }
    operator bool() const { return ptr != 0; }
};

class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        unsigned int uiCount;
    };

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

class PlayerCharacter {
public:
    uint64_t uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18; // meaning unknown
    uint64_t uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38; // meaning unknown
    uint64_t uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58; // meaning unknown
    uint64_t uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78; // meaning unknown
    uint64_t uiUnknown80, uiUnknown88, uiUnknown90, uiUnknown98; // meaning unknown
    uint64_t uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8; // meaning unknown
    uint64_t uiUnknownC0, uiUnknownC8, uiUnknownD0, uiUnknownD8; // meaning unknown
    uint64_t uiUnknownE0, uiUnknownE8, uiUnknownF0, uiUnknownF8; // meaning unknown
    uint64_t uiUnknown100, uiUnknown108, uiUnknown110, uiUnknown118; // meaning unknown
    uint64_t uiUnknown120, uiUnknown128, uiUnknown130, uiUnknown138; // meaning unknown
    uint64_t uiUnknown140, uiUnknown148, uiUnknown150, uiUnknown158; // meaning unknown
    uint64_t uiUnknown160, uiUnknown168, uiUnknown170, uiUnknown178; // meaning unknown
    uint64_t uiUnknown180, uiUnknown188, uiUnknown190, uiUnknown198; // meaning unknown
    uint64_t uiUnknown1A0, uiUnknown1A8, uiUnknown1B0, uiUnknown1B8; // meaning unknown
    uint64_t uiUnknown1C0, uiUnknown1C8, uiUnknown1D0, uiUnknown1D8; // meaning unknown
    uint64_t uiUnknown1E0, uiUnknown1E8, uiUnknown1F0, uiUnknown1F8; // meaning unknown
    uint64_t uiUnknown200, uiUnknown208, uiUnknown210, uiUnknown218; // meaning unknown
    uint64_t uiUnknown220, uiUnknown228, uiUnknown230, uiUnknown238; // meaning unknown
    uint64_t uiUnknown240, uiUnknown248, uiUnknown250, uiUnknown258; // meaning unknown
    uint64_t uiUnknown260, uiUnknown268, uiUnknown270, uiUnknown278; // meaning unknown
    uint64_t uiUnknown280, uiUnknown288, uiUnknown290, uiUnknown298; // meaning unknown
    uint64_t uiUnknown2A0, uiUnknown2A8, uiUnknown2B0, uiUnknown2B8; // meaning unknown
    uint64_t uiUnknown2C0, uiUnknown2C8, uiUnknown2D0, uiUnknown2D8; // meaning unknown
    uint64_t uiUnknown2E0, uiUnknown2E8, uiUnknown2F0, uiUnknown2F8; // meaning unknown
    uint64_t uiUnknown300, uiUnknown308, uiUnknown310, uiUnknown318; // meaning unknown
    uint64_t uiUnknown320, uiUnknown328, uiUnknown330, uiUnknown338; // meaning unknown
    uint64_t uiUnknown340, uiUnknown348, uiUnknown350, uiUnknown358; // meaning unknown
    uint64_t uiUnknown360, uiUnknown368, uiUnknown370, uiUnknown378; // meaning unknown
    uint64_t uiUnknown380, uiUnknown388, uiUnknown390, uiUnknown398; // meaning unknown
    uint64_t uiUnknown3A0, uiUnknown3A8, uiUnknown3B0, uiUnknown3B8; // meaning unknown
    uint64_t uiUnknown3C0, uiUnknown3C8, uiUnknown3D0, uiUnknown3D8; // meaning unknown
    uint64_t uiUnknown3E0, uiUnknown3E8, uiUnknown3F0, uiUnknown3F8; // meaning unknown
    uint64_t uiUnknown400, uiUnknown408, uiUnknown410, uiUnknown418; // meaning unknown
    uint64_t uiUnknown420, uiUnknown428, uiUnknown430, uiUnknown438; // meaning unknown
    uint64_t uiUnknown440, uiUnknown448, uiUnknown450, uiUnknown458; // meaning unknown
    uint64_t uiUnknown460, uiUnknown468, uiUnknown470, uiUnknown478; // meaning unknown
    uint64_t uiUnknown480, uiUnknown488, uiUnknown490, uiUnknown498; // meaning unknown
    uint64_t uiUnknown4A0, uiUnknown4A8, uiUnknown4B0, uiUnknown4B8; // meaning unknown
    uint64_t uiUnknown4C0, uiUnknown4C8, uiUnknown4D0, uiUnknown4D8; // meaning unknown
    uint64_t uiUnknown4E0, uiUnknown4E8, uiUnknown4F0, uiUnknown4F8; // meaning unknown
    uint64_t uiUnknown500, uiUnknown508, uiUnknown510, uiUnknown518; // meaning unknown
    uint64_t uiUnknown520, uiUnknown528, uiUnknown530, uiUnknown538; // meaning unknown
    uint64_t uiUnknown540, uiUnknown548, uiUnknown550, uiUnknown558; // meaning unknown
    uint64_t uiUnknown560, uiUnknown568, uiUnknown570, uiUnknown578; // meaning unknown
    uint64_t uiUnknown580, uiUnknown588, uiUnknown590, uiUnknown598; // meaning unknown
    uint64_t uiUnknown5A0, uiUnknown5A8, uiUnknown5B0, uiUnknown5B8; // meaning unknown
    uint64_t uiUnknown5C0, uiUnknown5C8, uiUnknown5D0, uiUnknown5D8; // meaning unknown
    uint64_t uiUnknown5E0, uiUnknown5E8, uiUnknown5F0, uiUnknown5F8; // meaning unknown
    uint64_t uiUnknown600, uiUnknown608, uiUnknown610, uiUnknown618; // meaning unknown
    uint64_t uiUnknown620, uiUnknown628, uiUnknown630, uiUnknown638; // meaning unknown
    uint64_t uiUnknown640, uiUnknown648, uiUnknown650, uiUnknown658; // meaning unknown
    uint64_t uiUnknown660, uiUnknown668, uiUnknown670, uiUnknown678; // meaning unknown
    uint64_t uiUnknown680, uiUnknown688, uiUnknown690, uiUnknown698; // meaning unknown
    uint64_t uiUnknown6A0, uiUnknown6A8, uiUnknown6B0, uiUnknown6B8; // meaning unknown
    uint64_t uiUnknown6C0, uiUnknown6C8, uiUnknown6D0, uiUnknown6D8; // meaning unknown
    uint64_t uiUnknown6E0, uiUnknown6E8, uiUnknown6F0, uiUnknown6F8; // meaning unknown
    uint64_t uiUnknown700, uiUnknown708, uiUnknown710, uiUnknown718; // meaning unknown
    uint64_t uiUnknown720, uiUnknown728, uiUnknown730, uiUnknown738; // meaning unknown
    uint64_t uiUnknown740, uiUnknown748, uiUnknown750, uiUnknown758; // meaning unknown
    uint64_t uiUnknown760, uiUnknown768, uiUnknown770, uiUnknown778; // meaning unknown
    uint64_t uiUnknown780, uiUnknown788, uiUnknown790, uiUnknown798; // meaning unknown
    uint64_t uiUnknown7A0, uiUnknown7A8, uiUnknown7B0, uiUnknown7B8; // meaning unknown
    uint64_t uiUnknown7C0, uiUnknown7C8, uiUnknown7D0, uiUnknown7D8; // meaning unknown
    uint64_t uiUnknown7E0, uiUnknown7E8, uiUnknown7F0, uiUnknown7F8; // meaning unknown
    uint64_t uiUnknown800, uiUnknown808, uiUnknown810, uiUnknown818; // meaning unknown
    uint64_t uiUnknown820, uiUnknown828, uiUnknown830, uiUnknown838; // meaning unknown
    uint64_t uiUnknown840, uiUnknown848, uiUnknown850, uiUnknown858; // meaning unknown
    uint64_t uiUnknown860, uiUnknown868, uiUnknown870, uiUnknown878; // meaning unknown
    uint64_t uiUnknown880, uiUnknown888, uiUnknown890, uiUnknown898; // meaning unknown
    uint64_t uiUnknown8A0, uiUnknown8A8, uiUnknown8B0, uiUnknown8B8; // meaning unknown
    uint64_t uiUnknown8C0, uiUnknown8C8, uiUnknown8D0, uiUnknown8D8; // meaning unknown
    uint64_t uiUnknown8E0, uiUnknown8E8, uiUnknown8F0, uiUnknown8F8; // meaning unknown
    uint64_t uiUnknown900, uiUnknown908, uiUnknown910, uiUnknown918; // meaning unknown
    uint64_t uiUnknown920, uiUnknown928, uiUnknown930, uiUnknown938; // meaning unknown
    uint64_t uiUnknown940, uiUnknown948, uiUnknown950, uiUnknown958; // meaning unknown
    uint64_t uiUnknown960, uiUnknown968, uiUnknown970, uiUnknown978; // meaning unknown
    uint64_t uiUnknown980, uiUnknown988, uiUnknown990, uiUnknown998; // meaning unknown
    uint64_t uiUnknown9A0, uiUnknown9A8, uiUnknown9B0, uiUnknown9B8; // meaning unknown
    uint64_t uiUnknown9C0, uiUnknown9C8, uiUnknown9D0, uiUnknown9D8; // meaning unknown
    uint64_t uiUnknown9E0, uiUnknown9E8, uiUnknown9F0, uiUnknown9F8; // meaning unknown
    uint64_t uiUnknownA00, uiUnknownA08, uiUnknownA10, uiUnknownA18; // meaning unknown
    uint64_t uiUnknownA20, uiUnknownA28, uiUnknownA30, uiUnknownA38; // meaning unknown
    // Current holotape name is a guess.
    BGSNote* pCurrentHolotape;
};
static_assert(offsetof(PlayerCharacter, pCurrentHolotape) == 0xA40, "current holotape offset");
extern PlayerCharacter* pPlayer;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class ContainerObject {
public:
    unsigned int uiCount;
    TESBoundObject* pObject;
};

class TESContainer : public BaseFormComponent {
public:
    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;

    template <class F>
    BSContainer::ForEachResult ForEachContainerObject(const F& arFunc);
};

// The caller's own lambda (its type name is not in the symbols); capture names are inferred from the
// inventory and extra-data accesses.
struct HolotapeVisitor {
    unsigned short& uniqueID;
    unsigned int& ownerID;
    NiPointer<TESObjectREFR>& originalReference;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& current) const {
        if (current.pObject == pPlayer->pCurrentHolotape) {
            current.spStackData->spExtra->GetUniqueID(uniqueID, ownerID);
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
                current.spStackData->spExtra->GetOriginalReference(), originalReference);
        }
        return uniqueID == 0 ? BSContainer::kContinue : BSContainer::kStop;
    }
};

struct lambda_34c92a667274eb1602739241884cb969 {
    BGSInventoryItem& item;
    const HolotapeVisitor& visitor;

    BSContainer::ForEachResult operator()(const ContainerObject* entry) const {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (entry) {
            unsigned int count = entry->uiCount;
            BGSInventoryItem& current = item;
            current.pObject = entry->pObject;
            if (current.spStackData)
                current.spStackData->uiCount = count < 1 ? 1 : count;
            result = visitor(item);
        }
        return result;
    }
};

// src: PC_PDB_2019 0x140b83f50
template <class F>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const F& arFunc)
{
    using namespace BSContainer;
    ForEachResult result = kContinue;
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i) {
        result = arFunc(pContainerObjectsA[i]);
        if (result != kContinue)
            i = uiNumContainerObjects;
    }
    return result;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject(const lambda_34c92a667274eb1602739241884cb969&);
}   // namespace f4m_140b83f50

// @f4 0x140b840d0
// BSTArray<HolotapeSaveData,BSTArrayHeapAllocator>::BSTArray<HolotapeSaveData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140b840e0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140b840e0

// @f4 0x140b840f0
// BSTArray<BSSoundHandle,BSTArrayHeapAllocator>::BSTArray<BSSoundHandle,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140b84100 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140b84100

// @f4 0x140b84180
// TMenuFactory<PipboyHolotapeMenu,&g_pPipboyHolotapeMenuNameA>::TMenuFactory<PipboyHolotapeMenu,&g_pPipboyHolotapeMenuNameA>   tmenufactory.h:39
namespace f4m_140b84190 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the PipboyHolotapeMenu creator with the UI, creating the UI on first use.  src: STRING "PipboyHolotapeMenu"
Registration* TMenuFactory_ctor(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    UI_RegisterMenu(DAT_1458d0898, "PipboyHolotapeMenu", TMenuFactory_CreateMenu, argument);
    return registration;
}
}   // namespace f4m_140b84190

// @f4 0x140b841e0
// TMenuFactory<TerminalHolotapeMenu,&g_pTerminalHolotapeMenuNameA>::TMenuFactory<TerminalHolotapeMenu,&g_pTerminalHolotapeMenuNameA>   tmenufactory.h:39
namespace f4m_140b841f0 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_CreateMenu_2(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the TerminalHolotapeMenu creator with the UI, creating the UI on first use.  src: STRING "TerminalHolotapeMenu"
Registration* TMenuFactory_ctor_2(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    UI_RegisterMenu(DAT_1458d0898, "TerminalHolotapeMenu", TMenuFactory_CreateMenu_2, argument);
    return registration;
}
}   // namespace f4m_140b841f0

// @f4 0x140b84240
// HolotapeSaveData::HolotapeSaveData
namespace f4m_140b84250 {
void BSFixedString_ctor_2(NiObject* object1, NiObject* object2);

NiObject* HolotapeSaveData_ctor(NiObject* object1, NiObject* object2)
{
    BSFixedString_ctor_2(object1, object2);
    BSFixedString_ctor_2(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object1) + 8),
                   reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object2) + 8));
    return object1;
}
}   // namespace f4m_140b84250

// @f4 0x140b84270
// HolotapeSaveData::HolotapeSaveData
namespace f4m_140b84280 {
// HolotapeSaveData_ctor_2: runs BSFixedString_ctor_3 on itself and BSFixedString_ctor_3 on its part at +0x08; returns itself.
// src: reasoned (name unknown)
struct Part_140b84280 {
    uint64_t unk00;  // 00

    void BSFixedString_ctor_3();
};

struct Object_140b84280 {
    uint64_t unk00;  // 00
    Part_140b84280 part;  // 08

    void BSFixedString_ctor_3();
    Object_140b84280* HolotapeSaveData_ctor_2();
};

Object_140b84280* Object_140b84280::HolotapeSaveData_ctor_2()
{
    BSFixedString_ctor_3();
    part.BSFixedString_ctor_3();
    return this;
}
}   // namespace f4m_140b84280

// @f4 0x140b84290
// PipboyHolotapeMenu::PipboyHolotapeMenu   holotapemenu.cpp:536
namespace f4m_140b842a0 {
// PipboyHolotapeMenu construction.  // src: PDB 1.10.155
extern const unsigned char DAT_142d21c88[];
extern const unsigned char DAT_142d21d48[];
extern const unsigned char DAT_142d21d98[];
extern unsigned char nsHolotapeMenu_RenderArea[];
extern unsigned char nsHolotapeMenu_RenderAreaPowerArmor[];
extern void* DAT_1458d0898;
extern void* DAT_1459d9dd0;

struct PipboyHolotapeMenu {  // src: PDB 1.10.155
    const unsigned char* primaryVftable;     // 0x000
    unsigned char pad0[8];                   // 0x008
    const unsigned char* inputEventVftable;  // 0x010
    unsigned char pad1[0xc8];                // 0x018
    const unsigned char* eventSinkVftable;   // 0x0e0
    unsigned char pad2[0x20];                // 0x0e8
    bool bWasPipboyActive;                   // 0x108

    PipboyHolotapeMenu(const void* arMessage);  // src: PDB 1.10.155
};

void HolotapeMenu_ctor(PipboyHolotapeMenu* p, const void* arMessage);
const void* InterfaceStrings_QPipboyMenu();
bool UI_GetMenuOpen(void* ui, const void* menuName);
const void* HUDMode_QHolotape();
void SendHUDMessage_PushHudMode(const void* mode);
void TESAudio_ActivateCategoryDucking(int category);
void PipboyManager_AddMenuToPipboy(void* manager, PipboyHolotapeMenu* menu, const void* renderArea, const void* powerArmorArea);

PipboyHolotapeMenu::PipboyHolotapeMenu(const void* arMessage)
{
    HolotapeMenu_ctor(this, arMessage);
    primaryVftable = DAT_142d21c88;
    bWasPipboyActive = false;
    inputEventVftable = DAT_142d21d48;
    eventSinkVftable = DAT_142d21d98;

    void* uiInstance = DAT_1458d0898;
    const void* menuName = InterfaceStrings_QPipboyMenu();
    if (UI_GetMenuOpen(uiInstance, menuName))
        bWasPipboyActive = true;

    SendHUDMessage_PushHudMode(HUDMode_QHolotape());
    TESAudio_ActivateCategoryDucking(0);
    PipboyManager_AddMenuToPipboy(DAT_1459d9dd0, this, nsHolotapeMenu_RenderArea, nsHolotapeMenu_RenderAreaPowerArmor);
}
}   // namespace f4m_140b842a0

// @f4 0x140b84330
// TerminalHolotapeMenu::TerminalHolotapeMenu   holotapemenu.cpp:573
namespace f4m_140b84340 {
struct Object;

struct Member48_Object
{
	char data[0x98];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0x28];
	unsigned __int64 u40;
	Member48_Object k48;
	void** pVtablee0;
};

extern void* DAT_142d21db8[];
extern void* DAT_142d21e78[];
extern void* DAT_142d21ec8[];
void HolotapeMenu_ctor();
unsigned __int64 InterfaceStrings_QTerminalMenu();
void BSFixedString_op_assign(void*, unsigned __int64);
void TESAudio_ActivateCategoryDucking(unsigned int);
void TerminalMenuUtils_PlayHolotapeMovie(unsigned __int64);

Object* TerminalHolotapeMenu_ctor(Object* apThis)
{
	HolotapeMenu_ctor();
	apThis->pVtable = DAT_142d21db8;
	apThis->pVtable10 = DAT_142d21e78;
	apThis->pVtablee0 = DAT_142d21ec8;
	unsigned __int64 r1 = InterfaceStrings_QTerminalMenu();
	unsigned __int64 v0 = r1;
	BSFixedString_op_assign(&apThis->k48, v0);
	TESAudio_ActivateCategoryDucking(0);
	TerminalMenuUtils_PlayHolotapeMovie(apThis->u40);
	return apThis;
}
}   // namespace f4m_140b84340

// @f4 0x140b84390
// BSTArray<HolotapeSaveData,BSTArrayHeapAllocator>::~BSTArray<HolotapeSaveData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140b843a0 {
void BSFixedString_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_dtor(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 8));
        BSFixedString_dtor((uint64_t)(value1));
        value1 = value1 + 0x10;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_140b843a0

// @f4 0x140b84430
// HolotapeSaveData::~HolotapeSaveData
namespace f4m_140b84440 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void HolotapeSaveData_dtor(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace f4m_140b84440

// @f4 0x140b84450
// PipboyHolotapeMenu::~PipboyHolotapeMenu   holotapemenu.cpp:548
namespace f4m_140b84460 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0xc8];
	void** pVtablee0;
};

extern void* DAT_142d21c88[];
extern void* DAT_142d21d48[];
extern void* DAT_142d21d98[];
unsigned __int64 TESAudio_DisableCategoryDucking(unsigned int);
unsigned __int64 HUDMode_QHolotape();
void SendHUDMessage_PopHudMode(unsigned __int64);
void HolotapeMenu_dtor(Object*);

void PipboyHolotapeMenu_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142d21c88;
	apThis->pVtable10 = DAT_142d21d48;
	apThis->pVtablee0 = DAT_142d21d98;
	unsigned __int64 r0 = TESAudio_DisableCategoryDucking(0);
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = HUDMode_QHolotape();
	SendHUDMessage_PopHudMode(r1);
	HolotapeMenu_dtor(apThis);
}
}   // namespace f4m_140b84460

// @f4 0x140b844a0
// TerminalHolotapeMenu::~TerminalHolotapeMenu   holotapemenu.cpp:581
namespace f4m_140b844b0 {
void HolotapeMenu_dtor(char*);
void TESAudio_DisableCategoryDucking(uint32_t);
extern char DAT_142d21db8[];
extern char DAT_142d21e78[];
extern char DAT_142d21ec8[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void TerminalHolotapeMenu_dtor(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d21db8;
    *reinterpret_cast<char**>((arg0 + 0x10)) = DAT_142d21e78;
    *reinterpret_cast<char**>((arg0 + 0xE0)) = DAT_142d21ec8;
    TESAudio_DisableCategoryDucking(0);
    HolotapeMenu_dtor(arg0);
}
}   // namespace f4m_140b844b0

// @f4 0x140b84550
// HolotapeDataManager::`scalar deleting destructor'
namespace f4m_140b84560 {
extern "C" void BSTArray_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_142d21970;
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" void* DAT_145a67e60;

struct HolotapeDataManager_140b84560 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" HolotapeDataManager_140b84560* HolotapeDataManager_scalar_deleting_destructor(HolotapeDataManager_140b84560* self, int flags)
{
    self->vtable = &DAT_142d21970;
    BSTArray_dtor(&self->unk10);
    DAT_145a67e60 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140b84560

// @f4 0x140b845c0
// HolotapeMenu::`scalar deleting destructor'
namespace f4m_140b845d0 {
extern "C" void HolotapeMenu_dtor(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *HolotapeMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::HolotapeMenu_scalar_deleting_destructor(unsigned int flag)
{
    HolotapeMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_140b845d0

// @f4 0x140b84600
// HolotapeSaveData::`scalar deleting destructor'
namespace f4m_140b84610 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSFixedString_dtor(void* ptr);
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* HolotapeSaveData_scalar_deleting_destructor(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 8);
    BSFixedString_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b84610

// @f4 0x140b84670
// PipboyHolotapeMenu::`scalar deleting destructor'
namespace f4m_140b84680 {
struct Object;
class Type_146577eb0;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0xc8];
	void** pVtablee0;
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(Object*);
};

extern Type_146577eb0* Scaleform_Memory_pGlobalHeap;
extern void* DAT_142d21c88[];
extern void* DAT_142d21d48[];
extern void* DAT_142d21d98[];
unsigned __int64 TESAudio_DisableCategoryDucking(unsigned int);
unsigned __int64 HUDMode_QHolotape();
void SendHUDMessage_PopHudMode(unsigned __int64);
void HolotapeMenu_dtor(Object*);

Object* PipboyHolotapeMenu_scalar_deleting_destructor(Object* apThis, unsigned int auiArg1)
{
	apThis->pVtable = DAT_142d21c88;
	apThis->pVtable10 = DAT_142d21d48;
	apThis->pVtablee0 = DAT_142d21d98;
	unsigned __int64 r0 = TESAudio_DisableCategoryDucking(0);
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = HUDMode_QHolotape();
	SendHUDMessage_PopHudMode(r1);
	HolotapeMenu_dtor(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->V12(apThis);
	}
	return apThis;
}
}   // namespace f4m_140b84680

// @f4 0x140b846f0
// TerminalHolotapeMenu::`scalar deleting destructor'
namespace f4m_140b84700 {
struct Object;
class Type_146577eb0;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0xc8];
	void** pVtablee0;
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(Object*);
};

extern Type_146577eb0* Scaleform_Memory_pGlobalHeap;
extern void* DAT_142d21db8[];
extern void* DAT_142d21e78[];
extern void* DAT_142d21ec8[];
void TESAudio_DisableCategoryDucking(unsigned int);
void HolotapeMenu_dtor(Object*);

Object* TerminalHolotapeMenu_scalar_deleting_destructor(Object* apThis, unsigned int auiArg1)
{
	apThis->pVtable = DAT_142d21db8;
	apThis->pVtable10 = DAT_142d21e78;
	apThis->pVtablee0 = DAT_142d21ec8;
	TESAudio_DisableCategoryDucking(0);
	HolotapeMenu_dtor(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->V12(apThis);
	}
	return apThis;
}
}   // namespace f4m_140b84700

// @f4 0x140b84760
// BSTArray<HolotapeSaveData,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140b84770 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) throw();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b84770Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A pair of strings.
struct Unknown140b84770Item {
    BSFixedString unk00;
    BSFixedString unk08;
};

static const uint32_t kUnknown140b84770ItemSize = 16;

// A BSTArray of string pairs on the heap allocator.
class Unknown140b84770Array {
public:
    Unknown140b84770Item* Data() const { return static_cast<Unknown140b84770Item*>(allocator.data); }

    uint32_t Push(const Unknown140b84770Item& item);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a copy of the item and returns its index, or -1 when the array could not grow.
uint32_t Unknown140b84770Array::Push(const Unknown140b84770Item& item)
{
    Unknown140b84770Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, kUnknown140b84770ItemSize);
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (&Data()[index]) Unknown140b84770Item(item);
    }
    return index;
}
}   // namespace f4m_140b84770

// @f4 0x140b84810
// BSTArray<HolotapeSaveData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b84820 {
struct HolotapeSaveData;  // HolotapeSaveData

// BSTArray<HolotapeSaveData, BSTArrayHeapAllocator>
struct HolotapeSaveDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HolotapeSaveDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(HolotapeSaveData) */);
}
}   // namespace f4m_140b84820

// @f4 0x140b84850
// BSTArray<HolotapeSaveData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b84860 {
void BSFixedString_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);

void BSTArray_Clear(int64_t *argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 8));
        BSFixedString_dtor((uint64_t)(value1));
        value1 = value1 + 0x10;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_140b84860

// @f4 0x140b848d0
// TMenuFactory<PipboyHolotapeMenu,&g_pPipboyHolotapeMenuNameA>::CreateMenu   tmenufactory.h:49
namespace f4m_140b848e0 {
struct Object;
struct ObjectDefinition;
struct Allocator;

struct AllocatorDispatch
{
    void (*otherOperations[10])();
    Object* (*allocate)(Allocator* allocator, size_t bytes, uint32_t alignment);
};

struct Allocator
{
    const AllocatorDispatch* dispatch;
};

extern __declspec(thread) int32_t etMemContextS;
extern Allocator* Scaleform_Memory_pGlobalHeap;

Object* PipboyHolotapeMenu_ctor(Object* object, const ObjectDefinition* definition);

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

Object* TMenuFactory_CreateMenu(const ObjectDefinition* definition)
{
    AllocationContextScope scope;
    scope.Enter(0x42);

    Allocator* allocator = Scaleform_Memory_pGlobalHeap;
    Object* object = allocator->dispatch->allocate(allocator, 0x110, 0);
    if (object)
    {
        Object* initialized = PipboyHolotapeMenu_ctor(object, definition);
        scope.Leave();
        return initialized;
    }

    scope.Leave();
    return 0;
}
}   // namespace f4m_140b848e0

// @f4 0x140b84a60
// PipboyHolotapeMenu::ProcessCancel   holotapemenu.cpp:555
namespace f4m_140b84a70 {
extern "C" void* InterfaceStrings_QPipboyMenu();
extern "C" void BSUIMessageData_SendUIBoolMessage(void* self, int mode, uint8_t flag);
extern "C" void* InterfaceStrings_QPipboyHolotapeMenu();
extern "C" void UIMessageQueue_AddMessage(void* self, void* arg, int mode);
extern "C" void* DAT_1458d0ac8;

struct FUN_140b84a70_Struct {
    uint8_t unk00[0x108];
    uint8_t unk108;
};

extern "C" void PipboyHolotapeMenu_ProcessCancel(FUN_140b84a70_Struct* self)
{
    if (self->unk108 == 0) {
        void* obj = InterfaceStrings_QPipboyMenu();
        BSUIMessageData_SendUIBoolMessage(obj, 1, 1);
    }
    void* global = DAT_1458d0ac8;
    void* result = InterfaceStrings_QPipboyHolotapeMenu();
    UIMessageQueue_AddMessage(global, result, 3);
}
}   // namespace f4m_140b84a70

// @f4 0x140b84ab0
// TerminalHolotapeMenu::ProcessCancel   holotapemenu.cpp:587
namespace f4m_140b84ac0 {
char* InterfaceStrings_QTerminalHolotapeMenu();
void UIMessageQueue_AddMessage(char*, char*, uint32_t);
void UIUtils_PlayMenuSound(const char*);
void TerminalMenuUtils_StopHolotapeMovie(char*);
extern char* DAT_1458d0ac8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void TerminalHolotapeMenu_ProcessCancel(char* arg0)
{
    char* value1 = DAT_1458d0ac8;
    char* result2 = InterfaceStrings_QTerminalHolotapeMenu();
    UIMessageQueue_AddMessage(value1, result2, 3);
    UIUtils_PlayMenuSound("UITerminalHolotapeProgramQuit");
    char* value5 = *reinterpret_cast<char**>((arg0 + 0x40));
    TerminalMenuUtils_StopHolotapeMovie(value5);
}
}   // namespace f4m_140b84ac0

// @f4 0x140b84b00
// HolotapeMenu::ProcessChatterImpl   holotapemenu.h:56
namespace f4m_140b84b10 {
class HolotapeMenu;

// src: RTTI (slot 21 of HolotapeMenu's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void HolotapeMenu_ProcessChatterImpl(HolotapeMenu* object)
{
}
}   // namespace f4m_140b84b10

// @f4 0x142a86c00
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a86c10 {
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
}   // namespace f4m_142a86c10

// @f4 0x142a86c30
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a86c40 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a86c40

// @f4 0x142a86c40
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a86c50 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a86c50()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a86c50

// @f4 0x142a86c90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a86ca0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a86ca0

// @f4 0x142a86ca0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a86cb0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a86cb0

// @f4 0x142a86cb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTrait   bsresourcestreamer.h:162
namespace f4m_142a86cc0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a86cc0

// @f4 0x142a86cc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a86cd0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a86cd0

// @f4 0x142a86cd0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a86ce0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_5();

void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a86ce0

// @f4 0x142a86ce0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a86cf0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_6();

void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a86cf0

// @f4 0x142a86cf0
// `dynamic initializer for 'HolotapeMenu::QuitMinigameMenuTitleKeySC''   holotapemenu.cpp:42
namespace f4m_142a86d00 {
struct BSFixedString;
extern BSFixedString HolotapeMenu_QuitMinigameMenuTitleKeySC;
void BSFixedStringCS_ctor(BSFixedString* string, const char* text);
void destroy_QuitMinigameMenuTitleKeySC();
int atexit_f(void (*function)());

// Builds the global "$LeaveMinigame" string and schedules its release.  src: STRING "$LeaveMinigame"
int init_QuitMinigameMenuTitleKeySC()
{
    BSFixedStringCS_ctor(&HolotapeMenu_QuitMinigameMenuTitleKeySC, "$LeaveMinigame");
    return atexit_f(destroy_QuitMinigameMenuTitleKeySC);
}
}   // namespace f4m_142a86d00

// @f4 0x142a86d20
// `dynamic initializer for 'HolotapeMenu::strHolotapePath''   holotapemenu.cpp:41
namespace f4m_142a86d30 {
struct GlobalObject;
extern GlobalObject HolotapeMenu_strHolotapePath;
void BSFixedString_ctor_3(GlobalObject* object);
void destroy_strHolotapePath();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_strHolotapePath()
{
    BSFixedString_ctor_3(&HolotapeMenu_strHolotapePath);
    return atexit_f(destroy_strHolotapePath);
}
}   // namespace f4m_142a86d30

// @f4 0x142a86d40
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a86d50 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a86d50

// @f4 0x142a86d60
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a86d70 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a86d70

// @f4 0x142a86d80
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a86d90 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a86d90

// @f4 0x142a86d90
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a86da0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a86da0

// @f4 0x142a86db0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a86dc0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a86dc0

// @f4 0x142a86dd0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a86de0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a86de0

// @f4 0x142a86df0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a86e00 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a86e00

// @f4 0x142a86e10
// `dynamic initializer for 'g_PipboyHolotapeMenuFactory''   holotapemenu.cpp:613
namespace f4m_142a86e20 {
extern "C" void* DAT_1458d0898;
extern "C" char DAT_145a66dd0;
extern "C" void* UI_ctor(void* p);
extern "C" void UI_RegisterMenu(void* p, const char* name, void (*fn)(), int flags);
extern "C" void TMenuFactory_CreateMenu();

void init_g_PipboyHolotapeMenuFactory()
{
    void* p = DAT_1458d0898;
    if (!p) {
        p = UI_ctor(&DAT_145a66dd0);
        DAT_1458d0898 = p;
    }
    UI_RegisterMenu(p, "PipboyHolotapeMenu", TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142a86e20

// @f4 0x142a86e50
// `dynamic initializer for 'g_TerminalHolotapeMenuFactory''   holotapemenu.cpp:614
namespace f4m_142a86e60 {
extern "C" void* DAT_1458d0898;
extern "C" char DAT_145a66dd0;
extern "C" void* UI_ctor(void* p);
extern "C" void UI_RegisterMenu(void* p, const char* name, void (*fn)(), int flags);
extern "C" void TMenuFactory_CreateMenu_2();

void init_g_TerminalHolotapeMenuFactory()
{
    void* p = DAT_1458d0898;
    if (!p) {
        p = UI_ctor(&DAT_145a66dd0);
        DAT_1458d0898 = p;
    }
    UI_RegisterMenu(p, "TerminalHolotapeMenu", TMenuFactory_CreateMenu_2, 0);
}
}   // namespace f4m_142a86e60

// @f4 0x142a86e90
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a86ea0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a67e54;
extern float DAT_145a67e58;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a67e54 = fBS2HkScaleSC_f;
    DAT_145a67e58 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a86ea0

// @f4 0x142a86ec0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a86ed0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a67e44;
extern float DAT_145a67e48;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a67e44 = fHk2BSScaleSC;
    DAT_145a67e48 = fHk2BSScaleSC;
}
}   // namespace f4m_142a86ed0

// @f4 0x142bce520
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bce530 {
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
void DestroyNiPtrArray_142bce530() {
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
}   // namespace f4m_142bce530

// @f4 0x142bce580
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bce590 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bce590

// @f4 0x142bce590
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bce5a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bce5a0

// @f4 0x142bce5a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142bce5b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bce5b0

// @f4 0x142bce5b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bce5c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bce5c0

// @f4 0x142bce5c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bce5d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bce5d0

// @f4 0x142bce5d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bce5e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bce5e0

// @f4 0x142bce5e0
// `dynamic atexit destructor for 'HolotapeMenu::QuitMinigameMenuTitleKeySC''
namespace f4m_142bce5f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HolotapeMenu_QuitMinigameMenuTitleKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_QuitMinigameMenuTitleKeySC() { BSFixedStringCS_dtor(&HolotapeMenu_QuitMinigameMenuTitleKeySC); }
}   // namespace f4m_142bce5f0

// @f4 0x142bce5f0
// `dynamic atexit destructor for 'HolotapeMenu::strHolotapePath''
namespace f4m_142bce600 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HolotapeMenu_strHolotapePath;
void BSFixedString_dtor(void *object);

void destroy_strHolotapePath() { BSFixedString_dtor(&HolotapeMenu_strHolotapePath); }
}   // namespace f4m_142bce600
