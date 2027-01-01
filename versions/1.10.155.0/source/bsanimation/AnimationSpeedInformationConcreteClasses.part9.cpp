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
