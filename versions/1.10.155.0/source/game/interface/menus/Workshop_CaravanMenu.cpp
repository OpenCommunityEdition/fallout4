#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include <xmmintrin.h>
#include "Setting.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <atomic>
#include <stdint.h>
#include <cstdint>
#include <new>
#include <string.h>

// @f4 0x140c00a00
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c00a10 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c00a10

// @f4 0x140c00a50
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c00a60 {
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
}   // namespace f4m_140c00a60

// @f4 0x140c00c50
// Workshop_CaravanMenu::~Workshop_CaravanMenu   workshop_caravanmenu.cpp:324
namespace f4m_140c00c60 {
extern "C" void* DAT_142d29e58;
extern "C" void* DAT_142d29f08;
extern "C" void* HUDMode_QWorkshopCaravanMode();
extern "C" void SendHUDMessage_PopHudMode(void* self);
extern "C" void nsWS_Caravan_MessageData_dtor(void* self);
extern "C" void GameMenuBase_dtor(void* self);

extern "C" void Workshop_CaravanMenu_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142d29e58;
    *reinterpret_cast<void**>(p + 0x10) = &DAT_142d29f08;
    void* obj = HUDMode_QWorkshopCaravanMode();
    SendHUDMessage_PopHudMode(obj);
    nsWS_Caravan_MessageData_dtor(p + 0xE0);
    GameMenuBase_dtor(p);
}
}   // namespace f4m_140c00c60

// @f4 0x140c00f10
// Workshop_CaravanMenu::MapCodeObjectFunctions   workshop_caravanmenu.cpp:374
namespace f4m_140c00f20 {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void Workshop_CaravanMenu_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "populateCaravanList", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "onLocationConfirm", 1);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "closeMenu", 2);
}
}   // namespace f4m_140c00f20

// @f4 0x140c01410
// <lambda_2f8dd3ac9e94907fce457cf155bcecc8>::operator()   bgsbasealias.h:166
namespace f4m_140c01420 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// lambda_2f8dd3ac_op_call: notify the optional object, then report success.
int lambda_2f8dd3ac_op_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140c01420

// @f4 0x140c01440
// <lambda_2f8dd3ac9e94907fce457cf155bcecc8>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_140c01450 {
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
int lambda_2f8dd3ac(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140c01450

// @f4 0x140c01820
// <lambda_68481d895b0608c25fd6435dd0ff3933>::operator()   workshop_caravanmenu.cpp:250
namespace f4m_140c01830 {

class BGSLocation;
class HandleManager;

template <class TRefObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TRefObject* pObject) : m_pObject(pObject) {}

    operator TRefObject*() const { return m_pObject; }
    TRefObject* operator->() const { return m_pObject; }
    TRefObject& operator*() const { return *m_pObject; }

    TRefObject* m_pObject;
};

template <class TRef, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<TRef, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<TRef>& pointer) throw();  // Q14: declared nothrow; the game has no exception frame here
};

// src: PC_PDB_2019 (the handle smart pointer the lookup fills; it drops its reference on destruction)
template <class TManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    ~BSPointerHandleSmartPointer() throw()  // Q14: declared nothrow; the game has no exception frame here
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

namespace Workshop
{
    bool IsWorkshopActi(const TESObjectREFR& arRef);
    const BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>& QAllWorkshopsArray();
}

extern const float DAT_143730f28;    // the distance below which another workshop counts as near
extern const __m128 DirectX_g_XMInfinity;   // the zero vector the length is masked against

// src: PC_PDB_2019 0x140c01830
struct lambda_68481d895b0608c25fd6435dd0ff3933
{
    unsigned int& count;

    bool operator()(TESObjectREFR*, BGSLocation*, TESObjectREFR* apScriptRef) const;
};

bool lambda_68481d895b0608c25fd6435dd0ff3933::operator()(TESObjectREFR*, BGSLocation*, TESObjectREFR* apScriptRef) const
{
    if (!Workshop::IsWorkshopActi(*apScriptRef)) {
        ++count;
    } else {
        const BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>& rWorkshops = Workshop::QAllWorkshopsArray();
        typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > WorkshopHandle;
        const WorkshopHandle* pBegin = rWorkshops.size == 0 ? 0 : static_cast<const WorkshopHandle*>(rWorkshops.data);
        const WorkshopHandle* pEnd = rWorkshops.size == 0 ? 0 : static_cast<const WorkshopHandle*>(rWorkshops.data) + rWorkshops.size;
        bool bFound = false;
        for (const WorkshopHandle* pWorkshop = pBegin; pWorkshop != pEnd; ++pWorkshop) {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spcheckWorkshop;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(*pWorkshop, spcheckWorkshop);
            if (spcheckWorkshop != apScriptRef) {
                __m128 vDelta = _mm_sub_ps(_mm_load_ps(&spcheckWorkshop->data.Location.x), _mm_load_ps(&apScriptRef->data.Location.x));
                __m128 vSaved;   // Q14: the saved position difference, kept for the bytes (no such local is listed)
                _mm_store_ps((float*)&vSaved, vDelta);
                __m128 vSum = _mm_mul_ps(vDelta, vDelta);
                __m128 vPart = _mm_shuffle_ps(vSum, vSum, 0x66);
                vSum = _mm_add_ss(vSum, vPart);
                vPart = _mm_shuffle_ps(vPart, vPart, 0x55);
                vSum = _mm_add_ss(vSum, vPart);
                vSum = _mm_shuffle_ps(vSum, vSum, 0);
                __m128 vLength = _mm_sqrt_ps(vSum);
                vLength = _mm_and_ps(_mm_cmpneq_ps(DirectX_g_XMInfinity, vLength), vLength);
                float fDistance = _mm_cvtss_f32(vLength);
                if (!(fDistance >= DAT_143730f28)) {
                    bFound = true;
                    break;
                }
            }
        }
        if (bFound)
            ++count;
    }
    return true;
}
}   // namespace f4m_140c01830

// @f4 0x140c019a0
// <lambda_830a8caa0c7b4d97ea59150812389743>::operator()   workshop_caravanmenu.cpp:397
namespace f4m_140c019b0 {
namespace Scaleform {
namespace GFx {

class Movie;

// src: Scaleform GFx value representation and member names.
class __declspec(align(16)) Value
{
public:
    enum ValueType : unsigned int
    {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };

    class ObjectInterface
    {
    public:
        unsigned int GetArraySize(void* data) const;
        void ObjectRelease(Value* value, void* data);
        bool PushBack(void* data, const Value& value);
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
    };

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    void ReleaseManagedValue()
    {
        if (IsManagedValue())
            pObjectInterface->ObjectRelease(this, mValue.pData);
    }

    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value,
                                           (Type & VTC_TypeMask) == VT_DisplayObject);
    }

    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union
    {
        void* pData;
        const char* pString;
        unsigned char BValue;
        unsigned int UValue;
    } mValue;
    size_t DataAux;
};

}
}

// src: RTTI and modding community form layout.
class TESForm
{
public:
    virtual ~TESForm();

    void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned int formData;
};

// src: reasoned name for the optional form's identifier.
inline unsigned int GetFormID(const TESForm* form)
{
    if (form)
        return form->formID;
    return 0;
}

class TESObjectREFR;
class BGSLocation : public TESForm {};

// src: GetFullName and IsFormReserved symbols.
class TESFullName
{
public:
    static const char* GetFullName(const TESForm* form);
};

class TESQuest
{
public:
    static bool IsFormReserved(unsigned int formID);
};

// src: RTTI and modding community actor value layout.
class ActorValueInfo;

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
};

// src: RTTI base classes for world references.
class BSHandleRefObject : public NiRefObject {};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase
{
protected:
    ActorValueOwner actorValueOwner;
};

class Actor : public TESObjectREFR {};
class PlayerCharacter : public Actor
{
public:
    const ActorValueOwner& GetActorValueOwner() const { return actorValueOwner; }
};

class ActorValue
{
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

public:
    ActorValueInfo* charisma;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: RTTI. Member names describe their roles when building the destination list.
class Workshop_CaravanMenu
{
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

public:
    Scaleform::GFx::Movie* movie;

private:
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

public:
    TESObjectREFR* sourceWorkshop;

private:
    uint64_t : 64;
    uint64_t : 64;

public:
    BGSLocation* selectedLocation;

private:
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint32_t : 32;

public:
    bool checkReservations;
};

extern SettingT<GameSettingCollection> iWorkshopSettlerPopulationMax; // src: setting name
extern TESObjectREFR* DAT_1459d73c0;
extern PlayerCharacter* pPlayer;

extern unsigned int Workshop_GetPopulation(const TESForm* workshop);
extern void GFx_Movie_CreateObject(Scaleform::GFx::Movie* movie, Scaleform::GFx::Value* value,
                          const char* className, const Scaleform::GFx::Value* args,
                          unsigned int argCount);

// src: PC_PDB_2019 0x140c019b0
struct lambda_830a8caa0c7b4d97ea59150812389743
{
    Workshop_CaravanMenu* menu;
    unsigned int* selectedIndex;
    Scaleform::GFx::Value* destinations;

    bool operator()(const TESForm* apWorkshop, const BGSLocation* apLocation, bool) const;
};

// src: PC_PDB_2019 0x140c019b0
bool lambda_830a8caa0c7b4d97ea59150812389743::operator()(
    const TESForm* apWorkshop, const BGSLocation* apLocation, bool) const
{
    using Scaleform::GFx::Value;

    if (apLocation == menu->selectedLocation)
        *selectedIndex = destinations->GetArraySize();

    Value obj;
    obj.pObjectInterface = nullptr;
    obj.Type = Value::VT_Undefined;
    GFx_Movie_CreateObject(menu->movie, &obj, nullptr, nullptr, 0);

    {
        Value text;
        text.mValue.pString = TESFullName::GetFullName(apLocation);
        text.pObjectInterface = nullptr;
        text.Type = Value::VT_String;
        obj.SetMember("text", text);
        text.ReleaseManagedValue();
    }

    bool isReserved = false;
    if (menu->checkReservations)
        isReserved = TESQuest::IsFormReserved(apWorkshop->formID);

    unsigned int isFull;
    if (menu->sourceWorkshop == DAT_1459d73c0)
    {
        const int baseLimit = iWorkshopSettlerPopulationMax.uValue.i;
        const ActorValueOwner& owner = pPlayer->GetActorValueOwner();
        const ActorValueInfo* charisma = BSTSingletonImplicit<ActorValue>::QInstance().charisma;
        if (static_cast<float>(Workshop_GetPopulation(apWorkshop)) >=
            owner.GetActorValue(*charisma) + static_cast<float>(baseLimit))
        {
            isFull = 1;
            goto populationChecked;
        }
    }
    isFull = 0;

populationChecked:
    // Q14: Share the disabled field write across both population outcomes.
    {
        Value disabled;
        disabled.mValue.BValue = static_cast<unsigned char>(isFull | static_cast<unsigned int>(isReserved));
        disabled.pObjectInterface = nullptr;
        disabled.Type = Value::VT_Boolean;
        obj.SetMember("disabled", disabled);
        disabled.ReleaseManagedValue();
    }

    {
        Value formID;
        formID.mValue.UValue = GetFormID(apLocation);
        formID.pObjectInterface = nullptr;
        formID.Type = Value::VT_UInt;
        obj.SetMember("formID", formID);
        formID.ReleaseManagedValue();
    }

    destinations->PushBack(obj);
    obj.ReleaseManagedValue();
    return true;
}
}   // namespace f4m_140c019b0

// @f4 0x140c01c50
// <lambda_79b75940e9f9b6b5532f64fce0dfe986>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c01c60 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_79b75940_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140c01c60

// @f4 0x140c01cd0
// <lambda_1545978cc909ed0eabe5febc2cbe4fb3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c01ce0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_1545978c_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c01ce0

// @f4 0x140c01d50
// <lambda_aef0768a1a8550baf37883b784e1ed53>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c01d60 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_aef0768a_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c01d60

// @f4 0x140c01dc0
// BSScript::Internal::CreateVarFromValue<BGSLocation>   bsscripttypetraitsobject.inl:44
namespace f4m_140c01dd0 {
struct RefCounted {
    virtual void DeleteThis(uint32_t flag);

    long refCount;

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }
};

// An eight byte type descriptor: the type code and a reserved word.
union TypeDesc {
    uint64_t raw;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    TypeDesc() {}

    explicit TypeDesc(uint32_t code) { Init(code); }

    void Init(uint32_t code) {
        raw = 0;
        value.type = code;
    }
};

// A script variable: type descriptor and an eight byte value.
struct Variable {
    TypeDesc type;
    uint64_t data;

    Variable() : type(0) { data = 0; }
};

struct VariableValue {
    TypeDesc type;
    uint64_t data;
};

struct Info {
    uint8_t field_00[0x10];
    uint8_t field_10[8];
};

struct Factory {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void* slot_07(uint32_t code, void* name);
};

struct Context {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual bool slot_09(uint32_t code, RefCounted** out);
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void slot_0c();
    virtual void slot_0d();
    virtual void slot_0e();
    virtual void slot_0f();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual bool slot_17(void* key, RefCounted** out);
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_1a();
    virtual void slot_1b();
    virtual void slot_1c();
    virtual void slot_1d();
    virtual void slot_1e();
    virtual bool slot_1f(void* handle, void* key, void* arg, RefCounted** out, bool flag);
    virtual void slot_20();
    virtual void slot_21();
    virtual void slot_22();
    virtual void slot_23();
    virtual void slot_24();
    virtual void slot_25();
    virtual void slot_26();
    virtual void slot_27();
    virtual void slot_28();
    virtual void slot_29();
    virtual void slot_2a();
    virtual void slot_2b();
    virtual void slot_2c();
    virtual void slot_2d();
    virtual void slot_2e();
    virtual void slot_2f();
    virtual void slot_30();
    virtual void slot_31();
    virtual void slot_32();
    virtual Factory* slot_33();
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;

TypeDesc* BSScript_TypeInfo_ctor(TypeDesc* result, RefCounted** object, int flag);
Info* BSScript_TypeInfo_GetObjectTypeInfo(TypeDesc* type);
void* BSFixedString_QString(void* key);
void BSScript_Internal_BindCObject(RefCounted** object, void* name, Factory* factory, Context* context);
TypeDesc* BSScript_TypeInfo_ctor_2(TypeDesc* result, Info* info, int flag);
void BSScript_Variable_Cleanup(VariableValue* variable);
void BSScript_Variable_FromObject(Variable* variable, RefCounted** object);
int BSScript_Object_DecRef(RefCounted* object);
void BSScript_Object_dtor(RefCounted* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Drops one reference and frees the object when it was the last.
inline void ReleaseObject(RefCounted* object)
{
    if (object != 0) {
        if (BSScript_Object_DecRef(object) == 0) {
            BSScript_Object_dtor(object);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, object, false);
        }
    }
}
// Finds or builds an object for a name and stores it in a variable.
Variable BSScript_Internal_CreateVarFromValue(void* name, Context* context)
{
    Variable result;
    if (name != 0) {
        RefCounted* owner = 0;
        TypeDesc buffer;
        TypeDesc one;
        TypeDesc* source;
        if (context->slot_09(0x6b, &owner)) {
            source = BSScript_TypeInfo_ctor(&buffer, &owner, 0);
        } else {
            one.Init(1);
            source = &one;
        }
        TypeDesc type = *source;
        if (owner != 0)
            owner->DecRef();
        Info* info = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        RefCounted* found = 0;
        void* handle = context->slot_33()->slot_07(0x6b, name);
        void* key = BSFixedString_QString(&info->field_10);
        if (!context->slot_1f(handle, key, 0, &found, false)) {
            if (context->slot_17(&info->field_10, &found)) {
                if (found != 0)
                    BSScript_Internal_BindCObject(&found, name, context->slot_33(), context);
            }
        }
        if (found != 0) {
            TypeDesc other;
            TypeDesc newType = *BSScript_TypeInfo_ctor_2(&other, info, 0);
            VariableValue old;
            old.type = result.type;
            result.type = newType;
            old.data = result.data;
            result.data = 0;
            BSScript_Variable_Cleanup(&old);
            BSScript_Variable_FromObject(&result, &found);
        }
        ReleaseObject(found);
    }
    return result;
}
}   // namespace f4m_140c01dd0

// @f4 0x140c02010
// <lambda_378a8eb0dea9d284ab3d8928ef5395fd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c02020 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_378a8eb0_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c02020

// @f4 0x140c02030
// <lambda_378a8eb0dea9d284ab3d8928ef5395fd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c02040 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_378a8eb0(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c02040

// @f4 0x140c02080
// <lambda_b3e6f338549bf710a6ba460750cff0c2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c02090 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b3e6f338_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c02090

// @f4 0x140c020d0
// <lambda_b3e6f338549bf710a6ba460750cff0c2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c020e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b3e6f338(ManagedObject* const& object)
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
}   // namespace f4m_140c020e0

// @f4 0x140c02130
// <lambda_60e3b341b1828bf62d23008e1026fcaa>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c02140 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c02140 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c02140 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c02140* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140c02140* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_60e3b341_op_call(void* context, Entry140c02140** item)
{
    EntryManager140c02140* manager = DAT_1458cd0a0;
    Entry140c02140* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c02140

// @f4 0x140c02180
// <lambda_60e3b341b1828bf62d23008e1026fcaa>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c02190 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_60e3b341(ManagedObject* const& object)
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
}   // namespace f4m_140c02190

// @f4 0x140c02c00
// BSScript::Internal::BindCObject<BGSLocation>   bsscripttypetraitsobject.inl:21
namespace f4m_140c02c10 {
struct Ref_140c02c10 {
    virtual ~Ref_140c02c10() {}
    volatile long refCount;
    uint32_t unk0c;
    uint64_t val;

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct A1_140c02c10 {
    uint64_t unk00;
    Ref_140c02c10* ref;
};

struct A3_140c02c10 {
    virtual void V0() {}
    virtual bool V1(uint32_t, void*) { return false; }
    virtual void V2() {}
    virtual void V3() {}
    virtual void V4() {}
    virtual void V5() {}
    virtual void* V6() { return 0; }
    virtual void* V7(uint32_t, void*) { return 0; }
};

struct A4_140c02c10 {
    virtual void V0() {}
    virtual void V1() {}
    virtual void V2() {}
    virtual void V3() {}
    virtual void V4() {}
    virtual void V5() {}
    virtual void V6() {}
    virtual void V7() {}
    virtual void V8() {}
    virtual void V9() {}
    virtual void V10() {}
    virtual void V11() {}
    virtual bool V12(void*, uint32_t*) { return false; }
    virtual void V13() {}
    virtual void V14() {}
    virtual void V15() {}
    virtual void V16() {}
    virtual void V17() {}
    virtual void V18() {}
    virtual void V19() {}
    virtual void V20() {}
    virtual void V21() {}
    virtual void V22() {}
    virtual void V23() {}
    virtual void V24() {}
    virtual void V25() {}
    virtual void V26() {}
    virtual void V27() {}
    virtual void V28() {}
    virtual void V29() {}
    virtual void V30() {}
    virtual void V31() {}
    virtual void V32() {}
    virtual void V33() {}
    virtual void V34() {}
    virtual void V35() {}
    virtual void V36() {}
    virtual void V37() {}
    virtual void V38() {}
    virtual void V39() {}
    virtual void V40() {}
    virtual void V41() {}
    virtual void V42() {}
    virtual void V43() {}
    virtual void V44() {}
    virtual void V45() {}
    virtual void V46() {}
    virtual void V47() {}
    virtual void V48() {}
    virtual void V49() {}
    virtual void V50() {}
    virtual void V51() {}
    virtual void V52() {}
    virtual void* V53() { return 0; }
};

extern void BSScript_ObjectBindPolicy_BindObject(void* obj, A1_140c02c10** a1, void* p);

void BSScript_Internal_BindCObject(A1_140c02c10** a1, void* a2, A3_140c02c10* a3, A4_140c02c10* a4) {
    Ref_140c02c10* sp = 0;
    uint32_t tmp = 0;
    if ((*a1)->ref) {
        sp = (*a1)->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (a4->V12(&sp->val, &tmp)) {
        void* p = a3->V7(0x6b, a2);
        if (a3->V1(tmp, p) || p == a3->V6()) {
            BSScript_ObjectBindPolicy_BindObject(a4->V53(), a1, p);
        }
    }
    if (sp) {
        sp->DecRef();
    }
}
}   // namespace f4m_140c02c10

// @f4 0x140c02cf0
// <lambda_2a8c18b858412556d7071044bd997744>::operator()   workshop_caravanmenu.cpp:101
namespace f4m_140c02d00 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_2a8c18b8_op_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>(value1);
    char* value3 = *reinterpret_cast<char**>((value2 + 0x50));
    uint8_t result4 = (*reinterpret_cast<uint8_t (***)(char*, char*, uint32_t)>((value2 + 0x50)))[1]((value2 + 0x50), arg1, 0);
    if (result4 != 0) {
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        *reinterpret_cast<uint8_t*>(value5) = 1;
    }
    char* value7 = *reinterpret_cast<char**>((arg0 + 0x8));
    uint8_t value8 = *reinterpret_cast<uint8_t*>(value7);
    bool value9 = value8 == 0;
    return value9;
}
}   // namespace f4m_140c02d00

// @f4 0x140c02d50
// <lambda_e850dae1018706618b6fadb17a5d27df>::operator()   workshop_caravanmenu.cpp:115
namespace f4m_140c02d60 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_e850dae1_op_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>(value1);
    char* value3 = *reinterpret_cast<char**>((value2 + 0x50));
    uint8_t result4 = (*reinterpret_cast<uint8_t (***)(char*, char*, uint32_t)>((value2 + 0x50)))[1]((value2 + 0x50), arg1, 0);
    if (result4 != 0) {
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        *reinterpret_cast<uint8_t*>(value5) = 1;
    }
    char* value7 = *reinterpret_cast<char**>((arg0 + 0x8));
    uint8_t value8 = *reinterpret_cast<uint8_t*>(value7);
    bool value9 = value8 == 0;
    return value9;
}
}   // namespace f4m_140c02d60

// @f4 0x140c02f90
// <lambda_e7c2bb6bc47c891deb66d14368fe7f12>::operator()   workshop_caravanmenu.cpp:101
namespace f4m_140c02fa0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_e7c2bb6b_op_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>(value1);
    char* value3 = *reinterpret_cast<char**>((value2 + 0x50));
    uint8_t result4 = (*reinterpret_cast<uint8_t (***)(char*, char*, uint32_t)>((value2 + 0x50)))[1]((value2 + 0x50), arg1, 0);
    if (result4 != 0) {
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        *reinterpret_cast<uint8_t*>(value5) = 1;
    }
    char* value7 = *reinterpret_cast<char**>((arg0 + 0x8));
    uint8_t value8 = *reinterpret_cast<uint8_t*>(value7);
    bool value9 = value8 == 0;
    return value9;
}
}   // namespace f4m_140c02fa0

// @f4 0x140c02ff0
// <lambda_b032e544f6fd314fed7bcee6afbface0>::operator()   workshop_caravanmenu.cpp:115
namespace f4m_140c03000 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_b032e544_op_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>(value1);
    char* value3 = *reinterpret_cast<char**>((value2 + 0x50));
    uint8_t result4 = (*reinterpret_cast<uint8_t (***)(char*, char*, uint32_t)>((value2 + 0x50)))[1]((value2 + 0x50), arg1, 0);
    if (result4 != 0) {
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        *reinterpret_cast<uint8_t*>(value5) = 1;
    }
    char* value7 = *reinterpret_cast<char**>((arg0 + 0x8));
    uint8_t value8 = *reinterpret_cast<uint8_t*>(value7);
    bool value9 = value8 == 0;
    return value9;
}
}   // namespace f4m_140c03000

// @f4 0x140c03250
// std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >::operator=<Workshop_CaravanMenu::FXWorkshopCaravanMenu,std::default_delete<Workshop_CaravanMenu::FXWorkshopCaravanMenu> >   memory:1369
namespace f4m_140c03260 {
struct FUN_140b298e0_Struct {
    void* unk00;
};

extern "C" FUN_140b298e0_Struct* std_unique_ptr_op_assign(FUN_140b298e0_Struct* self, void** other)
{
    void* incoming = *other;
    *other = nullptr;
    void* current = self->unk00;
    if (incoming != current) {
        if (current != nullptr) {
            void** vtable = *reinterpret_cast<void***>(current);
            typedef void (*ReleaseFunc)(void*, int);
            ReleaseFunc release = reinterpret_cast<ReleaseFunc>(vtable[0]);
            release(current, 1);
        }
        self->unk00 = incoming;
    }
    return self;
}
}   // namespace f4m_140c03260

// @f4 0x140c03290
// UIMessageQueue::AddMessage<nsWS_Caravan::MessageData>   uimessagequeue.h:69
namespace f4m_140c032a0 {
// UIMessageQueue::AddMessage<nsWS_Caravan::MessageData>  // src: PDB 1.10.155

extern const unsigned char DAT_142c894f8[];

void BSSpinLock_Lock(BSSpinLock* lock, const char* formal);  // BSSpinLock::Lock  // src: PDB 1.10.155
void UIMessage_SetMenuAndType(void* message, const void* menu, uint32_t type);  // UIMessage::SetMenuAndType  // src: PDB 1.10.155

struct UIMessage
{
    virtual ~UIMessage() {}
};

struct CaravanMessageData : UIMessage
{
};

struct MessageHolder
{
    CaravanMessageData* message;
};

// BSTSmallArrayHeapAllocatorCore  // src: PDB 1.10.155
struct SmallArrayCore
{
    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union Buffer
    {
        CaravanMessageData* internal[64];
        void* pExternal;
    } buffer;
};

struct SmallMessageArray
{
    SmallArrayCore core;
    BSTArrayBase base;
};

struct SmallArrayFunctor
{
    const void* vftable;
    SmallMessageArray* allocator;
};

struct UIMessageQueue
{
    char instanceData[8];
    SmallMessageArray messages;
    BSSpinLock uiMessagesLock;
};

struct ScopedLock
{
    BSSpinLock* lock;
    ScopedLock(UIMessageQueue* queue) : lock(&queue->uiMessagesLock) {}
};

void UIMessageQueue_AddMessage(UIMessageQueue* this_, const void* arMenu, uint32_t aeType, MessageHolder* aspMessage)
{
    ScopedLock guard(this_);
    BSSpinLock_Lock(guard.lock, nullptr);

    UIMessage_SetMenuAndType(aspMessage->message, arMenu, aeType);

    CaravanMessageData* myPtr = aspMessage->message;
    SmallMessageArray* pMessages = &this_->messages;
    aspMessage->message = nullptr;

    uint32_t uiAllocSize = pMessages->core.uiAllocSize;

    SmallArrayFunctor arFunctor;
    arFunctor.vftable = DAT_142c894f8;
    arFunctor.allocator = pMessages;

    uint32_t index = pMessages->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&arFunctor), uiAllocSize, 8);

    CaravanMessageData** buffer = pMessages->core.uiUsingInternalBuffer != 0
        ? pMessages->core.buffer.internal
        : static_cast<CaravanMessageData**>(pMessages->core.buffer.pExternal);

    CaravanMessageData** slot = buffer + index;
    if (slot != nullptr) {
        *slot = myPtr;
    } else if (myPtr != nullptr) {
        delete myPtr;
    }

    if (guard.lock != nullptr)
    {
        long lockCount = static_cast<long>(guard.lock->lockCount);
        if (lockCount - 1 == 0)
        {
            guard.lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&guard.lock->lockCount, 0, lockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&guard.lock->lockCount);
        }
    }
}
}   // namespace f4m_140c032a0

// @f4 0x140c03380
// UIMessageDataFactory::CreateT<nsWS_Caravan::MessageData>   iuimessagedata.h:32
namespace f4m_140c03390 {
struct Result1;
struct Object;

struct Result1
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	char pad1c[0x24];
	unsigned __int64 u40;
	char pad48[0x8];
	unsigned __int64 u50;
	unsigned int u58;
};

struct Object
{
	Result1* p0;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d29e08[];
void MemoryManager_UpdateInitState(void*, void*);
void UIMessage_ctor(Result1*);
void nsWS_Caravan_MessageData_Clear(Result1*);

Object* UIMessageDataFactory_CreateT(Object* apThis)
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x68, 0, false));
	if (r1)
	{
	UIMessage_ctor(r1);
	r1->pVtable = DAT_142d29e08;
	r1->u18 = 0;
	r1->u40 = 0;
	r1->u50 = 0;
	r1->u58 = 0;
	nsWS_Caravan_MessageData_Clear(r1);
	apThis->p0 = r1;
	return apThis;
	}
	apThis->p0 = r1;
	return apThis;
}
}   // namespace f4m_140c03390

// @f4 0x140c03420
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ForEach<<lambda_48aeedab92ba05d92af2b3787a010dd6> >   bstarray.h:688
namespace f4m_140c03430 {
// Predicate applied to one array element; returns 1 on success.
extern int lambda_48aeedab_op_call(void* context, int32_t* item);

// The game's dynamic array: heap allocator block followed by the base count.
struct ItemArray
{
    BSTArrayHeapAllocator allocator;  // data @ 0x00, capacity @ 0x08
    BSTArrayBase base;                // size @ 0x10

    int32_t* begin() const { return base.size == 0 ? 0 : static_cast<int32_t*>(allocator.data); }
    int32_t* end() const { return base.size == 0 ? 0 : static_cast<int32_t*>(allocator.data) + base.size; }
};

// BSTArray_ForEach: walks the array until the predicate reports a failure.
int BSTArray_ForEach(ItemArray* items, void* context)
{
    int32_t* it = items->begin();
    int32_t* end = items->end();
    int result = 1;
    while (it != end && (result = lambda_48aeedab_op_call(context, it)) == 1)
        ++it;
    return result;
}
}   // namespace f4m_140c03430

// @f4 0x140c03490
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ForEach<<lambda_b3fdab52188025129b123df14126cced> >   bstarray.h:688
namespace f4m_140c034a0 {
int lambda_b3fdab52_op_call(void* visitor, uint32_t* item);

struct ItemList_140c034a0
{
    uint32_t* data;             // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    uint32_t* begin() { return size == 0 ? 0 : data; }
    uint32_t* end() { return size == 0 ? 0 : data + size; }
};

int BSTArray_ForEach_2(ItemList_140c034a0* list, void* visitor)
{
    uint32_t* it = list->begin();
    uint32_t* last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = lambda_b3fdab52_op_call(visitor, it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c034a0

// @f4 0x140c03500
// BGSListForm::ForEachInList<<lambda_2a8c18b858412556d7071044bd997744> >   bgslistform.h:87
namespace f4m_140c03510 {
struct Item
{
    uint8_t unknown000[1];
};

class Worker
{
public:
    virtual void unknown000();
    virtual bool unknown008(Item* item, uint8_t flags);
};

struct Container
{
    uint8_t unknown000[0x50];
    Worker worker;
};

struct Output
{
    Container** container;
    bool* flag;
};

class ItemArray
{
public:
    void BGSListForm_ForEachInList(Output* output);

    uint8_t unknown000[0x20];
    Item** data;
    uint8_t unknown028[0x8];
    uint32_t count;
};

void ItemArray::BGSListForm_ForEachInList(Output* output)
{
    Item** begin = count == 0 ? 0 : data;
    Item** end = count == 0 ? 0 : data + count;
    for (Item** element = begin; element != end; ++element)
    {
        if ((*output->container)->worker.unknown008(*element, 0))
            *output->flag = true;
        if (*output->flag)
            break;
    }
}
}   // namespace f4m_140c03510

// @f4 0x140c03580
// BGSListForm::ForEachInList<<lambda_b032e544f6fd314fed7bcee6afbface0> >   bgslistform.h:87
namespace f4m_140c03590 {
struct Item
{
    uint8_t unknown000[1];
};

class Worker
{
public:
    virtual void unknown000();
    virtual bool unknown008(Item* item, uint8_t flags);
};

struct Container
{
    uint8_t unknown000[0x50];
    Worker worker;
};

struct Output
{
    Container** container;
    bool* flag;
};

class ItemArray
{
public:
    void BGSListForm_ForEachInList_2(Output* output);

    uint8_t unknown000[0x20];
    Item** data;
    uint8_t unknown028[0x8];
    uint32_t count;
};

void ItemArray::BGSListForm_ForEachInList_2(Output* output)
{
    Item** begin = count == 0 ? 0 : data;
    Item** end = count == 0 ? 0 : data + count;
    for (Item** element = begin; element != end; ++element)
    {
        if ((*output->container)->worker.unknown008(*element, 0))
            *output->flag = true;
        if (*output->flag)
            break;
    }
}
}   // namespace f4m_140c03590

// @f4 0x140c03600
// BGSListForm::ForEachInList<<lambda_e7c2bb6bc47c891deb66d14368fe7f12> >   bgslistform.h:87
namespace f4m_140c03610 {
struct Item
{
    uint8_t unknown000[1];
};

class Worker
{
public:
    virtual void unknown000();
    virtual bool unknown008(Item* item, uint8_t flags);
};

struct Container
{
    uint8_t unknown000[0x50];
    Worker worker;
};

struct Output
{
    Container** container;
    bool* flag;
};

class ItemArray
{
public:
    void BGSListForm_ForEachInList_3(Output* output);

    uint8_t unknown000[0x20];
    Item** data;
    uint8_t unknown028[0x8];
    uint32_t count;
};

void ItemArray::BGSListForm_ForEachInList_3(Output* output)
{
    Item** begin = count == 0 ? 0 : data;
    Item** end = count == 0 ? 0 : data + count;
    for (Item** element = begin; element != end; ++element)
    {
        if ((*output->container)->worker.unknown008(*element, 0))
            *output->flag = true;
        if (*output->flag)
            break;
    }
}
}   // namespace f4m_140c03610

// @f4 0x140c03680
// BGSListForm::ForEachInList<<lambda_e850dae1018706618b6fadb17a5d27df> >   bgslistform.h:87
namespace f4m_140c03690 {
struct Item
{
    uint8_t unknown000[1];
};

class Worker
{
public:
    virtual void unknown000();
    virtual bool unknown008(Item* item, uint8_t flags);
};

struct Container
{
    uint8_t unknown000[0x50];
    Worker worker;
};

struct Output
{
    Container** container;
    bool* flag;
};

class ItemArray
{
public:
    void BGSListForm_ForEachInList_4(Output* output);

    uint8_t unknown000[0x20];
    Item** data;
    uint8_t unknown028[0x8];
    uint32_t count;
};

void ItemArray::BGSListForm_ForEachInList_4(Output* output)
{
    Item** begin = count == 0 ? 0 : data;
    Item** end = count == 0 ? 0 : data + count;
    for (Item** element = begin; element != end; ++element)
    {
        if ((*output->container)->worker.unknown008(*element, 0))
            *output->flag = true;
        if (*output->flag)
            break;
    }
}
}   // namespace f4m_140c03690

// @f4 0x140c03700
// nsWS_Caravan::ForEachValidWorkshop<<lambda_68481d895b0608c25fd6435dd0ff3933> >   workshop_caravanmenu.cpp:57
namespace f4m_140c03710 {
// nsWS_Caravan::ForEachValidWorkshop<<lambda_68481d895b0608c25fd6435dd0ff3933> >  // src: PC_PDB_2019 0x140c03710

extern "C" unsigned BSUntypedPointerHandle_hNull;
extern "C" unsigned __int64 DAT_1458dffb0;

struct RefCounted_3710
{
    void** vtable;
    long refCount;
};

struct Target_3710
{
    void* vtable;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    RefCounted_3710 ref;
};

struct Manager_3710
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned handle;
    unsigned unk1c;
};

struct SmartPointer_3710
{
    Target_3710* m_pObject;
};

struct CallArgs_3710
{
    Manager_3710* manager;
    void** result;
    unsigned* state;
    void** argument;
    Target_3710** target;
};

struct ValueList_3710 : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct ValueListSpan_3710 : ValueList_3710
{
    bool empty() const { return size == 0; }
    unsigned* begin() const { return empty() ? 0 : (unsigned*)data; }
    unsigned* end() const { return empty() ? 0 : (unsigned*)data + size; }
};

struct LambdaArg_3710
{
    void* p;
};

extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer(unsigned* handle, SmartPointer_3710* result);
extern "C" void* Workshop_GetWorkshop(void* object);
extern "C" void* TESObjectREFR_GetCurrentLocation(void* object);
extern "C" void* BGSLocation_FindLocationWithKeyword(void* value, void* table);
extern "C" bool Workshop_IsWorkshopActi(Target_3710* target);
extern "C" ValueList_3710* Workshop_QAllWorkshopsArray();
extern "C" int lambda_b3fdab52_op_call(CallArgs_3710* args, unsigned* value);

void nsWS_Caravan_ForEachValidWorkshop(Manager_3710* manager, LambdaArg_3710 argument)
{
    unsigned state = BSUntypedPointerHandle_hNull;
    SmartPointer_3710 spscriptNPCRef;
    spscriptNPCRef.m_pObject = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(&manager->handle, &spscriptNPCRef);
    Target_3710* target = spscriptNPCRef.m_pObject;

    void* intermediate = nullptr;
    if (target != nullptr)
    {
        intermediate = Workshop_GetWorkshop(target);
    }
    else
    {
        intermediate = nullptr;
    }

    void* result = nullptr;
    if (intermediate != nullptr && TESObjectREFR_GetCurrentLocation(intermediate) != nullptr)
    {
        result = BGSLocation_FindLocationWithKeyword(TESObjectREFR_GetCurrentLocation(intermediate), (void*)DAT_1458dffb0);
    }

    CallArgs_3710 args;
    args.manager = manager;
    args.result = &result;
    args.state = &state;
    args.argument = &argument.p;
    args.target = &spscriptNPCRef.m_pObject;

    if (Workshop_IsWorkshopActi(spscriptNPCRef.m_pObject))
    {
        state = manager->handle;
    }

    ValueListSpan_3710* list = (ValueListSpan_3710*)Workshop_QAllWorkshopsArray();
    unsigned* it = list->begin();
    unsigned* endIt = list->end();
    while (it != endIt)
    {
        if (lambda_b3fdab52_op_call(&args, it) != 1)
        {
            break;
        }
        ++it;
    }

    if (spscriptNPCRef.m_pObject != nullptr)
    {
        RefCounted_3710* refObject = &spscriptNPCRef.m_pObject->ref;
        if ((_InterlockedDecrement(&refObject->refCount) & 0x3ff) == 0)
        {
            ((void (__fastcall *)(RefCounted_3710*))refObject->vtable[1])(refObject);
        }
    }
}
}   // namespace f4m_140c03710

// @f4 0x140c039d0
// TMenuFactory<Workshop_CaravanMenu,&g_pWorkshop_CaravanMenuNameA>::TMenuFactory<Workshop_CaravanMenu,&g_pWorkshop_CaravanMenuNameA>   tmenufactory.h:39
namespace f4m_140c039e0 {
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

// Registers the Workshop_CaravanMenu creator with the UI, creating the UI on first use.  src: STRING "Workshop_CaravanMenu"
Registration* TMenuFactory_ctor(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    UI_RegisterMenu(DAT_1458d0898, "Workshop_CaravanMenu", TMenuFactory_CreateMenu, argument);
    return registration;
}
}   // namespace f4m_140c039e0

// @f4 0x140c03a90
// nsWS_Caravan::MessageData::MessageData   workshop_caravanmenu.h:35
namespace f4m_140c03aa0 {
void nsWS_Caravan_MessageData_Clear(char*);
void UIMessage_ctor(char*);
extern char DAT_142d29e08[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* nsWS_Caravan_MessageData_ctor(char* arg0)
{
    UIMessage_ctor(arg0);
    *reinterpret_cast<char**>(arg0) = DAT_142d29e08;
    *reinterpret_cast<uint32_t*>((arg0 + 0x18)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x40)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x50)) = 0;
    *reinterpret_cast<uint32_t*>((arg0 + 0x58)) = 0;
    nsWS_Caravan_MessageData_Clear(arg0);
    return arg0;
}
}   // namespace f4m_140c03aa0

// @f4 0x140c03b10
// Workshop_CaravanMenu::FXWorkshopCaravanMenu::~FXWorkshopCaravanMenu
namespace f4m_140c03b20 {
void BSGFxShaderFXTarget_dtor(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void Workshop_CaravanMenu_FXWorkshopCaravanMenu_dtor(char* arg0)
{
    BSGFxShaderFXTarget_dtor((arg0 + 0x2C0));
    BSGFxShaderFXTarget_dtor((arg0 + 0x210));
    BSGFxShaderFXTarget_dtor((arg0 + 0x160));
    BSGFxShaderFXTarget_dtor((arg0 + 0xB0));
    BSGFxShaderFXTarget_dtor(arg0);
}
}   // namespace f4m_140c03b20

// @f4 0x140c03b60
// nsWS_Caravan::MessageData::~MessageData
namespace f4m_140c03b70 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool a);
extern "C" void UIMessage_dtor(void* self);
extern "C" uint8_t DAT_1438cce00[];
extern "C" uint8_t DAT_1438cc980[];
extern "C" uint8_t DAT_142c9c110[];

struct Cls_140c03b70 {
    void* vftable;
    uint8_t unk08[0x38];
    void* unk40;
    uint8_t unk48[8];
    void* unk50;
};

struct RefCounted_140c03b70 {
    void** vtbl;
    volatile long refCount;
};

extern "C" void nsWS_Caravan_MessageData_dtor(Cls_140c03b70* self)
{
    void* ptr = self->unk50;
    if (ptr != nullptr) {
        if (*reinterpret_cast<uint32_t*>(DAT_1438cce00) != 2U) {
            MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, ptr, false);
        self->unk50 = nullptr;
    }
    RefCounted_140c03b70* rc = static_cast<RefCounted_140c03b70*>(self->unk40);
    if (rc != nullptr) {
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = rc->vtbl;
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
    self->vftable = DAT_142c9c110;
    UIMessage_dtor(self);
}
}   // namespace f4m_140c03b70

// @f4 0x140c03bf0
// BSTSmartPointer<BSScript::IVirtualMachine,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_140c03c00 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_op_assign(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_op_assign(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_140c03c00

// @f4 0x140c03cc0
// Workshop_CaravanMenu::FXWorkshopCaravanMenu::`scalar deleting destructor'
namespace f4m_140c03cd0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Memberb0
{
	char data[0xb0];
};

struct Member160
{
	char data[0xb0];
};

struct Member210
{
	char data[0xb0];
};

struct Member2c0
{
	char data[0x8];
};

struct Object
{
	char pad00[0xb0];
	Memberb0 kb0;
	Member160 k160;
	Member210 k210;
	Member2c0 k2c0;
};
void BSGFxShaderFXTarget_dtor(void* apThis);

Object* Workshop_CaravanMenu_FXWorkshopCaravanMenu_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	BSGFxShaderFXTarget_dtor(&apThis->k2c0);
	BSGFxShaderFXTarget_dtor(&apThis->k210);
	BSGFxShaderFXTarget_dtor(&apThis->k160);
	BSGFxShaderFXTarget_dtor(&apThis->kb0);
	BSGFxShaderFXTarget_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140c03cd0

// @f4 0x140c03d50
// nsWS_Caravan::MessageData::`scalar deleting destructor'
namespace f4m_140c03d60 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace nsWS_Caravan {
    class MessageData;
}

void nsWS_Caravan_MessageData_dtor(nsWS_Caravan::MessageData* object);  // nsWS_Caravan::MessageData's destructor

// src: RTTI (slot 0 of nsWS_Caravan::MessageData's vtable, .?AVMessageData@nsWS_Caravan@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(nsWS_Caravan::MessageData* object, unsigned int flags)
{
    nsWS_Caravan_MessageData_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c03d60

// @f4 0x140c03db0
// Workshop_CaravanMenu::`scalar deleting destructor'
namespace f4m_140c03dc0 {
struct Object;
class Type_146577eb0;

struct Membere0_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0xc8];
	Membere0_Object ke0;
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
extern void* DAT_142d29e58[];
extern void* DAT_142d29f08[];
unsigned __int64 HUDMode_QWorkshopCaravanMode();
void SendHUDMessage_PopHudMode(unsigned __int64);
void nsWS_Caravan_MessageData_dtor(void*);
void GameMenuBase_dtor(Object*);

Object* Workshop_CaravanMenu_scalar_deleting_destructor(Object* apThis, unsigned int auiArg1)
{
	apThis->pVtable = DAT_142d29e58;
	apThis->pVtable10 = DAT_142d29f08;
	unsigned __int64 r0 = HUDMode_QWorkshopCaravanMode();
	SendHUDMessage_PopHudMode(r0);
	nsWS_Caravan_MessageData_dtor(&apThis->ke0);
	GameMenuBase_dtor(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->V12(apThis);
	}
	return apThis;
}
}   // namespace f4m_140c03dc0

// @f4 0x140c03e20
// nsWS_Caravan::MessageData::Clear   workshop_caravanmenu.h:41
namespace f4m_140c03e30 {
uint64_t BSStringT_Set(uint64_t, uint64_t, uint32_t);
class DispatchInterface140c03e30_50 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern uint32_t BSUntypedPointerHandle_hNull;
extern unsigned char DAT_142c4bb83[];

uint64_t nsWS_Caravan_MessageData_Clear(uint64_t arg1)
{
    const uint32_t value1 = BSUntypedPointerHandle_hNull;
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value1;
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = static_cast<uint64_t>(0);
    const uint64_t callResult1 = BSStringT_Set((arg1 + 0x50), reinterpret_cast<uintptr_t>(DAT_142c4bb83), 0);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    if (value7 == 0) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x48) = 0;
        *reinterpret_cast<uint64_t*>(arg1 + 0x38) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint32_t*>(arg1 + 0x60) = 0x100;
        return callResult1;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = static_cast<uint64_t>(0);
    const uint32_t atomicValue9 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value7 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue9 != 0) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x48) = 0;
        *reinterpret_cast<uint64_t*>(arg1 + 0x38) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint32_t*>(arg1 + 0x60) = 0x100;
        return callResult1;
    }
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface140c03e30_50*>(value7)->Invoke(static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x1));
    *reinterpret_cast<uint32_t*>(arg1 + 0x48) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x60) = 0x100;
    return callResult2;
}
}   // namespace f4m_140c03e30

// @f4 0x140c03e90
// nsWS_Caravan::MessageData::CopyData   workshop_caravanmenu.h:57
namespace f4m_140c03ea0 {
extern "C" void BSStringT_Set(void* self, void* str, uint32_t flags);
extern "C" uint8_t DAT_142c4bb83[];

struct Cls_140c03ea0 {
    uint8_t unk00[0x18];
    uint32_t unk18;
    uint8_t unk1c[0x1c];
    void* unk38;
    void* unk40;
    uint32_t unk48;
    uint8_t unk4c[0x14];
    uint8_t unk60;
    uint8_t unk61;
    uint8_t unk62;
    uint8_t unk63;
    uint8_t unk64;
};

struct RefCounted_140c03ea0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void nsWS_Caravan_MessageData_CopyData(Cls_140c03ea0* self, Cls_140c03ea0* other)
{
    self->unk18 = other->unk18;
    uint8_t* dst = reinterpret_cast<uint8_t*>(self) + 0x50;
    *reinterpret_cast<void**>(dst - 0x30) = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(other) + 0x20);
    *reinterpret_cast<void**>(dst - 0x28) = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(other) + 0x28);
    *reinterpret_cast<void**>(dst - 0x20) = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(other) + 0x30);
    void* rax = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(other) + 0x50);
    void* rdx = DAT_142c4bb83;
    if (rax != nullptr) {
        rdx = rax;
    }
    BSStringT_Set(dst, rdx, 0);
    void* rax2 = other->unk40;
    void* rcx = self->unk40;
    if (rax2 != rcx) {
        if (rax2 != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_140c03ea0*>(rax2)->refCount);
        }
        self->unk40 = rax2;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted_140c03ea0*>(rcx)->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
            }
        }
    }
    self->unk48 = other->unk48;
    self->unk38 = other->unk38;
    self->unk60 = other->unk60;
    self->unk61 = other->unk61;
    self->unk62 = other->unk62;
    self->unk63 = other->unk63;
    self->unk64 = other->unk64;
}
}   // namespace f4m_140c03ea0

// @f4 0x140c03fd0
// BSScript::TypeTraits<BGSLocation const *>::CreateVarFromValue   bsscripttypetraitsobject.inl:433
namespace f4m_140c03fe0 {
void BSScript_Internal_CreateVarFromValue(void* apThis);

void* BSScript_TypeTraits_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue(apThis);
	return apThis;
}
}   // namespace f4m_140c03fe0

// @f4 0x140c03ff0
// BSScript::Variable::QNoneValue   bsscriptvariable.h:243
namespace f4m_140c04000 {
extern uint64_t DAT_145a69250;
extern uint64_t DAT_145a69258;
extern uint32_t DAT_145a69260;
extern const char QNoneValue_2_destroy_noneVar;

void atexit_f(const char* name);

uint64_t* BSScript_Variable_QNoneValue()
{
    if ((DAT_145a69260 & 1) == 0)
    {
        DAT_145a69260 |= 1;
        DAT_145a69250 = 0;
        *(uint32_t*)&DAT_145a69250 = 0;
        DAT_145a69258 = 0;
        atexit_f(&QNoneValue_2_destroy_noneVar);
    }
    return &DAT_145a69250;
}
}   // namespace f4m_140c04000

// @f4 0x140c04040
// BSScript::TypeTraits<BGSLocation const *>::QTypeInfo   bsscripttypetraitsobject.inl:371
namespace f4m_140c04050 {
extern "C" uint64_t* BSScript_TypeInfo_ctor(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_QTypeInfo(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[0x48 / 8](obj, 0x6b, &p)) {
        src = BSScript_TypeInfo_ctor(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_140c04050

// @f4 0x142a8e590
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a8e5a0 {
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
}   // namespace f4m_142a8e5a0

// @f4 0x142a8e5c0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a8e5d0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a8e5d0

// @f4 0x142a8e5d0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142a8e5e0 {
struct Matrix34_142a8e5e0
{
    float entry[3][4];
};

extern Matrix34_142a8e5e0 Render_Matrix3x4_Identity;

// Sets Render_Matrix3x4_Identity to the identity rotation.
void init_Identity()
{
    for (int row = 0; row < 3; ++row)
        for (int column = 0; column < 4; ++column)
            Render_Matrix3x4_Identity.entry[row][column] = 0.0f;
    Render_Matrix3x4_Identity.entry[0][0] = 1.0f;
    Render_Matrix3x4_Identity.entry[1][1] = 1.0f;
    Render_Matrix3x4_Identity.entry[2][2] = 1.0f;
}
}   // namespace f4m_142a8e5e0

// @f4 0x142a8e620
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a8e630 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a8e630

// @f4 0x142a8e630
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a8e640 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a8e640

// @f4 0x142a8e640
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a8e650 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a8e650

// @f4 0x142a8e650
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a8e660 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a8e660

// @f4 0x142a8e660
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a8e670 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_5();

void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a8e670

// @f4 0x142a8e670
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a8e680 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a8e680

// @f4 0x142a8e690
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a8e6a0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a8e6a0

// @f4 0x142a8e6b0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a8e6c0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a8e6c0

// @f4 0x142a8e6c0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a8e6d0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a8e6d0

// @f4 0x142a8e6e0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a8e6f0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a8e6f0

// @f4 0x142a8e700
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a8e710 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a8e710

// @f4 0x142a8e720
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a8e730 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a8e730

// @f4 0x142a8e740
// `dynamic initializer for 'g_Workshop_CaravanMenuFactory''   workshop_caravanmenu.cpp:35
namespace f4m_142a8e750 {
struct MenuRegistry;
struct MenuRegistryStorage;
struct CaravanMenu;

extern MenuRegistry* DAT_1458d0898;
extern MenuRegistryStorage DAT_145a66dd0;

MenuRegistry* UI_ctor(MenuRegistryStorage* storage);
CaravanMenu* TMenuFactory_CreateMenu();
void UI_RegisterMenu(MenuRegistry* registry, const char* name, CaravanMenu* (*create)(), void* context);

void init_g_Workshop_CaravanMenuFactory()
{
    MenuRegistry* registry = DAT_1458d0898;
    if (!registry)
        DAT_1458d0898 = registry = UI_ctor(&DAT_145a66dd0);

    return UI_RegisterMenu(registry, "Workshop_CaravanMenu", TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142a8e750

// @f4 0x142a8e780
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142a8e790 {
struct BSFixedString;
extern BSFixedString sBaseObjectNameC_f;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void BSScript_Constants_destroy_sBaseObjectNameC();
int atexit_f(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor(&sBaseObjectNameC_f, "ScriptObject");
    return atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142a8e790

// @f4 0x142a8e7b0
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142a8e7c0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142a8e7c0

// @f4 0x142a8e7e0
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142a8e7f0 {
struct BSFixedString;
extern BSFixedString sSelfVarNameC_f;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void BSScript_Constants_destroy_sSelfVarNameC();
int atexit_f(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor(&sSelfVarNameC_f, "self");
    return atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142a8e7f0

// @f4 0x142a8e810
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142a8e820 {
struct BSFixedString;
extern BSFixedString sStateVarNameC_f;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void BSScript_Constants_destroy_sStateVarNameC();
int atexit_f(void (*function)());

// Builds the global "::State" string and schedules its release.  src: STRING "::State"
int BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor(&sStateVarNameC_f, "::State");
    return atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142a8e820

// @f4 0x142a8e840
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142a8e850 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142a8e850

// @f4 0x142a8e870
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a8e880 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a69244;
extern float DAT_145a69248;

void bhkConvert_init_vBS2HkScaleSC()
{
    const float value = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = value;
    DAT_145a69244 = value;
    DAT_145a69248 = value;
}
}   // namespace f4m_142a8e880

// @f4 0x142a8e8a0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a8e8b0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a69234;
extern float DAT_145a69238;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a69234 = fHk2BSScaleSC;
    DAT_145a69238 = fHk2BSScaleSC;
}
}   // namespace f4m_142a8e8b0

// @f4 0x142bd2300
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd2310 {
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
}   // namespace f4m_142bd2310

// @f4 0x142bd2360
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd2370 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd2370

// @f4 0x142bd2370
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bd2380 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd2380

// @f4 0x142bd2380
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd2390 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd2390

// @f4 0x142bd2390
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bd23a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bd23a0

// @f4 0x142bd23a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd23b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bd23b0

// @f4 0x142bd23b0
// `BSScript::Variable::QNoneValue'::`2'::`dynamic atexit destructor for 'noneVar''
namespace f4m_142bd23c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69250;
void BSScript_Variable_Cleanup(void *object);

void QNoneValue_2_destroy_noneVar_2() { BSScript_Variable_Cleanup(&DAT_145a69250); }
}   // namespace f4m_142bd23c0

// @f4 0x142bd23c0
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bd23d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bd23d0

// @f4 0x142bd23d0
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bd23e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bd23e0

// @f4 0x142bd23e0
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bd23f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bd23f0

// @f4 0x142bd23f0
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bd2400 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bd2400

// @f4 0x142bd2400
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bd2410 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bd2410
