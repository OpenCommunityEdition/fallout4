#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1407924a0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1407924b0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1407924b0

// @f4 0x1407924c0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1407924d0 {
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
}   // namespace f4m_1407924d0

// @f4 0x140792500
// PathingRequestFly::PathingRequestFly   pathingrequestfly.cpp:35
namespace f4m_140792510 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0xb2];
	unsigned short uba;
	char padbc[0x84];
	unsigned int u140;
	char pad144[0x4];
	unsigned __int64 u148;
	unsigned __int64 u150;
	unsigned int u158;
	unsigned char u15c;
};

extern void* DAT_142d00958[];
void PathingRequest_ctor();

Object* PathingRequestFly_ctor(Object* apThis)
{
	PathingRequest_ctor();
	apThis->pVtable = DAT_142d00958;
	apThis->u140 = 0;
	apThis->u148 = 0;
	apThis->u150 = 0;
	apThis->u158 = 0;
	apThis->u15c = 0;
	apThis->uba = apThis->uba | 0x240;
	return apThis;
}
}   // namespace f4m_140792510

// @f4 0x140792560
// PathingRequestFly::PathingRequestFly   pathingrequestfly.cpp:49
namespace f4m_140792570 {
// Base pathing request: vtable pointer followed by reserved storage through 0x140.
struct PathingRequest {
    const unsigned char* vftable;  // 0x000
    char reserved[0x138];          // 0x008
};

// Fly request fields appended by the derived class.
struct PathingRequestFly : PathingRequest {
    unsigned int hRef;              // 0x140
    const void* pIdle;              // 0x148
    float fIdleTargetSpeed;         // 0x150
    float fHeightOffsetMin;         // 0x154
    float fHeightOffsetMax;         // 0x158
    bool bUseHeightOffset;          // 0x15c
};

extern const unsigned char DAT_142d00958[];
extern void PathingRequest_ctor_2(PathingRequestFly* dest, const PathingRequestFly* source);

// PathingRequestFly copy constructor  // src: PDB 1.10.155
PathingRequestFly* PathingRequestFly_ctor_2(PathingRequestFly* dest, const PathingRequestFly* source)
{
    PathingRequest_ctor_2(dest, source);
    dest->vftable = DAT_142d00958;
    dest->hRef = source->hRef;
    dest->pIdle = source->pIdle;
    dest->fIdleTargetSpeed = source->fIdleTargetSpeed;
    dest->fHeightOffsetMin = source->fHeightOffsetMin;
    dest->fHeightOffsetMax = source->fHeightOffsetMax;
    dest->bUseHeightOffset = source->bUseHeightOffset;
    return dest;
}
}   // namespace f4m_140792570

// @f4 0x1407925e0
// PathingRequestFly::operator=   pathingrequestfly.cpp:54
namespace f4m_1407925f0 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* PathingRequestFly_op_assign(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}
}   // namespace f4m_1407925f0

// @f4 0x140792610
// PathingRequestFly::CopyTo   pathingrequestfly.cpp:63
namespace f4m_140792620 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x140];
	unsigned int u140;
	char pad144[0x4];
	unsigned __int64 u148;
	unsigned int u150;
	unsigned int u154;
	unsigned int u158;
	unsigned char u15c;
};

struct Arg1
{
	char pad00[0x140];
	unsigned int u140;
	char pad144[0x4];
	unsigned __int64 u148;
	unsigned int u150;
	unsigned int u154;
	unsigned int u158;
	unsigned char u15c;
};

void BSPathingRequest_CopyTo();

void PathingRequestFly_CopyTo(Object* apThis, Arg1* apArg1)
{
	apArg1->u140 = apThis->u140;
	apArg1->u148 = apThis->u148;
	apArg1->u150 = apThis->u150;
	apArg1->u15c = (unsigned char)apThis->u15c;
	apArg1->u154 = apThis->u154;
	apArg1->u158 = apThis->u158;
	BSPathingRequest_CopyTo();
}
}   // namespace f4m_140792620

// @f4 0x140792670
// PathingRequestFly::GetType   pathingrequestfly.cpp:76
namespace f4m_140792680 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestFly_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestFly", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140792680

// @f4 0x1407926b0
// PathingRequestFly::GetClassType   pathingrequestfly.cpp:82
namespace f4m_1407926c0 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestFly_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestFly", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_1407926c0

// @f4 0x140792810
// PathingRequestFly::Read   pathingrequestfly.cpp:121
namespace f4m_140792820 {
class TESForm;
class TESObjectREFR;
class PathingRequestFly;

// A save-game stream as read here: slot 1 reads four bytes, slot 10 a bool, slot 12 a form id.
class PathingFlyStream {
public:
    virtual void Unk00();
    virtual void Read4(void* value);          // 1
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void ReadBool(bool* value);       // 10
    virtual void Unk11();
    virtual void ReadFormID(uint32_t* id);    // 12
};

extern uint32_t BSUntypedPointerHandle_hNull;  // the invalid handle

void PathingRequest_Read(PathingRequestFly* request, PathingFlyStream* stream);  // loads the base request
TESForm* TESForm_GetFormByNumericID(uint32_t formID);                                  // looks a form up by id
uint32_t* BSPointerHandleManagerInterface_CreateHandle(uint32_t* handle, TESObjectREFR* ref);  // makes a handle for a reference

// The form as an actor (form type 0x41), or NULL.
inline TESObjectREFR* PathingFlyAsActor(TESForm* form)
{
    return reinterpret_cast<const uint8_t*>(form)[0x1A] == 0x41 ? reinterpret_cast<TESObjectREFR*>(form) : NULL;
}

// src: RTTI .?AVPathingRequestFly@@, virtual function slot 4; the real name is not known yet.
// Loads the fly request: the base request, the actor to fly (kept as a handle), the furniture form (type 0x51) and
// four more values.
void PathingRequestFly_Read(PathingRequestFly* request, PathingFlyStream* stream)
{
    PathingRequest_Read(request, stream);
    char* self = reinterpret_cast<char*>(request);
    bool hasActor = false;
    stream->ReadBool(&hasActor);
    if (hasActor) {
        uint32_t formID;
        stream->ReadFormID(&formID);
        TESForm* form = TESForm_GetFormByNumericID(formID);
        TESObjectREFR* actor = NULL;
        if (form) {
            actor = PathingFlyAsActor(form);
        }
        uint32_t handle;
        if (actor && (*reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(actor) + 0x28) & 0x3FF) == 0) {
            handle = BSUntypedPointerHandle_hNull;
        } else {
            uint32_t made;
            BSPointerHandleManagerInterface_CreateHandle(&made, actor);
            handle = made;
        }
        *reinterpret_cast<uint32_t*>(self + 0x140) = handle;
    }
    bool hasFurniture = false;
    stream->ReadBool(&hasFurniture);
    if (hasFurniture) {
        uint32_t formID;
        stream->ReadFormID(&formID);
        TESForm* form = TESForm_GetFormByNumericID(formID);
        TESForm* furniture = NULL;
        if (form && reinterpret_cast<const uint8_t*>(form)[0x1A] == 0x51) {
            furniture = form;
        }
        *reinterpret_cast<TESForm**>(self + 0x148) = furniture;
    }
    stream->Read4(self + 0x150);
    stream->ReadBool(reinterpret_cast<bool*>(self + 0x15C));
    stream->Read4(self + 0x154);
    stream->Read4(self + 0x158);
}
}   // namespace f4m_140792820

// @f4 0x140792940
// <lambda_09081b3f4a50c226c7478500f8f592db>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140792950 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_09081b3f_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140792950

// @f4 0x1407929c0
// <lambda_f72932e624bc8e7beb36ed0574b8eae5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407929d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_f72932e6_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407929d0

// @f4 0x140792a50
// <lambda_68625a150dd87c46c9fbb5f4941e33b4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140792a60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_68625a15_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140792a60

// @f4 0x140792aa0
// <lambda_68625a150dd87c46c9fbb5f4941e33b4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140792ab0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_68625a15(ManagedObject* const& object)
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
}   // namespace f4m_140792ab0

// @f4 0x140792b20
// <lambda_5d3de27a2e6719b863ac3b0f14ad1e08>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140792b30 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_5d3de27a_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140792b30

// @f4 0x140792b40
// <lambda_5d3de27a2e6719b863ac3b0f14ad1e08>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140792b50 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_5d3de27a(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140792b50

// @f4 0x140792b70
// AutoRegisterCreator<PathingRequestFly,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterCreator<PathingRequestFly,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >   bstcreatefactory.h:124
namespace f4m_140792b80 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestFly;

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
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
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
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<PathingRequestFly, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<PathingRequestFly, BSPathingRequest > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingRequest>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<PathingRequestFly, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<PathingRequestFly, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PathingRequestFly, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<PathingRequestFly, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace f4m_140792b80

// @f4 0x140792bc0
// AutoRegisterFactory<BSTDerivedCreator<PathingRequestFly,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterFactory<BSTDerivedCreator<PathingRequestFly,BSPathing   bstfactory.h:205
namespace f4m_140792bd0 {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const DAT_142d009c0[];

struct Key140792bd0 {
    const void* data;
};

struct FactoryManager140792bd0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager140792bd0* BSTSingletonImplicit_QInstance();
// Register a creator under a key.
void BSTScatterTableBase_SetAtImpl(void* factories, const Key140792bd0& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct AutoRegisterFactory140792bd0 {
    const void* const* vftable;

    AutoRegisterFactory140792bd0* AutoRegisterFactory_ctor(const Key140792bd0& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
AutoRegisterFactory140792bd0* AutoRegisterFactory140792bd0::AutoRegisterFactory_ctor(const Key140792bd0& key)
{
    vftable = DAT_142d009c0;
    void* self = this;
    BSTScatterTableBase_SetAtImpl(BSTSingletonImplicit_QInstance()->factories, key, self);
    return this;
}
}   // namespace f4m_140792bd0

// @f4 0x140792c10
// AutoRegisterSmartPtrDerivedPathingType<PathingRequestFly,BSPathingRequest,64>::AutoRegisterSmartPtrDerivedPathingType<PathingRequestFly,BSPathingRequest,64>   bstpathingfactory.h:127
namespace f4m_140792c20 {
extern const uint8_t DAT_142d009c0;
extern const uint8_t DAT_142d00a00;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d009c0;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash(manager);
    }
    factory->vtable = &DAT_142d00a00;
    return factory;
}
}   // namespace f4m_140792c20

// @f4 0x140792d30
// AutoRegisterCreator<PathingRequestFly,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_140792d40 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140792d40

// @f4 0x140792d80
// AutoRegisterFactory<BSTDerivedCreator<PathingRequestFly,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_140792d90 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140792d90

// @f4 0x140792dd0
// AutoRegisterSmartPtrDerivedPathingType<PathingRequestFly,BSPathingRequest,64>::`scalar deleting destructor'
namespace f4m_140792de0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140792de0

// @f4 0x140792e20
// BSTDerivedCreator<PathingRequestFly,BSPathingRequest>::`scalar deleting destructor'
namespace f4m_140792e30 {
class BSPathingRequest;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<PathingRequestFly, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestFly_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140792e30

// @f4 0x140792e70
// PathingRequestFly::`scalar deleting destructor'
namespace f4m_140792e80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void PathingRequest_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PathingRequestFly_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    PathingRequest_dtor(apArg1, apArg2);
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
}   // namespace f4m_140792e80

// @f4 0x140792ed0
// BSTDerivedCreator<PathingRequestFly,BSPathingRequest>::Create   bstcreatefactory.h:110
namespace f4m_140792ee0 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0xb2];
	unsigned short uba;
	char padbc[0x84];
	unsigned int u140;
	char pad144[0x4];
	unsigned __int64 u148;
	unsigned __int64 u150;
	unsigned int u158;
	unsigned char u15c;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d00958[];
void MemoryManager_UpdateInitState(void*, void*);
void PathingRequest_ctor(Result1*);

Result1* BSTDerivedCreator_Create()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x160, 0, false));
	if (r1)
	{
	PathingRequest_ctor(r1);
	r1->pVtable = DAT_142d00958;
	r1->u140 = 0;
	r1->u148 = 0;
	r1->u150 = 0;
	r1->u158 = 0;
	r1->u15c = 0;
	r1->uba = r1->uba | 0x240;
	return r1;
	}
	return r1;
}
}   // namespace f4m_140792ee0

// @f4 0x140792f60
// BSTDerivedCreator<PathingRequestFly,BSPathingRequest>::Destroy   bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_140792f70 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void BSTDerivedCreator_Destroy(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_140792f70
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x140792f80
// PathingRequestFly::QIdle   pathingrequestfly.h:121
namespace f4m_140792f90 {
struct Obj {
    char m_pad_0x0[0x148];
    void* m_value;
};

void* PathingRequestFly_QIdle(Obj* self) { return self->m_value; }
}   // namespace f4m_140792f90

// @f4 0x140792f90
// PathingRequestFly::QRef   pathingrequestfly.h:107
namespace f4m_140792fa0 {
struct Obj { char m_pad[1]; };
Obj* PathingRequestFly_QRef(Obj* self) { return (Obj*)((char*)self + 0x140); }
}   // namespace f4m_140792fa0

// @f4 0x140792fa0
// BSPathingRequest::SetMustQueue   bspathingrequest.h:122
namespace f4m_140792fb0 {
// An object with 16-bit flags at +0xba.  src: reasoned name
struct Flags {
    char unknown000[0xba];
    uint16_t bits;

    void BSPathingRequest_SetMustQueue(bool on);
};

// Turns flag 0x40 on or off.
void Flags::BSPathingRequest_SetMustQueue(bool on)
{
    if (on)
        bits |= 0x40;
    else
        bits &= ~0x40;
}
}   // namespace f4m_140792fb0

// @f4 0x140792fc0
// BSPathingRequest::SetProcessSynchronously   bspathingrequest.h:113
namespace f4m_140792fd0 {
// BSPathingRequest_SetProcessSynchronously: sets or clears flag 0x200 of the 16-bit flags at +0xBA.
// src: reasoned (name unknown)
struct Object_140792fd0 {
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
    uint16_t unkB8;  // B8
    uint16_t flags;  // BA

    void BSPathingRequest_SetProcessSynchronously(bool a_set);
};

void Object_140792fd0::BSPathingRequest_SetProcessSynchronously(bool a_set)
{
    if (a_set) {
        flags |= 0x200;
    } else {
        flags &= ~0x200;
    }
}
}   // namespace f4m_140792fd0

// @f4 0x142a66180
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a66190 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a66190

// @f4 0x142a66190
// `anonymous namespace'::`dynamic initializer for 'autoRegisterPathingRequestFly''   pathingrequestfly.cpp:24
namespace f4m_142a661a0 {
extern int icrc;
extern unsigned char DAT_145a07560[];
void AutoRegisterSmartPtrDerivedPathingType_ctor(void*, int);
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterPathingRequestFly();

void init_autoRegisterPathingRequestFly()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestFly", 0, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor(DAT_145a07560, icrc);
    atexit_f(destroy_autoRegisterPathingRequestFly);
}
}   // namespace f4m_142a661a0

// @f4 0x142bbe3a0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbe3b0 {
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
void DestroyNiPtrArray_142bbe3b0() {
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
}   // namespace f4m_142bbe3b0

// @f4 0x142bbe420
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterPathingRequestFly''
namespace f4m_142bbe430 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a07560;

void destroy_autoRegisterPathingRequestFly()
{
    DAT_145a07560 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe430
