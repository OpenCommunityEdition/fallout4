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
