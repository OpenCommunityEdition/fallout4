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
