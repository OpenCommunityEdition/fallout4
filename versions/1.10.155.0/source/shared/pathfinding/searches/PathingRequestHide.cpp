#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1407965c0
// PathingRequestHide::PathingRequestHide   pathingrequesthide.cpp:25
namespace f4m_1407965d0 {
extern const void* const DAT_142d00ea8[];

struct RequestPart_1407965d0
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    uint64_t unk28;                  
};

struct HideRequestState_1407965d0
{
    const void* const* vtable;       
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
    uint16_t unk80;                  
    uint8_t flags;                   
    uint8_t unk83;                   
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
    RequestPart_1407965d0 part;      
    uint32_t value;                  
};

void PathingRequest_ctor(HideRequestState_1407965d0* object);
void BSPathingLocation_ctor(RequestPart_1407965d0* part);

HideRequestState_1407965d0* PathingRequestHide_ctor(HideRequestState_1407965d0* object)
{
    PathingRequest_ctor(object);
    object->vtable = DAT_142d00ea8;
    BSPathingLocation_ctor(&object->part);
    uint32_t* valueSlot = &object->value;
    *valueSlot = 0x43000000;
    object->flags |= 2;
    return object;
}
}   // namespace f4m_1407965d0

// @f4 0x140796610
// PathingRequestHide::PathingRequestHide   pathingrequesthide.cpp:34
namespace f4m_140796620 {
// Stand-in for the PathingRequest base copy constructor (PathingRequest_ctor_2).
class PathingRequestBase_FUN_14077b5c0
{
public:
    PathingRequestBase_FUN_14077b5c0(const PathingRequestBase_FUN_14077b5c0& other) throw();
    virtual void Dummy0();

    char pad08[0x82 - 8];
    uint8_t flags;                  // 0x82
    char pad83[0x140 - 0x83];
};

struct PathingLocation_FUN_142488da0
{
    PathingLocation_FUN_142488da0() throw();
    char data[0x30];
};

void BSPathingLocation_op_assign(PathingLocation_FUN_142488da0* dst, const PathingLocation_FUN_142488da0& src) throw();

class PathingRequestHide : public PathingRequestBase_FUN_14077b5c0
{
public:
    PathingRequestHide(const PathingRequestHide& other);
    virtual void Dummy1();

    PathingLocation_FUN_142488da0 location;     // 0x140
    uint32_t extra;                             // 0x170
};

PathingRequestHide::PathingRequestHide(const PathingRequestHide& other)
    : PathingRequestBase_FUN_14077b5c0(other)
{
    BSPathingLocation_op_assign(&location, other.location);
    uint32_t* p = &extra;
    *p = other.extra;
    flags |= 2;
}
}   // namespace f4m_140796620

// @f4 0x140796680
// PathingRequestHide::operator=   pathingrequesthide.cpp:43
namespace f4m_140796690 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* PathingRequestHide_op_assign(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}
}   // namespace f4m_140796690

// @f4 0x1407966b0
// PathingRequestHide::CopyTo   pathingrequesthide.cpp:53
namespace f4m_1407966c0 {
struct Object;
struct Arg1;

struct Member140_Object
{
	char data[0x30];
};

struct Object
{
	char pad00[0x140];
	Member140_Object k140;
	unsigned int u170;
};

struct Member140_Arg1
{
	char data[0x30];
};

struct Arg1
{
	char pad00[0x140];
	Member140_Arg1 k140;
	unsigned int u170;
};

void BSPathingRequest_CopyTo();
void BSPathingLocation_op_assign(void*, void*);

void PathingRequestHide_CopyTo(Object* apThis, Arg1* apArg1)
{
	BSPathingRequest_CopyTo();
	BSPathingLocation_op_assign(&apArg1->k140, &apThis->k140);
	unsigned int v0 = apThis->u170;
	apArg1->u170 = v0;
}
}   // namespace f4m_1407966c0

// @f4 0x140796700
// PathingRequestHide::GetType   pathingrequesthide.cpp:64
namespace f4m_140796710 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestHide_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestHide", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140796710

// @f4 0x140796740
// PathingRequestHide::GetClassType   pathingrequesthide.cpp:71
namespace f4m_140796750 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestHide_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestHide", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140796750

// @f4 0x140796780
// PathingRequestHide::Write   pathingrequesthide.cpp:82
namespace f4m_140796790 {
struct Object;
class Arg1;

struct Member140_Object
{
	char data[0x30];
};

struct Object
{
	char pad00[0x140];
	Member140_Object k140;
	float f170;
};

class Arg1
{

public:
	virtual void V0();
	virtual void V1(float);
};

void PathingRequest_Write();
void BSPathingLocation_Write(void*, Arg1*);

void PathingRequestHide_Write(Object* apThis, Arg1* apArg1)
{
	PathingRequest_Write();
	BSPathingLocation_Write(&apThis->k140, apArg1);
	apArg1->V1(apThis->f170);
}
}   // namespace f4m_140796790

// @f4 0x1407967d0
// PathingRequestHide::Read   pathingrequesthide.cpp:95
namespace f4m_1407967e0 {
struct Object;
class Arg1;

struct Member140_Object
{
	char data[0x30];
};

struct Member170_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x140];
	Member140_Object k140;
	Member170_Object k170;
};

class Arg1
{

public:
	virtual void V0();
	virtual void V1(void*);
};

void PathingRequest_Read();
void BSPathingLocation_Read(void*, Arg1*);

void PathingRequestHide_Read(Object* apThis, Arg1* apArg1)
{
	PathingRequest_Read();
	BSPathingLocation_Read(&apThis->k140, apArg1);
	apArg1->V1(&apThis->k170);
}
}   // namespace f4m_1407967e0

// @f4 0x140796810
// AutoRegisterCreator<PathingRequestHide,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterCreator<PathingRequestHide,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >   bstcreatefactory.h:124
namespace f4m_140796820 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d00f10[];
extern const void* const DAT_142d00f30[];

struct FixedString140796820 {
    const char* data;
};

struct FactoryManager140796820 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager140796820* BSTSingletonImplicit_QInstance();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl(void* factories, const FixedString140796820& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator140796820 {
    const void* const* vftable;

    AutoRegisterCreator140796820* AutoRegisterCreator_ctor(const FixedString140796820& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator140796820* AutoRegisterCreator140796820::AutoRegisterCreator_ctor(const FixedString140796820& name)
{
    vftable = DAT_142d00f10;
    void* self = this;
    BSTScatterTableBase_SetAtImpl(BSTSingletonImplicit_QInstance()->factories, name, self);
    vftable = DAT_142d00f30;
    return this;
}
}   // namespace f4m_140796820

// @f4 0x140796860
// AutoRegisterFactory<BSTDerivedCreator<PathingRequestHide,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterFactory<BSTDerivedCreator<PathingRequestHide,BSPathi   bstfactory.h:205
namespace f4m_140796870 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestHide;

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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PathingRequestHide, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_140796870

// @f4 0x1407968b0
// AutoRegisterSmartPtrDerivedPathingType<PathingRequestHide,BSPathingRequest,64>::AutoRegisterSmartPtrDerivedPathingType<PathingRequestHide,BSPathingRequest,64>   bstpathingfactory.h:127
namespace f4m_1407968c0 {
extern const uint8_t DAT_142d00f10;
extern const uint8_t DAT_142d00f50;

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
    factory->vtable = &DAT_142d00f10;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash(manager);
    }
    factory->vtable = &DAT_142d00f50;
    return factory;
}
}   // namespace f4m_1407968c0

// @f4 0x1407969c0
// PathingRequestHide::~PathingRequestHide
namespace f4m_1407969d0 {
// PathingRequestHide_dtor: runs BSPathingLocation_dtor on its part at +0x140, then PathingRequest_dtor on itself.
// src: reasoned (name unknown)
struct Inner_1407969d0 {
    uint64_t unk00;  // 00

    void BSPathingLocation_dtor();
};

struct Object_1407969d0 {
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
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    Inner_1407969d0 part;  // 140

    void PathingRequest_dtor();
    void PathingRequestHide_dtor();
};

void Object_1407969d0::PathingRequestHide_dtor()
{
    part.BSPathingLocation_dtor();
    PathingRequest_dtor();
}
}   // namespace f4m_1407969d0

// @f4 0x1407969f0
// AutoRegisterCreator<PathingRequestHide,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_140796a00 {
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
//   AutoRegisterCreator<PathingRequestHide, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* AutoRegisterCreator_PathingRequestHide_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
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
}   // namespace f4m_140796a00

// @f4 0x140796a40
// AutoRegisterFactory<BSTDerivedCreator<PathingRequestHide,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_140796a50 {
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
}   // namespace f4m_140796a50

// @f4 0x140796a90
// AutoRegisterSmartPtrDerivedPathingType<PathingRequestHide,BSPathingRequest,64>::`scalar deleting destructor'
namespace f4m_140796aa0 {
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
}   // namespace f4m_140796aa0

// @f4 0x140796ae0
// BSTDerivedCreator<PathingRequestHide,BSPathingRequest>::`scalar deleting destructor'
namespace f4m_140796af0 {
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
void* BSTDerivedCreator_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_140796af0

// @f4 0x140796b30
// PathingRequestHide::`scalar deleting destructor'
namespace f4m_140796b40 {
extern "C" void BSPathingLocation_dtor(void* self);
extern "C" void PathingRequest_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void* PathingRequestHide_scalar_deleting_destructor(void* self, uint32_t flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSPathingLocation_dtor(p + 0x140);
    PathingRequest_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140796b40

// @f4 0x140796ba0
// BSTDerivedCreator<PathingRequestHide,BSPathingRequest>::Create   bstcreatefactory.h:110
namespace f4m_140796bb0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

struct BSPathingLocation {
    float location[3];
    const void* navMesh;
    void* cell;
    void* worldSpace;
    unsigned short triangle;
    unsigned char flags, state;
    void SetUnused() { flags |= 2; }
};

class __declspec(novtable) BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    unsigned refCount;
    BSPathingLocation origin;
    unsigned char originParameters[0x18];
    BSPathingLocation destination;
    unsigned char requestParameters[0xb8];
};

class PathingRequest;
extern void PathingRequest_ctor(PathingRequest*) throw();
extern void BSPathingLocation_ctor(BSPathingLocation*) throw();

class __declspec(novtable) PathingRequest : public BSPathingRequest {
public:
    PathingRequest() { PathingRequest_ctor(this); }
};

class PathingRequestHide : public PathingRequest {
    BSPathingLocation ThreatLocation;
    float fMinHideDistance;
public:
    PathingRequestHide() {
        BSPathingLocation_ctor(&ThreatLocation);
        fMinHideDistance = 128.0f;
        destination.SetUnused();
    }
    virtual ~PathingRequestHide();
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x140796bb0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template BSPathingRequest* BSTDerivedCreator<PathingRequestHide, BSPathingRequest>::Create() const;
}   // namespace f4m_140796bb0

// @f4 0x140796c20
// BSTDerivedCreator<PathingRequestHide,BSPathingRequest>::Destroy   bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_140796c30 {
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
}   // namespace f4m_140796c30
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x140796c40
// PathingRequestHide::GetThreatLocation   pathingrequesthide.h:42
namespace f4m_140796c50 {
struct Obj { char m_pad[1]; };
Obj* PathingRequestHide_GetThreatLocation(Obj* self) { return (Obj*)((char*)self + 0x140); }
}   // namespace f4m_140796c50

// @f4 0x142a66450
// `anonymous namespace'::`dynamic initializer for 'autoRegisterPathingRequestHide''   pathingrequesthide.cpp:19
namespace f4m_142a66460 {
extern int icrc;
extern unsigned char DAT_145a075d0[];
void AutoRegisterSmartPtrDerivedPathingType_ctor(void*, int);
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterPathingRequestHide();

void init_autoRegisterPathingRequestHide()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestHide", 0, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor(DAT_145a075d0, icrc);
    atexit_f(destroy_autoRegisterPathingRequestHide);
}
}   // namespace f4m_142a66460

// @f4 0x142bbe580
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterPathingRequestHide''
namespace f4m_142bbe590 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a075d0;

void destroy_autoRegisterPathingRequestHide()
{
    DAT_145a075d0 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe590
