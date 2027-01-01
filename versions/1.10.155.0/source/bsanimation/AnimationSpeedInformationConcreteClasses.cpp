#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <stdlib.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include <string.h>
#include "MemoryManager.h"
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x1416eef50
// IndividualClipAnimationSpeedContour::IndividualClipAnimationSpeedContour   animationspeedinformationconcreteclasses.cpp:51
namespace f4m_1416eef60 {
void AnimationSpeedContour_ctor(void* contour) throw();     // AnimationSpeedContour constructor
void BSFixedString_ctor(void* string) throw();      // BSFixedString default constructor

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

// src: RTTI
class BSFixedString {
public:
    BSFixedString() { BSFixedString_ctor(this); }
    const char* data;
};

// src: RTTI (base of IndividualClipAnimationSpeedContour; its constructor is not bound yet)
class __declspec(novtable) AnimationSpeedContour {
public:
    AnimationSpeedContour() { AnimationSpeedContour_ctor(this); }
    virtual ~AnimationSpeedContour();

    // set up by the out-of-line constructor
    uint32_t refCount;                 // 08
    BSTArrayHeapAllocator firstItems;  // 10
    BSTArrayBase firstCount;           // 20
    BSTArrayHeapAllocator secondItems; // 28
    BSTArrayBase secondCount;          // 38
    const char* name;                  // 40 (BSFixedString)
    const char* typeName;              // 48 (BSFixedString)
    uint32_t index;                    // 50
    uint32_t flags;                    // 54
};

// src: RTTI
class IndividualClipAnimationSpeedContour : public AnimationSpeedContour {
public:
    IndividualClipAnimationSpeedContour();
    virtual ~IndividualClipAnimationSpeedContour();

    float speedMin;
    float speedMax;
    float speedScale;
    BSFixedString clipName;
    uint32_t clipIndex;
};

// src: RTTI (class name and vtable)
IndividualClipAnimationSpeedContour::IndividualClipAnimationSpeedContour()
    : speedMin(NiPoint3_ZERO), speedMax(DAT_145c08da4), speedScale(DAT_145c08da8), clipIndex(0)
{
}
}   // namespace f4m_1416eef60

// @f4 0x1416eefb0
// IndividualClipAnimationSpeedContour::~IndividualClipAnimationSpeedContour   animationspeedinformationconcreteclasses.cpp:55
namespace f4m_1416eefc0 {
uint64_t BSFixedString_dtor(uint64_t);
uint64_t AnimationSpeedContour_dtor(uint64_t);

extern unsigned char DAT_142dc1490[];

uint64_t IndividualClipAnimationSpeedContour_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x68) - 0x68) = reinterpret_cast<uintptr_t>(DAT_142dc1490);
    BSFixedString_dtor((arg1 + 0x68));
    return AnimationSpeedContour_dtor(arg1);
}
}   // namespace f4m_1416eefc0

// @f4 0x1416ef3e0
// IndividualClipAnimationSpeedContour::GetContourTypeImpl   animationspeedinformationconcreteclasses.cpp:161
namespace f4m_1416ef3f0 {
extern char IndividualClipAnimationSpeedContourNameSC_f;

class BGSProcedureRangeExecState
{
public:
    const void* IndividualClipAnimationSpeedContour_GetContourTypeImpl() const;
};

const void* BGSProcedureRangeExecState::IndividualClipAnimationSpeedContour_GetContourTypeImpl() const
{
    return &IndividualClipAnimationSpeedContourNameSC_f;
}
}   // namespace f4m_1416ef3f0

// @f4 0x1416ef3f0
// IndividualClipAnimationSpeedContour::LoadBinaryImpl   animationspeedinformationconcreteclasses.cpp:168
namespace f4m_1416ef400 {
// A stream of bytes the engine loads from.  src: modding community (NiBinaryStream)
class NiBinaryStream {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual size_t DoRead(void* buffer, size_t bytes);

    void Read(void* buffer, size_t bytes) { position += DoRead(buffer, bytes); }

    uint64_t position;
};

void SaveLoadBinaryHelpers_LoadFixedString(NiBinaryStream* stream, void* value);

// A speed contour for one animation clip.  src: RTTI
class IndividualClipAnimationSpeedContour {
public:
    void IndividualClipAnimationSpeedContour_LoadBinaryImpl(NiBinaryStream* stream);

    void* vtable;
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
    float unk58;
    float unk5C;
    float unk60;
    uint64_t unk68;
    float unk70;
};

// Loads the contour's three values, its curve and its last value from stream.
void IndividualClipAnimationSpeedContour::IndividualClipAnimationSpeedContour_LoadBinaryImpl(NiBinaryStream* stream) {
    stream->Read(&unk58, 4);
    stream->Read(&unk5C, 4);
    stream->Read(&unk60, 4);
    SaveLoadBinaryHelpers_LoadFixedString(stream, &unk68);
    stream->Read(&unk70, 4);
}
}   // namespace f4m_1416ef400

// @f4 0x1416ef480
// SpeedSampledAnimationSpeedContour::SpeedSampledAnimationSpeedContour   animationspeedinformationconcreteclasses.cpp:216
namespace f4m_1416ef490 {
// The speed-contour base.  src: PC_PDB_2019
class AnimationSpeedContour
{
public:
    AnimationSpeedContour();
    virtual void Unknown00();
    char pad008[0x50];
};

// The stored speed-sample state.  src: PC_PDB_2019
class BSSpeedSampleStateData
{
public:
    BSSpeedSampleStateData();
    char pad000[0x30];
};

extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* self);

// The optimal-direction array.  src: PC_PDB_2019
struct SpeedArray
{
    BSTArrayHeapAllocator m_alloc;   // 0x00
    BSTArrayBase m_base;             // 0x10
    char pad014[4];                  // 0x14

    SpeedArray()
    {
        BSTArrayHeapAllocator_ctor(&m_alloc);
        BSTArrayBase_ctor(&m_base);
    }
};

// The sampled animation speed contour.  src: PC_PDB_2019
class SpeedSampledAnimationSpeedContour : public AnimationSpeedContour
{
public:
    BSSpeedSampleStateData StoredSpeedData;   // 0x58
    SpeedArray OptimalDirectionAndSpeedA;     // 0x88
    bool DataZeroCentered;                    // 0xa0

    SpeedSampledAnimationSpeedContour();
};

// src: PC_PDB_2019 0x1416ef490
SpeedSampledAnimationSpeedContour::SpeedSampledAnimationSpeedContour()
{
    DataZeroCentered = true;
}
}   // namespace f4m_1416ef490

// @f4 0x1416ef4e0
// SpeedSampledAnimationSpeedContour::~SpeedSampledAnimationSpeedContour   animationspeedinformationconcreteclasses.cpp:220
namespace f4m_1416ef4f0 {
// The array base and allocator teardown routines.  src: traced callees
extern "C" void BSTArrayBase_dtor(BSTArrayBase* base);
extern "C" void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* alloc);
// Tears down the array of arrays at +0x58.  src: traced callee
extern "C" void BSTArray_dtor(void* array);
// Runs the base class destructor.  src: traced callee
extern "C" void AnimationSpeedContour_dtor(void* self);

// The derived contour's vtable.  src: RTTI
extern "C" uint8_t DAT_142dc14c8[];

// The base part of the contour, destroyed last; it defers to the engine's base
// destructor.  src: reasoned name
struct AnimationSpeedContourBase {
    uint8_t m_pad00[0x58];

    ~AnimationSpeedContourBase() throw()
    {
        AnimationSpeedContour_dtor(this);
    }
};

// The array of element arrays at +0x58.  src: reasoned name
struct Array58 {
    uint8_t m_data[0x14];

    ~Array58() throw()
    {
        BSTArray_dtor(this);
    }
};

// The flat array at +0x88: the heap allocator followed by the element count.
// src: reasoned name (layout from the teardown code)
struct Array88 {
    BSTArrayHeapAllocator alloc;  // +0x00
    BSTArrayBase base;            // +0x10

    ~Array88() throw()
    {
        if (alloc.data) {
            alloc.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&alloc);
    }
};

// The contour object; the base part is the first member so its address is the
// object address.  src: reasoned name
class SpeedSampledAnimationSpeedContour {
public:
    ~SpeedSampledAnimationSpeedContour();

    AnimationSpeedContourBase m_base;  // +0x00
    Array58 m_array58;                 // +0x58
    uint8_t m_pad6c[0x1c];
    Array88 m_array88;                 // +0x88
};

// Installs the derived vtable and releases the members in reverse order.
// src: reasoned name
SpeedSampledAnimationSpeedContour::~SpeedSampledAnimationSpeedContour()
{
    *(void**)this = DAT_142dc14c8;
}
}   // namespace f4m_1416ef4f0

// @f4 0x1416efc10
// SpeedSampledAnimationSpeedContour::GetContourTypeImpl   animationspeedinformationconcreteclasses.cpp:346
namespace f4m_1416efc20 {
extern char SpeedSampledAnimationSpeedContourNameSC_f;

class BGSProcedureRangeExecState
{
public:
    const void* SpeedSampledAnimationSpeedContour_GetContourTypeImpl() const;
};

const void* BGSProcedureRangeExecState::SpeedSampledAnimationSpeedContour_GetContourTypeImpl() const
{
    return &SpeedSampledAnimationSpeedContourNameSC_f;
}
}   // namespace f4m_1416efc20

// @f4 0x1416efc20
// SpeedSampledAnimationSpeedContour::LoadBinaryImpl   animationspeedinformationconcreteclasses.cpp:353
namespace f4m_1416efc30 {
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    uint64_t m_uiAbsoluteCurrentPos;
};

class Stream_1416efc30
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual uint64_t Read(void* buffer, uint32_t size);
    uint64_t m_uiAbsoluteCurrentPos;
};

struct SpeedTuple_1416efc30
{
    float first;
    float second;
};

struct SpeedArray_1416efc30
{
    SpeedTuple_1416efc30* data;
    uint64_t unk08;
    uint64_t unk10;
};

struct SpeedSampleData_1416efc30
{
    uint8_t data[0x30];
};

class AnimationSpeedContour
{
public:
    uint8_t base[0x50];
};

class SpeedSampledAnimationSpeedContour : public AnimationSpeedContour
{
public:
    SpeedSampleData_1416efc30 StoredSpeedData;
    SpeedArray_1416efc30 OptimalDirectionAndSpeedA;
    bool DataZeroCentered;
    virtual void LoadBinaryImpl(NiBinaryStream& arStream, unsigned int auiStreamVersionC);
};

extern "C" void BSSpeedSampleStateData_LoadBinary(SpeedSampleData_1416efc30* state);
extern "C" void BSTArray_SetSize(SpeedArray_1416efc30* array, uint32_t count);

static inline uint64_t ReadBytes(Stream_1416efc30* stream, void* buffer, uint32_t size)
{
    uint64_t result = stream->Read(buffer, size);
    stream->m_uiAbsoluteCurrentPos += result;
    return result;
}

// src: PC_PDB_2019 0x1416efc30
void SpeedSampledAnimationSpeedContour::LoadBinaryImpl(NiBinaryStream& arStream, unsigned int auiStreamVersionC)
{
    Stream_1416efc30* stream = (Stream_1416efc30*)&arStream;

    BSSpeedSampleStateData_LoadBinary(&StoredSpeedData);

    if (auiStreamVersionC >= 3)
    {
        uint32_t uinumOptimalArray = 0;
        ReadBytes(stream, &uinumOptimalArray, 4);
        BSTArray_SetSize(&OptimalDirectionAndSpeedA, uinumOptimalArray);
        for (uint32_t index = 0; index < uinumOptimalArray; index++)
        {
            ReadBytes(stream, &OptimalDirectionAndSpeedA.data[index].first, 4);
            Stream_1416efc30* stream2 = stream;
            uint64_t result = stream2->Read(&OptimalDirectionAndSpeedA.data[index].second, 4);
            stream2->m_uiAbsoluteCurrentPos += result;
        }
    }

    if (auiStreamVersionC >= 6)
    {
        ReadBytes(stream, &DataZeroCentered, 1);
    }
}
}   // namespace f4m_1416efc30

// @f4 0x1416efd20
// CollectionAnimationSpeedContour::CollectionAnimationSpeedContour   animationspeedinformationconcreteclasses.cpp:404
namespace f4m_1416efd30 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_1416efd30 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_1416efd30() throw() {}
};

class AnimationSpeedContour_FUN_1416eb510
{
public:
    AnimationSpeedContour_FUN_1416eb510() throw();
    virtual void Dummy0();

    char pad08[0x58 - 8];
};

// src: RTTI (class name)
class CollectionAnimationSpeedContour : public AnimationSpeedContour_FUN_1416eb510
{
public:
    CollectionAnimationSpeedContour() throw();

    virtual void Dummy0();

    BSTArray_1416efd30<void*> contours;     // 0x58
    char flag;                      // 0x70
};

CollectionAnimationSpeedContour::CollectionAnimationSpeedContour() throw()
    : flag(0)
{
}
}   // namespace f4m_1416efd30

// @f4 0x1416efd70
// CollectionAnimationSpeedContour::~CollectionAnimationSpeedContour   animationspeedinformationconcreteclasses.cpp:408
namespace f4m_1416efd80 {
struct Member58
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x50];
	Member58 k58;
};
extern void* DAT_142dc1500[];
void BSTArray_dtor_2(void* apThis);
void AnimationSpeedContour_dtor(Object* apThis);

void CollectionAnimationSpeedContour_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142dc1500;
	BSTArray_dtor_2(&apThis->k58);
	AnimationSpeedContour_dtor(apThis);
}
}   // namespace f4m_1416efd80

// @f4 0x1416efdb0
// CollectionAnimationSpeedContour::GetGraphSpeedForRequestedSpeedAndDirectionImpl   animationspeedinformationconcreteclasses.cpp:446
namespace f4m_1416efdc0 {
struct SpeedContour {
    char base[0x70];
    bool useAlternateContour;
};

extern void* CollectionAnimationSpeedContour_GetGraphSpeedForRequestedSpeedAndDirectionForDirectionCont(SpeedContour*, void*, void*, void*, void*, void*);
extern void* CollectionAnimationSpeedContour_GetGraphSpeedForRequestedSpeedAndDirectionForSpeedContourH(SpeedContour*, void*, void*, void*, void*, void*);

void* CollectionAnimationSpeedContour_GetGraphSpeedForRequestedSpeedAndDirectionImpl(SpeedContour* contour, void* context, void* input,
                    void* output, void* state, void* extraData)
{
    if (contour->useAlternateContour)
        return CollectionAnimationSpeedContour_GetGraphSpeedForRequestedSpeedAndDirectionForDirectionCont(contour, context, input, output, state, extraData);

    return CollectionAnimationSpeedContour_GetGraphSpeedForRequestedSpeedAndDirectionForSpeedContourH(contour, context, input, output, state, extraData);
}
}   // namespace f4m_1416efdc0

// @f4 0x1416efdf0
// CollectionAnimationSpeedContour::GetOptimalSpeedsForDirectionImpl   animationspeedinformationconcreteclasses.cpp:454
namespace f4m_1416efe00 {
// src: reasoned. A child animation-speed contour (vtable slot 2 evaluates it).
class AnimationSpeedContour {
public:
    virtual ~AnimationSpeedContour();
    virtual void Unk01();
    virtual bool Evaluate(float time, void* context);
};

// src: RTTI (.?AVCollectionAnimationSpeedContour@@); fields from this function
class CollectionAnimationSpeedContour {
public:
    virtual ~CollectionAnimationSpeedContour();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    AnimationSpeedContour** contours;  // 58 (array storage)
    void* unk60;
    uint32_t contourCount;             // 68
    uint32_t unk6C;
    bool stopAtFirstSuccess;           // 70
};

// src: RTTI (slot 2 of CollectionAnimationSpeedContour's vtable) and a reasoned name. Evaluates the child contours in
// order (stopping after the first success when asked to) and reports whether any succeeded.
bool Evaluate(CollectionAnimationSpeedContour* collection, float time, void* context)
{
    bool result = false;
    for (uint32_t i = 0; i < collection->contourCount; ++i) {
        if (collection->stopAtFirstSuccess && result) {
            break;
        }
        AnimationSpeedContour* contour = collection->contours[i];
        if (contour) {
            if (contour->Evaluate(time, context) || result) {
                result = true;
            }
        }
    }
    return result;
}
}   // namespace f4m_1416efe00

// @f4 0x1416f02c0
// CollectionAnimationSpeedContour::GetContourTypeImpl   animationspeedinformationconcreteclasses.cpp:525
namespace f4m_1416f02d0 {
extern char CollectionAnimationSpeedContourNameSC_f;

class BGSProcedureRangeExecState
{
public:
    const void* CollectionAnimationSpeedContour_GetContourTypeImpl() const;
};

const void* BGSProcedureRangeExecState::CollectionAnimationSpeedContour_GetContourTypeImpl() const
{
    return &CollectionAnimationSpeedContourNameSC_f;
}
}   // namespace f4m_1416f02d0

// @f4 0x1416f02d0
// CollectionAnimationSpeedContour::LoadBinaryImpl   animationspeedinformationconcreteclasses.cpp:532
namespace f4m_1416f02e0 {
struct SpeedContourStream_1416f02e0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual size_t Read(void* data, uint32_t size);

    size_t position;
};

struct SpeedContourArray_1416f02e0 {
    BSTArrayHeapAllocator storage;
    BSTArrayBase elements;
};

struct CollectionAnimationSpeedContour {
    char unknown[0x58];
    SpeedContourArray_1416f02e0 contours;
    uint8_t option;

    void CollectionAnimationSpeedContour_LoadBinaryImpl(SpeedContourStream_1416f02e0* stream, uint32_t version);
};

void SaveLoadBinaryHelpers_LoadContourArray(SpeedContourStream_1416f02e0* stream, uint32_t version,
                   SpeedContourArray_1416f02e0* contours);

void CollectionAnimationSpeedContour::CollectionAnimationSpeedContour_LoadBinaryImpl(SpeedContourStream_1416f02e0* stream, uint32_t version)
{
    SaveLoadBinaryHelpers_LoadContourArray(stream, version, &contours);
    if (version >= 2) {
        stream->position += stream->Read(&option, sizeof(option));
    }
}
}   // namespace f4m_1416f02e0

// @f4 0x1416f0c80
// BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment,BSTObjectArenaScrapAlloc,16>::Add<BSFixedString const &,float>   bstobjectarena.h:207
namespace f4m_1416f0c90 {
// src: PC_PDB_2019 0x1416f0c90
class BSFixedString {
public:
    void* pData;

    BSFixedString(const BSFixedString& other);
};

struct BSTObjectArenaScrapAlloc {
    void* pHeap;
};

namespace AnimationSpeedInformationTypes {

struct AnimationStateAdjustment {
    BSFixedString name;
    float value;
    bool flagA;
    bool flagB;
};

} // namespace AnimationSpeedInformationTypes

template <class T, class Alloc, unsigned int Capacity>
class BSTObjectArena : public Alloc {
    void* Reserve();

public:
    template <class NameArg, class ValueArg>
    unsigned int Add(NameArg aP0, ValueArg aP1) {
        T* item = static_cast<T*>(Reserve());
        if (item) {
            item->name.BSFixedString::BSFixedString(aP0);
            float* valueSlot = &item->value;
            *valueSlot = aP1;
            item->flagA = true;
            item->flagB = true;
        }
        return Size - 1;
    }

    void* pHead;
    void** ppTail;
    void* pCurr;
    void* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

template unsigned int BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Add<const BSFixedString&, float>(const BSFixedString&, float);
}   // namespace f4m_1416f0c90

// @f4 0x1416f0ce0
// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSTArrayHeapAllocator>::Add<float,AnimationSpeedInformationTypes::RequestedSpeed>   bstarray.inl:641
namespace f4m_1416f0cf0 {
struct RequestedSpeed {
    uint32_t value;
};

struct SpeedEntry {
    float speed;
    RequestedSpeed requested;
};

// The engine array this function appends to. It keeps its allocator first and the element count at +8.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add(ArrayObject* object, float value, RequestedSpeed extra)
{
    uint32_t capacity = object->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&object->allocator);
    uint32_t index = object->base.AddUninitialized(functor, capacity, sizeof(SpeedEntry));
    if (index != 0xFFFFFFFF) {
        RequestedSpeed copy = extra;
        SpeedEntry* slot = static_cast<SpeedEntry*>(object->allocator.data) + index;
        if (slot) {
            slot->speed = value;
            slot->requested = copy;
        }
    }
    return index;
}
}   // namespace f4m_1416f0cf0

// @f4 0x1416f0d50
// AddUnique<AnimationSpeedInformationTypes::RequestedSpeed,BSScrapArrayAllocator>   bstarrayalg.h:351
namespace f4m_1416f0d60 {
// src: PC_PDB_2019 0x1416f0d60

class BSScrapArrayAllocator
{
public:
	BSSpinLock lock;	// 0x00
	void* data;			// 0x08
	uint32_t capacity;	// 0x10
	uint32_t pad;		// 0x14
};

namespace AnimationSpeedInformationTypes
{
	struct RequestedSpeed
	{
		float fRequestedSpeed;	// 0x00
	};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
};

template <class T1, class T2>
struct ArrayEqualFunctor
{
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arValue);

template <class T, class Functor, class Allocator, class Value>
unsigned int Find(const BSTArray<T, Allocator>& arArray, const T& arValue, unsigned int uiStartIndex, const Functor& arFunctor);

template <>
unsigned int AddUnique<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>(
	BSTArray<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>& arArray,
	const AnimationSpeedInformationTypes::RequestedSpeed& arValue)
{
	ArrayEqualFunctor<AnimationSpeedInformationTypes::RequestedSpeed, AnimationSpeedInformationTypes::RequestedSpeed> equalFunctor;
	unsigned int index = Find<AnimationSpeedInformationTypes::RequestedSpeed,
		ArrayEqualFunctor<AnimationSpeedInformationTypes::RequestedSpeed, AnimationSpeedInformationTypes::RequestedSpeed>,
		BSScrapArrayAllocator,
		AnimationSpeedInformationTypes::RequestedSpeed>(arArray, arValue, 0, equalFunctor);
	if (index == static_cast<unsigned int>(-1))
	{
		BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&arArray);
		index = arArray.AddUninitialized(functor, arArray.capacity, 4);
		if (index != static_cast<unsigned int>(-1))
		{
			AnimationSpeedInformationTypes::RequestedSpeed* item =
				&reinterpret_cast<AnimationSpeedInformationTypes::RequestedSpeed*>(arArray.data)[index];
			if (item)
			{
				item->fRequestedSpeed = arValue.fRequestedSpeed;
			}
		}
	}
	return index;
}
}   // namespace f4m_1416f0d60

// @f4 0x1416f0ec0
// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSTArrayHeapAllocator>::ConstructItems<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed> const &>   bstarray.inl:1352
namespace f4m_1416f0ed0 {
namespace AnimationSpeedInformationTypes {
struct RequestedSpeed {
    float speed;
};
}

template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;
    BSTTuple(const BSTTuple& rhs) : first(rhs.first), second(rhs.second) {}
};

typedef BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> Entry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x1416f0ed0
void BSTArray<Entry, BSTArrayHeapAllocator>::ConstructItems<const Entry&>(
    unsigned aiStartIndex, unsigned aiCount, const Entry& aP0)
{
    Entry* next = static_cast<Entry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Entry(aP0);
}
}   // namespace f4m_1416f0ed0

// @f4 0x1416f0fe0
// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSTArrayHeapAllocator>::CopyTo<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_1416f0ff0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1416f0ff0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Unknown1416f0ff0Array;

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown1416f0ff0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
void BSTArray_SetSize_2(Unknown1416f0ff0Array* array, uint32_t count);

// A pair of 32-bit values.
struct Unknown1416f0ff0Item {
    Unknown1416f0ff0Item(const Unknown1416f0ff0Item& other) : first(other.first), second(other.second) {}
    Unknown1416f0ff0Item& operator=(const Unknown1416f0ff0Item& other)
    {
        if (&other != this) {
            first = other.first;
            second = other.second;
        }
        return *this;
    }

    uint32_t first;
    uint32_t second;
};

// A position in an array.
template <class T>
class Unknown1416f0ff0Iterator {
public:
    explicit Unknown1416f0ff0Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown1416f0ff0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown1416f0ff0Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pairs on the heap allocator.
class Unknown1416f0ff0Array {
public:
    typedef Unknown1416f0ff0Item Item;

    Item* Data() const { return static_cast<Item*>(allocator.data); }

    Unknown1416f0ff0Iterator<Item> begin() const
    {
        Item* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown1416f0ff0Iterator<Item>(first);
    }
    Unknown1416f0ff0Iterator<Item> end() const
    {
        Item* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown1416f0ff0Iterator<Item>(last);
    }

    void Push(const Item& item)
    {
        Unknown1416f0ff0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) Item(item);
        }
    }

    bool CopyTo(Unknown1416f0ff0Array& other) const;

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies this array into the other one, growing the other one when it is shorter.
bool Unknown1416f0ff0Array::CopyTo(Unknown1416f0ff0Array& other) const
{
    if (other.base.size >= base.size) {
        uint32_t i = 0;
        for (auto& item : *this) {
            other.Data()[i++] = item;
        }
        BSTArray_SetSize_2(&other, base.size);
        return true;
    }
    if (other.allocator.capacity < base.size) {
        Unknown1416f0ff0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &other.allocator;
        if (!BSTArrayBase_SetAllocSize(&other.base, functor, other.allocator.capacity, base.size, 8)) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = other.base.size;
    for (auto& item : *this) {
        if (i < count) {
            other.Data()[i++] = item;
        } else {
            other.Push(item);
        }
    }
    return true;
}
}   // namespace f4m_1416f0ff0

// @f4 0x1416f1180
// Find<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,bool __cdecl(BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed> const &,BSTTuple<float,AnimationSpeedInformationTypes::R   bstarrayalg.h:197
namespace f4m_1416f1190 {
// A BSTArray of 8-byte items (heap block, then the count).
struct BSTPointerArray : BSTArrayHeapAllocator, BSTArrayBase {
};

typedef bool (*BSTArrayItemCompare)(void* const& item, const void* key);

// Returns the index of the first item from startIndex on that the compare function matches against key, or -1.
// src: reasoned name (linear search with a caller-supplied compare function)
uint32_t BSTPointerArray_FindWith(BSTPointerArray* array, const void* key, uint32_t startIndex, BSTArrayItemCompare compare)
{
    uint32_t count = array->size;
    uint32_t found = 0xFFFFFFFF;
    for (uint32_t i = startIndex; i < count && found == 0xFFFFFFFF; ++i) {
        if (compare(((void**)array->data)[i], key)) {
            found = i;
        }
    }
    return found;
}
}   // namespace f4m_1416f1190

// @f4 0x1416f1350
// FindFirstGreaterEqualSorted<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,TupleUtils::FirstObjectSortingFunctor<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSTArrayHeapAlloc   bstarrayalg.inl:210
namespace f4m_1416f1360 {
// src: PC_PDB_2019 (BSTTuple<First, Second>)
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

namespace TupleUtils {
// Orders tuples by their first member.  src: PC_PDB_2019 (TupleUtils::FirstObjectSortingFunctor)
template <class First, class Second>
struct FirstObjectSortingFunctor {
    bool operator()(const BSTTuple<First, Second>& arLeft, const BSTTuple<First, Second>& arRight) const
    {
        return arRight.first > arLeft.first;
    }
};
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iFound = -1;
    int iLow = 0;
    if (arArray.size == 0) {
        iFound = iLow;
    } else {
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && iFound == -1) {
            const unsigned int iMid = ((iHigh - iLow) >> 1) + iLow;
            if (!arFunctor(arArray[iMid], arValue)) {
                if (arFunctor(arValue, arArray[iMid])) {
                    iHigh = iMid - 1;
                } else {
                    iFound = iMid;
                    arbFoundExact = true;
                }
            } else {
                iLow = iMid + 1;
            }
        }
        if (iFound == -1) {
            iFound = iLow;
        }
    }
    return iFound;
}

namespace AnimationSpeedInformationTypes {
// src: PC_PDB_2019 (AnimationSpeedInformationTypes::RequestedSpeed; contents not used here)
struct RequestedSpeed { float fSpeed; };
}

typedef BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> SpeedTuple;

// src: PC_PDB_2019 0x1416f1360
template unsigned int FindFirstGreaterEqualSorted<SpeedTuple, TupleUtils::FirstObjectSortingFunctor<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator, SpeedTuple>(
    const BSTArray<SpeedTuple, BSTArrayHeapAllocator>& arArray, const SpeedTuple& arValue,
    const TupleUtils::FirstObjectSortingFunctor<float, AnimationSpeedInformationTypes::RequestedSpeed>& arFunctor, bool& arbFoundExact);
}   // namespace f4m_1416f1360

// @f4 0x1416f1470
// FindFirstGreaterEqualSorted<BSSpeedSampleStateData::DirectionSampleData,<lambda_0c7bcf7f909f67bbebedcefc82dc89ad>,BSTArrayHeapAllocator,float>   bstarrayalg.inl:210
namespace f4m_1416f1480 {
namespace BSSpeedSampleStateData
{
    struct DirectionSampleData
    {
        uint8_t cHeaderData[0x18];  // 0x00
        float fValue;               // 0x18
        uint8_t cTailData[0x4];     // 0x1c
    };
}

// Three-way comparison of a direction sample against a float query value.
struct DirectionSampleCompare
{
    int operator()(const BSSpeedSampleStateData::DirectionSampleData& arData, const float& arValue) const
    {
        if (arValue > arData.fValue)
            return 1;
        return (arData.fValue > arValue) ? -1 : 0;
    }
};

// src: PC_PDB_2019 0x1416f1480
unsigned int FindFirstGreaterEqualSorted(
    const BSTArray<BSSpeedSampleStateData::DirectionSampleData, BSTArrayHeapAllocator>& arArray,
    const float& arValue,
    const DirectionSampleCompare& arFunctor,
    bool& arbFoundExact)
{
    arbFoundExact = false;
    int iFound = -1;
    if (!arArray.size)
        return 0;
    int iLow = 0;
    int iHigh = arArray.size - 1;
    while (iLow <= iHigh)
    {
        if (iFound != -1)
            return iFound;
        int iMid = iLow + ((iHigh - iLow) >> 1);
        int iCompare = arFunctor(
            static_cast<const BSSpeedSampleStateData::DirectionSampleData*>(arArray.data)[static_cast<unsigned int>(iMid)],
            arValue);
        if (iCompare > 0)
            iLow = iMid + 1;
        else if (iCompare < 0)
            iHigh = iMid - 1;
        else
        {
            iFound = iMid;
            arbFoundExact = true;
        }
    }
    if (iFound != -1)
        return iFound;
    return iLow;
}
}   // namespace f4m_1416f1480

// @f4 0x1416f1510
// FindFirstGreaterEqualSorted<NiPoint2,<lambda_d2279a38ce36c7629ee7d20c01c60c82>,BSTArrayHeapAllocator,AnimationSpeedInformationTypes::RequestedSpeed>   bstarrayalg.inl:262
namespace f4m_1416f1520 {
struct NiPoint2 { float x; float y; };

namespace AnimationSpeedInformationTypes {
struct RequestedSpeed { float fRequestedSpeed; };
}

struct SpeedCompare {
    int operator()(const NiPoint2& e, const AnimationSpeedInformationTypes::RequestedSpeed& v) const
    {
        if (v.fRequestedSpeed > e.y) return 1;
        return v.fRequestedSpeed < e.y ? -1 : 0;
    }
};

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t i) const { return ((const T*)data)[i]; }
};

// src: PC_PDB_2019 0x1416f1520
unsigned int FindFirstGreaterEqualSorted_f(const BSTArray<NiPoint2>& arArray, const AnimationSpeedInformationTypes::RequestedSpeed& arValue, const SpeedCompare& arFunctor)
{
    int iFound = -1;
    if (!arArray.GetSize())
        return 0;
    int iLow = 0;
    int iHigh = arArray.GetSize() - 1;
    while (iLow <= iHigh) {
        if (iFound != -1) return iFound;
        int iMid = iLow + ((iHigh - iLow) >> 1);
        int iResult = arFunctor(arArray[iMid], arValue);
        if (iResult > 0)
            iLow = iMid + 1;
        else if (iResult < 0)
            iHigh = iMid - 1;
        else
            iFound = iMid;
    }
    if (iFound != -1)
        return iFound;
    return iLow;
}
}   // namespace f4m_1416f1520

// @f4 0x1416f15a0
// FindFirstGreaterEqualSorted<NiPoint2,<lambda_d2279a38ce36c7629ee7d20c01c60c82>,BSTArrayHeapAllocator,AnimationSpeedInformationTypes::RequestedSpeed>   bstarrayalg.inl:210
namespace f4m_1416f15b0 {
struct NiPoint2 {
    float x;
    float y;
};

struct RequestedSpeed {
    float f;
};

class DirectionalSpeedSorter {
public:
    int operator()(const RequestedSpeed& aSpeed, const NiPoint2& aPoint) const {
        return aSpeed.f > aPoint.y ? 1 : (aPoint.y > aSpeed.f ? -1 : 0);
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const {
        return static_cast<const T*>(data)[auiIndex];
    }
};

unsigned int FindFirstGreaterEqualSorted_2(const BSTArray<NiPoint2, BSTArrayHeapAllocator>& arArray,
                           const RequestedSpeed& arValue,
                           const DirectionalSpeedSorter& arFunctor,
                           bool& arbFoundExact)
{
    arbFoundExact = false;
    unsigned int uiFound = 0xffffffff;
    if (arArray.size == 0) {
        return 0;
    }
    int iLow = 0;
    int iHigh = (int)arArray.size - 1;
    while (iLow <= iHigh && uiFound == 0xffffffff) {
        int iMid = iLow + ((iHigh - iLow) >> 1);
        int iCmp = arFunctor(arValue, arArray[(uint32_t)iMid]);
        if (iCmp > 0) {
            iLow = iMid + 1;
        } else if (iCmp < 0) {
            iHigh = iMid - 1;
        } else {
            uiFound = (unsigned int)iMid;
            arbFoundExact = true;
        }
    }
    if (uiFound != 0xffffffff) {
        return uiFound;
    }
    return (unsigned int)iLow;
}
}   // namespace f4m_1416f15b0

// @f4 0x1416f1650
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<AnimationSpeedContour> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBas   bstscattertable.h:438
namespace f4m_1416f1660 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntryf1660
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntryf1660* m_next;     // 10

	ScatterEntryf1660(const BSFixedString& a_key, void* const& a_value, ScatterEntryf1660* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry(ScatterEntryf1660* a_entry, ScatterEntryf1660* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTablef1660
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntryf1660* m_eolPtr;   // 10

	ScatterEntryf1660* BSTScatterTableKernel_GetNewEntry(ScatterEntryf1660* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntryf1660* Find(ScatterEntryf1660* a_start, const BSFixedString& a_key) const
	{
		ScatterEntryf1660* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt(ScatterEntryf1660* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
// src: PC_PDB_2019 0x1416f1660
bool ScatterTablef1660::BSTScatterTableKernel_SetAt(ScatterEntryf1660* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntryf1660* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntryf1660(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntryf1660* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntryf1660* freeEntry = BSTScatterTableKernel_GetNewEntry(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntryf1660* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntryf1660* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntryf1660), entry, sizeof(ScatterEntryf1660));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1416f1660

// @f4 0x1416f17c0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<AnimationSpeedContour> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<   bstscattertable.h:1058
namespace f4m_1416f17d0 {
extern "C" {
void BSCRC32_GenerateCRC(unsigned int* outSlot, void*, unsigned int);
unsigned char BSTScatterTableKernel_SetAt(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void BSTScatterTableBase_Rehash(void* self);
}

struct EntryOwner_1416f17d0
{
    char pad_0[0x318];
    void* entryList_318;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke_1416f17d0(EntryOwner_1416f17d0* self, void** item, void* arg3, void* arg4)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    BSCRC32_GenerateCRC(&slot, *item, 0);
    index = slot;
    result = BSTScatterTableKernel_SetAt(self, self->entryList_318, index, item, arg3, arg4);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash(self);
        result = BSTScatterTableKernel_SetAt(self, self->entryList_318, index, item, arg3, arg4);
    }
    return result;
}
}   // namespace f4m_1416f17d0

// @f4 0x1416f1860
// SortedInsert<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,TupleUtils::FirstObjectSortingFunctor<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSTArrayHeapAllocator>   bstarrayalg.inl:336
namespace f4m_1416f1870 {
class SortedPointerArray;
class ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry*, const ArrayEntry*);

extern int32_t FindFirstGreaterEqualSorted_3(const SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare);
extern void BSTArray_Insert(SortedPointerArray* entries, uint32_t index, ArrayEntry* const& entry);

int32_t SortedInsert_f(SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare)
{
    const int32_t index = FindFirstGreaterEqualSorted_3(entries, entry, compare);
    if (index != -1)
        BSTArray_Insert(entries, index, entry);
    return index;
}
}   // namespace f4m_1416f1870

// @f4 0x1416f18a0
// AutoRegisterCreator<CollectionAnimationSpeedContour,BSTCreateFactoryManager<BSFixedString,AnimationSpeedContour,32> >::AutoRegisterCreator<CollectionAnimationSpeedContour,BSTCreateFactoryManager<BSFix   bstcreatefactory.h:124
namespace f4m_1416f18b0 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142dc16d8[];
extern const void* const DAT_142dc16f8[];

struct FixedString1416f18b0 {
    const char* data;
};

struct FactoryManager1416f18b0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager1416f18b0* BSTSingletonImplicit_QInstance();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl(void* factories, const FixedString1416f18b0& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator1416f18b0 {
    const void* const* vftable;

    AutoRegisterCreator1416f18b0* AutoRegisterCreator_ctor(const FixedString1416f18b0& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator1416f18b0* AutoRegisterCreator1416f18b0::AutoRegisterCreator_ctor(const FixedString1416f18b0& name)
{
    vftable = DAT_142dc16d8;
    void* self = this;
    BSTScatterTableBase_SetAtImpl(BSTSingletonImplicit_QInstance()->factories, name, self);
    vftable = DAT_142dc16f8;
    return this;
}
}   // namespace f4m_1416f18b0

// @f4 0x1416f18f0
// AutoRegisterCreator<IndividualClipAnimationSpeedContour,BSTCreateFactoryManager<BSFixedString,AnimationSpeedContour,32> >::AutoRegisterCreator<IndividualClipAnimationSpeedContour,BSTCreateFactoryManag   bstcreatefactory.h:124
namespace f4m_1416f1900 {
class AnimationSpeedContour;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class IndividualClipAnimationSpeedContour;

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
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<AnimationSpeedContour>*& creator);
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
class AutoRegisterFactory<BSTDerivedCreator<IndividualClipAnimationSpeedContour, AnimationSpeedContour >, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > > : public BSTDerivedCreator<IndividualClipAnimationSpeedContour, AnimationSpeedContour > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<AnimationSpeedContour>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<IndividualClipAnimationSpeedContour, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > > : public AutoRegisterFactory<BSTDerivedCreator<IndividualClipAnimationSpeedContour, AnimationSpeedContour >, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<IndividualClipAnimationSpeedContour, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<IndividualClipAnimationSpeedContour, AnimationSpeedContour >, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > >(key)
{
}
}   // namespace f4m_1416f1900

// @f4 0x1416f1940
// AutoRegisterCreator<SpeedSampledAnimationSpeedContour,BSTCreateFactoryManager<BSFixedString,AnimationSpeedContour,32> >::AutoRegisterCreator<SpeedSampledAnimationSpeedContour,BSTCreateFactoryManager<B   bstcreatefactory.h:124
namespace f4m_1416f1950 {
class AnimationSpeedContour;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class SpeedSampledAnimationSpeedContour;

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
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<AnimationSpeedContour>*& creator);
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
class AutoRegisterFactory<BSTDerivedCreator<SpeedSampledAnimationSpeedContour, AnimationSpeedContour >, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > > : public BSTDerivedCreator<SpeedSampledAnimationSpeedContour, AnimationSpeedContour > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<AnimationSpeedContour>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<SpeedSampledAnimationSpeedContour, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > > : public AutoRegisterFactory<BSTDerivedCreator<SpeedSampledAnimationSpeedContour, AnimationSpeedContour >, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<SpeedSampledAnimationSpeedContour, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<SpeedSampledAnimationSpeedContour, AnimationSpeedContour >, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > >(key)
{
}
}   // namespace f4m_1416f1950

// @f4 0x1416f1990
// AutoRegisterFactory<BSTDerivedCreator<CollectionAnimationSpeedContour,AnimationSpeedContour>,BSTCreateFactoryManager<BSFixedString,AnimationSpeedContour,32> >::AutoRegisterFactory<BSTDerivedCreator<Co   bstfactory.h:205
namespace f4m_1416f19a0 {
class AnimationSpeedContour;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CollectionAnimationSpeedContour;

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
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<AnimationSpeedContour>*& creator);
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
AutoRegisterFactory<BSTDerivedCreator<CollectionAnimationSpeedContour, AnimationSpeedContour >, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<AnimationSpeedContour>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1416f19a0

// @f4 0x1416f19e0
// AutoRegisterFactory<BSTDerivedCreator<IndividualClipAnimationSpeedContour,AnimationSpeedContour>,BSTCreateFactoryManager<BSFixedString,AnimationSpeedContour,32> >::AutoRegisterFactory<BSTDerivedCreato   bstfactory.h:205
namespace f4m_1416f19f0 {
class AnimationSpeedContour;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class IndividualClipAnimationSpeedContour;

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
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<AnimationSpeedContour>*& creator);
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
AutoRegisterFactory<BSTDerivedCreator<IndividualClipAnimationSpeedContour, AnimationSpeedContour >, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<AnimationSpeedContour>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1416f19f0

// @f4 0x1416f1a30
// AutoRegisterFactory<BSTDerivedCreator<SpeedSampledAnimationSpeedContour,AnimationSpeedContour>,BSTCreateFactoryManager<BSFixedString,AnimationSpeedContour,32> >::AutoRegisterFactory<BSTDerivedCreator<   bstfactory.h:205
namespace f4m_1416f1a40 {
struct FixedString;
struct FactoryRegistry;
struct AnimationContourRegistration;

extern const void* const DAT_142dc1678[];

struct FactoryManager
{
    const void* dispatch;
    FactoryRegistry& Registry()
    {
        return *reinterpret_cast<FactoryRegistry*>(this + 1);
    }
};

FactoryManager* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(FactoryRegistry& registry, const FixedString& name,
                   AnimationContourRegistration* const& creator);

struct AnimationContourRegistration
{
    const void* dispatch;

    AnimationContourRegistration* AutoRegisterFactory_ctor(const FixedString& name);
};

AnimationContourRegistration* AnimationContourRegistration::AutoRegisterFactory_ctor(const FixedString& name)
{
    dispatch = DAT_142dc1678;
    AnimationContourRegistration* creator = this;
    BSTScatterTableBase_SetAtImpl(BSTSingletonImplicit_QInstance()->Registry(), name, creator);
    return this;
}
}   // namespace f4m_1416f1a40

// @f4 0x1416f1a80
// BSTArray<BSTTuple<float,float>,BSTArrayHeapAllocator>::BSTArray<BSTTuple<float,float>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1416f1a90 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_1416f1a90

// @f4 0x1416f1aa0
// BSTArray<BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAl   bstarray.inl:43
namespace f4m_1416f1ab0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1416f1ab0

// @f4 0x1416f1b20
// BSTScatterTableDefaultKVStorage<BSFixedString,IBSTCreator<AnimationSpeedContour> const *>::BSTScatterTableDefaultKVStorage<BSFixedString,IBSTCreator<AnimationSpeedContour> const *>   bstscattertable.h:1611
namespace f4m_1416f1b30 {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_2(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1416f1b30

// @f4 0x1416f1b50
// BSTScatterTableEntry<BSFixedString,IBSTCreator<AnimationSpeedContour> const *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,IBSTCreator<AnimationSpeedContour> const *,BSTScatter   bstscattertable.h:70
namespace f4m_1416f1b60 {
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};

struct BSTScatterTableEntry_ctor
{
	BSFixedString kName;
	void* pB;
	void* pA;
	BSTScatterTableEntry_ctor(void* apA, const BSFixedString& aName, void* const& apB);
};

BSTScatterTableEntry_ctor::BSTScatterTableEntry_ctor(void* apA, const BSFixedString& aName, void* const& apB) :
	kName(aName),
	pB(apB),
	pA(apA)
{
}
}   // namespace f4m_1416f1b60

// @f4 0x1416f1ba0
// BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>::BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>   bsttuple.h:29
namespace f4m_1416f1bb0 {
// A member object whose layout is not known yet.
struct Member_1416f1bb0
{
    uint8_t unk00;
};

void AnimationSpeedInformationTypes_RequestedSpeed_ctor(Member_1416f1bb0* member); // constructor

struct Object_1416f1bb0
{
    Object_1416f1bb0* BSTTuple_ctor();

    uint32_t unk00;
    Member_1416f1bb0 member; // 0x04
};

// Constructor: builds the member at 0x04.
Object_1416f1bb0* Object_1416f1bb0::BSTTuple_ctor()
{
    AnimationSpeedInformationTypes_RequestedSpeed_ctor(&member);
    return this;
}
}   // namespace f4m_1416f1bb0

// @f4 0x1416f1bd0
// AnimationSpeedInformationTypes::AnimationStateAdjustment::AnimationStateAdjustment   animationspeedinformation.h:108
namespace f4m_1416f1be0 {
// The engine's interned string; its copy constructor lives in the shared
// symbol map.  src: reasoned name (shared symbol map)
class BSFixedString
{
public:
    void* data;  // 0x00

    __declspec(nothrow) BSFixedString(const BSFixedString& aOther);
};

// The initialised record.  src: reasoned name
struct Self : BSFixedString
{
    float m_f8;            // 0x08
    unsigned char m_b0c;   // 0x0c
    unsigned char m_b0d;   // 0x0d

    Self(const BSFixedString& aName, float aValue);
};

// Initialises the record from the name and value.
// src: reasoned name
Self::Self(const BSFixedString& aName, float aValue)
    : BSFixedString(aName)
{
    m_f8 = aValue;
    unsigned char* p = &m_b0c;
    p[0] = 1;
    p[1] = 1;
}
}   // namespace f4m_1416f1be0

// @f4 0x1416f1c70
// BSTArray<BSTTuple<float,float>,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<float,float>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1416f1c80 {
struct BSTTupleFloatFloat;  // BSTTuple<float,float>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<float,float>, BSTArrayHeapAllocator>
struct BSTTupleFloatFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleFloatFloatArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1416f1c80

// @f4 0x1416f1cb0
// BSTArray<BSSpeedSampleStateData::DirectionSampleData,BSTArrayHeapAllocator>::~BSTArray<BSSpeedSampleStateData::DirectionSampleData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1416f1cc0 {
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class Inner_1416f1cc0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~Inner_1416f1cc0() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }

    uint64_t unknown18;
};

class Outer_FUN_1416f1cc0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~Outer_FUN_1416f1cc0() throw();
};

Outer_FUN_1416f1cc0::~Outer_FUN_1416f1cc0() throw()
{
    Inner_1416f1cc0* items = (Inner_1416f1cc0*)data;
    if (items)
    {
        uint32_t count = size;
        if (count)
        {
            uint64_t n = count;
            do
            {
                items->~Inner_1416f1cc0();
                ++items;
                --n;
            } while (n != 0);
        }
        Deallocate();
        size = 0;
    }
}
}   // namespace f4m_1416f1cc0

// @f4 0x1416f1d40
// BSTArray<BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapA   bstarray.inl:155
namespace f4m_1416f1d50 {
struct RefCountedObject
{
    virtual ~RefCountedObject();

    long refCount;
};

struct ObjectPointer
{
    RefCountedObject* object;

    ~ObjectPointer()
    {
        RefCountedObject* value = object;
        if (value && _InterlockedDecrement(&value->refCount) == 0)
        {
            delete value;
        }
    }
};

struct ObjectArray
{
    ObjectPointer* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;
};

void BSTArrayHeapAllocator_Deallocate(ObjectArray* array);
void BSTArrayHeapAllocator_dtor(ObjectArray* array);
void BSTArrayBase_dtor(uint32_t* count);

void BSTArray_dtor_2(ObjectArray* array)
{
    ObjectPointer* entry = array->entries;
    if (entry)
    {
        const uint32_t entryCount = array->count;
        if (entryCount)
            for (size_t remaining = entryCount; remaining; --remaining, ++entry)
                entry->~ObjectPointer();
        BSTArrayHeapAllocator_Deallocate(array);
        array->count = 0;
    }
    BSTArrayBase_dtor(&array->count);
    BSTArrayHeapAllocator_dtor(array);
}
}   // namespace f4m_1416f1d50

// @f4 0x1416f1dc0
// BSTArray<NiPoint2,BSTArrayHeapAllocator>::~BSTArray<NiPoint2,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1416f1dd0 {
struct NiPoint2;  // NiPoint2
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NiPoint2, BSTArrayHeapAllocator>
struct NiPoint2Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiPoint2Array::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1416f1dd0

// @f4 0x1416f1e80
// BSSpeedSampleStateData::DirectionSampleData::~DirectionSampleData
namespace f4m_1416f1e90 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSSpeedSampleStateData_DirectionSampleData_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::BSSpeedSampleStateData_DirectionSampleData_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1416f1e90

// @f4 0x1416f2010
// AutoRegisterCreator<CollectionAnimationSpeedContour,BSTCreateFactoryManager<BSFixedString,AnimationSpeedContour,32> >::`scalar deleting destructor'
namespace f4m_1416f2020 {
// Declarations for the creator base and the heap used by the sized release path.
class AnimationSpeedContour;

template <class T>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};

extern unsigned char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, int flags);

// Scalar deleting destructor: runs the base destructor and releases the block when bit 0 is set.
void* AutoRegisterCreator_scalar_deleting_destructor(IBSTCreator<AnimationSpeedContour>* self, unsigned char freeStorage) {
    self->IBSTCreator<AnimationSpeedContour>::~IBSTCreator();
    if (freeStorage & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1416f2020

// @f4 0x1416f2060
// AutoRegisterCreator<IndividualClipAnimationSpeedContour,BSTCreateFactoryManager<BSFixedString,AnimationSpeedContour,32> >::`scalar deleting destructor'
namespace f4m_1416f2070 {
class AnimationSpeedContour;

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
//   AutoRegisterCreator<IndividualClipAnimationSpeedContour, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<AnimationSpeedContour>* AutoRegisterCreator_IndividualClipAnimationSpeedContour_ScalarDeletingDestructor(IBSTCreator<AnimationSpeedContour>* object, uint32_t flags)
{
    object->IBSTCreator<AnimationSpeedContour>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1416f2070

// @f4 0x1416f20b0
// AutoRegisterCreator<SpeedSampledAnimationSpeedContour,BSTCreateFactoryManager<BSFixedString,AnimationSpeedContour,32> >::`scalar deleting destructor'
namespace f4m_1416f20c0 {
class AnimationSpeedContour;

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
//   AutoRegisterCreator<SpeedSampledAnimationSpeedContour, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<AnimationSpeedContour>* AutoRegisterCreator_SpeedSampledAnimationSpeedContour_ScalarDeletingDestructor(IBSTCreator<AnimationSpeedContour>* creator, uint32_t flags)
{
    creator->IBSTCreator<AnimationSpeedContour>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1416f20c0

// @f4 0x1416f2100
// AutoRegisterFactory<BSTDerivedCreator<CollectionAnimationSpeedContour,AnimationSpeedContour>,BSTCreateFactoryManager<BSFixedString,AnimationSpeedContour,32> >::`scalar deleting destructor'
namespace f4m_1416f2110 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class AnimationSpeedContour;

// src: RTTI (IBSTCreator<AnimationSpeedContour>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<AnimationSpeedContour>::AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1416f2110

// @f4 0x1416f2150
// AutoRegisterFactory<BSTDerivedCreator<IndividualClipAnimationSpeedContour,AnimationSpeedContour>,BSTCreateFactoryManager<BSFixedString,AnimationSpeedContour,32> >::`scalar deleting destructor'
namespace f4m_1416f2160 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class AnimationSpeedContour;

// src: RTTI (IBSTCreator<AnimationSpeedContour>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* IBSTCreator<AnimationSpeedContour>::AutoRegisterFactory_scalar_deleting_destructor_2(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1416f2160

// @f4 0x1416f21a0
// AutoRegisterFactory<BSTDerivedCreator<SpeedSampledAnimationSpeedContour,AnimationSpeedContour>,BSTCreateFactoryManager<BSFixedString,AnimationSpeedContour,32> >::`scalar deleting destructor'
namespace f4m_1416f21b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class AnimationSpeedContour;

// src: RTTI (IBSTCreator<AnimationSpeedContour>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor_3(unsigned int flags);
};

template <>
void* IBSTCreator<AnimationSpeedContour>::AutoRegisterFactory_scalar_deleting_destructor_3(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1416f21b0

// @f4 0x1416f21f0
// BSTDerivedCreator<CollectionAnimationSpeedContour,AnimationSpeedContour>::`scalar deleting destructor'
namespace f4m_1416f2200 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142dc15d8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct IBSTCreatorAnimationSpeedContour {
    void* vtable;
};

// Stores the creator's vtable, then frees the object when the low flag bit is set.
void* BSTDerivedCreator_scalar_deleting_destructor(IBSTCreatorAnimationSpeedContour* object, uint32_t flags)
{
    object->vtable = &DAT_142dc15d8;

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
}   // namespace f4m_1416f2200

// @f4 0x1416f2240
// BSTDerivedCreator<IndividualClipAnimationSpeedContour,AnimationSpeedContour>::`scalar deleting destructor'
namespace f4m_1416f2250 {
class AnimationSpeedContour;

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
//   BSTDerivedCreator<IndividualClipAnimationSpeedContour, AnimationSpeedContour>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<AnimationSpeedContour>* BSTDerivedCreator_IndividualClipAnimationSpeedContour_ScalarDeletingDestructor(IBSTCreator<AnimationSpeedContour>* creator, uint32_t flags)
{
    creator->IBSTCreator<AnimationSpeedContour>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1416f2250

// @f4 0x1416f2290
// BSTDerivedCreator<SpeedSampledAnimationSpeedContour,AnimationSpeedContour>::`scalar deleting destructor'
namespace f4m_1416f22a0 {
class AnimationSpeedContour;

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
//   BSTDerivedCreator<SpeedSampledAnimationSpeedContour, AnimationSpeedContour>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<AnimationSpeedContour>* BSTDerivedCreator_SpeedSampledAnimationSpeedContour_ScalarDeletingDestructor(IBSTCreator<AnimationSpeedContour>* creator, uint32_t flags)
{
    creator->IBSTCreator<AnimationSpeedContour>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1416f22a0

// @f4 0x1416f22e0
// IBSTCreator<AnimationSpeedContour>::`scalar deleting destructor'
namespace f4m_1416f22f0 {
class AnimationSpeedContour;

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

// src: RTTI (IBSTCreator<AnimationSpeedContour> vtable slot 0, the scalar deleting destructor)
IBSTCreator<AnimationSpeedContour>* IBSTCreator_AnimationSpeedContour_ScalarDeletingDestructor(IBSTCreator<AnimationSpeedContour>* creator, uint32_t flags)
{
    creator->IBSTCreator<AnimationSpeedContour>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1416f22f0

// @f4 0x1416f2330
// CollectionAnimationSpeedContour::`scalar deleting destructor'
namespace f4m_1416f2340 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member58
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x50];
	Member58 k58;
};
extern void* DAT_142dc1500[];
void BSTArray_dtor_2(void* apThis);
void AnimationSpeedContour_dtor(Object* apThis);

Object* CollectionAnimationSpeedContour_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142dc1500;
	BSTArray_dtor_2(&apThis->k58);
	AnimationSpeedContour_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1416f2340

// @f4 0x1416f23a0
// BSSpeedSampleStateData::DirectionSampleData::`scalar deleting destructor'
namespace f4m_1416f23b0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSSpeedSampleStateData_DirectionSampleData_scalar_deleting_destructor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1416f23b0

// @f4 0x1416f2420
// IndividualClipAnimationSpeedContour::`scalar deleting destructor'
namespace f4m_1416f2430 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);

class AnimationContourBase_FUN_1416eb590 {
public:
    virtual ~AnimationContourBase_FUN_1416eb590() throw();

private:
    char reserved[0x60];
};

class BSFixedString_FUN_141b41e60 {
public:
    ~BSFixedString_FUN_141b41e60() throw();

private:
    const char* value;
};

// src: RTTI
class IndividualClipAnimationSpeedContour : public AnimationContourBase_FUN_1416eb590 {
public:
    virtual ~IndividualClipAnimationSpeedContour() throw() {}

    static void operator delete(void* memory) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(memory, false);
    }

    void* IndividualClipAnimationSpeedContour_scalar_deleting_destructor(unsigned int flags);

private:
    BSFixedString_FUN_141b41e60 clipName;
};

void* IndividualClipAnimationSpeedContour::IndividualClipAnimationSpeedContour_scalar_deleting_destructor(unsigned int flags) {
    this->IndividualClipAnimationSpeedContour::~IndividualClipAnimationSpeedContour();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
}   // namespace f4m_1416f2430

// @f4 0x1416f2490
// SpeedSampledAnimationSpeedContour::`scalar deleting destructor'
namespace f4m_1416f24a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void SpeedSampledAnimationSpeedContour_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* SpeedSampledAnimationSpeedContour_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    SpeedSampledAnimationSpeedContour_dtor(apArg1, apArg2);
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
}   // namespace f4m_1416f24a0

// @f4 0x1416f24f0
// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1416f2500 {
// BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed {
    BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed(const BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray::Add(const BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed*>(data)[index]) BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed(item);
    }
    return index;
}
}   // namespace f4m_1416f2500

// @f4 0x1416f2560
// BSTArray<AnimationSpeedInformationTypes::RequestedSpeed,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1416f2570 {
// AnimationSpeedInformationTypes::RequestedSpeed
struct AnimationSpeedInformationTypes_RequestedSpeed {
    AnimationSpeedInformationTypes_RequestedSpeed(const AnimationSpeedInformationTypes_RequestedSpeed& other)
    {
        value0 = other.value0;
    }

    uint32_t value0;
};
class ScrapHeap;

// BSTArray<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>
struct AnimationSpeedInformationTypes_RequestedSpeedArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const AnimationSpeedInformationTypes_RequestedSpeed& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t AnimationSpeedInformationTypes_RequestedSpeedArrayScrap::Add(const AnimationSpeedInformationTypes_RequestedSpeed& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(AnimationSpeedInformationTypes_RequestedSpeed));
    if (index != (uint32_t)-1) {
        new (&static_cast<AnimationSpeedInformationTypes_RequestedSpeed*>(data)[index]) AnimationSpeedInformationTypes_RequestedSpeed(item);
    }
    return index;
}
}   // namespace f4m_1416f2570

// @f4 0x1416f25c0
// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1416f25d0 {
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed;  // BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>

// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>) */);
}
}   // namespace f4m_1416f25d0

// @f4 0x1416f2600
// BSTArray<AnimationSpeedInformationTypes::RequestedSpeed,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1416f2610 {
struct AnimationSpeedInformationTypes_RequestedSpeed;  // AnimationSpeedInformationTypes::RequestedSpeed
class ScrapHeap;

// BSTArray<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>
struct AnimationSpeedInformationTypes_RequestedSpeedArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t AnimationSpeedInformationTypes_RequestedSpeedArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(AnimationSpeedInformationTypes::RequestedSpeed) */);
}
}   // namespace f4m_1416f2610

// @f4 0x1416f2650
// BSTArray<BSTTuple<float,float>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1416f2660 {
struct BSTTupleFloatFloat;  // BSTTuple<float,float>

// BSTArray<BSTTuple<float,float>, BSTArrayHeapAllocator>
struct BSTTupleFloatFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleFloatFloatArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1416f2660

// @f4 0x1416f2680
// BSTArray<BSSpeedSampleStateData::DirectionSampleData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1416f2690 {
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_Clear(int64_t *argument1,char argument2)

{
  int64_t *value1;
  uint64_t value2;
  
  value1 = (int64_t *)*argument1;
  if (value1 != (int64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        if (*value1 != 0) {
          BSTArrayHeapAllocator_Deallocate((uint64_t)(value1));
          *(uint32_t *)(value1 + 2) = 0;
        }
        BSTArrayBase_dtor((uint64_t)(value1 + 2));
        BSTArrayHeapAllocator_dtor((uint64_t)(value1));
        value1 = value1 + 4;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_1416f2690

// @f4 0x1416f2710
// BSTArray<NiPoint2,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1416f2720 {
struct NiPoint2;  // NiPoint2

// BSTArray<NiPoint2, BSTArrayHeapAllocator>
struct NiPoint2Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiPoint2Array::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1416f2720

// @f4 0x1416f2750
// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1416f2760 {
void AnimationSpeedInformationTypes_RequestedSpeed_ctor(void* item);

struct Owner_1416f2760
{
    uint64_t* items;
};

void BSTArray_ConstructDefaultItems(Owner_1416f2760* owner, uint32_t start, uint32_t count)
{
    uint8_t* item = (uint8_t*)&owner->items[start];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (item != 0)
            AnimationSpeedInformationTypes_RequestedSpeed_ctor(item + 4);
        item += 8;
    }
}
}   // namespace f4m_1416f2760

// @f4 0x1416f27a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<AnimationSpeedContour> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBas   bstscattertable.h:209
namespace f4m_1416f27b0 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedString_ctor_2(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor_2(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_1416f27b0

// @f4 0x1416f27f0
// BSTDerivedCreator<CollectionAnimationSpeedContour,AnimationSpeedContour>::Create   bstcreatefactory.h:110
namespace f4m_1416f2800 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_1416f2800 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_1416f2800() throw() {}
};

class AnimationSpeedContour;

class AnimationSpeedContour_FUN_1416eb510
{
public:
    AnimationSpeedContour_FUN_1416eb510() throw();
    virtual void Dummy0();

    char pad08[0x58 - 8];
};

// src: RTTI (class name)
class CollectionAnimationSpeedContour : public AnimationSpeedContour_FUN_1416eb510
{
public:
    CollectionAnimationSpeedContour() throw() : flag(0) {}

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }

    virtual void Dummy0();

    BSTArray_1416f2800<void*> contours;     // 0x58
    char flag;                      // 0x70
};

template <class Derived, class Base>
struct BSTDerivedCreator
{
    virtual void Dummy0();
    Base* BSTDerivedCreator_Create();
};

template <>
AnimationSpeedContour* BSTDerivedCreator<CollectionAnimationSpeedContour, AnimationSpeedContour>::BSTDerivedCreator_Create()
{
    return (AnimationSpeedContour*)new CollectionAnimationSpeedContour();
}
}   // namespace f4m_1416f2800

// @f4 0x1416f2880
// BSTDerivedCreator<IndividualClipAnimationSpeedContour,AnimationSpeedContour>::Create   bstcreatefactory.h:110
namespace f4m_1416f2890 {
// vtable of IndividualClipAnimationSpeedContour (src: RTTI)
extern const void* const DAT_142dc1490[];

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern float NiPoint3_ZERO[3];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_Allocate(void* pool, size_t size, uint32_t alignment, bool aligned);
void AnimationSpeedContour_ctor(void* contour);
void BSFixedString_ctor(void* member);

struct IndividualClipAnimationSpeedContour {
    const void* const* vtable;
    uint8_t baseData[0x50];
    float offset[3];
    uint32_t unknown64;
    uint8_t member68[8];
    uint32_t unknown70;
};

// src: RTTI (BSTDerivedCreator<IndividualClipAnimationSpeedContour, AnimationSpeedContour>: creates one contour)
IndividualClipAnimationSpeedContour* CreateIndividualClipAnimationSpeedContour()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    IndividualClipAnimationSpeedContour* contour = static_cast<IndividualClipAnimationSpeedContour*>(
        MemoryManager_Allocate(DAT_1438cc980, sizeof(IndividualClipAnimationSpeedContour), 0, false));
    if (contour) {
        AnimationSpeedContour_ctor(contour);
        contour->vtable = DAT_142dc1490;
        contour->offset[0] = NiPoint3_ZERO[0];
        contour->offset[1] = NiPoint3_ZERO[1];
        contour->offset[2] = NiPoint3_ZERO[2];
        BSFixedString_ctor(contour->member68);
        contour->unknown70 = 0;
        return contour;
    }
    return 0;
}
}   // namespace f4m_1416f2890

// @f4 0x1416f2920
// BSTDerivedCreator<SpeedSampledAnimationSpeedContour,AnimationSpeedContour>::Create   bstcreatefactory.h:110
namespace f4m_1416f2930 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-ins for the BSTArray constructors, which BSTArray.h does not declare yet (see its notes).
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

struct Member_FUN_141897ad0
{
    Member_FUN_141897ad0() throw();
    char data[0x30];
};

// Stand-in for AnimationSpeedContour (src: RTTI); its constructor is AnimationSpeedContour_ctor.
class AnimationSpeedContour_FUN_1416eb510
{
public:
    AnimationSpeedContour_FUN_1416eb510() throw();
    virtual ~AnimationSpeedContour_FUN_1416eb510();

    char pad08[0x58 - 0x8];
};

class AnimationSpeedContour
{
};

// src: RTTI (class name)
class Array_1416f2930 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00 {};

class SpeedSampledAnimationSpeedContour : public AnimationSpeedContour_FUN_1416eb510
{
public:
    SpeedSampledAnimationSpeedContour() throw() { flag = true; }

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }

    virtual ~SpeedSampledAnimationSpeedContour();

    Member_FUN_141897ad0 member;                    // 0x58
    Array_1416f2930 items;
    
    bool flag;                                      // 0xa0
};

template <class Derived, class Base>
struct BSTDerivedCreator
{
    virtual void Dummy0();
    Base* BSTDerivedCreator_Create_2();
};

template <>
AnimationSpeedContour* BSTDerivedCreator<SpeedSampledAnimationSpeedContour, AnimationSpeedContour>::BSTDerivedCreator_Create_2()
{
    return (AnimationSpeedContour*)new SpeedSampledAnimationSpeedContour();
}
}   // namespace f4m_1416f2930

// @f4 0x1416f29c0
// BSTDerivedCreator<CollectionAnimationSpeedContour,AnimationSpeedContour>::Destroy   bstcreatefactory.h:111
#pragma push_macro("AnimationSpeedContour_DESTRUCTOR_DECLARED")
namespace f4m_1416f29d0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef AnimationSpeedContour_DESTRUCTOR_DECLARED
#define AnimationSpeedContour_DESTRUCTOR_DECLARED
class AnimationSpeedContour {
public:
    virtual ~AnimationSpeedContour();
};
#endif

void BSTDerivedCreator_Destroy(void*, AnimationSpeedContour* product)
{
    delete product;
}
}   // namespace f4m_1416f29d0
#pragma pop_macro("AnimationSpeedContour_DESTRUCTOR_DECLARED")

// @f4 0x1416f29e0
// BSTDerivedCreator<IndividualClipAnimationSpeedContour,AnimationSpeedContour>::Destroy   bstcreatefactory.h:111
#pragma push_macro("AnimationSpeedContour_DESTRUCTOR_DECLARED")
namespace f4m_1416f29f0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef AnimationSpeedContour_DESTRUCTOR_DECLARED
#define AnimationSpeedContour_DESTRUCTOR_DECLARED
class AnimationSpeedContour {
public:
    virtual ~AnimationSpeedContour();
};
#endif

void BSTDerivedCreator_Destroy_2(void*, AnimationSpeedContour* product)
{
    delete product;
}
}   // namespace f4m_1416f29f0
#pragma pop_macro("AnimationSpeedContour_DESTRUCTOR_DECLARED")

// @f4 0x1416f2a00
// BSTDerivedCreator<SpeedSampledAnimationSpeedContour,AnimationSpeedContour>::Destroy   bstcreatefactory.h:111
#pragma push_macro("AnimationSpeedContour_DESTRUCTOR_DECLARED")
namespace f4m_1416f2a10 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef AnimationSpeedContour_DESTRUCTOR_DECLARED
#define AnimationSpeedContour_DESTRUCTOR_DECLARED
class AnimationSpeedContour {
public:
    virtual ~AnimationSpeedContour();
};
#endif

void BSTDerivedCreator_Destroy_3(void*, AnimationSpeedContour* product)
{
    delete product;
}
}   // namespace f4m_1416f2a10
#pragma pop_macro("AnimationSpeedContour_DESTRUCTOR_DECLARED")

// @f4 0x1416f2a20
// BSTArray<BSTTuple<float,float>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1416f2a30 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_1416f2a30

// @f4 0x1416f2a30
// BSTArray<BSSpeedSampleStateData::DirectionSampleData,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1416f2a40 {
void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);

struct Entry32_1416f2a40
{
    BSTArrayHeapAllocator allocator;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
};

struct EntryOwner_1416f2a40
{
    Entry32_1416f2a40* entries;
};

void BSTArray_DestructItems_2(EntryOwner_1416f2a40* owner, uint32_t index, uint32_t count)
{
    Entry32_1416f2a40* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (entry->allocator.data != nullptr)
        {
            entry->allocator.Deallocate();
            entry->unk10 = 0;
        }
        BSTArrayBase_dtor(&entry->unk10);
        BSTArrayHeapAllocator_dtor(&entry->allocator);
        ++entry;
    }
}
}   // namespace f4m_1416f2a40

// @f4 0x1416f2a90
// BSTArray<NiPoint2,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1416f2aa0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_1416f2aa0

// @f4 0x1416f2aa0
// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSTArrayHeapAllocator>::GetFirst   bstarray.inl:510
namespace f4m_1416f2ab0 {
__int64 BSTArray_GetFirst(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1416f2ab0

// @f4 0x1416f2ab0
// BSTArray<NiPoint2,BSTArrayHeapAllocator>::GetFirst   bstarray.inl:510
namespace f4m_1416f2ac0 {
__int64 BSTArray_GetFirst_2(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1416f2ac0

// @f4 0x1416f2ac0
// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSTArrayHeapAllocator>::GetLast   bstarray.inl:537
namespace f4m_1416f2ad0 {
uint64_t BSTArray_GetLast(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    return value2 + (static_cast<uint64_t>((value1 - 1)) * 8);
}
}   // namespace f4m_1416f2ad0

// @f4 0x1416f2ad0
// BSTArray<BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::GetLast   bstarray.inl:537
namespace f4m_1416f2ae0 {
uint64_t BSTArray_GetLast_2(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    return value2 + (static_cast<uint64_t>((value1 - 1)) * 8);
}
}   // namespace f4m_1416f2ae0

// @f4 0x1416f2ae0
// BSTArray<NiPoint2,BSTArrayHeapAllocator>::GetLast   bstarray.inl:537
namespace f4m_1416f2af0 {
// src: reasoned (an array of pointers: data at 0x00, size at 0x10)
struct PointerArray_1416f2af0
{
    void** BSTArray_GetLast_3() const;

    void**   data; // 0x00
    uint64_t unk08;
    uint32_t size; // 0x10
};

// back(): the address of the last element.
void** PointerArray_1416f2af0::BSTArray_GetLast_3() const
{
    return &data[size - 1];
}
}   // namespace f4m_1416f2af0

// @f4 0x1416f2af0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<AnimationSpeedContour> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBas   bstscattertable.h:236
namespace f4m_1416f2b00 {
// BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorAnimationSpeedContourEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorAnimationSpeedContourEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<AnimationSpeedContour>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorAnimationSpeedContourEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorAnimationSpeedContourEntry* GetNewEntry(BSFixedStringIBSTCreatorAnimationSpeedContourEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorAnimationSpeedContourEntry* BSFixedStringIBSTCreatorAnimationSpeedContourEntryKernel::GetNewEntry(BSFixedStringIBSTCreatorAnimationSpeedContourEntry* entries)
{
    BSFixedStringIBSTCreatorAnimationSpeedContourEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1416f2b00

// @f4 0x1416f2b90
// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSTArrayHeapAllocator>::Insert   bstarray.inl:745
namespace f4m_1416f2ba0 {
struct Pair_1416f2ba0
{
    Pair_1416f2ba0(const Pair_1416f2ba0& other) : first(other.first), second(other.second) {}

    uint32_t first;
    uint32_t second;
};

struct PairArray_1416f2ba0 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;          // 0x10
};

// BSTArrayBase insert of uninitialised items (not declared in BSTArray.h yet).
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

// Inserts a copy of the value at the index; true on success.
bool BSTArray_Insert(PairArray_1416f2ba0* array, uint32_t index, const Pair_1416f2ba0* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, functor, array->data, array->capacity, index, sizeof(Pair_1416f2ba0));
    if (inserted)
        new (&((Pair_1416f2ba0*)array->data)[index]) Pair_1416f2ba0(*value);
    return inserted;
}
}   // namespace f4m_1416f2ba0

// @f4 0x1416f2c10
// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_1416f2c20 {
uint64_t BSTArrayBase_InsertUninitialized(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char DAT_142c4a948[];

uint64_t BSTArray_InsertUninitialized(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c4a948);
    const uint64_t callResult1 = BSTArrayBase_InsertUninitialized((arg1 + 16), reinterpret_cast<uintptr_t>(&localState1), value2, value1, static_cast<uint32_t>(arg2), 8);
    return callResult1;
}
}   // namespace f4m_1416f2c20

// @f4 0x1416f2c60
// BSTFactoryManager<BSFixedString,IBSTCreator<AnimationSpeedContour>,32,BSTSingletonImplicit>::RegisterFactory   bstfactory.h:100
namespace f4m_1416f2c70 {
void BSTScatterTableBase_SetAtImpl(uint64_t* next, uint64_t value, uint64_t* count);

bool BSTFactoryManager_RegisterFactory(uint64_t* object, uint64_t source, uint64_t count)
{
    BSTScatterTableBase_SetAtImpl(object + 1, source, &count);
    return true;
}
}   // namespace f4m_1416f2c70

// @f4 0x1416f2c80
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<AnimationSpeedContour> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<   bstscattertable.h:916
namespace f4m_1416f2c90 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    uint64_t unk10;
    HashEntry buffer[32];
    HashEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, HashEntry* entry);

void BSTScatterTableBase_Rehash(HashTable* table)
{
    uint32_t oldCapacity = table->capacity;
    HashEntry* oldEntries = table->entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 32;
    HashEntry* entries = table->buffer;
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;
    if (entries && newCapacity) {
        for (uint32_t i = newCapacity; i; --i) {
            entries->next = 0;
            ++entries;
        }
    }
    if (oldEntries) {
        HashEntry* entry = oldEntries;
        uint32_t i = oldCapacity;
        while (i) {
            --i;
            if (entry->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_2(table, table->entries, hash, entry);
            }
            ++entry;
        }
    }
}
}   // namespace f4m_1416f2c90

// @f4 0x1416f2d40
// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1416f2d50 {
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed;  // BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 8  /* sizeof(BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>) */);
}
}   // namespace f4m_1416f2d50

// @f4 0x1416f2d90
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<AnimationSpeedContour> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBas   bstscattertable.h:370
namespace f4m_1416f2da0 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1416f2da0

// @f4 0x1416f2ee0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<AnimationSpeedContour> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<   bstscattertable.h:1077
namespace f4m_1416f2ef0 {
// Engine helpers, bound by address.
extern void BSCRC32_GenerateCRC(void* result, void* key, bool flag);
extern bool BSTScatterTableKernel_SetAt(void* self, void* list, uint32_t value, void* arg2, void* arg3, uint8_t* out);
extern void BSTScatterTableBase_Rehash(void* self);

// The owning object: it keeps a list handle at 0x318.
struct Object {
    uint8_t unknown[0x318];
    void* list;
};

void BSTScatterTableBase_SetAtImpl(Object* self, void** arg2, void* arg3)
{
    uint32_t scratch;
    BSCRC32_GenerateCRC(&scratch, *arg2, false);
    uint32_t value = scratch;
    uint8_t out;
    while (!BSTScatterTableKernel_SetAt(self, self->list, value, arg2, arg3, &out))
        BSTScatterTableBase_Rehash(self);
}
}   // namespace f4m_1416f2ef0

// @f4 0x1416f2f70
// BSTArray<BSTTuple<float,float>,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1416f2f80 {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_1416f2f80 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_SetSize(PointerArray_1416f2f80* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, count, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_1416f2f80

// @f4 0x1416f3000
// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1416f3010 {
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed;  // BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray::SetSize(uint32_t newSize)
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
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 8  /* sizeof(BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 8  /* sizeof(BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>) */);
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
}   // namespace f4m_1416f3010

// @f4 0x142ae0e20
// `anonymous namespace'::`dynamic initializer for 'CollectionAnimationSpeedContourNameSC''   animationspeedinformationconcreteclasses.cpp:28
namespace f4m_142ae0e30 {
class BSFixedString;

extern BSFixedString CollectionAnimationSpeedContourNameSC_f;
extern BSFixedString* BSFixedString_ctor_3(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_CollectionAnimationSpeedContourNameSC();

// src: The initializer's string literal supplies the name.
void InitializeCollectionAnimationSpeedContourNameFixedString()
{
    BSFixedString_ctor_3(&CollectionAnimationSpeedContourNameSC_f, "CollectionAnimationSpeedContourName");
    atexit_f(destroy_CollectionAnimationSpeedContourNameSC);
}
}   // namespace f4m_142ae0e30

// @f4 0x142ae0e50
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ae0e60 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ae0e60

// @f4 0x142ae0e70
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ae0e80 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ae0e80

// @f4 0x142ae0e90
// `anonymous namespace'::`dynamic initializer for 'IndividualClipAnimationSpeedContourNameSC''   animationspeedinformationconcreteclasses.cpp:26
namespace f4m_142ae0ea0 {
class BSFixedString;

extern BSFixedString IndividualClipAnimationSpeedContourNameSC_f;
extern BSFixedString* BSFixedString_ctor_3(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_IndividualClipAnimationSpeedContourNameSC();

// src: The initializer's string literal supplies the name.
void InitializeIndividualClipAnimationSpeedContourFixedString()
{
    BSFixedString_ctor_3(&IndividualClipAnimationSpeedContourNameSC_f, "IndividualClipAnimationSpeedContour");
    atexit_f(destroy_IndividualClipAnimationSpeedContourNameSC);
}
}   // namespace f4m_142ae0ea0

// @f4 0x142ae0ec0
// `anonymous namespace'::`dynamic initializer for 'SpeedSampledAnimationSpeedContourNameSC''   animationspeedinformationconcreteclasses.cpp:27
namespace f4m_142ae0ed0 {
class BSFixedString;

extern BSFixedString SpeedSampledAnimationSpeedContourNameSC_f;
extern BSFixedString* BSFixedString_ctor_3(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_SpeedSampledAnimationSpeedContourNameSC();

// src: The initializer's string literal supplies the name.
void InitializeSpeedSampledAnimationSpeedContourFixedString()
{
    BSFixedString_ctor_3(&SpeedSampledAnimationSpeedContourNameSC_f, "SpeedSampledAnimationSpeedContour");
    atexit_f(destroy_SpeedSampledAnimationSpeedContourNameSC);
}
}   // namespace f4m_142ae0ed0

// @f4 0x142ae0ef0
// `anonymous namespace'::`dynamic initializer for 'fDirectionAngleDifferenceToUseBinForSC''   animationspeedinformationconcreteclasses.cpp:22
namespace f4m_142ae0f00 {
extern float DEG_1_f;
extern float fDirectionAngleDifferenceToUseBinForSC_f;

void init_fDirectionAngleDifferenceToUseBinForSC()
{
    fDirectionAngleDifferenceToUseBinForSC_f = DEG_1_f;
}
}   // namespace f4m_142ae0f00

// @f4 0x142ae0f10
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ae0f20 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ae0f20

// @f4 0x142bfc7c0
// `anonymous namespace'::`dynamic atexit destructor for 'CollectionAnimationSpeedContourNameSC''
namespace f4m_142bfc7d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CollectionAnimationSpeedContourNameSC_f;
void BSFixedString_dtor(void *object);

void destroy_CollectionAnimationSpeedContourNameSC() { BSFixedString_dtor(&CollectionAnimationSpeedContourNameSC_f); }
}   // namespace f4m_142bfc7d0

// @f4 0x142bfc7d0
// `anonymous namespace'::`dynamic atexit destructor for 'IndividualClipAnimationSpeedContourNameSC''
namespace f4m_142bfc7e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IndividualClipAnimationSpeedContourNameSC_f;
void BSFixedString_dtor(void *object);

void destroy_IndividualClipAnimationSpeedContourNameSC() { BSFixedString_dtor(&IndividualClipAnimationSpeedContourNameSC_f); }
}   // namespace f4m_142bfc7e0

// @f4 0x142bfc7e0
// `anonymous namespace'::`dynamic atexit destructor for 'SpeedSampledAnimationSpeedContourNameSC''
namespace f4m_142bfc7f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SpeedSampledAnimationSpeedContourNameSC_f;
void BSFixedString_dtor(void *object);

void destroy_SpeedSampledAnimationSpeedContourNameSC() { BSFixedString_dtor(&SpeedSampledAnimationSpeedContourNameSC_f); }
}   // namespace f4m_142bfc7f0

// @f4 0x142bfc7f0
// `anonymous namespace'::`dynamic atexit destructor for 'fMaxSpeedAdjustmentPercentS''
namespace f4m_142bfc800 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_14382cd10;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxSpeedAdjustmentPercent:Animation" (the key of the setting at DAT_14382cd10)
void DestroyINISetting_fMaxSpeedAdjustmentPercent_Animation()
{
	DAT_14382cd10 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_14382cd10));
	Setting_dtor(&DAT_14382cd10);
}
}   // namespace f4m_142bfc800

// @f4 0x142bfc830
// `AnimationSpeedInformationConcreteClasses::InitSDM'::`2'::`dynamic atexit destructor for 'registerCollectionAnimationSpeedContour''
namespace f4m_142bfc840 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142dc15d8;
extern void* registerCollectionAnimationSpeedContour_f;

void InitSDM_2_destroy_registerCollectionAnimationSpeedContour()
{
    registerCollectionAnimationSpeedContour_f = &DAT_142dc15d8;
}
}   // namespace f4m_142bfc840

// @f4 0x142bfc840
// `AnimationSpeedInformationConcreteClasses::InitSDM'::`2'::`dynamic atexit destructor for 'registerIndividualClipAnimationSpeedContour''
namespace f4m_142bfc850 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142dc15d8;
extern void* registerIndividualClipAnimationSpeedContour_f;

void InitSDM_2_destroy_registerIndividualClipAnimationSpeedContour()
{
    registerIndividualClipAnimationSpeedContour_f = &DAT_142dc15d8;
}
}   // namespace f4m_142bfc850

// @f4 0x142bfc850
// `AnimationSpeedInformationConcreteClasses::InitSDM'::`2'::`dynamic atexit destructor for 'registerSpeedSampledAnimationSpeedContour''
namespace f4m_142bfc860 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142dc15d8;
extern void* registerSpeedSampledAnimationSpeedContour_f;

void InitSDM_2_destroy_registerSpeedSampledAnimationSpeedContour()
{
    registerSpeedSampledAnimationSpeedContour_f = &DAT_142dc15d8;
}
}   // namespace f4m_142bfc860
