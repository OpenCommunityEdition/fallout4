#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include <new>
#include <cstdint>
#include <float.h>
#include <stdint.h>

// @f4 0x14256a6b0
// MovementErrorTracker::MovementErrorTracker   movementerror.cpp:37
namespace f4m_14256a6c0 {
struct Member10
{
	char data[0x8];
};

#pragma pack(push, 1)
struct Object
{
	char pad00[0x10];
	Member10 k10;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned __int64 u2c;
	unsigned char u34;
};
#pragma pack(pop)
void BSTArrayHeapAllocator_ctor(Object* apThis);
void BSTArrayBase_ctor(void* apThis);

Object* MovementErrorTracker_ctor(Object* apThis)
{
	BSTArrayHeapAllocator_ctor(apThis);
	BSTArrayBase_ctor(&apThis->k10);
	apThis->u18 = 0x40000000;
	apThis->u1c = 0x7f7fffff;
	apThis->u20 = 0x7f7fffff;
	apThis->u24 = 0x7f7fffff;
	apThis->u28 = 0x7f7fffff;
	apThis->u2c = 0x7f7fffff;
	apThis->u34 = 0;
	return apThis;
}
}   // namespace f4m_14256a6c0

// @f4 0x14256a710
// MovementErrorTracker::~MovementErrorTracker   movementerror.cpp:43
namespace f4m_14256a720 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MovementErrorTracker_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::MovementErrorTracker_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14256a720

// @f4 0x14256aa50
// MovementErrorTracker::IsActorStuck   movementerror.cpp:104
namespace f4m_14256aa60 {
// src: PC_PDB_2019 0x14256aa60


__declspec(align(16)) struct NiPoint3A
{
	float x, y, z, w;
};

struct MovementFrame
{
	uint8_t pad0[0x0c];
	float locX;	// 0x0c
	float locY;	// 0x10
	float locZ;	// 0x14
	uint8_t pad1[0x34 - 0x18];
};

class MovementErrorTracker
{
public:
	const MovementFrame* movementFrames;	// 0x00
	uint8_t pad8[0x2c - 0x08];
	float actorDimensionsRadius;	// 0x2c
	unsigned short frameCount;	// 0x30
	unsigned short headIndex;	// 0x32
	bool hasWrapped;	// 0x34

	bool IsActorStuck() const;
};

extern const float DAT_142c5fdb0;

bool MovementErrorTracker::IsActorStuck() const
{
	if (hasWrapped)													// 106
	{
		unsigned short nextIndex = headIndex + 1;						// 108
		if (nextIndex >= frameCount)									// 109
			nextIndex = 0;											// 110

		NiPoint3A tailFrameLoc;
		NiPoint3A headFrameLoc;
		headFrameLoc.x = movementFrames[headIndex].locX;				// 112
		headFrameLoc.y = movementFrames[headIndex].locY;
		headFrameLoc.z = movementFrames[headIndex].locZ;
		tailFrameLoc.x = movementFrames[nextIndex].locX;				// 113
		tailFrameLoc.y = movementFrames[nextIndex].locY;
		tailFrameLoc.z = movementFrames[nextIndex].locZ;

		__m128 sum = _mm_load_ps(&tailFrameLoc.x);				// 114
		sum = _mm_sub_ps(sum, _mm_load_ps(&headFrameLoc.x));
		sum = _mm_mul_ps(sum, sum);
		__m128 shuf = _mm_shuffle_ps(sum, sum, 0x99);
		sum = _mm_add_ss(sum, shuf);
		shuf = _mm_shuffle_ps(shuf, shuf, 0x55);
		sum = _mm_add_ss(sum, shuf);
		const float sqDist = _mm_cvtss_f32(sum);

		const float radius = actorDimensionsRadius;					// 117
		const bool bStuck = radius * radius * DAT_142c5fdb0 > sqDist;	// 117
		return bStuck;									// 121
	}
	return false;													// 120
}
}   // namespace f4m_14256aa60

// @f4 0x14256ab20
// MovementErrorTracker::Write   movementerror.cpp:164
namespace f4m_14256ab30 {
class Stream_14256ab30
{
public:
    virtual void Dummy0();
    virtual void WriteFloat(float value);
};

class Object_14256ab30
{
public:
    void MovementErrorTracker_WriteFrameBuffer(Stream_14256ab30* stream);
    void MovementErrorTracker_Write(Stream_14256ab30* stream);

    char pad[0x18];
    float f18, f1c, f20, f24, f28, f2c;
};

void Object_14256ab30::MovementErrorTracker_Write(Stream_14256ab30* stream)
{
    stream->WriteFloat(f18);
    MovementErrorTracker_WriteFrameBuffer(stream);
    stream->WriteFloat(f1c);
    stream->WriteFloat(f20);
    stream->WriteFloat(f24);
    stream->WriteFloat(f28);
    stream->WriteFloat(f2c);
}
}   // namespace f4m_14256ab30

// @f4 0x14256aba0
// MovementErrorTracker::Read   movementerror.cpp:181
namespace f4m_14256abb0 {
typedef uint64_t code_t(...);

void MovementErrorFrame_Read(uint64_t, uint64_t);
char BSTArray_SetSize(int64_t *a1,uint32_t a2);

void MovementErrorTracker_Read(int64_t *a1,int64_t *a2)
{
  uint32_t u1;
  bool b2;
  uint32_t h8 [2];

  (**(code_t **)(*a2 + 8))(a2,a1 + 3);
  (**(code_t **)(*a2 + 0x20))(a2,h8);
  BSTArray_SetSize(a1,h8[0]);
  u1 = 0;
  for (; u1 < h8[0]; u1++)
  {
    MovementErrorFrame_Read((uint64_t)u1 * 0x34 + *a1,(uint64_t)(a2));
  }
  (**(code_t **)(*a2 + 8))(a2,(int64_t)a1 + 0x1c);
  (**(code_t **)(*a2 + 8))(a2,a1 + 4);
  (**(code_t **)(*a2 + 8))(a2,(int64_t)a1 + 0x24);
  (**(code_t **)(*a2 + 8))(a2,a1 + 5);
  (**(code_t **)(*a2 + 8))(a2,(int64_t)a1 + 0x2c);
  *(short *)(a1 + 6) = (short)(int64_t)(*(float *)(a1 + 3) * 30.0f);
  b2 = ((uint32_t)(int64_t)(*(float *)(a1 + 3) * 30.0f) & 0xffff) == *(uint32_t *)(a1 + 2);
  *(bool *)((int64_t)a1 + 0x34) = b2;
  *(uint16_t *)((int64_t)a1 + 0x32) = b2 ? 0 : (uint16_t)(*(uint32_t *)(a1 + 2) - 1);
  return;
}
}   // namespace f4m_14256abb0

// @f4 0x14256ae20
// MovementErrorTracker::IncrementCurrentIndex   movementerror.cpp:151
namespace f4m_14256ae30 {
// Advances the 16-bit counter at +0x32; when it reaches the limit at +0x30 it wraps to 0 and sets the flag at +0x34.
void MovementErrorTracker_IncrementCurrentIndex(char* object)
{
    uint16_t& counter = *reinterpret_cast<uint16_t*>(object + 0x32);
    ++counter;
    if (counter >= *reinterpret_cast<uint16_t*>(object + 0x30)) {
        object[0x34] = 1;
        counter = 0;
    }
}
}   // namespace f4m_14256ae30

// @f4 0x14256ae40
// MovementErrorTracker::WriteFrameBuffer   movementerror.cpp:197
namespace f4m_14256ae50 {
class SaveStream {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void WriteCount(uint32_t count);
};

struct RingItem {
    uint8_t unk00[0x34];
};

void MovementErrorFrame_Write(RingItem* item, SaveStream* stream);

struct RingBuffer {
    void MovementErrorTracker_WriteFrameBuffer(SaveStream* stream);

    RingItem* items;
    uint64_t unk08;
    uint32_t count;
    uint8_t unk14[0x1c];
    uint16_t capacity;
    uint16_t start;
    bool wrapped;
};

// Saves the items in order (from the ring start when wrapped).
void RingBuffer::MovementErrorTracker_WriteFrameBuffer(SaveStream* stream) {
    if (wrapped) {
        stream->WriteCount(count);
        uint16_t first = start;
        uint16_t index = first;
        do {
            MovementErrorFrame_Write(&items[index], stream);
            if (++index >= capacity) {
                index = 0;
            }
        } while (index != first);
    } else {
        uint32_t total = count;
        stream->WriteCount(total);
        for (uint32_t i = 0; i < total; ++i) {
            MovementErrorFrame_Write(&items[i], stream);
        }
    }
}
}   // namespace f4m_14256ae50

// @f4 0x14256af50
// MovementErrorFrame::Write   movementerror.cpp:253
namespace f4m_14256af60 {
class Stream_FUN_14256af60
{
public:
    virtual void v0();
    virtual void WriteFloat(float value);
};

struct Floats13_FUN_14256af60
{
    float v[13];

    void MovementErrorFrame_Write(Stream_FUN_14256af60* s);
};

void Floats13_FUN_14256af60::MovementErrorFrame_Write(Stream_FUN_14256af60* s)
{
    s->WriteFloat(v[0]);
    s->WriteFloat(v[1]);
    s->WriteFloat(v[2]);
    s->WriteFloat(v[3]);
    s->WriteFloat(v[4]);
    s->WriteFloat(v[5]);
    s->WriteFloat(v[6]);
    s->WriteFloat(v[7]);
    s->WriteFloat(v[8]);
    s->WriteFloat(v[9]);
    s->WriteFloat(v[10]);
    s->WriteFloat(v[11]);
    s->WriteFloat(v[12]);
}
}   // namespace f4m_14256af60

// @f4 0x14256b030
// MovementErrorFrame::Read   movementerror.cpp:265
namespace f4m_14256b040 {
class BSPathingStreamRead
{
public:
    virtual ~BSPathingStreamRead();
    virtual void Read(float& arValue);

    void Read(NiPoint3& arPoint)
    {
        Read(arPoint.x);
        Read(arPoint.y);
        Read(arPoint.z);
    }
};

struct MovementErrorFrame
{
    void Read(BSPathingStreamRead& arStream);

    NiPoint3 PredictedLocation;
    NiPoint3 ActualLocation;
    NiPoint3 PredictedDisplacement;
    NiPoint3 ActualDisplacement;
    float fFrameDelta;
};

// Reads the four position/displacement vectors and frame delta from the pathing stream.
// src: PC_PDB_2019 0x14256b040
void MovementErrorFrame::Read(BSPathingStreamRead& arStream)
{
    arStream.Read(PredictedLocation);
    arStream.Read(ActualLocation);
    arStream.Read(PredictedDisplacement);
    arStream.Read(ActualDisplacement);
    arStream.Read(fFrameDelta);
}
}   // namespace f4m_14256b040

// @f4 0x14256b100
// BSTArray<MovementErrorFrame,BSTArrayHeapAllocator>::ConstructItems<MovementErrorFrame const &>   bstarray.inl:1352
namespace f4m_14256b110 {
struct Vector3 {
    float x, y, z;
    Vector3(const Vector3& other) : x(other.x), y(other.y), z(other.z) {}
};

struct MovementSample {
    Vector3 start, end;
    Vector3 linearMotion, angularMotion;
    float duration;
};

// src: reasoned from the movement history buffer that appends a sample
void ConstructMovementHistorySamples(BSTArrayHeapAllocator* storage, unsigned first, unsigned count,
                   const MovementSample& value)
{
    MovementSample* next = static_cast<MovementSample*>(storage->data) + first;
    for (unsigned index = 0; index < count; ++index, ++next)
        new (next) MovementSample(value);
}
}   // namespace f4m_14256b110

// @f4 0x14256b360
// BSPathingStreamRead::Read<BSTArray<MovementErrorFrame,BSTArrayHeapAllocator> >   bspathingstream.h:122
namespace f4m_14256b370 {
extern "C" void BSTArray_SetSize(void* self, uint32_t count);
extern "C" void MovementErrorFrame_Read(void* item, void* arg);

struct Cls_14256b370 {
    void* vtable;
};

struct Arr_14256b370 {
    void* data;
    uint32_t size;
};

extern "C" bool BSPathingStreamRead_Read(Cls_14256b370* self, Arr_14256b370* arr)
{
    uint32_t count;
    void** vtbl = *reinterpret_cast<void***>(self);
    typedef void (*GetCountFn)(Cls_14256b370*, uint32_t*);
    GetCountFn fn = reinterpret_cast<GetCountFn>(vtbl[4]);
    fn(self, &count);
    BSTArray_SetSize(arr, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            uint8_t* item = reinterpret_cast<uint8_t*>(arr->data) + static_cast<uint64_t>(i) * 0x34;
            MovementErrorFrame_Read(item, self);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace f4m_14256b370

// @f4 0x14256b3c0
// BSPathingStreamWrite::Write<BSTArray<MovementErrorFrame,BSTArrayHeapAllocator> >   bspathingstream.h:215
namespace f4m_14256b3d0 {
extern "C" void MovementErrorFrame_Write(void* elem, void* dst);

uint8_t BSPathingStreamWrite_Write(void* dst, uint8_t* arr)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(arr + 16);
    typedef void (*ReserveFn)(void*, uint32_t);
    (*reinterpret_cast<ReserveFn**>(dst))[32 / 8](dst, count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            MovementErrorFrame_Write(*reinterpret_cast<uint8_t**>(arr) + off, dst);
            off += 52;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace f4m_14256b3d0

// @f4 0x14256b430
// BSTArray<MovementErrorFrame,BSTArrayHeapAllocator>::BSTArray<MovementErrorFrame,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14256b440 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// BSTArray: the shared heap block followed by the element count.
struct GenericArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;  // 0x10

    GenericArray* BSTArray_ctor();
};

// Constructor: an empty array.
GenericArray* GenericArray::BSTArray_ctor()
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    return this;
}
}   // namespace f4m_14256b440

// @f4 0x14256b5f0
// BSTArray<MovementErrorFrame,BSTArrayHeapAllocator>::~BSTArray<MovementErrorFrame,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14256b600 {
struct MovementErrorFrame;  // MovementErrorFrame
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>
struct MovementErrorFrameArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void MovementErrorFrameArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14256b600

// @f4 0x14256b6a0
// BSTArray<MovementErrorFrame,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_14256b6b0 {
// A 52-byte array element; its fields are copied as 13 dwords.  src: reasoned (layout from the copy)
struct Item34 {
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0C;
    uint32_t field10;
    uint32_t field14;
    uint32_t field18;
    uint32_t field1C;
    uint32_t field20;
    uint32_t field24;
    uint32_t field28;
    uint32_t field2C;
    uint32_t field30;
};

// A BSTArray of Item34 with the heap allocator: the block, then the element count.  src: reasoned (BSTArray layout)
struct Item34Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a copy of item and returns its index.  src: reasoned (BSTArray push_back for 0x34-byte items)
uint32_t BSTArray_Add(Item34Array* array, const Item34& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(Item34));
    Item34* slot = static_cast<Item34*>(array->allocator.data) + index;
    new (slot) Item34(item);
    return index;
}
}   // namespace f4m_14256b6b0

// @f4 0x14256b750
// BSTArray<MovementErrorFrame,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14256b760 {
extern void BSTArray_ConstructItems(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSize34(uint8_t* fields, const void* value) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(callback, heap->capacity, 0x34);
    if (index != UINT32_MAX) {
        BSTArray_ConstructItems(fields, index, 1, value);
    }
    return index;
}
}   // namespace f4m_14256b760

// @f4 0x14256b7c0
// BSTArray<MovementErrorFrame,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14256b7d0 {
struct MovementErrorFrame;  // MovementErrorFrame

// BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>
struct MovementErrorFrameArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t MovementErrorFrameArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 52  /* sizeof(MovementErrorFrame) */);
}
}   // namespace f4m_14256b7d0

// @f4 0x14256b800
// BSTArray<MovementErrorFrame,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14256b810 {
struct MovementErrorFrame;  // MovementErrorFrame

// BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>
struct MovementErrorFrameArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void MovementErrorFrameArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14256b810

// @f4 0x14256b830
// BSTArray<MovementErrorFrame,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_14256b840 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};
extern const NiPoint3 NiPoint3_INFINITY_POINT3;

struct MovementErrorFrame {
    NiPoint3 PredictedLocation, ActualLocation, PredictedDisplacement, ActualDisplacement;
    float fFrameDelta;

    MovementErrorFrame()
        : PredictedLocation(NiPoint3_INFINITY_POINT3), ActualLocation(NiPoint3_INFINITY_POINT3),
          PredictedDisplacement(NiPoint3_INFINITY_POINT3), ActualDisplacement(NiPoint3_INFINITY_POINT3), fFrameDelta(FLT_MAX) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x14256b840
void BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount)
{
    MovementErrorFrame* next = static_cast<MovementErrorFrame*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) MovementErrorFrame;
}
}   // namespace f4m_14256b840

// @f4 0x14256b910
// BSTArray<MovementErrorFrame,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14256b920 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_14256b920

// @f4 0x14256b990
// MovementErrorFrame::GetErrorDelta   movementerror.h:173
namespace f4m_14256b9a0 {
struct Vec3_14256b9a0 {
    float x;
    float y;
    float z;
};

struct Src_14256b9a0 {
    Vec3_14256b9a0 pos;
    Vec3_14256b9a0 offset;
};

extern "C" void MovementErrorFrame_GetErrorDelta(Src_14256b9a0* self, Vec3_14256b9a0* out)
{
    out->x = self->pos.x;
    out->y = self->pos.y;
    out->z = self->pos.z;
    out->x -= self->offset.x;
    out->y -= self->offset.y;
    out->z -= self->offset.z;
}
}   // namespace f4m_14256b9a0

// @f4 0x14256b9d0
// BSPathingStream::Trait<MovementErrorFrame>::Read   bspathingstream.h:69
namespace f4m_14256b9e0 {
// src: reasoned name

void MovementErrorFrame_Read(void*, void*);

bool BSPathingStream_Trait_Read(char* rcx, char* rdx)
{
    MovementErrorFrame_Read(rdx, rcx);
    return 1;
}
}   // namespace f4m_14256b9e0

// @f4 0x14256b9f0
// BSPathingStream::Trait<BSTArray<MovementErrorFrame,BSTArrayHeapAllocator> >::Read   bspathingstreamhelper.h:239
namespace f4m_14256ba00 {
extern "C" void BSTArray_SetSize(void* self, uint32_t count);
extern "C" void MovementErrorFrame_Read(void* item, void* arg);

struct Cls_14256b370 {
    void* vtable;
};

struct Arr_14256b370 {
    void* data;
    uint32_t size;
};

extern "C" bool BSPathingStream_Trait_Read_2(Cls_14256b370* self, Arr_14256b370* arr)
{
    uint32_t count;
    void** vtbl = *reinterpret_cast<void***>(self);
    typedef void (*GetCountFn)(Cls_14256b370*, uint32_t*);
    GetCountFn fn = reinterpret_cast<GetCountFn>(vtbl[4]);
    fn(self, &count);
    BSTArray_SetSize(arr, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            uint8_t* item = reinterpret_cast<uint8_t*>(arr->data) + static_cast<uint64_t>(i) * 0x34;
            MovementErrorFrame_Read(item, self);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace f4m_14256ba00

// @f4 0x14256ba50
// BSTArray<MovementErrorFrame,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_14256ba60 {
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
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 52);
}
}   // namespace f4m_14256ba60

// @f4 0x14256ba90
// BSTArray<MovementErrorFrame,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_14256baa0 {
struct MovementErrorFrame;  // MovementErrorFrame
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>
struct MovementErrorFrameArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool MovementErrorFrameArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 52  /* sizeof(MovementErrorFrame) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 52  /* sizeof(MovementErrorFrame) */);
        }
        if (result) {
            BSTArray_ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize >= size) {
        BSTArray_ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_14256baa0

// @f4 0x14256bb30
// BSPathingStream::Trait<MovementErrorFrame>::Write   bspathingstream.h:64
namespace f4m_14256bb40 {
// src: reasoned name

void MovementErrorFrame_Write(void*, void*);

bool BSPathingStream_Trait_Write(char* rcx, char* rdx)
{
    MovementErrorFrame_Write(rdx, rcx);
    return 1;
}
}   // namespace f4m_14256bb40

// @f4 0x14256bb50
// BSPathingStream::Trait<BSTArray<MovementErrorFrame,BSTArrayHeapAllocator> >::Write   bspathingstreamhelper.h:226
namespace f4m_14256bb60 {
// A 52-byte record holding thirteen floating-point channel values.
struct ChannelRecord {
    float channel[13];
};

// A list of records, with the data buffer and the number of valid entries.
struct RecordList {
    ChannelRecord* data; // 0x00
    uint32_t unk08;      // 0x08
    uint32_t unk0c;      // 0x0c
    uint32_t count;      // 0x10
};

// A destination that receives the channel values through a virtual interface.
struct FloatSink {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void prepare(uint32_t count) = 0;
};

void MovementErrorFrame_Write(ChannelRecord* record, FloatSink* sink);

// Copies every record of the list into the sink.
bool BSPathingStream_Trait_Write_2(FloatSink* sink, RecordList* list) {
    uint32_t count = list->count;
    sink->prepare(count);
    if (count == 0) {
        return true;
    }
    for (uint32_t i = 0; i < count; ++i) {
        MovementErrorFrame_Write(&list->data[i], sink);
    }
    return true;
}
}   // namespace f4m_14256bb60
