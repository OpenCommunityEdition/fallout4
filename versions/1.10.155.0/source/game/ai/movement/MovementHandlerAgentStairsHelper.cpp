#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140f3a770
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140f3a780 {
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
}   // namespace f4m_140f3a780

// @f4 0x140f3a790
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140f3a7a0 {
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
}   // namespace f4m_140f3a7a0

// @f4 0x140f3a7d0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_140f3a7e0 {
// lambda_3917b636_ctor: copy dword from arg2 to arg1, return arg1.
// src: reasoned â€” load/store/return-this shape (L42).
struct Self140f3a7e0 { int value; };
Self140f3a7e0* lambda_3917b636_ctor(Self140f3a7e0* self, Self140f3a7e0* other) {
    self->value = other->value;
    return self;
}
}   // namespace f4m_140f3a7e0

// @f4 0x140f3a7e0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f3a7f0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f3a7f0

// @f4 0x140f3a830
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f3a840 {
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
}   // namespace f4m_140f3a840

// @f4 0x140f3a880
// MovementHandlerAgentStairsHelper::MovementHandlerAgentStairsHelper   movementhandleragentstairshelper.cpp:37
namespace f4m_140f3a890 {
// MovementHandlerAgentStairsHelper: primary vtable at +0, IMovementHandlerAgent interface vtable at +0x18.  src: RTTI
struct MovementHandlerAgentStairsHelper {
    const void* const* vtable;
    uint8_t unk08[0x10];
    const void* const* interfaceVtable;
    void* unk20;
};

// vtables of MovementHandlerAgentStairsHelper and of its IMovementHandlerAgent subobject (src: RTTI)
extern const void* const DAT_142d48308[];
extern const void* const DAT_142d48380[];
// base-class constructor
void MovementHandlerAgent_ctor(MovementHandlerAgentStairsHelper* object);

// src: RTTI: constructor of MovementHandlerAgentStairsHelper
MovementHandlerAgentStairsHelper* ConstructMovementHandlerAgentStairsHelper(MovementHandlerAgentStairsHelper* object)
{
    MovementHandlerAgent_ctor(object);
    object->vtable = DAT_142d48308;
    object->interfaceVtable = DAT_142d48380;
    object->unk20 = nullptr;
    return object;
}
}   // namespace f4m_140f3a890

// @f4 0x140f3a8e0
// MovementHandlerAgentStairsHelper::GetAgentType   movementhandleragentstairshelper.cpp:50
namespace f4m_140f3a8f0 {
extern int DAT_145ad3af8;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementHandlerAgentStairsHelper_GetAgentType()
{
    if ((DAT_145ad3af8 & 1) == 0)
    {
        DAT_145ad3af8 = DAT_145ad3af8 | 1;
        BSFixedString_ctor(typeString_f, "Stairs Helper");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_140f3a8f0

// @f4 0x140f3a940
// MovementHandlerAgentStairsHelper::QClassAgentType   movementhandleragentstairshelper.cpp:58
namespace f4m_140f3a950 {
extern int DAT_145ad3af8;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementHandlerAgentStairsHelper_QClassAgentType()
{
    if ((DAT_145ad3af8 & 1) == 0)
    {
        DAT_145ad3af8 = DAT_145ad3af8 | 1;
        BSFixedString_ctor(typeString_f, "Stairs Helper");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_140f3a950

// @f4 0x140f3a9a0
// MovementHandlerAgentStairsHelper::GetAgentSaveType   movementhandleragentstairshelper.cpp:67
namespace f4m_140f3a9b0 {
uint8_t MovementHandlerAgentStairsHelper_GetAgentSaveType()
{
    return 0x87;
}
}   // namespace f4m_140f3a9b0

// @f4 0x140f3a9b0
// MovementHandlerAgentStairsHelper::QClassAgentSaveType   movementhandleragentstairshelper.cpp:75
namespace f4m_140f3a9c0 {
uint8_t MovementHandlerAgentStairsHelper_QClassAgentSaveType()
{
    return 0x87;
}
}   // namespace f4m_140f3a9c0

// @f4 0x140f3a9c0
// MovementHandlerAgentStairsHelper::RegisterWithController   movementhandleragentstairshelper.cpp:83
namespace f4m_140f3a9d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void MovementHandlerAgentStairsHelper_RegisterWithController(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_140f3a9d0

// @f4 0x140f3a9d0
// MovementHandlerAgentStairsHelper::UnregisterWithController   movementhandleragentstairshelper.cpp:91
namespace f4m_140f3a9e0 {
struct Self140f3a9e0 {
    void* f000; void* f008; void* f010; void* f018; void* f020;
    void* value;
};

// src: reasoned - field accessor at offset 0x28
void MovementHandlerAgentStairsHelper_UnregisterWithController(Self140f3a9e0* self)
{
    self->value = nullptr;
}
}   // namespace f4m_140f3a9e0

// @f4 0x140f3a9e0
// MovementHandlerAgentStairsHelper::Activate   movementhandleragentstairshelper.cpp:99
namespace f4m_140f3a9f0 {
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);

struct Cls_140f3a9f0 {
    uint8_t unk00[0x10];
    void* obj10;
    uint8_t unk18[0x8];
    void* result20;
};

extern "C" void MovementHandlerAgentStairsHelper_Activate(Cls_140f3a9f0* self)
{
    void* obj = self->obj10;
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef uint32_t(__fastcall* Fn)(void*);
    uint32_t id = reinterpret_cast<Fn>(vtable[1])(obj);
    void* result = TESForm_GetFormByNumericID(id);
    if (result != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(result) + 0x1a) == 0x41) {
        self->result20 = result;
    } else {
        self->result20 = nullptr;
    }
}
}   // namespace f4m_140f3a9f0

// @f4 0x140f3aa30
// MovementHandlerAgentStairsHelper::UpdateSmallDelta   movementhandleragentstairshelper.cpp:112
namespace f4m_140f3aa40 {
extern char IMovementSetStaticAvoider_TypeString;
extern char IMovementQueryStaticAvoider_TypeString;
extern float DAT_1437995e8;
extern float DAT_142c4b1b8;

class Interface_140f3aa40
{
public:
    virtual void v00();
    virtual void v01();
    virtual bool Query();               // +0x10
};

class Interface2_140f3aa40
{
public:
    virtual void v00();
    virtual void v01();
    virtual void SetFlag(bool flag);    // +0x10
};

class Owner_140f3aa40
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void* GetInterface(const char* id);   // +0x18
};

struct Data_140f3aa40
{
    char pad00[0x90];
    float f90;                          // 0x90
    char pad94[0xb4 - 0x94];
    float fb4;                          // 0xb4
};

struct Actor_140f3aa40
{
    char pad00[0x41c];
    uint32_t id;                        // 0x41c
};

struct Target_140f3aa40
{
    char pad00;
};

Actor_140f3aa40* Actor_GetCharController(Target_140f3aa40* target);
bool bhkUtilFunctions_GetMaterialIsStairs(uint32_t id);

class MovementHandlerAgentStairsHelper
{
public:
    virtual void v00();
    virtual void v01();
    virtual void MovementHandlerAgentStairsHelper_UpdateSmallDelta(Data_140f3aa40** data);

    bool IsActive()
    {
        if (target)
        {
            Actor_140f3aa40* actor = Actor_GetCharController(target);
            if (actor && bhkUtilFunctions_GetMaterialIsStairs(actor->id))
                return true;
        }
        return false;
    }

    Target_140f3aa40* target;           // 0x08
    Owner_140f3aa40* owner;             // 0x10
};

void MovementHandlerAgentStairsHelper::MovementHandlerAgentStairsHelper_UpdateSmallDelta(Data_140f3aa40** data)
{
    bool active = IsActive();
    if (owner)
    {
        Interface2_140f3aa40* a = (Interface2_140f3aa40*)owner->GetInterface(&IMovementSetStaticAvoider_TypeString);
        if (a)
            a->SetFlag(!active);
    }
    if (active)
    {
        float limit = DAT_1437995e8;
        float v = (*data)->f90;
        if (v >= DAT_142c4b1b8 && !(v >= limit))
            (*data)->f90 = limit;
        if (owner)
        {
            Interface_140f3aa40* b = (Interface_140f3aa40*)owner->GetInterface(&IMovementQueryStaticAvoider_TypeString);
            if (b && b->Query())
            {
                if (limit > (*data)->fb4)
                    (*data)->fb4 = limit;
            }
        }
    }
}
}   // namespace f4m_140f3aa40

// @f4 0x140f3ab20
// MovementHandlerAgentStairsHelper::UpdateLargeDelta   movementhandleragentstairshelper.cpp:153
namespace f4m_140f3ab30 {
class MovementHandlerAgentStairsHelper;

// src: RTTI (slot 3 of MovementHandlerAgentStairsHelper's vtable); the function's name is not known. It does nothing (an empty virtual function).
void MovementHandlerAgentStairsHelper_UpdateLargeDelta(MovementHandlerAgentStairsHelper* object)
{
}
}   // namespace f4m_140f3ab30

// @f4 0x140f3ab30
// <lambda_80a2d7c386384d133fd35c0f879250cc>::<lambda_80a2d7c386384d133fd35c0f879250cc>   bsqueuedresourcecollection.h:216
namespace f4m_140f3ab40 {
// lambda_80a2d7c3_ctor: copy dword from arg2 to arg1, return arg1.
// src: reasoned â€” load/store/return-this shape (L42).
struct Self140f3ab40 { int value; };
Self140f3ab40* lambda_80a2d7c3_ctor(Self140f3ab40* self, Self140f3ab40* other) {
    self->value = other->value;
    return self;
}
}   // namespace f4m_140f3ab40

// @f4 0x140f3ab40
// <lambda_80a2d7c386384d133fd35c0f879250cc>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f3ab50 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_80a2d7c3_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f3ab50

// @f4 0x140f3abc0
// <lambda_bb48f65892cc1c0c2b2168254cab3e5d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f3abd0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_bb48f658_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f3abd0

// @f4 0x140f3ac50
// <lambda_9fba8c493a67046cf9bc3b8132f184dd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f3ac60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_9fba8c49_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f3ac60

// @f4 0x140f3ac70
// <lambda_9fba8c493a67046cf9bc3b8132f184dd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f3ac80 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_9fba8c49(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f3ac80

// @f4 0x140f3acc0
// <lambda_3a13a112d95f3d3146139af2323731bf>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f3acd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3a13a112_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f3acd0

// @f4 0x140f3ad10
// <lambda_3a13a112d95f3d3146139af2323731bf>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f3ad20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3a13a112(ManagedObject* const& object)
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
}   // namespace f4m_140f3ad20

// @f4 0x140f3ad70
// AutoRegisterCreator<MovementHandlerAgentStairsHelper,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterCreator<MovementHandlerAgentStairsHelper,BSTCreateFactoryManager<BSFixedStri   bstcreatefactory.h:124
namespace f4m_140f3ad80 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentStairsHelper;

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
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent > {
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
class AutoRegisterCreator<MovementHandlerAgentStairsHelper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementHandlerAgentStairsHelper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace f4m_140f3ad80

// @f4 0x140f3adc0
// AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAg   bstfactory.h:205
namespace f4m_140f3add0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentStairsHelper;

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
AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_140f3add0

// @f4 0x140f3ae10
// AutoRegisterMovementAgentCreator<MovementHandlerAgentStairsHelper>::AutoRegisterMovementAgentCreator<MovementHandlerAgentStairsHelper>   movementagent.h:166
namespace f4m_140f3ae20 {
// Vtables stored into the object during construction.
extern void* DAT_142d483e8;
extern void* DAT_142d48428;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_ctor(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_142d483e8;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    object->vtable = &DAT_142d48428;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace f4m_140f3ae20

// @f4 0x140f3aee0
// AutoRegisterCreator<MovementHandlerAgentStairsHelper,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_140f3aef0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementHandlerAgentStairsHelper;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentStairsHelper@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementHandlerAgentStairsHelper@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementHandlerAgentStairsHelper@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementHandlerAgentStairsHelper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<MovementHandlerAgentStairsHelper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<MovementHandlerAgentStairsHelper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<MovementHandlerAgentStairsHelper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3aef0

// @f4 0x140f3af30
// AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_140f3af40 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementHandlerAgentStairsHelper;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentStairsHelper@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementHandlerAgentStairsHelper@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3af40

// @f4 0x140f3af80
// AutoRegisterMovementAgentCreator<MovementHandlerAgentStairsHelper>::`scalar deleting destructor'
namespace f4m_140f3af90 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementHandlerAgentStairsHelper;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentStairsHelper@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementHandlerAgentStairsHelper@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementHandlerAgentStairsHelper@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementHandlerAgentStairsHelper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterMovementAgentCreator@VMovementHandlerAgentStairsHelper@@@@)
template <>
struct AutoRegisterMovementAgentCreator<MovementHandlerAgentStairsHelper> : public AutoRegisterCreator<MovementHandlerAgentStairsHelper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterMovementAgentCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterMovementAgentCreator<MovementHandlerAgentStairsHelper>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterMovementAgentCreator<MovementHandlerAgentStairsHelper>* object, unsigned int flags)
{
    object->AutoRegisterMovementAgentCreator<MovementHandlerAgentStairsHelper>::~AutoRegisterMovementAgentCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3af90

// @f4 0x140f3afd0
// BSTDerivedCreator<MovementHandlerAgentStairsHelper,MovementAgent>::`scalar deleting destructor'
namespace f4m_140f3afe0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementAgent;

class MovementHandlerAgentStairsHelper;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentStairsHelper@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>* object, unsigned int flags)
{
    object->BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3afe0

// @f4 0x140f3b020
// MovementHandlerAgentStairsHelper::`scalar deleting destructor'
namespace f4m_140f3b030 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// MovementHandlerAgentStairsHelper (src: RTTI)
struct MovementHandlerAgentStairsHelper {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
};

// src: RTTI vtable ??_7MovementHandlerAgentStairsHelper@@6B@
extern const void* const DAT_142d48308[];
// src: RTTI vtable ??_7MovementHandlerAgentStairsHelper@@6BIMovementHandlerAgent@@@
extern const void* const DAT_142d48380[];
void MovementHandlerAgent_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the MovementHandlerAgentStairsHelper vtable)
MovementHandlerAgentStairsHelper* MovementHandlerAgentStairsHelper_ScalarDeletingDestructor(MovementHandlerAgentStairsHelper* object, uint32_t flags)
{
    object->vtable = DAT_142d48308;
    object->vtableIMovementHandlerAgent = DAT_142d48380;
    MovementHandlerAgent_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140f3b030

// @f4 0x140f3b090
// BSTDerivedCreator<MovementHandlerAgentStairsHelper,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_140f3b0a0 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

extern uint8_t DAT_142d48380[]; // the helper's default settings

class MovementHandlerAgentStairsHelper;
void MovementHandlerAgent_ctor(MovementHandlerAgentStairsHelper* helper) throw(); // base class constructor

// src: RTTI
class MovementHandlerAgentStairsHelper
{
public:
    // The base class constructor has no name to call it by yet, so this constructor installs the vtable and members.
    MovementHandlerAgentStairsHelper()
    {
        stairs = NULL;
        settings = DAT_142d48380;
    }
    virtual void unk00();

    uint8_t unk08[0x10];
    void*   settings; // 0x18
    void*   stairs;   // 0x20
    uint64_t unk28;
};

// src: RTTI (BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>)
struct StairsHelperCreator_140f3b0a0
{
    virtual void Unk00();
    virtual MovementHandlerAgentStairsHelper* Create(); // slot 1
};

// Virtual slot 1: creates a stairs helper.
MovementHandlerAgentStairsHelper* StairsHelperCreator_140f3b0a0::Create()
{
    MovementHandlerAgentStairsHelper* helper =
        static_cast<MovementHandlerAgentStairsHelper*>(MemoryManager_Allocate(&MemoryManager::GetSingleton(), sizeof(MovementHandlerAgentStairsHelper), 0, false));
    if (helper)
    {
        MovementHandlerAgent_ctor(helper);
        helper->MovementHandlerAgentStairsHelper::MovementHandlerAgentStairsHelper();
        return helper;
    }
    return NULL;
}
}   // namespace f4m_140f3b0a0

// @f4 0x140f3b110
// BSTDerivedCreator<MovementHandlerAgentStairsHelper,MovementAgent>::Destroy   bstcreatefactory.h:111
namespace f4m_140f3b120 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementHandlerAgentStairsHelper;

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

// src: RTTI (slot 2 of BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>* creator, MovementAgent* object)
{
    delete object;
}
}   // namespace f4m_140f3b120

// @f4 0x142aaf320
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aaf330 {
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
}   // namespace f4m_142aaf330

// @f4 0x142aaf350
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aaf360 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aaf360

// @f4 0x142aaf360
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142aaf370 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142aaf370

// @f4 0x142aaf370
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142aaf380 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142aaf380

// @f4 0x142aaf380
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142aaf390 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142aaf390

// @f4 0x142aaf390
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142aaf3a0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142aaf3a0

// @f4 0x142aaf3b0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142aaf3c0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142aaf3c0

// @f4 0x142aaf3d0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142aaf3e0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142aaf3e0

// @f4 0x142aaf500
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142aaf510 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142aaf510

// @f4 0x142aaf520
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142aaf530 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142aaf530

// @f4 0x142aaf5b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142aaf5c0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142aaf5c0

// @f4 0x142aaf5d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142aaf5e0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142aaf5e0

// @f4 0x142aaf5f0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142aaf600 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad3ae4;
extern float DAT_145ad3ae8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad3ae4 = fBS2HkScaleSC_f;
	DAT_145ad3ae8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142aaf600

// @f4 0x142aaf620
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142aaf630 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad3ad4;
extern float DAT_145ad3ad8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad3ad4 = fHk2BSScaleSC;
	DAT_145ad3ad8 = fHk2BSScaleSC;
}
}   // namespace f4m_142aaf630

// @f4 0x142be53b0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be53c0 {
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
void DestroyNiPtrArray_142be53c0() {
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
}   // namespace f4m_142be53c0

// @f4 0x142be5410
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be5420 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be5420

// @f4 0x142be5420
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be5430 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be5430

// @f4 0x142be5430
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be5440 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be5440

// @f4 0x142be5440
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementHandlerAgentStairsHelper''
namespace f4m_142be5450 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_145ad3ac0;

void destroy_autoRegisterMovementHandlerAgentStairsHelper()
{
    DAT_145ad3ac0 = &DAT_142c69048;
}
}   // namespace f4m_142be5450

// @f4 0x142be5490
// `MovementHandlerAgentStairsHelper::QClassAgentType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142be54a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_f;
void BSFixedString_dtor(void *object);

void QClassAgentType_2_destroy_typeString() { BSFixedString_dtor(&typeString_f); }
}   // namespace f4m_142be54a0
