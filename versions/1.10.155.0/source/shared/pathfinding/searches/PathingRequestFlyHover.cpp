#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <cstdint>
#include <float.h>
#include <atomic>

// @f4 0x140793d10
// PathingRequestFlyHover::PathingRequestFlyHover   pathingrequestflyhover.cpp:33
namespace f4m_140793d20 {
struct Arg1;
struct Object;

struct Member170_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x160];
	unsigned int u160;
	unsigned int u164;
	unsigned int u168;
	char pad16c[0x4];
	Member170_Arg1 k170;
};

struct Member170_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x158];
	unsigned int u160;
	unsigned int u164;
	unsigned int u168;
	char pad16c[0x4];
	Member170_Object k170;
};

extern void* DAT_142d00b18[];
void PathingRequestFly_ctor();
void BSTArray_ctor(void*, void*);

Object* PathingRequestFlyHover_ctor(Object* apThis, Arg1* apArg1)
{
	PathingRequestFly_ctor();
	apThis->pVtable = DAT_142d00b18;
	apThis->u160 = apArg1->u160;
	apThis->u164 = apArg1->u164;
	apThis->u168 = apArg1->u168;
	BSTArray_ctor(&apThis->k170, &apArg1->k170);
	return apThis;
}
}   // namespace f4m_140793d20

// @f4 0x140793d80
// PathingRequestFlyHover::operator=   pathingrequestflyhover.cpp:38
namespace f4m_140793d90 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* PathingRequestFlyHover_op_assign(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}
}   // namespace f4m_140793d90

// @f4 0x140793db0
// PathingRequestFlyHover::CopyTo   pathingrequestflyhover.cpp:47
namespace f4m_140793dc0 {
struct Object;
struct Arg1;

struct Member170_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x160];
	unsigned int u160;
	unsigned int u164;
	unsigned int u168;
	char pad16c[0x4];
	Member170_Object k170;
};

struct Member170_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x160];
	unsigned int u160;
	unsigned int u164;
	unsigned int u168;
	char pad16c[0x4];
	Member170_Arg1 k170;
};

void BSTArray_CopyTo(void*, void*);
void PathingRequestFly_CopyTo(Object*, Arg1*);

void PathingRequestFlyHover_CopyTo(Object* apThis, Arg1* apArg1)
{
	apArg1->u160 = apThis->u160;
	apArg1->u164 = apThis->u164;
	apArg1->u168 = apThis->u168;
	BSTArray_CopyTo(&apThis->k170, &apArg1->k170);
	PathingRequestFly_CopyTo(apThis, apArg1);
}
}   // namespace f4m_140793dc0

// @f4 0x140793e10
// PathingRequestFlyHover::GetType   pathingrequestflyhover.cpp:56
namespace f4m_140793e20 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestFlyHover_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestFlyHover", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140793e20

// @f4 0x140793e50
// PathingRequestFlyHover::GetClassType   pathingrequestflyhover.cpp:62
namespace f4m_140793e60 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestFlyHover_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestFlyHover", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140793e60

// @f4 0x140793e90
// PathingRequestFlyHover::Write   pathingrequestflyhover.cpp:72
namespace f4m_140793ea0 {
class FloatSink_140793ea0 {
public:
    virtual void unk00();
    virtual void unk08(float value);
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(int count);
};

struct Element_140793ea0 {
    uint8_t unk00[0x50];
};

struct Object_140793ea0 {
    uint8_t unk00[0x160];
    float x;
    float y;
    float z;
    uint8_t unk16c[4];
    Element_140793ea0* elements;
    uint8_t unk178[8];
    uint32_t count;
};

void PathingRequestFly_Write(Object_140793ea0* object);
void BSPathingGoal_Write(Element_140793ea0* element, FloatSink_140793ea0* sink);

void PathingRequestFlyHover_Write(Object_140793ea0* object, FloatSink_140793ea0* sink)
{
    PathingRequestFly_Write(object);
    sink->unk08(object->x);
    sink->unk08(object->y);
    sink->unk08(object->z);

    uint32_t count = object->count;
    sink->unk20(count);

    for (uint32_t i = 0; i < count; i++)
        BSPathingGoal_Write(&object->elements[i], sink);
}
}   // namespace f4m_140793ea0

// @f4 0x140793f40
// PathingRequestFlyHover::Read   pathingrequestflyhover.cpp:82
namespace f4m_140793f50 {
// PathingRequestFlyHover::Read  // src: PDB 1.10.155

struct BSPathingStreamRead  // src: PDB 1.10.155
{
    virtual bool DoRead(void* value) = 0;
    virtual bool DoRead_2(float* value) = 0;
};

struct PathingRequestFlyHover;

extern void PathingRequestFly_Read(PathingRequestFlyHover* self, BSPathingStreamRead* stream);
extern void BSPathingStream_Trait_Read(BSPathingStreamRead* stream, void* goals);

struct PathingRequestFlyHover  // src: PDB 1.10.155
{
    char inherited[0x160];
    float HoverX;
    float HoverY;
    float HoverZ;
    char pad[4];
    void* ProspectiveGoalsA;
};

void PathingRequestFlyHover_Read(PathingRequestFlyHover* self, BSPathingStreamRead* arStream)
{
    float* px = &self->HoverX;
    void* goals = &self->ProspectiveGoalsA;
    PathingRequestFly_Read(self, arStream);
    arStream->DoRead_2(px);
    arStream->DoRead_2(px + 1);
    arStream->DoRead_2(px + 2);
    BSPathingStream_Trait_Read(arStream, goals);
}
}   // namespace f4m_140793f50

// @f4 0x140793fb0
// BSTArray<BSPathingGoal,BSTArrayHeapAllocator>::ConstructItems<BSPathingGoal const &>   bstarray.inl:1352
namespace f4m_140793fc0 {
class BSPathingLocation;
extern void BSPathingLocation_ctor(BSPathingLocation* destination, const BSPathingLocation& source) throw();

class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& other) { BSPathingLocation_ctor(this, other); }
private:
    float position[3];
    void* world;
    void* cell;
    void* navmesh;
    unsigned short triangle;
    unsigned char locationType, flags;
};

struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

class BSPathingGoal {
    NiPoint3 position;
    float radius;
    BSPathingLocation Location;
    float tangent, tolerance, weight;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<class T, class Allocator>
template<class P>
// src: PC_PDB_2019 0x140793fc0
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0);
}

template void BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::ConstructItems<const BSPathingGoal&>(
    unsigned, unsigned, const BSPathingGoal&);
}   // namespace f4m_140793fc0

// @f4 0x140794210
// BSPathingStreamWrite::Write<BSTArray<BSPathingGoal,BSTArrayHeapAllocator> >   bspathingstream.h:215
namespace f4m_140794220 {
extern "C" void BSPathingGoal_Write(void* elem, void* dst);

uint8_t BSPathingStreamWrite_Write(void* dst, uint8_t* arr)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(arr + 16);
    typedef void (*ReserveFn)(void*, uint32_t);
    (*reinterpret_cast<ReserveFn**>(dst))[32 / 8](dst, count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            BSPathingGoal_Write(*reinterpret_cast<uint8_t**>(arr) + off, dst);
            off += 80;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace f4m_140794220

// @f4 0x140794270
// AutoRegisterCreator<PathingRequestFlyHover,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterCreator<PathingRequestFlyHover,BSTSmartPointerPathingFactoryManager<BSPathingRequest   bstcreatefactory.h:124
namespace f4m_140794280 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d00b80[];
extern const void* const DAT_142d00ba0[];

struct FixedString140794280 {
    const char* data;
};

struct FactoryManager140794280 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager140794280* BSTSingletonImplicit_QInstance();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl(void* factories, const FixedString140794280& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator140794280 {
    const void* const* vftable;

    AutoRegisterCreator140794280* AutoRegisterCreator_ctor(const FixedString140794280& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator140794280* AutoRegisterCreator140794280::AutoRegisterCreator_ctor(const FixedString140794280& name)
{
    vftable = DAT_142d00b80;
    void* self = this;
    BSTScatterTableBase_SetAtImpl(BSTSingletonImplicit_QInstance()->factories, name, self);
    vftable = DAT_142d00ba0;
    return this;
}
}   // namespace f4m_140794280

// @f4 0x1407942c0
// AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyHover,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyHover   bstfactory.h:205
namespace f4m_1407942d0 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestFlyHover;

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
AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyHover, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1407942d0

// @f4 0x140794310
// AutoRegisterSmartPtrDerivedPathingType<PathingRequestFlyHover,BSPathingRequest,64>::AutoRegisterSmartPtrDerivedPathingType<PathingRequestFlyHover,BSPathingRequest,64>   bstpathingfactory.h:127
namespace f4m_140794320 {
extern const uint8_t DAT_142d00b80;
extern const uint8_t DAT_142d00bc0;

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
    factory->vtable = &DAT_142d00b80;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash(manager);
    }
    factory->vtable = &DAT_142d00bc0;
    return factory;
}
}   // namespace f4m_140794320

// @f4 0x1407943d0
// BSTArray<BSPathingGoal,BSTArrayHeapAllocator>::BSTArray<BSPathingGoal,BSTArrayHeapAllocator>   bstarray.inl:102
namespace f4m_1407943e0 {
// One element of the copied array; only its size matters here (0x50 bytes).
struct ArrayElement {
    uint8_t data[0x50];
};

// The engine's array of ArrayElement: the shared heap allocator followed by the
// shared element count.  The allocator is at offset 0, the count at 0x10.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    // Empty arrays hand out a null pair, so one size test builds both ends.
    ArrayElement* begin() const {
        return base.size == 0 ? 0 : static_cast<ArrayElement*>(allocator.data);
    }
    ArrayElement* end() const {
        return base.size == 0 ? 0 : static_cast<ArrayElement*>(allocator.data) + base.size;
    }
};

// Constructors the shared header does not declare yet.  src: PDB 1.10.155
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
extern void BSTArrayBase_ctor(BSTArrayBase* self);
// BSTArrayBase::InitialReserve, called by placeholder until the header declares it.
extern void BSTArrayBase_InitialReserve(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor& functor,
                          uint32_t count, uint32_t itemSize);
// Appends a copy of one element to the array.
extern void BSTArray_Add(ElementArray* self, ArrayElement& item);

ElementArray* BSTArray_ctor(ElementArray* self, const ElementArray* src) {
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&self->allocator);
    BSTArrayBase_InitialReserve(&self->base, functor, src->base.size, sizeof(ArrayElement));
    for (ArrayElement& element : *src) {
        BSTArray_Add(self, element);
    }
    return self;
}
}   // namespace f4m_1407943e0

// @f4 0x140794470
// BSTArray<BSPathingGoal,BSTArrayHeapAllocator>::BSTArray<BSPathingGoal,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140794480 {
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
}   // namespace f4m_140794480

// @f4 0x1407944b0
// BSPathingGoal::BSPathingGoal   bspathinggoal.h:88
namespace f4m_1407944c0 {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x30];
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	Member10_Arg1 k10;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
};

struct Member10_Object
{
	char data[0x30];
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	Member10_Object k10;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
};

void BSPathingLocation_ctor(void*, void*);

Object* BSPathingGoal_ctor(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	BSPathingLocation_ctor(&apThis->k10, &apArg1->k10);
	apThis->u40 = apArg1->u40;
	apThis->u44 = apArg1->u44;
	apThis->u48 = apArg1->u48;
	return apThis;
}
}   // namespace f4m_1407944c0

// @f4 0x140794510
// BSPathingGoal::BSPathingGoal   bspathinggoal.h:69
namespace f4m_140794520 {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

// Position with a squared-distance bound, an embedded record, and two more bounds.
struct BoundedPosition140794520 {
    NiPoint3 position;
    float maxDistance;
    uint8_t record[0x2b]; // built by its own constructor
    bool resolved;
    float unknown3C;
    float maxRange;
    float maxHeight;
    float unknown48;
};

extern NiPoint3 NiPoint3_ZERO; // the zero point

void BSPathingLocation_ctor_2(void* record);

// src: reasoned name (constructor: zero position, every bound at FLT_MAX)
BoundedPosition140794520* BSPathingGoal_ctor_2(BoundedPosition140794520* object)
{
    object->position = NiPoint3_ZERO;
    object->maxDistance = FLT_MAX;
    BSPathingLocation_ctor_2(object->record);
    object->maxRange = FLT_MAX;
    object->maxHeight = FLT_MAX;
    object->unknown48 = 0.0f;
    object->resolved = false;
    return object;
}
}   // namespace f4m_140794520

// @f4 0x1407945a0
// BSTArray<BSPathingGoal,BSTArrayHeapAllocator>::~BSTArray<BSPathingGoal,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1407945b0 {
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class Member_FUN_1424891c0
{
public:
    ~Member_FUN_1424891c0() throw();
    char storage[0x40];
};

struct Element_1407945b0
{
    ~Element_1407945b0() throw() {}
    char head[0x10];
    Member_FUN_1424891c0 member;
};

class Array_1407945b0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~Array_1407945b0() throw();
};

Array_1407945b0::~Array_1407945b0() throw()
{
    Element_1407945b0* elems = (Element_1407945b0*)data;
    if (elems)
    {
        uint32_t n = size;
        if (n != 0)
        {
            for (uint64_t i = n; i > 0; --i)
            {
                elems->~Element_1407945b0();
                ++elems;
            }
        }
        Deallocate();
        size = 0;
    }
}
}   // namespace f4m_1407945b0

// @f4 0x140794640
// PathingRequestFlyHover::~PathingRequestFlyHover
namespace f4m_140794650 {
// PathingRequestFlyHover_dtor: runs BSTArray_dtor on its part at +0x170, then PathingRequest_dtor on itself.
// src: reasoned (name unknown)
struct Inner_140794650 {
    uint64_t unk00;  // 00

    void BSTArray_dtor();
};

struct Object_140794650 {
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
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    Inner_140794650 part;  // 170

    void PathingRequest_dtor();
    void PathingRequestFlyHover_dtor();
};

void Object_140794650::PathingRequestFlyHover_dtor()
{
    part.BSTArray_dtor();
    PathingRequest_dtor();
}
}   // namespace f4m_140794650

// @f4 0x140794670
// BSPathingGoal::operator=   bspathinggoal.h:93
namespace f4m_140794680 {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x30];
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	Member10_Arg1 k10;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
};

struct Member10_Object
{
	char data[0x30];
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	Member10_Object k10;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
};

void BSPathingLocation_op_assign(void*, void*);

Object* BSPathingGoal_op_assign(Object* apThis, Arg1* apArg1)
{
	BSPathingLocation_op_assign(&apThis->k10, &apArg1->k10);
	apThis->u40 = apArg1->u40;
	apThis->u44 = apArg1->u44;
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	apThis->u48 = apArg1->u48;
	return apThis;
}
}   // namespace f4m_140794680

// @f4 0x140794720
// AutoRegisterCreator<PathingRequestFlyHover,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_140794730 {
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
}   // namespace f4m_140794730

// @f4 0x140794770
// AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyHover,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_140794780 {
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
}   // namespace f4m_140794780

// @f4 0x1407947c0
// AutoRegisterSmartPtrDerivedPathingType<PathingRequestFlyHover,BSPathingRequest,64>::`scalar deleting destructor'
namespace f4m_1407947d0 {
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
}   // namespace f4m_1407947d0

// @f4 0x140794810
// BSTDerivedCreator<PathingRequestFlyHover,BSPathingRequest>::`scalar deleting destructor'
namespace f4m_140794820 {
class BSPathingRequest;

// Interface for factory creators producing objects of type T0.
template <class T0>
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
//   BSTDerivedCreator<PathingRequestFlyHover, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestFlyHover_BSPathingRequest_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* object, uint32_t flags)
{
    object->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140794820

// @f4 0x140794860
// BSPathingGoal::`scalar deleting destructor'
namespace f4m_140794870 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPathingLocation_dtor(void*);

void* BSPathingGoal_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSPathingLocation_dtor((char*)apArg1 + 0x10);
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
}   // namespace f4m_140794870

// @f4 0x1407948c0
// PathingRequestFlyHover::`scalar deleting destructor'
namespace f4m_1407948d0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class Member_FUN_1407945b0
{
public:
    ~Member_FUN_1407945b0() throw();

    char data[0x10];
};

class Base_FUN_14077b5a0
{
public:
    ~Base_FUN_14077b5a0() throw();

    char pad000[0x170];
};

class Owner_1407948d0 : public Base_FUN_14077b5a0
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }

    void* PathingRequestFlyHover_scalar_deleting_destructor(uint32_t flags);

    Member_FUN_1407945b0 member;    // 0x170
};

void* Owner_1407948d0::PathingRequestFlyHover_scalar_deleting_destructor(uint32_t flags)
{
    this->Owner_1407948d0::~Owner_1407948d0();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1407948d0

// @f4 0x140794a00
// BSTArray<BSPathingGoal,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140794a10 {
struct BSPathingGoal;  // BSPathingGoal

// BSTArray<BSPathingGoal, BSTArrayHeapAllocator>
struct BSPathingGoalArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathingGoalArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 80  /* sizeof(BSPathingGoal) */);
}
}   // namespace f4m_140794a10

// @f4 0x140794a40
// BSTArray<BSPathingGoal,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140794a50 {
extern "C" void BSPathingLocation_dtor(void* member);

struct _140794a50_Elem {
    uint8_t pad00[0x10];
    uint8_t member[0x40];
    ~_140794a50_Elem() { BSPathingLocation_dtor(member); }
};

struct _ElementArray_140794a50 : BSTArrayHeapAllocator, BSTArrayBase {
    static __forceinline void DestroyItems(_140794a50_Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_140794a50_Elem();
            ++p;
        }
    }

    void ClearElements_140794a50(bool dealloc);
};

// Destroys all array elements via BSPathingLocation_dtor and optionally frees the buffer.
// src: reasoned name
void _ElementArray_140794a50::ClearElements_140794a50(bool dealloc) {
    if (data) {
        if (size) {
            DestroyItems((_140794a50_Elem*)data, size);
        }
        if (dealloc) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140794a50

// @f4 0x140794b40
// BSTDerivedCreator<PathingRequestFlyHover,BSPathingRequest>::Create   bstcreatefactory.h:110
namespace f4m_140794b50 {
class MemoryManager;
class PathingRequestFlyHover;
class BSPathingRequest;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern PathingRequestFlyHover* PathingRequestFlyHover_ctor_2(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<PathingRequestFlyHover, BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator();
    virtual PathingRequestFlyHover* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
PathingRequestFlyHover* BSTDerivedCreator<PathingRequestFlyHover, BSPathingRequest>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x188;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return PathingRequestFlyHover_ctor_2(storage);
    }
    return nullptr;
}
}   // namespace f4m_140794b50

// @f4 0x140794b90
// BSTDerivedCreator<PathingRequestFlyHover,BSPathingRequest>::Destroy   bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_140794ba0 {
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
}   // namespace f4m_140794ba0
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x140794bb0
// BSTArray<BSPathingGoal,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140794bc0 {
struct PathLocation;
extern void BSPathingLocation_dtor(PathLocation* location);

struct PathLocation {
    float position[3];
    unsigned char locationData[36];
    ~PathLocation() { BSPathingLocation_dtor(this); }
};

class BSPathingGoal {
    unsigned char goalData[16];
    PathLocation location;
    unsigned char remainingData[16];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x140794bc0
void BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    BSPathingGoal* first = static_cast<BSPathingGoal*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~BSPathingGoal();
}
}   // namespace f4m_140794bc0

// @f4 0x140794bf0
// BSTArray<BSPathingGoal,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140794c00 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 80);
}
}   // namespace f4m_140794c00

// @f4 0x140794c40
// BSPathingStream::Trait<BSTArray<BSPathingGoal,BSTArrayHeapAllocator> >::Read   bspathingstreamhelper.h:239
namespace f4m_140794c50 {
// The object that reports the entry count.  src: reasoned name
struct CountSource {
    virtual void slot0();                     // +0x00
    virtual void slot1();                     // +0x08
    virtual void slot2();                     // +0x10
    virtual void slot3();                     // +0x18
    virtual void GetCount(uint32_t* pCount);  // +0x20
};

// One 0x50-byte entry.  src: reasoned name
struct Entry {
    uint8_t m_auData[0x50];
};

// The entry array: the data block at +0x00.  src: reasoned name
struct EntryArray {
    Entry* m_pData;   // +0x00
};

// Prepares the array for the requested entry count.  src: traced callee
extern "C" void BSTArray_SetSize(EntryArray* pArray, uint32_t uiCount);
// Builds one entry.  src: traced callee
extern "C" void BSPathingGoal_Read(Entry* pEntry, CountSource* pSource);

// Rebuilds every entry from the source.  src: reasoned name
bool BSPathingStream_Trait_Read(CountSource* pSource, EntryArray* pArray)
{
    uint32_t uiCount;
    pSource->GetCount(&uiCount);

    BSTArray_SetSize(pArray, uiCount);

    for (uint32_t i = 0; i < uiCount; ++i)
        BSPathingGoal_Read(&pArray->m_pData[i], pSource);

    return true;
}
}   // namespace f4m_140794c50

// @f4 0x140794cb0
// BSPathingStream::Trait<BSPathingGoal>::Read   bspathingstream.h:69
namespace f4m_140794cc0 {
// src: reasoned name

void BSPathingGoal_Read(void*, void*);

bool BSPathingStream_Trait_Read_2(char* rcx, char* rdx)
{
    BSPathingGoal_Read(rdx, rcx);
    return 1;
}
}   // namespace f4m_140794cc0

// @f4 0x140794cd0
// BSTArray<BSPathingGoal,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140794ce0 {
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
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 80);
}
}   // namespace f4m_140794ce0

// @f4 0x140794d10
// BSTArray<BSPathingGoal,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140794d20 {
// src: PC_PDB_2019 0x141b10ff0 (BSTArrayHeapAllocator::Allocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: PC_PDB_2019 0x141b11070 (BSTArrayHeapAllocator::Reallocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// src: PC_PDB_2019 (class name)
class BSPathingLocation
{
public:
    // src: PC_PDB_2019
    ~BSPathingLocation();

    uint64_t unk00;
};

// An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
class BSPathingGoal
{
public:
    uint64_t unk00;
    uint64_t unk08;
    BSPathingLocation unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count);
    // src: PC_PDB_2019
    void DestructItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x140794d20
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > this->capacity) {
        if (this->capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(T));
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize < size) {
        DestructItems(newSize, size - newSize);
    } else {
        ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}

template bool BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace f4m_140794d20

// @f4 0x140794e00
// BSPathingStream::Trait<BSTArray<BSPathingGoal,BSTArrayHeapAllocator> >::Write   bspathingstreamhelper.h:226
namespace f4m_140794e10 {
extern "C" void BSPathingGoal_Write(void* elem, void* dst);

uint8_t BSPathingStream_Trait_Write(void* dst, uint8_t* arr)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(arr + 16);
    typedef void (*ReserveFn)(void*, uint32_t);
    (*reinterpret_cast<ReserveFn**>(dst))[32 / 8](dst, count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            BSPathingGoal_Write(*reinterpret_cast<uint8_t**>(arr) + off, dst);
            off += 80;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace f4m_140794e10

// @f4 0x140794e60
// BSPathingStream::Trait<BSPathingGoal>::Write   bspathingstream.h:64
namespace f4m_140794e70 {
// src: reasoned name

void BSPathingGoal_Write(void*, void*);

bool BSPathingStream_Trait_Write_2(char* rcx, char* rdx)
{
    BSPathingGoal_Write(rdx, rcx);
    return 1;
}
}   // namespace f4m_140794e70

// @f4 0x142a662a0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterPathingRequestFlyHover''   pathingrequestflyhover.cpp:18
namespace f4m_142a662b0 {
extern int icrc;
extern unsigned char DAT_145a07588[];
void AutoRegisterSmartPtrDerivedPathingType_ctor(void*, int);
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterPathingRequestFlyHover();

void init_autoRegisterPathingRequestFlyHover()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestFlyHover", 0, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor(DAT_145a07588, icrc);
    atexit_f(destroy_autoRegisterPathingRequestFlyHover);
}
}   // namespace f4m_142a662b0

// @f4 0x142bbe4c0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterPathingRequestFlyHover''
namespace f4m_142bbe4d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a07588;

void destroy_autoRegisterPathingRequestFlyHover()
{
    DAT_145a07588 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe4d0
