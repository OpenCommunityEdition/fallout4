#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140f38be0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140f38bf0 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* lambda_3763db3e_ctor(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_140f38bf0

// @f4 0x140f38c00
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140f38c10 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140f38c10

// @f4 0x140f38c40
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_140f38c50 {
struct Pair140f38c50 { int value; };

Pair140f38c50* lambda_3917b636_ctor(Pair140f38c50* self, Pair140f38c50* other)
{
    self->value = other->value;
    return self;
}
}   // namespace f4m_140f38c50

// @f4 0x140f38c50
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f38c60 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3917b636_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140f38c60

// @f4 0x140f38ca0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f38cb0 {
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
}   // namespace f4m_140f38cb0

// @f4 0x140f38cf0
// MovementHandlerAgentPlayerControlsActionTrigger::MovementHandlerAgentPlayerControlsActionTrigger   movementhandleragentplayercontrolsactiontrigger.cpp:24
namespace f4m_140f38d00 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	void** pVtable18;
	volatile unsigned int u20;
};
extern void* DAT_142d47d68[];
void MovementHandlerAgent_ctor(Object* apThis);
extern void* DAT_142d47de0[];

Object* MovementHandlerAgentPlayerControlsActionTrigger_ctor(Object* apThis)
{
	MovementHandlerAgent_ctor(apThis);
	apThis->pVtable = DAT_142d47d68;
	apThis->pVtable18 = DAT_142d47de0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace f4m_140f38d00

// @f4 0x140f38d50
// MovementHandlerAgentPlayerControlsActionTrigger::GetAgentType   movementhandleragentplayercontrolsactiontrigger.cpp:63
namespace f4m_140f38d60 {
// Returns the address of a process-lifetime object whose one-time setup runs on the first call.
// The setup stores the label "Player Controls Actions Trigger" and registers the teardown at exit.

extern uint32_t DAT_145ad3a38;
extern uint64_t typeString_f;
extern uint64_t QClassAgentType_2_destroy_typeString;

void BSFixedString_ctor(void* self, const char* text);
void atexit_f(void* teardown);

void* MovementHandlerAgentPlayerControlsActionTrigger_GetAgentType() {
    if ((DAT_145ad3a38 & 1) == 0) {
        DAT_145ad3a38 |= 1;
        BSFixedString_ctor(&typeString_f, "Player Controls Actions Trigger");
        atexit_f(&QClassAgentType_2_destroy_typeString);
    }
    return &typeString_f;
}
}   // namespace f4m_140f38d60

// @f4 0x140f38db0
// MovementHandlerAgentPlayerControlsActionTrigger::QClassAgentType   movementhandleragentplayercontrolsactiontrigger.cpp:71
namespace f4m_140f38dc0 {
extern int DAT_145ad3a38;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString_2();

void* MovementHandlerAgentPlayerControlsActionTrigger_QClassAgentType()
{
    if ((DAT_145ad3a38 & 1) == 0)
    {
        DAT_145ad3a38 = DAT_145ad3a38 | 1;
        BSFixedString_ctor(typeString_f, "Player Controls Actions Trigger");
        atexit_f(QClassAgentType_2_destroy_typeString_2);
    }
    return typeString_f;
}
}   // namespace f4m_140f38dc0

// @f4 0x140f38e10
// MovementHandlerAgentPlayerControlsActionTrigger::GetAgentSaveType   movementhandleragentplayercontrolsactiontrigger.cpp:80
namespace f4m_140f38e20 {
uint8_t MovementHandlerAgentPlayerControlsActionTrigger_GetAgentSaveType()
{
    return 0x85;
}
}   // namespace f4m_140f38e20

// @f4 0x140f38e20
// MovementHandlerAgentPlayerControlsActionTrigger::QClassAgentSaveType   movementhandleragentplayercontrolsactiontrigger.cpp:88
namespace f4m_140f38e30 {
uint8_t MovementHandlerAgentPlayerControlsActionTrigger_QClassAgentSaveType()
{
    return 0x85;
}
}   // namespace f4m_140f38e30

// @f4 0x140f38e30
// MovementHandlerAgentPlayerControlsActionTrigger::Activate   movementhandleragentplayercontrolsactiontrigger.cpp:34
namespace f4m_140f38e40 {
class FormHandle {
public:
    FormHandle(const FormHandle& other) : value(other.value) {}
    FormHandle& operator=(const FormHandle& other) { value = other.value; return *this; }

    uint32_t value;
};

class LinkedForm {
public:
    uint8_t unk00[0x1a];
    uint8_t formType;

    FormHandle Actor_GetActorHandle();
};

class IdSource {
public:
    virtual void Unk00();
    virtual uint32_t GetId();
};

struct HandleWatcher {
    uint64_t unk00;
    uint64_t unk08;
    IdSource* source;
    uint64_t unk18;
    FormHandle handle;
};

LinkedForm* TESForm_GetFormByNumericID(uint32_t id);
class HandleRegistry;
extern HandleRegistry* DAT_1459da218;
void PlayerControls_RegisterActor(HandleRegistry* registry, FormHandle* handle);

// Looks up the source's form; for type 0x41 stores its handle and registers it.
void MovementHandlerAgentPlayerControlsActionTrigger_Activate(HandleWatcher* watcher) {
    LinkedForm* form = TESForm_GetFormByNumericID(watcher->source->GetId());
    if (form && form->formType == 0x41) {
        watcher->handle = form->Actor_GetActorHandle();
        if (DAT_1459da218) {
            PlayerControls_RegisterActor(DAT_1459da218, &watcher->handle);
        }
    }
}
}   // namespace f4m_140f38e40

// @f4 0x140f38e90
// MovementHandlerAgentPlayerControlsActionTrigger::Deactivate   movementhandleragentplayercontrolsactiontrigger.cpp:50
namespace f4m_140f38ea0 {
// MovementHandlerAgentPlayerControlsActionTrigger, virtual function slot 9.  src: RTTI (class and vtable).
// The private field at offset 0x20 mirrors a global action-trigger id; the manager is notified of a change.
struct MovementHandlerAgentPlayerControlsActionTrigger {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    int triggerId;  // 0x20
};

extern int BSUntypedPointerHandle_hNull;
extern void* DAT_1459da218;

void PlayerControls_UnregisterActor(void* manager, int* triggerId);

void MovementHandlerAgentPlayerControlsActionTrigger_Deactivate(MovementHandlerAgentPlayerControlsActionTrigger* self)
{
    int* triggerId = &self->triggerId;
    if (*triggerId != BSUntypedPointerHandle_hNull) {
        if (DAT_1459da218)
            PlayerControls_UnregisterActor(DAT_1459da218, triggerId);
        *triggerId = BSUntypedPointerHandle_hNull;
    }
}
}   // namespace f4m_140f38ea0

// @f4 0x140f38ed0
// MovementHandlerAgentPlayerControlsActionTrigger::UpdateSmallDelta   movementhandleragentplayercontrolsactiontrigger.cpp:96
namespace f4m_140f38ee0 {
class MovementHandlerAgentPlayerControlsActionTrigger;

// src: RTTI (slot 2 of MovementHandlerAgentPlayerControlsActionTrigger's vtable); the function's name is not known. It does nothing (an empty virtual function).
void MovementHandlerAgentPlayerControlsActionTrigger_UpdateSmallDelta(MovementHandlerAgentPlayerControlsActionTrigger* object)
{
}
}   // namespace f4m_140f38ee0

// @f4 0x140f38ee0
// MovementHandlerAgentPlayerControlsActionTrigger::UpdateLargeDelta   movementhandleragentplayercontrolsactiontrigger.cpp:105
namespace f4m_140f38ef0 {
class MovementHandlerAgentPlayerControlsActionTrigger;

// src: RTTI (slot 3 of MovementHandlerAgentPlayerControlsActionTrigger's vtable); the function's name is not known. It does nothing (an empty virtual function).
void MovementHandlerAgentPlayerControlsActionTrigger_UpdateLargeDelta(MovementHandlerAgentPlayerControlsActionTrigger* object)
{
}
}   // namespace f4m_140f38ef0

// @f4 0x140f38ef0
// <lambda_50a6e630ab48ccdcc5302b1db0fd6635>::<lambda_50a6e630ab48ccdcc5302b1db0fd6635>   bsqueuedresourcecollection.h:216
namespace f4m_140f38f00 {
struct Pair140f38f00 { int value; };

Pair140f38f00* lambda_50a6e630_ctor(Pair140f38f00* self, Pair140f38f00* other)
{
    self->value = other->value;
    return self;
}
}   // namespace f4m_140f38f00

// @f4 0x140f38f00
// <lambda_50a6e630ab48ccdcc5302b1db0fd6635>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f38f10 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_50a6e630_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f38f10

// @f4 0x140f38f80
// <lambda_3a06bc90eb16b7655951ba5d64c4e136>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f38f90 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3a06bc90_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f38f90

// @f4 0x140f39010
// <lambda_98ad5653c51d19e7cb116b4a1f15f23f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f39020 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_98ad5653_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f39020

// @f4 0x140f39030
// <lambda_98ad5653c51d19e7cb116b4a1f15f23f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f39040 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_98ad5653(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f39040

// @f4 0x140f39080
// <lambda_cc3628989d7db17f1872268bf646574b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f39090 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140f39090 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140f39090 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140f39090* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140f39090* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_cc362898_op_call(void* context, Entry140f39090** item)
{
    EntryManager140f39090* manager = DAT_1438ccfd0;
    Entry140f39090* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140f39090

// @f4 0x140f390d0
// <lambda_cc3628989d7db17f1872268bf646574b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f390e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_cc362898(ManagedObject* const& object)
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
}   // namespace f4m_140f390e0

// @f4 0x140f39130
// AutoRegisterCreator<MovementHandlerAgentPlayerControlsActionTrigger,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterCreator<MovementHandlerAgentPlayerControlsActionTrigger,BSTCr   bstcreatefactory.h:124
namespace f4m_140f39140 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentPlayerControlsActionTrigger;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementAgent>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementHandlerAgentPlayerControlsActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementHandlerAgentPlayerControlsActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace f4m_140f39140

// @f4 0x140f39180
// AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterFactory<BSTDerivedCreator<Mo   bstfactory.h:205
namespace f4m_140f39190 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentPlayerControlsActionTrigger;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_140f39190

// @f4 0x140f391d0
// AutoRegisterMovementAgentCreator<MovementHandlerAgentPlayerControlsActionTrigger>::AutoRegisterMovementAgentCreator<MovementHandlerAgentPlayerControlsActionTrigger>   movementagent.h:166
namespace f4m_140f391e0 {
class BSFixedString;
class MovementAgent;
class MovementHandlerAgentPlayerControlsActionTrigger;
template <class Derived, class Base>
struct BSTDerivedCreator;

// Keeps the factories of one object family by id.  src: RTTI
template <class Key, class Base, uint32_t Size>
class BSTCreateFactoryManager {
public:
    typedef Key KeyType;
    typedef Base BaseType;

    // The id-to-factory table.
    struct Table {
        void BSTScatterTableBase_SetAtImpl(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance();

    void* unk00;
    Table factories;
};

// A factory that adds itself to its manager when it is built.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory {
public:
    AutoRegisterFactory(const typename Manager::KeyType& key)
    {
        void* self = this;
        Manager::BSTSingletonImplicit_QInstance()->factories.BSTScatterTableBase_SetAtImpl(key, self);
    }

    virtual typename Manager::BaseType* Create() = 0;
};

void MovementAgent_RegisterSaveType(bool flag, const BSFixedString& name);

// The self-registering factory of one movement agent type.  src: RTTI
template <class Type>
class AutoRegisterMovementAgentCreator
    : public AutoRegisterFactory<BSTDerivedCreator<Type, MovementAgent>,
                                 BSTCreateFactoryManager<BSFixedString, MovementAgent, 64> > {
public:
    AutoRegisterMovementAgentCreator(const BSFixedString& name, bool flag);

    virtual MovementAgent* Create();
};

// Registers the factory under its name, then reports the name and flag to the movement system.
// src: RTTI (the two vtables this constructor installs)
template <class Type>
AutoRegisterMovementAgentCreator<Type>::AutoRegisterMovementAgentCreator(const BSFixedString& name, bool flag)
    : AutoRegisterFactory<BSTDerivedCreator<Type, MovementAgent>,
                          BSTCreateFactoryManager<BSFixedString, MovementAgent, 64> >(name)
{
    MovementAgent_RegisterSaveType(flag, name);
}

template AutoRegisterMovementAgentCreator<MovementHandlerAgentPlayerControlsActionTrigger>::
    AutoRegisterMovementAgentCreator(const BSFixedString& name, bool flag);
}   // namespace f4m_140f391e0

// @f4 0x140f392a0
// AutoRegisterCreator<MovementHandlerAgentPlayerControlsActionTrigger,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_140f392b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementHandlerAgentPlayerControlsActionTrigger;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentPlayerControlsActionTrigger@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementHandlerAgentPlayerControlsActionTrigger@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementHandlerAgentPlayerControlsActionTrigger@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementHandlerAgentPlayerControlsActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<MovementHandlerAgentPlayerControlsActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<MovementHandlerAgentPlayerControlsActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<MovementHandlerAgentPlayerControlsActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f392b0

// @f4 0x140f392f0
// AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_140f39300 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementHandlerAgentPlayerControlsActionTrigger;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentPlayerControlsActionTrigger@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementHandlerAgentPlayerControlsActionTrigger@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f39300

// @f4 0x140f39340
// AutoRegisterMovementAgentCreator<MovementHandlerAgentPlayerControlsActionTrigger>::`scalar deleting destructor'
namespace f4m_140f39350 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementHandlerAgentPlayerControlsActionTrigger;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class T> struct AutoRegisterMovementAgentCreator;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentPlayerControlsActionTrigger@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementHandlerAgentPlayerControlsActionTrigger@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementHandlerAgentPlayerControlsActionTrigger@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementHandlerAgentPlayerControlsActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterMovementAgentCreator@VMovementHandlerAgentPlayerControlsActionTrigger@@@@)
template <>
struct AutoRegisterMovementAgentCreator<MovementHandlerAgentPlayerControlsActionTrigger> : public AutoRegisterCreator<MovementHandlerAgentPlayerControlsActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterMovementAgentCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterMovementAgentCreator<MovementHandlerAgentPlayerControlsActionTrigger>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterMovementAgentCreator<MovementHandlerAgentPlayerControlsActionTrigger>* object, unsigned int flags)
{
    object->AutoRegisterMovementAgentCreator<MovementHandlerAgentPlayerControlsActionTrigger>::~AutoRegisterMovementAgentCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f39350

// @f4 0x140f39390
// BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger,MovementAgent>::`scalar deleting destructor'
namespace f4m_140f393a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementAgent;

class MovementHandlerAgentPlayerControlsActionTrigger;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentPlayerControlsActionTrigger@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>* object, unsigned int flags)
{
    object->BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f393a0

// @f4 0x140f393e0
// MovementHandlerAgentPlayerControlsActionTrigger::`scalar deleting destructor'
namespace f4m_140f393f0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// MovementHandlerAgentPlayerControlsActionTrigger (src: RTTI)
struct MovementHandlerAgentPlayerControlsActionTrigger {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
};

// src: RTTI vtable ??_7MovementHandlerAgentPlayerControlsActionTrigger@@6B@
extern const void* const DAT_142d47d68[];
// src: RTTI vtable ??_7MovementHandlerAgentPlayerControlsActionTrigger@@6BIMovementHandlerAgent@@@
extern const void* const DAT_142d47de0[];
void MovementHandlerAgent_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the MovementHandlerAgentPlayerControlsActionTrigger vtable)
MovementHandlerAgentPlayerControlsActionTrigger* MovementHandlerAgentPlayerControlsActionTrigger_ScalarDeletingDestructor(MovementHandlerAgentPlayerControlsActionTrigger* object, uint32_t flags)
{
    object->vtable = DAT_142d47d68;
    object->vtableIMovementHandlerAgent = DAT_142d47de0;
    MovementHandlerAgent_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140f393f0

// @f4 0x140f39450
// BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_140f39460 {
// BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>::Create: allocates the
// 0x28-byte agent from the engine heap, runs the MovementHandlerAgent base constructor, installs the derived
// primary and secondary vtables, then zeroes the agent's own trailing field.
// src: reasoned name unknown; kept as the placeholder.

extern uint8_t DAT_1438cc980[];   // the engine heap
extern int32_t DAT_1438cce00;     // its initialisation state (2 = ready)

void MemoryManager_UpdateInitState(void* heap, int32_t* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);
void MovementHandlerAgent_ctor(void* agent) throw();   // MovementHandlerAgent base constructor

extern const uint8_t DAT_142d47d68[];   // MovementHandlerAgentPlayerControlsActionTrigger primary vtable
extern const uint8_t DAT_142d47de0[];   // its secondary vtable

// The MovementHandlerAgent part with the derived vtables installed.
struct AgentBase140f39460 {
    AgentBase140f39460()
    {
        MovementHandlerAgent_ctor(this);
        vtable = DAT_142d47d68;
        vtable18 = DAT_142d47de0;
    }

    const void* vtable;     // 00
    uint8_t unk08[0x10];    // 08
    const void* vtable18;   // 18
};

// Zero-initialised 32-bit field owned by the derived agent.
struct Field140f39460 {
    Field140f39460() : value(0) {}

    uint32_t value;
};

struct Agent140f39460 : public AgentBase140f39460 {
    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
    }

    Field140f39460 unk20;   // 20
};

struct Creator140f39460 {
    Agent140f39460* BSTDerivedCreator_Create();
};

Agent140f39460* Creator140f39460::BSTDerivedCreator_Create()
{
    return new Agent140f39460;
}
}   // namespace f4m_140f39460

// @f4 0x140f394d0
// BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger,MovementAgent>::Destroy   bstcreatefactory.h:111
namespace f4m_140f394e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementHandlerAgentPlayerControlsActionTrigger;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVMovementAgent@@)
class MovementAgent : public BSIntrusiveRefCounted {
public:
    virtual ~MovementAgent() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>* creator, MovementAgent* object)
{
    delete object;
}
}   // namespace f4m_140f394e0

// @f4 0x142aaec50
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aaec60 {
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
}   // namespace f4m_142aaec60

// @f4 0x142aaec80
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aaec90 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aaec90

// @f4 0x142aaec90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142aaeca0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142aaeca0

// @f4 0x142aaeca0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142aaecb0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142aaecb0

// @f4 0x142aaecb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142aaecc0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142aaecc0

// @f4 0x142aaecc0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142aaecd0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142aaecd0

// @f4 0x142aaece0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142aaecf0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142aaecf0

// @f4 0x142aaed00
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142aaed10 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142aaed10

// @f4 0x142aaee30
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142aaee40 {
extern const float DAT_142c48d60;
extern const float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Static initializer: stores the ratio of two constants in a global float.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = DAT_142c48d60 / fHk2BSScaleSC;
}
}   // namespace f4m_142aaee40

// @f4 0x142aaee50
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142aaee60 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142aaee60

// @f4 0x142aaee70
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142aaee80 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142aaee80

// @f4 0x142aaee90
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142aaeea0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142aaeea0

// @f4 0x142aaeeb0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142aaeec0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad3a24;
extern float DAT_145ad3a28;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad3a24 = fBS2HkScaleSC_f;
	DAT_145ad3a28 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142aaeec0

// @f4 0x142aaeee0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142aaeef0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad3a14;
extern float DAT_145ad3a18;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad3a14 = fHk2BSScaleSC;
	DAT_145ad3a18 = fHk2BSScaleSC;
}
}   // namespace f4m_142aaeef0

// @f4 0x142be5190
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be51a0 {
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
void DestroyNiPtrArray_142be51a0() {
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
}   // namespace f4m_142be51a0

// @f4 0x142be51f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be5200 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be5200

// @f4 0x142be5200
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be5210 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be5210

// @f4 0x142be5210
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be5220 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be5220

// @f4 0x142be5220
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementHandlerAgentPlayerControlsActionTrigger''
namespace f4m_142be5230 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_145ad3a00;

void destroy_autoRegisterMovementHandlerAgentPlayerControlsActionTrigger()
{
    DAT_145ad3a00 = &DAT_142c69048;
}
}   // namespace f4m_142be5230

// @f4 0x142be5230
// `MovementHandlerAgentPlayerControlsActionTrigger::QClassAgentType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142be5240 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_f;
void BSFixedString_dtor(void *object);

void QClassAgentType_2_destroy_typeString_2() { BSFixedString_dtor(&typeString_f); }
}   // namespace f4m_142be5240
