#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSSpinLock.h"

// @f4 0x140796cc0
// PathingRequestLOS::PathingRequestLOS   pathingrequestlos.cpp:36
namespace f4m_140796cd0 {
struct BSPathingLOSGridMap
{
    uint8_t reserved0[0x80];
    long refCount;
};

struct ArrayStorage
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct PathingRequestLOS
{
    void* vftable;
    uint8_t reserved0[0x138];
    BSPathingLOSGridMap* spLOSGridMap;
    ArrayStorage IgnoreLocations;
    float fIgnoreLocationRadius;
    NiPoint3 SearchCenter;
    float fSearchCenterRadius;

    PathingRequestLOS* PathingRequestLOS_ctor(const PathingRequestLOS& aRequest);
};

extern unsigned char DAT_142d00f88[];

extern "C" {
void PathingRequest_ctor(PathingRequestLOS*, const PathingRequestLOS*);
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
bool BSTArray_CopyTo(const void*, void*);
}

PathingRequestLOS* PathingRequestLOS::PathingRequestLOS_ctor(const PathingRequestLOS& aRequest)
{
    PathingRequest_ctor(this, &aRequest);
    this->vftable = DAT_142d00f88;
    this->spLOSGridMap = aRequest.spLOSGridMap;
    if (aRequest.spLOSGridMap != 0)
        _InterlockedIncrement(&aRequest.spLOSGridMap->refCount);
    BSTArrayHeapAllocator_ctor(&this->IgnoreLocations.allocator);
    BSTArrayBase_ctor(&this->IgnoreLocations.base);
    this->fIgnoreLocationRadius = aRequest.fIgnoreLocationRadius;
    BSTArray_CopyTo(&aRequest.IgnoreLocations, &this->IgnoreLocations);

    __m128 v0 = _mm_load_ss(&aRequest.SearchCenter.x);
    __m128 v1 = _mm_load_ss(&aRequest.SearchCenter.y);
    __m128 v2 = _mm_load_ss(&aRequest.SearchCenter.z);
    __m128 v3 = _mm_load_ss(&aRequest.fSearchCenterRadius);
    _mm_store_ss(&this->SearchCenter.x, v0);
    _mm_store_ss(&this->SearchCenter.y, v1);
    _mm_store_ss(&this->SearchCenter.z, v2);
    _mm_store_ss(&this->fSearchCenterRadius, v3);
    return this;
}
}   // namespace f4m_140796cd0

// @f4 0x140796da0
// PathingRequestLOS::operator=   pathingrequestlos.cpp:44
namespace f4m_140796db0 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* PathingRequestLOS_op_assign(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}
}   // namespace f4m_140796db0

// @f4 0x140796dd0
// PathingRequestLOS::CopyTo   pathingrequestlos.cpp:52
namespace f4m_140796de0 {
struct RefTarget_140796de0
{
    virtual void unk00(uint32_t flags) = 0;  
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
    long refCount;                              
};

struct SubObject_140796de0
{
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
};

struct FloatGroup_140796de0
{
    float x;  
    float y;  
    float z;  
    float w;  
};

struct State_140796de0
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
    uint64_t unka0;    
    uint64_t unka8;    
    uint64_t unkb0;    
    uint64_t unkb8;    
    uint64_t unkc0;    
    uint64_t unkc8;    
    uint64_t unkd0;    
    uint64_t unkd8;    
    uint64_t unke0;    
    uint64_t unke8;    
    uint64_t unkf0;    
    uint64_t unkf8;    
    uint64_t unk100;   
    uint64_t unk108;   
    uint64_t unk110;   
    uint64_t unk118;   
    uint64_t unk120;   
    uint64_t unk128;   
    uint64_t unk130;   
    uint64_t unk138;   
    RefTarget_140796de0* refObject;  
    SubObject_140796de0 subObject;   
    uint32_t unk160;                 
    FloatGroup_140796de0 floatGroup; 
};

void BSPathingRequest_CopyTo(State_140796de0* source, State_140796de0* destination);
void BSTArray_CopyTo(SubObject_140796de0* source, SubObject_140796de0* destination);

void PathingRequestLOS_CopyTo(State_140796de0* source, State_140796de0* destination)
{
    BSPathingRequest_CopyTo(source, destination);

    RefTarget_140796de0* incoming = source->refObject;
    RefTarget_140796de0* previous = destination->refObject;
    if (incoming != previous)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        destination->refObject = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->unk00(1);
    }

    BSTArray_CopyTo(&source->subObject, &destination->subObject);

    destination->unk160 = source->unk160;

    __m128 f0 = _mm_load_ss(&source->floatGroup.x);
    __m128 f1 = _mm_load_ss(&source->floatGroup.y);
    __m128 f2 = _mm_load_ss(&source->floatGroup.z);
    __m128 f3 = _mm_load_ss(&source->floatGroup.w);
    _mm_store_ss(&destination->floatGroup.x, f0);
    _mm_store_ss(&destination->floatGroup.y, f1);
    _mm_store_ss(&destination->floatGroup.z, f2);
    _mm_store_ss(&destination->floatGroup.w, f3);
}
}   // namespace f4m_140796de0

// @f4 0x140796ea0
// PathingRequestLOS::GetType   pathingrequestlos.cpp:65
namespace f4m_140796eb0 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestLOS_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestLOS", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140796eb0

// @f4 0x140796ee0
// PathingRequestLOS::GetClassType   pathingrequestlos.cpp:72
namespace f4m_140796ef0 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestLOS_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestLOS", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140796ef0

// @f4 0x140796f20
// PathingRequestLOS::Write   pathingrequestlos.cpp:83
namespace f4m_140796f30 {
uint64_t PathingRequest_Write();
uint64_t BSPathingStream_Trait_Write(uint64_t, uint64_t);
class DispatchInterface140796f30_32 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface140796f30_43 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface140796f30_54 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface140796f30_65 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface140796f30_80 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};

uint64_t PathingRequestLOS_Write(uint64_t arg1, uint64_t arg2)
{
    PathingRequest_Write();
    BSPathingStream_Trait_Write(arg2, arg1 + 0x148);
    const float value4 = *reinterpret_cast<const float*>(arg1 + 0x160);
    reinterpret_cast<DispatchInterface140796f30_32*>(arg2)->Invoke(value4);
    const float value7 = *reinterpret_cast<const float*>(arg1 + 0x164);
    reinterpret_cast<DispatchInterface140796f30_43*>(arg2)->Invoke(value7);
    const float value10 = *reinterpret_cast<const float*>(arg1 + 0x168);
    reinterpret_cast<DispatchInterface140796f30_54*>(arg2)->Invoke(value10);
    const float value13 = *reinterpret_cast<const float*>(arg1 + 0x16c);
    reinterpret_cast<DispatchInterface140796f30_65*>(arg2)->Invoke(value13);
    const float value16 = *reinterpret_cast<const float*>(arg1 + 0x170);
    return reinterpret_cast<DispatchInterface140796f30_80*>(arg2)->Invoke(value16);
}
}   // namespace f4m_140796f30

// @f4 0x140796fb0
// PathingRequestLOS::Read   pathingrequestlos.cpp:98
namespace f4m_140796fc0 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class BSPathingStreamRead {
public:
    virtual void Unk00();
    virtual bool Read(float& arValue);

    void ReadPoint(NiPoint3& arPoint) {
        Read(arPoint.x);
        Read(arPoint.y);
        Read(arPoint.z);
    }
};

class BSPathingLOSGridMap;

template <class T, class RefCountPolicy = void>
class BSTSmartPointer {
public:
    T* pPtr;
};

class BSTSmartPointerIntrusiveRefCount;

class PathingRequest {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Read(BSPathingStreamRead& arStream);

    uint8_t pad08[0x138];
};

class PathingRequestLOS : public PathingRequest {
public:
    virtual void Read(BSPathingStreamRead& arStream);

    BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount> spLOSGridMap;
    BSTArray<NiPoint3, BSTArrayHeapAllocator> IgnoreLocations;
    float fIgnoreLocationRadius;
    NiPoint3 SearchCenter;
    float fSearchCenterRadius;
};

extern "C" void PathingRequest_Read(PathingRequest* self, BSPathingStreamRead& arStream);
extern "C" bool BSPathingStream_Trait_Read(BSPathingStreamRead& arStream, BSTArray<NiPoint3, BSTArrayHeapAllocator>& arr);

// src: PC_PDB_2019 0x140796fc0
void PathingRequestLOS::Read(BSPathingStreamRead& arStream) {
    PathingRequest_Read(this, arStream);
    BSPathingStream_Trait_Read(arStream, IgnoreLocations);
    arStream.Read(fIgnoreLocationRadius);
    arStream.ReadPoint(SearchCenter);
    arStream.Read(fSearchCenterRadius);
}
}   // namespace f4m_140796fc0

// @f4 0x140797040
// BSTArray<NiPoint3,BSTArrayHeapAllocator>::CopyTo<NiPoint3,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_140797050 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140797050
template <>
template <>
bool BSTArray<NiPoint3, BSTArrayHeapAllocator>::CopyTo<NiPoint3, BSTArrayHeapAllocator>(BSTArray<NiPoint3, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            { NiPoint3& rDest = arDestArray[uiIndex++]; rDest.x = rItem.x; rDest.y = rItem.y; rDest.z = rItem.z; }
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(NiPoint3)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    { NiPoint3& rDest = arDestArray[uiIndex++]; rDest.x = rItem.x; rDest.y = rItem.y; rDest.z = rItem.z; }
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140797050

// @f4 0x1407971c0
// AutoRegisterCreator<PathingRequestLOS,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterCreator<PathingRequestLOS,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >   bstcreatefactory.h:124
namespace f4m_1407971d0 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestLOS;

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
class AutoRegisterFactory<BSTDerivedCreator<PathingRequestLOS, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<PathingRequestLOS, BSPathingRequest > {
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
class AutoRegisterCreator<PathingRequestLOS, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<PathingRequestLOS, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PathingRequestLOS, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<PathingRequestLOS, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace f4m_1407971d0

// @f4 0x140797210
// AutoRegisterFactory<BSTDerivedCreator<PathingRequestLOS,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterFactory<BSTDerivedCreator<PathingRequestLOS,BSPathing   bstfactory.h:205
namespace f4m_140797220 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestLOS;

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
AutoRegisterFactory<BSTDerivedCreator<PathingRequestLOS, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_140797220

// @f4 0x140797260
// AutoRegisterSmartPtrDerivedPathingType<PathingRequestLOS,BSPathingRequest,64>::AutoRegisterSmartPtrDerivedPathingType<PathingRequestLOS,BSPathingRequest,64>   bstpathingfactory.h:127
namespace f4m_140797270 {
extern const uint8_t DAT_142d00ff0;
extern const uint8_t DAT_142d01030;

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
    factory->vtable = &DAT_142d00ff0;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash(manager);
    }
    factory->vtable = &DAT_142d01030;
    return factory;
}
}   // namespace f4m_140797270

// @f4 0x1407973e0
// PathingRequestLOS::~PathingRequestLOS
namespace f4m_1407973f0 {
// Stand-ins for the BSTArray destructors, which BSTArray.h does not declare yet (see its notes).
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T>
class BSTArray_1407973f0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray_1407973f0() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

// Reference-counted object (count at +0x80, virtual destructor first).
class Shared_1407973f0
{
public:
    virtual ~Shared_1407973f0();

    char pad08[0x80 - 0x8];
    uint32_t refCount;      // 0x80
};

template <class T>
class SmartPointer_1407973f0
{
public:
    ~SmartPointer_1407973f0() throw()
    {
        T* object = pointer;
        if (object && _InterlockedDecrement((long*)&object->refCount) == 0)
            delete object;
    }

    T* pointer;
};

// Stand-in for the base class; its destructor is PathingRequest_dtor.
class Base_FUN_14077b5a0
{
public:
    ~Base_FUN_14077b5a0() throw();

    char pad000[0x140];
};

class Owner_FUN_1407973f0 : public Base_FUN_14077b5a0
{
public:
    ~Owner_FUN_1407973f0() throw();

    SmartPointer_1407973f0<Shared_1407973f0> shared;    // 0x140
    BSTArray_1407973f0<void*> items;                    // 0x148
};

Owner_FUN_1407973f0::~Owner_FUN_1407973f0() throw()
{
}
}   // namespace f4m_1407973f0

// @f4 0x140797460
// BSTSmartPointer<BSPathingLOSGridMap,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_140797470 {
class ReferenceCountedObject
{
public:
    virtual ~ReferenceCountedObject();

    long& References()
    {
        const size_t referencesOffset = 0x80;
        return *reinterpret_cast<long*>(reinterpret_cast<char*>(this) + referencesOffset);
    }
};

struct ObjectReference
{
    ReferenceCountedObject* object;

    ObjectReference& BSTSmartPointer_op_assign(const ObjectReference& source);
};

ObjectReference& ObjectReference::BSTSmartPointer_op_assign(const ObjectReference& source)
{
    ReferenceCountedObject* replacement = source.object;
    ReferenceCountedObject* previous = object;
    if (replacement != previous)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->References());
        object = replacement;
        if (previous && _InterlockedDecrement(&previous->References()) == 0)
            delete previous;
    }
    return *this;
}
}   // namespace f4m_140797470

// @f4 0x1407974e0
// AutoRegisterCreator<PathingRequestLOS,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_1407974f0 {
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
}   // namespace f4m_1407974f0

// @f4 0x140797530
// AutoRegisterFactory<BSTDerivedCreator<PathingRequestLOS,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_140797540 {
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
}   // namespace f4m_140797540

// @f4 0x140797580
// AutoRegisterSmartPtrDerivedPathingType<PathingRequestLOS,BSPathingRequest,64>::`scalar deleting destructor'
namespace f4m_140797590 {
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
}   // namespace f4m_140797590

// @f4 0x1407975d0
// BSTDerivedCreator<PathingRequestLOS,BSPathingRequest>::`scalar deleting destructor'
namespace f4m_1407975e0 {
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
//   BSTDerivedCreator<PathingRequestLOS, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestLOS_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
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
}   // namespace f4m_1407975e0

// @f4 0x140797620
// PathingRequestLOS::`scalar deleting destructor'
namespace f4m_140797630 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void PathingRequestLOS_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PathingRequestLOS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    PathingRequestLOS_dtor(apArg1, apArg2);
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
}   // namespace f4m_140797630

// @f4 0x1407976a0
// BSTDerivedCreator<PathingRequestLOS,BSPathingRequest>::Create   bstcreatefactory.h:110
namespace f4m_1407976b0 {
class MemoryManager;
class PathingRequestLOS;
class BSPathingRequest;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern PathingRequestLOS* PathingRequestLOS_ctor_2(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<PathingRequestLOS, BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator();
    virtual PathingRequestLOS* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
PathingRequestLOS* BSTDerivedCreator<PathingRequestLOS, BSPathingRequest>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x178;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return PathingRequestLOS_ctor_2(storage);
    }
    return nullptr;
}
}   // namespace f4m_1407976b0

// @f4 0x140797700
// BSTDerivedCreator<PathingRequestLOS,BSPathingRequest>::Destroy   bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_140797710 {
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
}   // namespace f4m_140797710
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x140797720
// BSPathingLOSGridMap::IncRef   bspathinglosgridmap.h:193
namespace f4m_140797730 {
// src: unknown; atomically increments a reference count kept at +0x80.
struct RefCountedAt80
{
    uint8_t data[0x80];
    long    refCount;   // +0x80
};

void BSPathingLOSGridMap_IncRef(RefCountedAt80* object)
{
    _InterlockedIncrement(&object->refCount);
}
}   // namespace f4m_140797730

// @f4 0x140797730
// BSTArray<NiPoint3,BSTArrayHeapAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_140797740 {
// An object with a 32-bit field at 0x08; the words below it are not read here.
struct Word08Holder
{
    uint64_t unk00;
    uint32_t word08;   // 0x08
};

// Reads the object's 32-bit field at 0x08.
uint32_t BSTArray_QAllocSize(Word08Holder* target)
{
    return target->word08;
}
}   // namespace f4m_140797740

// @f4 0x140797740
// BSPathingStream::Trait<BSTArray<NiPoint3,BSTArrayHeapAllocator> >::Read   bspathingstreamhelper.h:239
namespace f4m_140797750 {
// The visitor whose virtual slots are called for each field.  src: reasoned name
struct Visitor;

// The visitor's virtual table: slot 1 visits one field, slot 4 reports the
// element count.  src: reasoned name
struct VisitorVtable {
    void (*slot0)(Visitor*);                    // 0x00
    void (*visit)(Visitor*, int32_t*);          // 0x08
    void (*slot2)(Visitor*);                    // 0x10
    void (*slot3)(Visitor*);                    // 0x18
    void (*getCount)(Visitor*, int32_t*);       // 0x20
};

// The visitor object.  src: reasoned name
struct Visitor {
    VisitorVtable* vtable;  // 0x00
};

// One entry of the array: three 32-bit fields.  src: reasoned name
struct Entry {
    int32_t field0;  // 0x00
    int32_t field4;  // 0x04
    int32_t field8;  // 0x08
};

// The container whose first word points at the entry array.  src: reasoned name
struct Container {
    Entry* entries;  // 0x00
};

// Prepares the container for the reported number of entries.  src: traced callee
extern "C" void BSTArray_SetSize(Container* container, uint32_t count);

// Visits all three fields of every entry.
// src: reasoned name
bool Visitor_VisitEntries(Visitor* visitor, Container* container)
{
    int32_t count;
    visitor->vtable->getCount(visitor, &count);
    BSTArray_SetSize(container, (uint32_t)count);

    for (uint32_t i = 0; i < (uint32_t)count; ++i) {
        Entry* entry = &container->entries[i];
        visitor->vtable->visit(visitor, &entry->field0);
        visitor->vtable->visit(visitor, &entry->field4);
        visitor->vtable->visit(visitor, &entry->field8);
    }

    return true;
}
}   // namespace f4m_140797750

// @f4 0x140797800
// BSTArray<NiPoint3,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140797810 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 12);
}
}   // namespace f4m_140797810

// @f4 0x140797870
// BSPathingStream::Trait<BSTArray<NiPoint3,BSTArrayHeapAllocator> >::Write   bspathingstreamhelper.h:226
namespace f4m_140797880 {
// An element of the source data: three consecutive floats.
struct Vector3Data {
    float x;
    float y;
    float z;
};

// Stand-in for the source array: data pointer at 0x00, element count at 0x10.
struct SourceArray {
    const Vector3Data* data;
    uint32_t reserved0;
    uint32_t reserved1;
    uint32_t count;
};

// Stand-in sink: virtual add(float) lives in vtable slot 1 (+0x08),
// reserve(uint32_t) lives in vtable slot 4 (+0x20).
class FloatSink {
public:
    virtual void slot00() = 0;
    virtual void add(float value) = 0;
    virtual void slot10() = 0;
    virtual void slot18() = 0;
    virtual void reserve(uint32_t count) = 0;
};

bool BSPathingStream_Trait_Write(FloatSink* sink, const SourceArray* src) {
    uint32_t count = src->count;
    sink->reserve(count);
    if (count == 0)
        return true;
    for (uint32_t i = 0; i < count; ++i) {
        const Vector3Data& v = src->data[i];
        sink->add(v.x);
        sink->add(v.y);
        sink->add(v.z);
    }
    return true;
}
}   // namespace f4m_140797880

// @f4 0x142a664a0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterPathingRequestLOS''   pathingrequestlos.cpp:19
namespace f4m_142a664b0 {
extern int icrc;
extern unsigned char DAT_145a075e0[];
void AutoRegisterSmartPtrDerivedPathingType_ctor(void*, int);
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterPathingRequestLOS();

void init_autoRegisterPathingRequestLOS()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestLOS", 0, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor(DAT_145a075e0, icrc);
    atexit_f(destroy_autoRegisterPathingRequestLOS);
}
}   // namespace f4m_142a664b0

// @f4 0x142bbe590
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterPathingRequestLOS''
namespace f4m_142bbe5a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a075e0;

void destroy_autoRegisterPathingRequestLOS()
{
    DAT_145a075e0 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe5a0
