#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include <windows.h>
#include <cstdint>

// @f4 0x14077b560
// PathingRequest::PathingRequest   pathingrequest.cpp:27
namespace f4m_14077b570 {
extern char DAT_142cffe88;

struct VtableObject {
    void* vtable;
};

void BSPathingRequest_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* PathingRequest_ctor(VtableObject* object)
{
    BSPathingRequest_ctor(object);
    object->vtable = &DAT_142cffe88;
    return object;
}
}   // namespace f4m_14077b570

// @f4 0x14077b590
// PathingRequest::~PathingRequest   pathingrequest.cpp:33
namespace f4m_14077b5a0 {
struct DispatchObject14077b5a0 { const void* dispatch; };
extern const char DAT_142cffe88[];
void BSPathingRequest_dtor(DispatchObject14077b5a0* self);

void PathingRequest_dtor(DispatchObject14077b5a0* self)
{
    self->dispatch = DAT_142cffe88;
    BSPathingRequest_dtor(self);
}
}   // namespace f4m_14077b5a0

// @f4 0x14077b5b0
// PathingRequest::PathingRequest   pathingrequest.cpp:39
namespace f4m_14077b5c0 {
extern "C" void BSPathingRequest_ctor(void* self);
extern "C" void BSPathingRequest_CopyTo(void* self, void* arg);
extern "C" void* DAT_142cffe88;

extern "C" void* PathingRequest_ctor_2(void* self, void* arg)
{
    BSPathingRequest_ctor(self);
    *(void**)self = &DAT_142cffe88;
    BSPathingRequest_CopyTo(arg, self);
    return self;
}
}   // namespace f4m_14077b5c0

// @f4 0x14077b5f0
// PathingRequest::GetType   pathingrequest.cpp:47
namespace f4m_14077b600 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequest_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequest", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_14077b600

// @f4 0x14077b630
// PathingRequest::GetClassType   pathingrequest.cpp:54
namespace f4m_14077b640 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequest_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequest", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_14077b640

// @f4 0x14077b670
// PathingRequest::Write   pathingrequest.cpp:65
namespace f4m_14077b680 {
void BSPathingRequest_Write();

void PathingRequest_Write(void)
{
    BSPathingRequest_Write();
    return;
}
}   // namespace f4m_14077b680

// @f4 0x14077b680
// PathingRequest::Read   pathingrequest.cpp:73
namespace f4m_14077b690 {
void BSPathingRequest_Read();

void PathingRequest_Read(void)
{
    BSPathingRequest_Read();
    return;
}
}   // namespace f4m_14077b690

// @f4 0x14077b690
// AutoRegisterCreator<PathingRequest,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterCreator<PathingRequest,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >   bstcreatefactory.h:124
namespace f4m_14077b6a0 {
class PathingRequest;
class BSPathingRequest;

template <class Derived, class Base>
struct BSTDerivedCreator
{
};

// Registry that maps keys to the factories creating pathing requests.
template <class Product, int Buckets>
class BSTSmartPointerPathingFactoryManager
{
public:
    // Hash map from key to factory.
    class FactoryMap
    {
    public:
        void BSTScatterTableBase_SetAtImpl(const uint32_t& key, void* const& factory);
    };

    static BSTSmartPointerPathingFactoryManager* BSTSingletonImplicit_QInstance();

    void* vtable;
    FactoryMap factories;
};

// Factory that registers itself with the manager under its key when constructed.
template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const uint32_t& key)
    {
        Manager::BSTSingletonImplicit_QInstance()->factories.BSTScatterTableBase_SetAtImpl(key, this);
    }
};

template <class Product, class Manager>
class AutoRegisterCreator
    : public AutoRegisterFactory<BSTDerivedCreator<Product, BSPathingRequest>, Manager>
{
public:
    virtual ~AutoRegisterCreator() {}

    AutoRegisterCreator(const uint32_t& key)
        : AutoRegisterFactory<BSTDerivedCreator<Product, BSPathingRequest>, Manager>(key)
    {
    }

    AutoRegisterCreator* AutoRegisterCreator_ctor(const uint32_t& key);
};

typedef AutoRegisterCreator<PathingRequest, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64> >
    PathingRequestCreator;

// Constructs the creator for pathing requests and registers it under key.
template <>
PathingRequestCreator* PathingRequestCreator::AutoRegisterCreator_ctor(const uint32_t& key)
{
    this->AutoRegisterCreator::AutoRegisterCreator(key);
    return this;
}
}   // namespace f4m_14077b6a0

// @f4 0x14077b6e0
// AutoRegisterFactory<BSTDerivedCreator<PathingRequest,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterFactory<BSTDerivedCreator<PathingRequest,BSPathingReques   bstfactory.h:205
namespace f4m_14077b6f0 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequest;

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
AutoRegisterFactory<BSTDerivedCreator<PathingRequest, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_14077b6f0

// @f4 0x14077b730
// AutoRegisterSmartPtrDerivedPathingType<PathingRequest,BSPathingRequest,64>::AutoRegisterSmartPtrDerivedPathingType<PathingRequest,BSPathingRequest,64>   bstpathingfactory.h:127
namespace f4m_14077b740 {
extern const uint8_t DAT_142cffef0;
extern const uint8_t DAT_142cfff30;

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
    factory->vtable = &DAT_142cffef0;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash(manager);
    }
    factory->vtable = &DAT_142cfff30;
    return factory;
}
}   // namespace f4m_14077b740

// @f4 0x14077b840
// AutoRegisterCreator<PathingRequest,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_14077b850 {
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
}   // namespace f4m_14077b850

// @f4 0x14077b890
// AutoRegisterFactory<BSTDerivedCreator<PathingRequest,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_14077b8a0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeCreator(void* creator)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, creator, false);
}

class BSPathingRequest;

template<class Request>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual Request* Create() = 0;

    IBSTCreator* AutoRegisterFactory_scalar_deleting_destructor(uint32_t flags);
};

template<>
IBSTCreator<BSPathingRequest>* IBSTCreator<BSPathingRequest>::AutoRegisterFactory_scalar_deleting_destructor(uint32_t flags)
{
    this->IBSTCreator::~IBSTCreator();
    if (flags & 1)
        FreeCreator(this);
    return this;
}
}   // namespace f4m_14077b8a0

// @f4 0x14077b8e0
// AutoRegisterSmartPtrDerivedPathingType<PathingRequest,BSPathingRequest,64>::`scalar deleting destructor'
namespace f4m_14077b8f0 {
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
}   // namespace f4m_14077b8f0

// @f4 0x14077b930
// BSTDerivedCreator<PathingRequest,BSPathingRequest>::`scalar deleting destructor'
namespace f4m_14077b940 {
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
//   BSTDerivedCreator<PathingRequest, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequest_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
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
}   // namespace f4m_14077b940

// @f4 0x14077b980
// PathingRequest::`scalar deleting destructor'
namespace f4m_14077b990 {
struct PathingRequest
{
    const void* const* vtable;
};

struct MemoryManager;
extern const void* const DAT_142cffe88[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSPathingRequest_dtor(PathingRequest* request);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

PathingRequest* PathingRequest_scalar_deleting_destructor(PathingRequest* request, uint32_t deletionFlags)
{
    request->vtable = DAT_142cffe88;
    BSPathingRequest_dtor(request);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, request, false);
    }
    return request;
}
}   // namespace f4m_14077b990

// @f4 0x14077b9e0
// BSTDerivedCreator<PathingRequest,BSPathingRequest>::Create   bstcreatefactory.h:110
namespace f4m_14077b9f0 {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142cffe88[];
void MemoryManager_UpdateInitState(void*, void*);
void BSPathingRequest_ctor(Result1*);

Result1* BSTDerivedCreator_Create()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x140, 0, false));
	if (r1)
	{
	BSPathingRequest_ctor(r1);
	r1->pVtable = DAT_142cffe88;
	return r1;
	}
	return r1;
}
}   // namespace f4m_14077b9f0

// @f4 0x14077ba50
// BSTDerivedCreator<PathingRequest,BSPathingRequest>::Destroy   bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_14077ba60 {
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
}   // namespace f4m_14077ba60
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x142a65a70
// `anonymous namespace'::`dynamic initializer for 'autoRegisterPathingRequest''   pathingrequest.cpp:21
namespace f4m_142a65a80 {
struct PathingTypeRegistration;

extern uint32_t icrc;
extern PathingTypeRegistration DAT_145a07440;
void BSCRC32_GenerateCRC(uint32_t* hash, const char* name, uint32_t length, uint32_t seed);
void AutoRegisterSmartPtrDerivedPathingType_ctor(PathingTypeRegistration* registration, uint32_t typeHash);
void destroy_autoRegisterPathingRequest();
int atexit_f(void (*cleanup)());

void init_autoRegisterPathingRequest()
{
    if (icrc == 0)
        BSCRC32_GenerateCRC(&icrc, "PathingRequest", 0, 0);

    AutoRegisterSmartPtrDerivedPathingType_ctor(&DAT_145a07440, icrc);
    atexit_f(destroy_autoRegisterPathingRequest);
}
}   // namespace f4m_142a65a80

// @f4 0x142bbe220
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterPathingRequest''
namespace f4m_142bbe230 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a07440;

void destroy_autoRegisterPathingRequest()
{
    DAT_145a07440 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe230
