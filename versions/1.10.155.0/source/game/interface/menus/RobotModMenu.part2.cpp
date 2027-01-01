#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "BSExtraData.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x140baa5a0
// RobotModMenu::~RobotModMenu   robotmodmenu.cpp:219
namespace f4m_140baa5b0 {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();
    long uiRefCount;
    void DecRefCount() throw() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};
class TESForm {
public:
    virtual ~TESForm();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void SetDelete(bool abDeleted);
    void* sourceFiles;
    unsigned formFlags, formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};
class TESObjectREFR;
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle;
template <class T, class Handle> class BSPointerHandle;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle() throw();
};
template <class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    void Set(T* value) throw() {
        T* old = m_pObject;
        if (old != value) {
            if (value)
                _InterlockedIncrement(&value->uiRefCount);
            m_pObject = value;
            if (old)
                old->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};
struct HandleEntry {
    unsigned state;
    BSHandleRefObject* object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& h) { this->value = h.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out) throw() {
        if (handle.value) {
            unsigned index = handle.value & 0x1fffff;
            unsigned age = handle.value & 0x3e00000;
            HandleEntry& entry = BSPointerHandleManager_HandleEntries[index];
            out.Set(static_cast<T*>(entry.object));
            if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
                (static_cast<unsigned>(out.m_pObject->uiRefCount) >> 11) != index) {
                out.Set(0);
            }
        } else
            out.Set(0);
        return out.m_pObject != 0;
    }
    static NiPointer<T> GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle) throw() {
        NiPointer<T> sp;
        GetSmartPointer(handle, sp);
        return sp;
    }
};
struct ActorCPMEvent;
template <class E> class BSTEventSink {
public:
    virtual ~BSTEventSink() throw() {}
};
template <class E> class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<E>* pSink) throw();
};
class Actor : public TESObjectREFR {
public:
    char pad[0x130 - 0x30];
    unsigned flags0 : 31;
    unsigned bHeadTrack : 1;
    char pad2[0x278 - 0x134];
    BSTEventSource<ActorCPMEvent> cpmEvents;
};
inline Actor* AsActor(TESObjectREFR* apRef) { return apRef->formType == 0x41 ? static_cast<Actor*>(apRef) : 0; }

class ControlMap;
class TaskQueueInterface;
extern ControlMap* DAT_1459da210;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern bool ControlMap_PopInputContext(ControlMap* self, int aeContext) throw();
extern ObjectRefHandle BuildABot_QBuildRobot() throw();
extern void Actor_SetProcessMe(Actor* self, bool abFlags, bool abStopVoice) throw();
extern void BuildABot_SetEnable(bool abEnabled) throw();
extern bool TESForm_IsCreated(const TESForm* self) throw();
extern void TaskQueueInterface_QueueSet3DNull(TaskQueueInterface* self, TESObjectREFR* apRef) throw();
extern void TESObjectREFR_SetWantsDelete(TESObjectREFR* self, bool abVal) throw();
extern void DeferredDeleter_Add(const ObjectRefHandle& ahRef) throw();
extern void Actor_SetGhost(Actor* self, bool abflag) throw();
extern void BSTArrayBase_dtor(BSTArrayBase* self) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self) throw();
extern void BSTScatterTableBase_dtor(void* self) throw();

class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    void* movie;
};
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
};
class ExamineMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    char state[0x810 - 0x18];
    virtual ~ExamineMenu();
};
struct SlotTable {
    char policy[8];
    char table[40];
    ~SlotTable() { BSTScatterTableBase_dtor(table); }
};
template <class T> struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~HeapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};
struct ResistInfo { unsigned id; float value; };

class RobotModMenu : public ExamineMenu, public BSTEventSink<ActorCPMEvent> {
public:
    SlotTable SlotIndexMap;
    HeapArray<ResistInfo> CachedResistInfo;
    NiPointer<TESObjectREFR> spWorkbenchRef;
    bool bHeadTracking, bBotInitialized, bBaseBotBuilt;
    virtual ~RobotModMenu();
};

// src: PC_PDB_2019 0x140baa5b0
RobotModMenu::~RobotModMenu()
{
    ControlMap_PopInputContext(DAT_1459da210, 31);
    NiPointer<TESObjectREFR> sprobot = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(BuildABot_QBuildRobot());
    if (sprobot) {
        Actor* pbot = AsActor(sprobot);
        Actor_SetProcessMe(pbot, true, false);
        pbot->bHeadTrack = bHeadTracking;
        pbot->cpmEvents.UnregisterSink(this);
        BuildABot_SetEnable(false);
        if (!bBaseBotBuilt && TESForm_IsCreated(sprobot)) {
            TaskQueueInterface_QueueSet3DNull(TaskQueueInterface_pInstance, sprobot);
            TESObjectREFR_SetWantsDelete(sprobot, true);
            if (AsActor(sprobot))
                sprobot->SetDelete(true);
            else
                DeferredDeleter_Add(sprobot->GetHandle());
        }
        Actor_SetGhost(pbot, false);
    } else {
        BuildABot_SetEnable(false);
    }
}
}   // namespace f4m_140baa5b0

// @f4 0x140baa790
// RobotModMenu::BaseBotBuildConfirmed   robotmodmenu.cpp:1200
namespace f4m_140baa7a0 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);
void BSTArrayBase_ctor(BSTArrayBase* apBase);
void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arRHS) : m_pObject(arRHS.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    long uiLock;
};

class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BSExtraData;

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aeType) const;

    unsigned char pad00[0x18];
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aeType)
    {
        BSAutoReadLock lock(&ExtraRWLock);
        return BaseList.GetExtraData(aeType);
    }

    void* pVTable;
    BaseExtraList BaseList;
    BSReadWriteLock ExtraRWLock;
};

class TESForm
{
public:
    virtual ~TESForm();

    unsigned char pad08[0x12];
    unsigned char formType;
};

class TESBoundObject;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    const char* GetDisplayFullName();

    unsigned char pad30[0xd0];
    ExtraDataList* pExtraList;
};

class Actor;

class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

class ObjectRefHandle
{
public:
    ObjectRefHandle(const ObjectRefHandle& arRHS) : raw(arRHS.raw) {}
    const unsigned int* GetBits() const { return &raw.iHandle; }

    BSUntypedPointerHandle raw;
};

__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer(const unsigned int* apHandle, NiPointer<TESObjectREFR>& arSmartPointer);

namespace BuildABot {
ObjectRefHandle BuildABot_QBuildRobot();
}

class PlayerCharacter
{
public:
    class ScopedInventoryChangeMessageContext
    {
    public:
        ScopedInventoryChangeMessageContext(bool abSuppressMessages, bool abSuppressSounds);
        ~ScopedInventoryChangeMessageContext();

        unsigned char data[1];
    };
};

namespace BSRandom {
unsigned int UnsignedInt(unsigned int auiMin, unsigned int auiMax);
}

int FormatTextBuffer(char* apBuffer, unsigned __int64 auiSize, const char* apFormat, ...);

namespace UIUtils {
void PlayMenuSound(const char* apSoundName);
}

namespace TESObjectREFR_Events {
void SendOnPlayerCreateRobot(const NiPointer<TESObjectREFR>& arRobot);
}

namespace Scaleform {
namespace GFx {
class Value
{
public:
    class ObjectInterface
    {
    public:
        bool SetMember(void* apData, const char* apName, const Value& arValue, bool abIsDisplayObj);
        bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs, unsigned __int64 auiNumArgs,
                    bool abIsDisplayObj);
        void ObjectRelease(Value* apValue, void* apData);
    };

    Value(bool abValue) : pObjectInterface(0), Type(2) { mValue.BValue = abValue; }
    ~Value()
    {
        if (IsManagedValue())
            pObjectInterface->ObjectRelease(this, mValue.pData);
    }
    bool IsManagedValue() const { return (Type >> 6) & 1; }

    bool IsDisplayObject() const { return (Type & 0x8f) == 10; }
    bool SetMember(const char* apName, const Value& arValue)
    {
        return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
    }
    bool Invoke(const char* apName)
    {
        return pObjectInterface->Invoke(mValue.pData, 0, apName, 0, 0, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    unsigned int Type;
    union {
        bool BValue;
        void* pData;
    } mValue;
    unsigned __int64 DataAux;
};
}
}

class BSTArrayIteratorBase
{
public:
    ~BSTArrayIteratorBase() {}
};

template <class T>
class ArrayIterator : public BSTArrayIteratorBase
{
public:
    ArrayIterator(T* apItem) : pItem(apItem) {}
    bool operator!=(const ArrayIterator& arRHS) const { return pItem != arRHS.pItem; }
    void operator++() { ++pItem; }
    T& operator*() const { return *pItem; }

    T* pItem;
};

template <class T>
struct PlainIterator
{
    PlainIterator(T* apItem) : pItem(apItem) {}
    bool operator!=(const PlainIterator& arRHS) const { return pItem != arRHS.pItem; }
    void operator++() { ++pItem; }
    T& operator*() const { return *pItem; }

    T* pItem;
};

struct FormValuePair : public BSTArrayIteratorBase
{
    FormValuePair(const FormValuePair& arRHS) : pForm(arRHS.pForm), uiValue(arRHS.uiValue) {}

    TESForm* const& GetForm() const { return pForm; }
    const unsigned int& GetValue() const { return uiValue; }

    TESForm* pForm;
    unsigned int uiValue;
};

class BSScrapArrayAllocator
{
public:
    void Deallocate();

    void* pScrapHeap;
    void* data;
    unsigned int capacity;
};

template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ScrapArray()
    {
        pScrapHeap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
    }
    ~ScrapArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    ArrayIterator<T> begin() { T* first = (T*)data; if (!size) first = 0; return ArrayIterator<T>(first); }
    ArrayIterator<T> end() { return ArrayIterator<T>(!size ? 0 : (T*)data + size); }
};

template <class T>
class HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    HeapArray()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }
    ~HeapArray()
    {
        T* p = (T*)data;
        if (p) {
            unsigned int n = size;
            if (n) {
                unsigned __int64 count = n;
                do {
                    p->~T();
                    ++p;
                } while (--count);
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
    PlainIterator<T> begin() { T* first = 0; if (size) first = (T*)data; return PlainIterator<T>(first); }
    PlainIterator<T> end() { return PlainIterator<T>(!size ? 0 : (T*)data + size); }
};

class WorkbenchMenuBase
{
public:
    struct ModChoiceData
    {
        ~ModChoiceData();
        unsigned char data[0x38];
    };

    bool WorkbenchMenuBase_GenerateBestRecipe(HeapArray<FormValuePair>* apRecipe, const void* arFilter, ScrapArray<FormValuePair>* apConsumed);
    void QueueCraftingComponent(TESForm* apForm);
    virtual ~WorkbenchMenuBase();

protected:
    void RemoveItemFromWorkshopContainers(TESBoundObject* apObject, unsigned int auiCount);
};

namespace nsWorkbenchUtils {
void nsWorkbenchUtils_GiveSpareChangeToPlayer(HeapArray<FormValuePair>* apRecipe, ScrapArray<FormValuePair>& arConsumed,
                             TESObjectREFR* apContainer, bool abSilent);
}

struct WorkbenchRecipeData
{
    unsigned char pad00[0x50];
    HeapArray<FormValuePair>* pRecipe;
};
extern WorkbenchRecipeData* DAT_1459de2e0;
extern TESObjectREFR* pPlayer;

struct ModsCollector
{
    HeapArray<WorkbenchMenuBase::ModChoiceData>* pMods;
};

struct ModsVisitor
{
    bool* pTmp;
    ModsCollector* pCollector;
};

struct ModsVisitorRef
{
    ModsVisitor* pVisitor;
};

void BGSObjectInstanceExtra_ForEachModIndexData(BSExtraData* apInstanceData, ModsVisitorRef* apVisitor);

class RobotModMenu : public WorkbenchMenuBase
{
public:
    void BaseBotBuildConfirmed();
    void SetName(const char* apName)
    {
        typedef void (*Fn)(RobotModMenu*, const char*);
        (*(Fn*)(*(char**)this + 0x168))(this, apName);
    }

    unsigned char pad08[0x18];
    Scaleform::GFx::Value menuObj;
    unsigned char pad40[0xa8];
    TESObjectREFR* pContainer;
    unsigned char padf0[0x160];
    unsigned char Filter[0x10];
    unsigned char pad260[0x60a];
    bool bBaseBotBuilt;
};

// src: PC_PDB_2019 0x140baa7a0
void RobotModMenu::BaseBotBuildConfirmed()
{
    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
    const unsigned int* pHandle = BuildABot::BuildABot_QBuildRobot().GetBits();
    NiPointer<TESObjectREFR> sprobot;
    BSPointerHandleManagerInterface_GetSmartPointer(pHandle, sprobot);
    TESObjectREFR* obj = sprobot;
    BSExtraData* pInstanceData = obj->pExtraList->GetByType(0x35);

    HeapArray<WorkbenchMenuBase::ModChoiceData> Mods;
    bool tmp = false;
    ModsCollector collector = { &Mods };
    ModsVisitor visitor = { &tmp, &collector };
    ModsVisitorRef visitorRef = { &visitor };
    BGSObjectInstanceExtra_ForEachModIndexData(pInstanceData, &visitorRef);

    ScrapArray<FormValuePair> totalConsumedItems;
    WorkbenchRecipeData* pData = DAT_1459de2e0;
    if (pData) {
        WorkbenchMenuBase_GenerateBestRecipe(pData->pRecipe, Filter, &totalConsumedItems);
        nsWorkbenchUtils::nsWorkbenchUtils_GiveSpareChangeToPlayer(pData->pRecipe, totalConsumedItems,
                                                  pContainer ? pContainer : pPlayer, false);
    }
    for (FormValuePair item : totalConsumedItems)
        RemoveItemFromWorkshopContainers((TESBoundObject*)item.GetForm(), item.GetValue());
    if (pData && pData->pRecipe) {
        for (FormValuePair& component : *pData->pRecipe)
            QueueCraftingComponent(component.pForm);
    }

    Actor* pActor = obj->formType == 0x41 ? (Actor*)obj : 0;
    char name[260] = { 0, 0 };
    unsigned int suffix = BSRandom::UnsignedInt(0, 999);
    FormatTextBuffer(name, 260, "%s-%u", ((TESObjectREFR*)pActor)->GetDisplayFullName(), suffix);
    SetName(name);
    bBaseBotBuilt = true;
    menuObj.SetMember("alternateTextEnabled", Scaleform::GFx::Value(false));
    menuObj.Invoke("UpdateButtons");
    NiPointer<TESObjectREFR> spRobot(obj);
    spRobot.m_pObject = sprobot.m_pObject;
    TESObjectREFR_Events::SendOnPlayerCreateRobot(spRobot);
    UIUtils::PlayMenuSound("DLC01UIWorkshopRobotBuilderBuildTorso");
}
}   // namespace f4m_140baa7a0

// @f4 0x140babe00
// RobotModMenu::RegisterMenuComponents   robotmodmenu.cpp:272
namespace f4m_140babe10 {
namespace Scaleform {
namespace GFx {
class Movie;
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        const char* pString;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        void ObjectAddRef(Value* value, void* data);
        void ObjectRelease(Value* value, void* data);
    };

    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0) { return Invoke(name, result, 0, 0); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

// The movie's calls into the game.  src: PC_PDB_2019 (class name)
class FunctionHandler {
public:
    // The arguments of one call.  src: PC_PDB_2019 (class name)
    struct Params;
};
}  // namespace GFx
}  // namespace Scaleform

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();

    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;                    // +20
    uint8_t pad40[0x2b0];
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name and field names)
class WorkbenchMenuBase : public IMenu {
public:
    bool bRepairing;                                  // +2F0
    bool bQueueHide;                                  // +2F1
    bool bHiding;                                     // +2F2
    uint8_t pad2F3[0x4d];
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
protected:
    // src: PC_PDB_2019 (vtable entry names)
    virtual void UpdateModSlotList();
    virtual void RegisterMenuComponents(const Scaleform::GFx::FunctionHandler::Params& params);

public:
    uint8_t pad340[0x4d0];
};

// The menu that modifies a robot.  src: PC_PDB_2019 (class name)
class RobotModMenu : public ExamineMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    virtual void RegisterMenuComponents(const Scaleform::GFx::FunctionHandler::Params& params);
    void ShowBaseBotConfirm(bool abShow);

public:
    uint8_t pad810[0x58];
    bool bHeadTracking;                               // +868  src: PC_PDB_2019 (field names)
    bool bBotInitialized;                             // +869
    bool bBaseBotBuilt;                               // +86A  src: PC_PDB_2019 (field name)
    uint8_t pad86B[5];
};

// Registers the menu's parts: the examine menu's, then the robot's mod slots, the labels of the build button, the
// slot list and the mod list, and the slot mode; asks for a base robot when none is being made yet.
// src: PC_PDB_2019 0x140babe10
void RobotModMenu::RegisterMenuComponents(const Scaleform::GFx::FunctionHandler::Params& arParams)
{
    ExamineMenu::RegisterMenuComponents(arParams);
    UpdateModSlotList();
    Scaleform::GFx::Value str("$BUILD");
    menuObj.SetMember("BuildOverrideText", str);
    Scaleform::GFx::Value gfxlabel("$MOD SLOTS");
    menuObj.Invoke("SetModSlotsLabel", 0, &gfxlabel, 1);
    gfxlabel = "$InventoryCategoryMods";
    menuObj.Invoke("SetModsLabel", 0, &gfxlabel, 1);
    menuObj.Invoke("InventoryModeToSlotsMode");
    if (!bBaseBotBuilt && !bQueueHide && !bHiding) {
        ShowBaseBotConfirm(false);
    }
}
}   // namespace f4m_140babe10

// @f4 0x140bac030
// RobotModMenu::UpdateModSlotList   robotmodmenu.cpp:300
namespace f4m_140bac040 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Int = 3,
        VT_UInt = 4,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        int IValue;
        unsigned int UIValue;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        void ObjectAddRef(Value* value, void* data);
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    int GetInt() const { return mValue.IValue; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0) { return Invoke(name, result, 0, 0); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The kinds of forms.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum ENUM_FORM_ID {
    kARMO = 0x1d,
    kMISC = 0x23,
    kWEAP = 0x2b,
};

// A record of the game's data.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class TESForm {
public:
    virtual ~TESForm();
    uint8_t pad08[0x12];
    uint8_t formType;         // +1A
};

// An object that can be placed in the world.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Empties the array and frees its block.  src: reasoned
    void clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    // Empties the array and keeps its block.  src: reasoned
    void reset()
    {
        if (data) {
            size = 0;
        }
    }
};

class NiAVObject;
class BGSKeyword;
class BGSComponent;

// A form and a count.  src: PC_PDB_2019 (class name)
template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual void ProcessMessage();
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool PassesRenderConditionText();
    virtual void SetIsTopButtonBar(bool isTopButtonBar);
    virtual void OnMenuStackChanged();
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual bool CanAdvanceMovie(bool pauseMenuShowing);
    virtual bool CanHandleWhenDisabled();
    virtual bool OnButtonEventRelease();
    virtual bool CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer();
    virtual void SetViewportRect();
    virtual void AppendShaderFXInfos();

    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name and virtual order); layout src: reasoned
class WorkbenchMenuBase : public IMenu {
public:
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    // src: PC_PDB_2019 (vtable entry names)
    virtual TESBoundObject* GetCurrentObj();
    virtual void FindWeaponMods(TESBoundObject* object, Scaleform::GFx::Value& list);
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();

    uint8_t pad40[0x300];
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name and layout)
class ExamineMenu : public WorkbenchMenuBase {
public:
    // Collects the components of a recipe.  src: PC_PDB_2019 (class name); layout src: reasoned (an array first)
    struct ComponentBuilderFunctor {
        BSTArray<BSTTuple<BGSComponent*, unsigned int> > components;
        uint8_t pad18[0x10];
    };

protected:
    // src: PC_PDB_2019 (bound names)
    virtual void UpdateModSlotList();
    void FindMiscItemComponents(TESBoundObject* object);

public:

    ComponentBuilderFunctor ComponentFunctor;                          // +340
    uint8_t pad368[0xd8];
    BSTArray<BSTTuple<NiAVObject*, const BGSKeyword*> > SlotObjects;   // +440
    uint8_t pad458[8];
    unsigned int uiSlotObjectIndex;                                    // +460
    uint8_t pad464[0xa4];
    Scaleform::GFx::Value ModSlotList;                                 // +508
    Scaleform::GFx::Value CurrentModsList;                             // +528
    uint8_t pad548[0x10];
    bool bQueueItemHighlight;                                          // +558
    uint8_t pad559[0x94];
    bool InspectMode;                                                  // +5ED
};


// The handle of a pointer, split into an index and an age.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}
    unsigned int handle;
};
// A handle to an object of one type.  src: PC_PDB_2019 (class name)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

// The counted pointer the handle lookup fills.  src: PC_PDB_2019 (class name as the symbol map binds it)
struct SmartPtr_14000ac90 {
    SmartPtr_14000ac90() : object(0) {}
    SmartPtr_14000ac90& operator=(SmartPtr_14000ac90&& other)
    {
        if (this != &other) {
            if (object) {
                object->DecRefCount();
            }
            object = other.object;
            other.object = 0;
        }
        return *this;
    }
    ~SmartPtr_14000ac90()
    {
        if (object) {
            object->DecRefCount();
        }
    }
    TESObjectREFR* object;
};
// Finds the object of a handle (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer).
// src: PC_PDB_2019 0x14000ac90 (called by the name the symbol map binds)
bool ResolveHandle_14000ac90(const unsigned int* handle, SmartPtr_14000ac90& object);
// The lookup, as the handle manager's template inlines it.  src: reasoned
inline SmartPtr_14000ac90 GetSmartPointer(const BSPointerHandle<TESObjectREFR>& handle)
{
    SmartPtr_14000ac90 object;
    ResolveHandle_14000ac90(&handle.handle, object);
    return object;
}

// The robot workbench.  src: PC_PDB_2019 (namespace name)
namespace BuildABot {
    // The robot being built.  src: PC_PDB_2019 (bound name)
    BSPointerHandle<TESObjectREFR> QBuildRobot();
}

// The menu that modifies a robot.  src: PC_PDB_2019 (class name)
class RobotModMenu : public ExamineMenu {
protected:
    // src: PC_PDB_2019 (bound name)
    virtual void UpdateModSlotList();
};

// The name the slot list uses for its selection, and its update call.  src: reasoned
extern const char DAT_142d1b7e0[];
extern const char DAT_142d1cc70[];

// Rebuilds the list of modification slots of the robot: the components of a misc item, or the mods of the robot's
// part, keeping the selection on the chosen slot.
// src: PC_PDB_2019 0x140bac040
void RobotModMenu::UpdateModSlotList()
{
    TESBoundObject* object = GetCurrentObj();
    SmartPtr_14000ac90 sprobot;
    sprobot = GetSmartPointer(BuildABot::QBuildRobot());
    if (object) {
        ComponentFunctor.components.clear();
        SlotObjects.reset();
        if (object->formType == kMISC) {
            FindMiscItemComponents(object);
        } else if (sprobot.object) {
            FindWeaponMods(object, ModSlotList);
            Scaleform::GFx::Value weapIndex;
            Scaleform::GFx::Value currentSlotObjectIndex(uiSlotObjectIndex);
            if (ModSlotList.GetMember(DAT_142d1b7e0, &weapIndex) && weapIndex.IsInt() && weapIndex.GetInt() == -1) {
                currentSlotObjectIndex = Scaleform::GFx::Value(0u);
                ModSlotList.SetMember(DAT_142d1b7e0, currentSlotObjectIndex);
            }
            ModSlotList.Invoke(DAT_142d1cc70, 0, &currentSlotObjectIndex, 1);
        }
        if (uiSlotObjectIndex > SlotObjects.size) {
            uiSlotObjectIndex = 0;
        }
        bQueueItemHighlight = false;
    }
}
}   // namespace f4m_140bac040

// @f4 0x140bac550
// RobotModMenu::GetObjectInstanceExtra   robotmodmenu.cpp:602
namespace f4m_140bac560 {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};


// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// A BSTArray of event sinks on the heap allocator.
struct Unknown140bac560SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// An event source.  src: PC_PDB_2019 (BSTEventSource layout)
template <class T>
struct BSTEventSource {
    BSSpinLock lock;
    Unknown140bac560SinkArray sinks;
    Unknown140bac560SinkArray pendingRegisters;
    Unknown140bac560SinkArray pendingUnregisters;
    int8_t notifying;
};

// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

class TESBoundObject;

// The placement of a reference.  src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
// src: PC_PDB_2019 BGSInventoryListEvent
struct BGSInventoryListEvent {
    struct Event;
};
class TESObjectCELL;
struct LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>
template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObj; }

    T* pObj;
};

// src: PC_PDB_2019 IAnimationGraphManagerHolder
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

// src: PC_PDB_2019 IKeywordFormBase
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

// src: PC_PDB_2019 ActorValueOwner
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

// src: PC_PDB_2019 ActorValueEvents
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};


// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// A NiPointer that takes its object from a handle.  src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};
// src: f4decomp_symbols.json (BuildABot::QBuildRobot)
namespace BuildABot {
BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QBuildRobot();
}

// The engine's reader/writer lock.  src: PC_PDB_2019 BSReadWriteLock, f4decomp_symbols.json
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

// Locks a BSReadWriteLock for reading.  src: PC_PDB_2019 (BSAutoLockReadLockPolicy)
template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

// src: PC_PDB_2019 BGSObjectInstanceExtra
class BGSObjectInstanceExtra : public BSExtraData {
};

// src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

// A list of extra data.  src: PC_PDB_2019 BaseExtraList
class BaseExtraList {
public:
    // src: f4decomp_symbols.json (BaseExtraList::GetExtraData)
    BSExtraData* GetExtraData(unsigned char aeType) const;

    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};

// The extra data of a reference, with its lock.  src: PC_PDB_2019 ExtraDataList
class ExtraDataList : public BSIntrusiveRefCounted {
public:
    BSExtraData* GetByType(unsigned char aeType)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(ExtraRWLock);
        return ExtraData.GetExtraData(aeType);
    }

    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// The robot workbench menu.  src: PC_PDB_2019 RobotModMenu
class RobotModMenu {
protected:
    virtual BGSObjectInstanceExtra* GetObjectInstanceExtra();
};

// The instance data (extra type 0x35) of the robot being built.
// src: PC_PDB_2019 0x140bac560
BGSObjectInstanceExtra* RobotModMenu::GetObjectInstanceExtra()
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sprobot(BuildABot::QBuildRobot());
    return static_cast<BGSObjectInstanceExtra*>(sprobot->spExtraList->GetByType(0x35));
}
}   // namespace f4m_140bac560

// @f4 0x140bac650
// RobotModMenu::GetCurrent3D   robotmodmenu.cpp:342
namespace f4m_140bac660 {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};
class NiAVObject;

// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm {
public:
    virtual ~TESForm();
    // vtable slots 0x008-0x458 are not used here
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8();
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2a0();
    virtual void Unk2a8();
    virtual void Unk2b0();
    virtual void Unk2b8();
    virtual void Unk2c0();
    virtual void Unk2c8();
    virtual void Unk2d0();
    virtual void Unk2d8();
    virtual void Unk2e0();
    virtual void Unk2e8();
    virtual void Unk2f0();
    virtual void Unk2f8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3a0();
    virtual void Unk3a8();
    virtual void Unk3b0();
    virtual void Unk3b8();
    virtual void Unk3c0();
    virtual void Unk3c8();
    virtual void Unk3d0();
    virtual void Unk3d8();
    virtual void Unk3e0();
    virtual void Unk3e8();
    virtual void Unk3f0();
    virtual void Unk3f8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual void Unk420();
    virtual void Unk428();
    virtual void Unk430();
    virtual void Unk438();
    virtual void Unk440();
    virtual void Unk448();
    virtual void Unk450();
    virtual void Unk458();
    virtual NiAVObject* Get3D() const;

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases; TESObjectREFR::Get3D at vtable slot 0x460)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// A NiPointer that takes its object from a handle.
// src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

namespace BuildABot {
    // The robot being built at the workbench.  src: f4decomp_symbols.json (BuildABot::QBuildRobot)
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QBuildRobot();
}

// The menu that modifies a robot at the robot workbench.  src: PC_PDB_2019 RobotModMenu
class RobotModMenu {
protected:
    virtual NiAVObject* GetCurrent3D() const;
};

// The 3D of the robot being built, if there is one.
// src: PC_PDB_2019 0x140bac660
NiAVObject* RobotModMenu::GetCurrent3D() const
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spRobot(BuildABot::QBuildRobot());
    if (spRobot) {
        return spRobot->Get3D();
    }
    return nullptr;
}
}   // namespace f4m_140bac660

// @f4 0x140bac970
// RobotModMenu::GetCurrentName   robotmodmenu.cpp:1298
namespace f4m_140bac980 {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm {
public:
    virtual ~TESForm();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

class Actor;

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // src: f4decomp_symbols.json (TESObjectREFR::GetDisplayFullName)
    const char* GetDisplayFullName();

    Actor* AsActor();
};

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
};

// Form type 0x41 is an actor.
inline Actor* TESObjectREFR::AsActor()
{
    return formType == 0x41 ? static_cast<Actor*>(this) : nullptr;
}


// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// A NiPointer that takes its object from a handle.  src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};
// src: f4decomp_symbols.json (BuildABot::QBuildRobot)
namespace BuildABot {
BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QBuildRobot();
}

// The robot workbench menu.  src: PC_PDB_2019 RobotModMenu
class RobotModMenu {
protected:
    virtual const char* GetCurrentName();
};

// The name of the robot being built, or an empty string.
// src: PC_PDB_2019 0x140bac980
const char* RobotModMenu::GetCurrentName()
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sprobot(BuildABot::QBuildRobot());
    Actor* pRobot = sprobot ? sprobot->AsActor() : nullptr;
    return pRobot ? pRobot->GetDisplayFullName() : "";
}
}   // namespace f4m_140bac980

// @f4 0x140baca00
// RobotModMenu::RenameCurrent   robotmodmenu.cpp:1309
namespace f4m_140baca10 {
class HandleManager;
class ActorValueInfo;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // An empty handle; with a constructor of its own the handle is returned through memory, as the game does.
    BSPointerHandle() {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (ActorValueOwner)
// src: PC_PDB_2019 0x14042e840 (ActorValueOwner::SetActorValue, slot 9 of the Actor table for this base)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void SetActorValue(const ActorValueInfo& akInfo, float afValue);   // src: PC_PDB_2019 0x14042e840
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void SetOverrideName(const char* apName);   // src: PC_PDB_2019 0x140089440
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    ActorValueOwner actorValueOwner;        // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: PC_PDB_2019 (TESObjectREFR tail: parent cell, rotation, position, base object, loaded data,
    // inventory, extra data; 0x110 bytes)
    void* parentCell;                       // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    TESForm* data_objectReference;          // e0
    uint64_t unke8;                         // e8
    void* pLoadedData;                      // f0
    void* pInventoryList;                   // f8
    ExtraDataList* spExtraList;             // 100
    uint16_t usRefScale;                    // 108
    uint8_t eModelState;                    // 10a
    bool bPredestroyed;                     // 10b
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0; form type 41)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

namespace Scaleform
{
    namespace GFx
    {
        // src: PC_PDB_2019 (Scaleform::GFx::Value)
        // src: modding-community layout (object interface, type, value, extra data)
        class Value
        {
        public:
            void* pObjectInterface;     // 00
            uint32_t type;              // 08
            void* value;                // 10
            void* dataAux;              // 18
        };
    }
}

namespace UIUtils
{
    // src: PC_PDB_2019 0x1412c13d0
    void SetText(Scaleform::GFx::Value& arValue, const char* apText, bool abHTML, bool abUpperCase);
}

namespace BuildABot
{
    // src: PC_PDB_2019 0x1409e7980
    BSPointerHandle<TESObjectREFR> QBuildRobot();
}

// src: reasoned name (the actor value the robot menu sets on the renamed robot)
extern ActorValueInfo* DAT_145a68798;
// src: reasoned name (the value it is set to)
extern const float DAT_142c48d60;

// src: RTTI (RobotModMenu: ExamineMenu at 0, BSTEventSink<ActorCPMEvent> at 810; 0x870 bytes)
// src: PC_PDB_2019 (GetCurrentName in virtual slot 2c, RenameCurrent in slot 2d of the primary virtual table)
class RobotModMenu
{
public:
    virtual ~RobotModMenu();
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b();

protected:
    virtual const char* GetCurrentName();   // src: PC_PDB_2019 0x140bac980
    virtual void RenameCurrent(const char* apNewName);

public:
    uint64_t unk008;                        // 008
    uint64_t unk010;                        // 010
    uint64_t unk018;                        // 018
    uint64_t unk020;                        // 020
    uint64_t unk028;                        // 028
    uint64_t unk030;                        // 030
    uint64_t unk038;                        // 038
    uint64_t unk040;                        // 040
    uint64_t unk048;                        // 048
    uint64_t unk050;                        // 050
    uint64_t unk058;                        // 058
    uint64_t unk060;                        // 060
    uint64_t unk068;                        // 068
    uint64_t unk070;                        // 070
    uint64_t unk078;                        // 078
    uint64_t unk080;                        // 080
    uint64_t unk088;                        // 088
    uint64_t unk090;                        // 090
    uint64_t unk098;                        // 098
    uint64_t unk0a0;                        // 0a0
    uint64_t unk0a8;                        // 0a8
    uint64_t unk0b0;                        // 0b0
    uint64_t unk0b8;                        // 0b8
    uint64_t unk0c0;                        // 0c0
    uint64_t unk0c8;                        // 0c8
    uint64_t unk0d0;                        // 0d0
    uint64_t unk0d8;                        // 0d8
    uint64_t unk0e0;                        // 0e0
    uint64_t unk0e8;                        // 0e8
    uint64_t unk0f0;                        // 0f0
    uint64_t unk0f8;                        // 0f8
    uint64_t unk100;                        // 100
    uint64_t unk108;                        // 108
    uint64_t unk110;                        // 110
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    uint64_t unk128;                        // 128
    uint64_t unk130;                        // 130
    uint64_t unk138;                        // 138
    uint64_t unk140;                        // 140
    uint64_t unk148;                        // 148
    uint64_t unk150;                        // 150
    uint64_t unk158;                        // 158
    uint64_t unk160;                        // 160
    uint64_t unk168;                        // 168
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    uint64_t unk1a8;                        // 1a8
    uint64_t unk1b0;                        // 1b0
    uint64_t unk1b8;                        // 1b8
    uint64_t unk1c0;                        // 1c0
    uint64_t unk1c8;                        // 1c8
    uint64_t unk1d0;                        // 1d0
    uint64_t unk1d8;                        // 1d8
    uint64_t unk1e0;                        // 1e0
    uint64_t unk1e8;                        // 1e8
    uint64_t unk1f0;                        // 1f0
    uint64_t unk1f8;                        // 1f8
    uint64_t unk200;                        // 200
    uint64_t unk208;                        // 208
    uint64_t unk210;                        // 210
    uint64_t unk218;                        // 218
    uint64_t unk220;                        // 220
    uint64_t unk228;                        // 228
    uint64_t unk230;                        // 230
    uint64_t unk238;                        // 238
    uint64_t unk240;                        // 240
    uint64_t unk248;                        // 248
    uint64_t unk250;                        // 250
    uint64_t unk258;                        // 258
    uint64_t unk260;                        // 260
    uint64_t unk268;                        // 268
    uint64_t unk270;                        // 270
    uint64_t unk278;                        // 278
    uint64_t unk280;                        // 280
    uint64_t unk288;                        // 288
    uint64_t unk290;                        // 290
    uint64_t unk298;                        // 298
    uint64_t unk2a0;                        // 2a0
    uint64_t unk2a8;                        // 2a8
    uint64_t unk2b0;                        // 2b0
    uint64_t unk2b8;                        // 2b8
    uint64_t unk2c0;                        // 2c0
    uint64_t unk2c8;                        // 2c8
    uint64_t unk2d0;                        // 2d0
    uint64_t unk2d8;                        // 2d8
    uint64_t unk2e0;                        // 2e0
    uint64_t unk2e8;                        // 2e8
    uint64_t unk2f0;                        // 2f0
    uint64_t unk2f8;                        // 2f8
    uint64_t unk300;                        // 300
    uint64_t unk308;                        // 308
    uint64_t unk310;                        // 310
    uint64_t unk318;                        // 318
    uint64_t unk320;                        // 320
    uint64_t unk328;                        // 328
    uint64_t unk330;                        // 330
    uint64_t unk338;                        // 338
    uint64_t unk340;                        // 340
    uint64_t unk348;                        // 348
    uint64_t unk350;                        // 350
    uint64_t unk358;                        // 358
    uint64_t unk360;                        // 360
    uint64_t unk368;                        // 368
    uint64_t unk370;                        // 370
    uint64_t unk378;                        // 378
    uint64_t unk380;                        // 380
    uint64_t unk388;                        // 388
    uint64_t unk390;                        // 390
    uint64_t unk398;                        // 398
    uint64_t unk3a0;                        // 3a0
    uint64_t unk3a8;                        // 3a8
    uint64_t unk3b0;                        // 3b0
    uint64_t unk3b8;                        // 3b8
    uint64_t unk3c0;                        // 3c0
    uint64_t unk3c8;                        // 3c8
    uint64_t unk3d0;                        // 3d0
    uint64_t unk3d8;                        // 3d8
    uint64_t unk3e0;                        // 3e0
    uint64_t unk3e8;                        // 3e8
    uint64_t unk3f0;                        // 3f0
    uint64_t unk3f8;                        // 3f8
    uint64_t unk400;                        // 400
    uint64_t unk408;                        // 408
    uint64_t unk410;                        // 410
    uint64_t unk418;                        // 418
    uint64_t unk420;                        // 420
    uint64_t unk428;                        // 428
    uint64_t unk430;                        // 430
    uint64_t unk438;                        // 438
    uint64_t unk440;                        // 440
    uint64_t unk448;                        // 448
    uint64_t unk450;                        // 450
    uint64_t unk458;                        // 458
    uint64_t unk460;                        // 460
    uint64_t unk468;                        // 468
    uint64_t unk470;                        // 470
    uint64_t unk478;                        // 478
    uint64_t unk480;                        // 480
    uint64_t unk488;                        // 488
    uint64_t unk490;                        // 490
    uint64_t unk498;                        // 498
    uint64_t unk4a0;                        // 4a0
    // src: reasoned name (the menu's text field that shows the current name)
    Scaleform::GFx::Value CurrentNameText;  // 4a8
};

// src: PC_PDB_2019 0x140baca10
void RobotModMenu::RenameCurrent(const char* apNewName)
{
    // Look up the robot being built at the workbench.
    // Q14: the looked-up pointer is copied into a second holder that owns the release; one holder with a
    // destructor handed straight to the lookup compiles to different code (210 bytes, other saved registers).
    BSScopedHandleRef<TESObjectREFR> sprobot(LookupRefByHandle(BuildABot::QBuildRobot()));
    if (sprobot) {
        // Only an actor can be renamed.
        Actor* pRobot = (sprobot->cFormType == 0x41) ? static_cast<Actor*>(sprobot.m_pObject) : 0;
        if (pRobot) {
            // Store the new name on the robot's extra data, refresh the actor value, then show the name.
            pRobot->spExtraList->SetOverrideName(apNewName);
            if (DAT_145a68798)
                pRobot->actorValueOwner.SetActorValue(*DAT_145a68798, DAT_142c48d60);
            UIUtils::SetText(CurrentNameText, GetCurrentName(), false, false);
        }
    }
}
}   // namespace f4m_140baca10

// @f4 0x140baccb0
// RobotModMenu::SetDataForConditionCheck   robotmodmenu.cpp:1720
namespace f4m_140baccc0 {
// src: PC_PDB_2019 0x140baccc0

class TBO_InstanceData;

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    volatile long m_uiRefCount;
};

class TESObjectREFR
{
public:
    uint8_t pad00[0x20];
    BSHandleRefObject handleRef;
    uint8_t pad30[0xb0];
    uint64_t pObjectReference;
    uint8_t padE8[0x18];
    ExtraDataList* extraList;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->handleRef.DecRefCount();
    }

    void Reset(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->handleRef.IncRefCount();
            if (m_pObject)
                m_pObject->handleRef.DecRefCount();
            m_pObject = apObject;
        }
    }

    T* m_pObject;
};

template <unsigned int IDBits = 21, unsigned int AgeBits = 5>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : m_iBits(0) {}
    uint32_t m_iBits;
};

class HandleManager;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    NiPointer<T> get() const;

    Handle m_Handle;
};

struct HandleEntry
{
    uint32_t uiHandle;
    TESObjectREFR* pObject;
};

extern BSSpinLock g_HandleLock;
extern HandleEntry g_HandleTable[];

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiBits = arHandle.m_Handle.m_iBits;
        if (uiBits == 0)
        {
            arSmartPointer.Reset(0);
            return false;
        }
        BSAutoLock<BSSpinLock> kLock(g_HandleLock);
        uint32_t uiIndex = uiBits & 0xFFFFF;
        HandleEntry& entry = g_HandleTable[uiIndex];
        if (entry.uiHandle == uiBits && entry.pObject)
        {
            arSmartPointer.Reset(entry.pObject);
            return true;
        }
        arSmartPointer.Reset(0);
        return false;
    }
};

template <class T, class Handle>
inline NiPointer<T> BSPointerHandle<T, Handle>::get() const
{
    NiPointer<T> spObject;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, spObject);
    return spObject;
}

namespace BuildABot
{
    BSPointerHandle<TESObjectREFR> QBuildRobot();
}

extern uint64_t nsUIUtils_pModdedObject;
extern TBO_InstanceData* nsUIUtils_pModdedInstanceData;

class RobotModMenu
{
protected:
    virtual void SetDataForConditionCheck();
};

// src: PC_PDB_2019 0x140baccc0
void RobotModMenu::SetDataForConditionCheck()
{
    NiPointer<TESObjectREFR> sprobot = BuildABot::QBuildRobot().get();
    nsUIUtils_pModdedObject = sprobot.m_pObject->pObjectReference;
    nsUIUtils_pModdedInstanceData = sprobot.m_pObject->extraList->GetInstanceData();
}
}   // namespace f4m_140baccc0

// @f4 0x140bb3440
// TESObjectREFR::ForEachInventoryItem<<lambda_8feaaf77985e2cd541eb3e6d53ccaea0> >   tesobjectrefr.h:1031
namespace f4m_140bb3450 {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_ForEach(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_2(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_ForEach(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_2(manager, &pair);
        }
    }
}
}   // namespace f4m_140bb3450
