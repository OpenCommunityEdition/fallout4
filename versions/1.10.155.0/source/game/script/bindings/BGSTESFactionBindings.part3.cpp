#include "f4_common.h"
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <utility>
#include "MemoryManager.h"

// @f4 0x1413e9ee0
// GameScript::`anonymous namespace'::SendPlayerToJailFunctor::operator()   bgstesfactionbindings.cpp:79
namespace f4m_1413e9ef0 {
struct Form_1413e9ef0 {
    uint8_t unk00[0x1a];
    uint8_t type;
};

struct Dispatcher_1413e9ef0;

struct DispatcherVtable_1413e9ef0 {
    uint8_t unk00[0x6d0];
    void (*unk6d0)(Dispatcher_1413e9ef0* self, Form_1413e9ef0* form, bool flag0, bool flag1);
};

struct Dispatcher_1413e9ef0 {
    DispatcherVtable_1413e9ef0* vtbl;
};

struct Logger_1413e9ef0;

struct LoggerVtable_1413e9ef0 {
    uint8_t unk00[0x1e0];
    void (*unk1e0)(Logger_1413e9ef0* self, void* message, uint32_t id, uint32_t severity);
};

struct Logger_1413e9ef0 {
    LoggerVtable_1413e9ef0* vtbl;
};

struct ErrorMessage_1413e9ef0 {
    void* vtbl;
    const char* text;
};

struct LocalString_1413e9ef0 {
    void* unk00;
    uint64_t unk08;
};

struct Request_1413e9ef0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t count;
    uint32_t formId;
    uint8_t flags;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    void* data;
};

struct InitState_1413e9ef0 {
    union {
        uint64_t unk00;
        uint32_t unk00_32;
    };
    uint64_t unk08;
};

struct Out_1413e9ef0 {
    uint64_t unk00;
    uint64_t unk08;
};

struct OutNarrow_1413e9ef0 {
    uint32_t unk00;
};

extern "C" {
Form_1413e9ef0* TESForm_GetFormByNumericID(uint32_t formId);
void GameScript_LogFormError(Form_1413e9ef0* form, const char* name, void* data, uint32_t count, int mode);
void BSScript_ICachedErrorMessage_ctor(void* message);
void BSFixedString_ctor(void* str);
void BSFixedString_dtor(void* str);
void BSScript_ICachedErrorMessage_dtor(void* message);
void atexit_f(void* arg);
void BSScript_Variable_Assign(Out_1413e9ef0* out, InitState_1413e9ef0* state);

extern const char DAT_142da3df0[];
extern uint8_t DAT_142d8dce0;
extern const char DAT_142da3e30[];
extern uint8_t QNoneValue_2_destroy_noneVar;
extern Dispatcher_1413e9ef0* pPlayer;
extern InitState_1413e9ef0 DAT_145a69250;
extern uint32_t DAT_145a69260;
}

Out_1413e9ef0* GameScript_SendPlayerToJailFunctor_op_call(Request_1413e9ef0* request, Out_1413e9ef0* out)
{
    Form_1413e9ef0* form = TESForm_GetFormByNumericID(request->formId);
    if (form != 0) {
        if (form->type == 0xe) {
            uint8_t flags = request->flags;
            Dispatcher_1413e9ef0* dispatcher = pPlayer;
            DispatcherVtable_1413e9ef0* vtbl = dispatcher->vtbl;
            vtbl->unk6d0(dispatcher, form, (flags & 1) != 0, ((flags >> 1) & 1) != 0);
        } else {
            GameScript_LogFormError(form, DAT_142da3df0, request->data, request->count, 2);
        }
    } else {
        uint32_t id = request->count;
        Logger_1413e9ef0* logger = (Logger_1413e9ef0*)request->data;
        ErrorMessage_1413e9ef0 message;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.vtbl = &DAT_142d8dce0;
        message.text = DAT_142da3e30;
        LocalString_1413e9ef0 str;
        BSFixedString_ctor(&str);
        logger->vtbl->unk1e0(logger, &message, id, 2);
        BSFixedString_dtor(&str);
        BSScript_ICachedErrorMessage_dtor(&message);
    }

    uint32_t globalFlags = DAT_145a69260;
    uint64_t zero = 0;
    if ((globalFlags & 1) == 0) {
        globalFlags |= 1;
        DAT_145a69250.unk00 = zero;
        void* initArg = &QNoneValue_2_destroy_noneVar;
        DAT_145a69250.unk00_32 = (uint32_t)zero;
        DAT_145a69250.unk08 = zero;
        DAT_145a69260 = globalFlags;
        atexit_f(initArg);
    }

    Out_1413e9ef0* wide = out;
    OutNarrow_1413e9ef0* narrow = (OutNarrow_1413e9ef0*)out;
    wide->unk00 = zero;
    (&narrow->unk00)[0] = (uint32_t)zero;
    InitState_1413e9ef0* state = &DAT_145a69250;
    wide->unk08 = zero;
    BSScript_Variable_Assign(out, state);
    return out;
}
}   // namespace f4m_1413e9ef0

// @f4 0x1413ea020
// GameScript::`anonymous namespace'::SendPlayerToJailFunctor::SaveImpl   bgstesfactionbindings.cpp:98
namespace f4m_1413ea030 {
struct Object_1413ea030
{
    uint64_t unk00;         
    uint64_t unk08;         
    uint8_t* writePtr;      
};

struct Target_1413ea030
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual int unk28(int arg, uint8_t* out) = 0;

    uint64_t unk08Data;                  
    Object_1413ea030* buffer;            
    uint8_t flag;                        
};

struct Source_1413ea030
{
    uint64_t unk00;         
    uint64_t unk08;         
    uint32_t id;            
    uint8_t byteValue;      
};

bool GameScript_WriteFormIDToSave(Target_1413ea030* target, uint32_t id);
int BSStorage_PrepareStreamBuffer(Target_1413ea030* target, int arg);

bool GameScript_SendPlayerToJailFunctor_SaveImpl(Source_1413ea030* source, Target_1413ea030* target)
{
    if (GameScript_WriteFormIDToSave(target, source->id))
    {
        uint8_t value = source->byteValue;
        if (target->flag && target->buffer)
        {
            if (BSStorage_PrepareStreamBuffer(target, 1) != 0)
                return false;
            Object_1413ea030* buffer = target->buffer;
            *buffer->writePtr = value;
            ++buffer->writePtr;
        }
        else
        {
            if (target->unk28(1, &value) != 0)
                return false;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1413ea030

// @f4 0x1413ea120
// GameScript::`anonymous namespace'::mem_Faction_CanPayCrimeGold   bgstesfactionbindings.cpp:126
namespace f4m_1413ea130 {
uint32_t TESObjectREFR_GetGoldAmount(char*);
extern char* pPlayer;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool GameScript_mem_Faction_CanPayCrimeGold(char* arg0, char* arg1, char* arg2)
{
    char* value1 = pPlayer;
    char* value2 = *reinterpret_cast<char**>(value1);
    uint32_t result3 = (*reinterpret_cast<uint32_t (***)(char*, char*)>(value1))[217](value1, arg2);
    uint32_t result4 = TESObjectREFR_GetGoldAmount(value1);
    bool value5 = result4 >= result3;
    return value5;
}
}   // namespace f4m_1413ea130

// @f4 0x1413ea220
// GameScript::`anonymous namespace'::mem_Faction_GetFactionReaction   bgstesfactionbindings.cpp:212
namespace f4m_1413ea230 {
class Actor;
class TESFaction;

extern const void* DAT_142d8dce0[];  // CachedErrorMessageImpl<const char*> vtable
extern const char DAT_142d942b8[];

// Cached error message posted to the virtual machine.
struct CachedStringMessage {
    const void* const* vtable;
    const char* text;
    void* message;
};

class VirtualMachine {
public:
    void PostError(CachedStringMessage* error, uint32_t stackID, uint32_t severity) {
        PostErrorImpl(error, stackID, severity);
    }

private:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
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
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void PostErrorImpl(CachedStringMessage* error, uint32_t stackID, uint32_t severity);  // slot 60
};

void BSScript_ICachedErrorMessage_ctor(CachedStringMessage* message);
void BSScript_ICachedErrorMessage_dtor(CachedStringMessage* message);
void BSFixedString_ctor(void** text);
void BSFixedString_dtor(void** text);
uint32_t Actor_GetFactionFightReaction(Actor* actor, TESFaction* faction);

uint32_t GameScript_mem_Faction_GetFactionReaction(VirtualMachine* vm, uint32_t stackID, TESFaction* faction, Actor* actor)
{
    uint32_t result = 0;
    if (actor) {
        result = Actor_GetFactionFightReaction(actor, faction);
    } else {
        CachedStringMessage error;
        BSScript_ICachedErrorMessage_ctor(&error);
        error.vtable = DAT_142d8dce0;
        error.text = DAT_142d942b8;
        BSFixedString_ctor(&error.message);
        vm->PostError(&error, stackID, 2);
        BSFixedString_dtor(&error.message);
        BSScript_ICachedErrorMessage_dtor(&error);
    }
    return result;
}
}   // namespace f4m_1413ea230

// @f4 0x1413ea690
// GameScript::`anonymous namespace'::mem_Faction_SetEnemy   bgstesfactionbindings.cpp:360
namespace f4m_1413ea6a0 {
// Papyrus Faction.SetEnemy: records the relation from this faction to the other one, and from the
// other one back, then tells the process lists. A None other faction posts a Papyrus error.

struct FUN_1413ea6a0_Faction;
struct FUN_1413ea6a0_VM;
struct FUN_1413ea6a0_ProcessLists;

struct FUN_1413ea6a0_ErrorMessage {
    const void* vtable;
    const char* message;
};

struct FUN_1413ea6a0_String {
    const char* text;
};

struct FUN_1413ea6a0_ErrorState {
    FUN_1413ea6a0_ErrorMessage message;
    FUN_1413ea6a0_String text;
};

void TESFaction_SetFactionFightReaction(FUN_1413ea6a0_Faction* faction, FUN_1413ea6a0_Faction* other, uint32_t neutral);
void ProcessLists_ClearCachedFactionFightReactions(FUN_1413ea6a0_ProcessLists* lists);
void BSScript_ICachedErrorMessage_ctor(FUN_1413ea6a0_ErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(FUN_1413ea6a0_ErrorMessage* message);
void BSFixedString_ctor(FUN_1413ea6a0_String* text);
void BSFixedString_dtor(FUN_1413ea6a0_String* text);

extern const char DAT_142d8dce0[];
extern FUN_1413ea6a0_ProcessLists* DAT_1458cee98;

typedef void (*FUN_1413ea6a0_PostError)(FUN_1413ea6a0_VM* vm, FUN_1413ea6a0_ErrorMessage* message, uint32_t stackId, int severity);

void GameScript_mem_Faction_SetEnemy(FUN_1413ea6a0_VM* vm, uint32_t stackId, FUN_1413ea6a0_Faction* self, FUN_1413ea6a0_Faction* akOther, bool abSelfIsNeutralToOther, bool abOtherIsNeutralToSelf)
{
    if (akOther != 0) {
        if (!abSelfIsNeutralToOther) {
            TESFaction_SetFactionFightReaction(self, akOther, true);
        } else {
            TESFaction_SetFactionFightReaction(self, akOther, false);
        }
        if (!abOtherIsNeutralToSelf) {
            TESFaction_SetFactionFightReaction(akOther, self, true);
        } else {
            TESFaction_SetFactionFightReaction(akOther, self, false);
        }
        ProcessLists_ClearCachedFactionFightReactions(DAT_1458cee98);
    } else {
        FUN_1413ea6a0_ErrorState error;
        BSScript_ICachedErrorMessage_ctor(&error.message);
        error.message.vtable = DAT_142d8dce0;
        error.message.message = "Cannot be an ally of a None faction";
        BSFixedString_ctor(&error.text);
        FUN_1413ea6a0_PostError post = *reinterpret_cast<FUN_1413ea6a0_PostError*>(
            reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(vm)) + 0x1e0);
        post(vm, &error.message, stackId, 2);
        BSFixedString_dtor(&error.text);
        BSScript_ICachedErrorMessage_dtor(&error.message);
    }
}
}   // namespace f4m_1413ea6a0

// @f4 0x1413ec3c0
// GameScript::`anonymous namespace'::SendPlayerToJailFunctor::~SendPlayerToJailFunctor
namespace f4m_1413ec3d0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x18.  src: reasoned name
struct Holder {
    char unknown000[0x18];
    RefObject* object;

    void GameScript_SendPlayerToJailFunctor_dtor();
};

void GameScript_DelayFunctor_dtor(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::GameScript_SendPlayerToJailFunctor_dtor()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    GameScript_DelayFunctor_dtor(this);
}
}   // namespace f4m_1413ec3d0

// @f4 0x1413ec8e0
// GameScript::`anonymous namespace'::SendPlayerToJailFunctor::`scalar deleting destructor'
namespace f4m_1413ec8f0 {
struct RefCounted
{
    void** vtable;
    long   count;
};

struct ManagedObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    RefCounted* ref;
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void*, int*);
void MemoryManager_Deallocate(void*, void*, bool);
void GameScript_DelayFunctor_dtor(ManagedObject*);

ManagedObject* GameScript_SendPlayerToJailFunctor_scalar_deleting_destructor(ManagedObject* object, uint32_t flags)
{
    RefCounted* ref = object->ref;
    if (ref != nullptr)
    {
        if (_InterlockedDecrement(&ref->count) == 0)
            ((void (*)(RefCounted*, int))ref->vtable[0])(ref, 1);
    }

    GameScript_DelayFunctor_dtor(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }

    return object;
}
}   // namespace f4m_1413ec8f0

// @f4 0x1413ed310
// GameScript::ConcreteDelayFunctorFactory<GameScript::`anonymous namespace'::SendPlayerToJailFunctor,18>::Create   bgsgamescriptdelayfunctor.h:136
namespace f4m_1413ed320 {
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
// MemoryManager::UpdateInitState (protected static in the game)
void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T> static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject = 0) : pObject(apObject) { if (pObject) RefManager::Acquire(pObject); }
    ~BSTSmartPointer() { if (pObject) RefManager::Release(pObject); }
    BSTSmartPointer& operator=(T* apObject)
    {
        BSTSmartPointer kTemp(apObject);
        if (pObject != kTemp.pObject)
        {
            T* pOld = pObject;
            pObject = kTemp.pObject;
            kTemp.pObject = pOld;
        }
        return *this;
    }
    T* pObject;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}
    long iRefCount;
};

// A reference handle; its default constructor clears it.
struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(0) {}
    unsigned int uiHandle;
};

namespace BSScript { class Variable; }

namespace GameScript
{
class DelayFunctor : public BSIntrusiveRefCounted
{
public:
    DelayFunctor() : uiStackID(0) {}
    virtual ~DelayFunctor();
    virtual void Run(BSScript::Variable& arResult) = 0;
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    unsigned int uiStackID;
};

class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const = 0;
};

template <class T, unsigned int ID>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const;
};

template <class T, unsigned int ID>
void ConcreteDelayFunctorFactory<T, ID>::Create(BSTSmartPointer<DelayFunctor>& apNewObj) const
{
    apNewObj = new T();
}

// A pointer member whose default constructor clears it.
struct ObjectPointer
{
    ObjectPointer() : pObject(0) {}
    void* pObject;
};

namespace
{
class SendPlayerToJailFunctor : public DelayFunctor
{
public:
    SendPlayerToJailFunctor() : uiUnk10(0), bUnk14(false) {}
    virtual ~SendPlayerToJailFunctor();
    virtual void Run(BSScript::Variable& arResult);
    unsigned int uiUnk10;
    bool bUnk14;
    ObjectPointer kUnk18;
};
}

// src: PC_PDB_2019 0x1413ed320
template class ConcreteDelayFunctorFactory<SendPlayerToJailFunctor, 18>;
}
}   // namespace f4m_1413ed320

// @f4 0x142ada5f0
// GameScript::`anonymous namespace'::`dynamic initializer for 'sSendPlayerToJailFunctorFactory''   bgstesfactionbindings.cpp:74
namespace f4m_142ada600 {
extern unsigned char sSendPlayerToJailFunctorFactory_f[];
void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_f(void (*)());
void GameScript_destroy_sSendPlayerToJailFunctorFactory();

void GameScript_init_sSendPlayerToJailFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(0x12, sSendPlayerToJailFunctorFactory_f);
    atexit_f(GameScript_destroy_sSendPlayerToJailFunctorFactory);
}
}   // namespace f4m_142ada600

// @f4 0x142bf9f60
// GameScript::`anonymous namespace'::`dynamic atexit destructor for 'sSendPlayerToJailFunctorFactory''
namespace f4m_142bf9f70 {
struct DelayFunctorFactory
{
    const void* vtable;
};

extern DelayFunctorFactory sSendPlayerToJailFunctorFactory_f;
extern const char DAT_142da3dd8;
void GameScript_DelayFunctorFactory_UnregisterFactory(int32_t functorType);
void GameScript_DelayFunctorFactory_dtor(DelayFunctorFactory* factory);

void GameScript_destroy_sSendPlayerToJailFunctorFactory()
{
    const int32_t sendPlayerToJail = 0x12;
    sSendPlayerToJailFunctorFactory_f.vtable = &DAT_142da3dd8;
    GameScript_DelayFunctorFactory_UnregisterFactory(sendPlayerToJail);
    return GameScript_DelayFunctorFactory_dtor(&sSendPlayerToJailFunctorFactory_f);
}
}   // namespace f4m_142bf9f70
