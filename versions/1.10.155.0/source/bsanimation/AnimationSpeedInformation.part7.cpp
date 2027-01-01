#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include "BSScrapArray.h"
#include <stddef.h>
#include <stdlib.h>
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x1416eb4e0
// AnimationSpeedInformationTypes::GraphSpeedInput::GraphSpeedInput   animationspeedinformation.cpp:42
namespace f4m_1416eb4f0 {
struct Integer {
    int value;
};

Integer* AnimationSpeedInformationTypes_GraphSpeedInput_ctor(Integer* integer)
{
    integer->value = 0;
    return integer;
}
}   // namespace f4m_1416eb4f0

// @f4 0x1416eb4f0
// AnimationSpeedInformationTypes::GraphSpeedInput::GraphSpeedInput   animationspeedinformation.cpp:47
namespace f4m_1416eb500 {
struct Object_1416eb500
{
    Object_1416eb500* AnimationSpeedInformationTypes_GraphSpeedInput_ctor_2(float value);

    float value; // 0x00
};

// Constructor.
Object_1416eb500* Object_1416eb500::AnimationSpeedInformationTypes_GraphSpeedInput_ctor_2(float value)
{
    this->value = value;
    return this;
}
}   // namespace f4m_1416eb500

// @f4 0x1416eb500
// AnimationSpeedContour::AnimationSpeedContour   animationspeedinformation.cpp:51
namespace f4m_1416eb510 {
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
class BSTArray_1416eb510 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_1416eb510() throw() {}
};

void BSFixedString_ctor(void* self) throw();
struct String_1416eb510
{
    String_1416eb510() throw() { BSFixedString_ctor(this); }
    const char* data;
};

class VBase_1416eb510
{
public:
    virtual ~VBase_1416eb510() throw();
};
struct Count_1416eb510
{
    Count_1416eb510() throw() : refCount(0) {}
    uint32_t refCount;      // 0x08
};

// src: RTTI (vtable ??_7AnimationSpeedContour@@6B@)
class AnimationSpeedContour : public VBase_1416eb510, public Count_1416eb510
{
public:
    AnimationSpeedContour() throw();
    virtual ~AnimationSpeedContour() throw();

    BSTArray_1416eb510<void*> a;    // 0x10
    BSTArray_1416eb510<void*> b;    // 0x28
    String_1416eb510 s1;            // 0x40
    String_1416eb510 s2;            // 0x48
    int32_t v50;
    uint32_t v54;
};

AnimationSpeedContour::AnimationSpeedContour() throw()
{
    v50 = -1;
    v54 = 0;
}
}   // namespace f4m_1416eb510

// @f4 0x1416eb580
// AnimationSpeedContour::~AnimationSpeedContour   animationspeedinformation.cpp:55
namespace f4m_1416eb590 {
struct HeapArray_1416eb590 {
    BSTArrayHeapAllocator allocator;     
    BSTArrayBase base;                   
};

struct Object_1416eb590 {
    void* data;                          
};

struct Object2_1416eb590 {
    void* vtable;                        
    uint64_t unk08;                      
    HeapArray_1416eb590 first;           
    HeapArray_1416eb590 second;          
    Object_1416eb590 string1;       
    Object_1416eb590 string2;       
};

extern void* DAT_142dc1428[];

void BSFixedString_dtor(Object_1416eb590* str);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

static inline void ClearArray_1416eb590(HeapArray_1416eb590* array)
{
    if (array->allocator.data)
    {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void AnimationSpeedContour_dtor(Object2_1416eb590* object)
{
    object->vtable = DAT_142dc1428;
    BSFixedString_dtor(&object->string2);
    BSFixedString_dtor(&object->string1);
    ClearArray_1416eb590(&object->second);
    ClearArray_1416eb590(&object->first);
}
}   // namespace f4m_1416eb590

// @f4 0x1416eb610
// AnimationSpeedContour::CompareSpeedToContour   animationspeedinformation.cpp:245
namespace f4m_1416eb620 {
// BSTTuple<T0, T1> (ActorValueStorage.h declares it; include/ does not define it yet): a pair
template <class T0, class T1>
struct BSTTuple
{
    T0 first;
    T1 second;
};

namespace AnimationSpeedInformationTypes
{
    // src: PC_PDB_2019 0x1416eb4e0
    struct RequestedSpeed
    {
        RequestedSpeed(float afRequestedSpeed) : fRequestedSpeed(afRequestedSpeed) {}

        float fRequestedSpeed;   // 0x0
    };

    // src: PC_PDB_2019 0x1416ed7a0 (constructor: the string and the state are copied, the flags start false / true)
    struct AnimationStateAdjustment
    {
        BSFixedString StateVariable;   // 0x0
        int iState;                    // 0x8
        bool bConsumed;                // 0xC
        bool bEnabled;                 // 0xD
    };
}

// The policy a BSTObjectArena allocates its pages from: the scrap heap they come from
struct ScrapHeap;
struct BSTObjectArenaHeapAlloc {};

struct BSTObjectArenaScrapAlloc
{
    ScrapHeap* pScrapHeap;   // 0x0
};

// BSTObjectArena<T, Allocator, PageSize>: a paged arena of T (one page holds PageSize items)
template <class T, class Allocator = BSTObjectArenaHeapAlloc, unsigned int PageSize = 256>
class BSTObjectArena : public Allocator
{
public:
    struct Page;

    Page* pHead;            // 0x8
    Page** ppTail;          // 0x10
    Page* pCurr;            // 0x18
    Page* pAvail;           // 0x20
    char* pCurrAddPos;      // 0x28
    char* pCurrHeadPos;     // 0x30
    unsigned int Size;      // 0x38
};

typedef BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> StateAdjustmentArena;

typedef BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator> DirectionSpeedArray;

// src: PC_PDB_2019 (class AnimationSpeedContour, 0x58 bytes)
class AnimationSpeedContour : public BSIntrusiveRefCounted
{
public:
    virtual ~AnimationSpeedContour();

    float CompareSpeedToContour(const AnimationSpeedInformationTypes::RequestedSpeed& arRequestedSpeed, float afDirectionC,
                                const StateAdjustmentArena& arLastStateAdjustementMadeAC) const;

    DirectionSpeedArray DirectionMinA;                     // 0x10
    DirectionSpeedArray DirectionMaxA;                     // 0x28
    BSFixedString EventToReachNode;                        // 0x40
    BSFixedString StateVariableToSet;                      // 0x48
    int iStateToSet;                                       // 0x50
    float fMoveStopDistanceSpeedFactor;                    // 0x54
};

namespace
{
    // src: PC_PDB_2019 0x1416ec0b0
    // Q14: noalias lets the caller keep the first speed in a register across the second call, as the game does.
    __declspec(noalias) bool ComputeSpeedForDirection(const DirectionSpeedArray& arDirectionSpeeds, float afDirection,
                                                      AnimationSpeedInformationTypes::RequestedSpeed& arSpeed);
}

// The largest share of the contour's half range that a queued state adjustment may pull the result by (0.03)
extern float DAT_14382ccc0;

// src: PC_PDB_2019 0x1416ecae0
// BSTObjectArena<AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::ForEach over the arena's items: the
// functor's closure comes second and stops the walk when it returns false
extern "C" bool BSTObjectArena_ForEach(const StateAdjustmentArena& arArena, const void* apFunctor);

// src: PC_PDB_2019 0x1416eb620
float AnimationSpeedContour::CompareSpeedToContour(
    const AnimationSpeedInformationTypes::RequestedSpeed& arRequestedSpeed,
    float afDirectionC,
    const StateAdjustmentArena& arLastStateAdjustementMadeAC) const
{
    float fResult = -FLT_MAX;
    AnimationSpeedInformationTypes::RequestedSpeed directionSpeedMin(0.0f);
    AnimationSpeedInformationTypes::RequestedSpeed directionSpeedMax(0.0f);

    if (ComputeSpeedForDirection(DirectionMaxA, afDirectionC, directionSpeedMax))
    {
        // Q14: the speeds are read through references, as the game does (it decides which registers they live in).
        const AnimationSpeedInformationTypes::RequestedSpeed& arMax = directionSpeedMax;
        if (arRequestedSpeed.fRequestedSpeed > arMax.fRequestedSpeed)
        {
            fResult = (arRequestedSpeed.fRequestedSpeed - arMax.fRequestedSpeed) / arMax.fRequestedSpeed + 1.0f;
        }
        else if (ComputeSpeedForDirection(DirectionMinA, afDirectionC, directionSpeedMin))
        {
            const AnimationSpeedInformationTypes::RequestedSpeed& arMin = directionSpeedMin;

            if (arRequestedSpeed.fRequestedSpeed < arMin.fRequestedSpeed)
            {
                fResult = (arRequestedSpeed.fRequestedSpeed - arMin.fRequestedSpeed) / arMin.fRequestedSpeed - 1.0f;
            }
            else
            {
                float fHalfRange = (directionSpeedMax.fRequestedSpeed - directionSpeedMin.fRequestedSpeed) * 0.5f;
                float fRatio = (arRequestedSpeed.fRequestedSpeed - (directionSpeedMin.fRequestedSpeed + fHalfRange)) / fHalfRange;

                // Is the state this contour sets already queued?
                bool bourAdjustmentFound = false;
                auto findAdjustment = [&bourAdjustmentFound, this](const AnimationSpeedInformationTypes::AnimationStateAdjustment& arAdjustment)
                {
                    bourAdjustmentFound = arAdjustment.StateVariable.pData == StateVariableToSet.pData && arAdjustment.bEnabled &&
                                          !arAdjustment.bConsumed && arAdjustment.iState == iStateToSet;
                    return !bourAdjustmentFound;
                };
                BSTObjectArena_ForEach(arLastStateAdjustementMadeAC, &findAdjustment);

                // A queued state pulls the result toward 0, by at most DAT_14382ccc0.
                float fAdjustment = 0.0f;
                if (fRatio >= 0.0f)
                {
                    fAdjustment = (-fRatio > -DAT_14382ccc0) ? -fRatio : -DAT_14382ccc0;
                }
                else
                {
                    fAdjustment = -fRatio;
                    if (-fRatio >= DAT_14382ccc0)
                        fAdjustment = DAT_14382ccc0;
                }
                if (!bourAdjustmentFound)
                    fAdjustment = 0.0f;
                fRatio += fAdjustment;
                if (fRatio > 1.0f)
                    fResult = 1.0f;
                else if (fRatio >= -1.0f)
                    fResult = fRatio;
                else
                    fResult = -1.0f;
            }
        }
    }
    return fResult;
}
}   // namespace f4m_1416eb620

// @f4 0x1416eb7c0
// AnimationSpeedContour::GetGraphSpeedForRequestedSpeedAndDirection   animationspeedinformation.cpp:292
namespace f4m_1416eb7d0 {
struct AnimationSpeedInformationTypes_RequestedSpeed
{
    float fRequestedSpeed;
};

struct AnimationSpeedInformationTypes_GraphSpeedInput
{
    float fGraphSpeedInput;
};

enum AnimationSpeedInformationTypes_GraphSpeedInputResponse
{
    GRAPH_SPEED_INPUT_RESPONSE_NONE = 0
};

struct AnimationSpeedInformationTypes_AnimationStateAdjustment
{
    BSFixedString EventName;
    int iState;
    uint8_t uType;
    uint8_t uType_hi;
    uint8_t padE[2];
};

struct BSTObjectArenaScrapAlloc
{
    uint8_t pad0[8];
};

template<class T, class A, unsigned int N>
class BSTObjectArena
{
public:
    void* Reserve();
    void* Add(BSFixedString const&, int const&);
};

typedef AnimationSpeedInformationTypes_GraphSpeedInputResponse (*GraphSpeedVirtualFn)(
    class AnimationSpeedContour const*,
    AnimationSpeedInformationTypes_RequestedSpeed const&,
    float,
    BSTObjectArena<AnimationSpeedInformationTypes_AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> const&,
    AnimationSpeedInformationTypes_GraphSpeedInput&,
    BSTObjectArena<AnimationSpeedInformationTypes_AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>&);

struct AnimationSpeedContourVTable
{
    void* Slot00;
    GraphSpeedVirtualFn Slot01;
};

class AnimationSpeedContour
{
public:
    AnimationSpeedInformationTypes_GraphSpeedInputResponse GetGraphSpeedForRequestedSpeedAndDirection(
        AnimationSpeedInformationTypes_RequestedSpeed const& arRequestedSpeedC,
        float afDirectionC,
        BSTObjectArena<AnimationSpeedInformationTypes_AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> const& arLastStateAdjustementMadeAC,
        AnimationSpeedInformationTypes_GraphSpeedInput& arGraphSpeedInput,
        BSTObjectArena<AnimationSpeedInformationTypes_AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>& arStateAdjustementToMakeA) const;

    AnimationSpeedContourVTable* vtable;
    uint8_t pad8[8];
    uint8_t pad10[48];
    BSFixedString EventToReachNode;
    BSFixedString StateVariableToSet;
    int iStateToSet;
    float fMoveStopDistanceSpeedFactor;
};

extern "C" uint32_t BSFixedString_QLength(BSFixedString const* str);
extern "C" void* BSTObjectArena_Reserve(void* arena);
extern "C" void* BSTObjectArena_Add(void* arena, BSFixedString const* name, int state);
extern "C" void BSFixedString_ctor_2(BSFixedString* dst, BSFixedString const& src);

// src: PC_PDB_2019 0x1416eb7d0
AnimationSpeedInformationTypes_GraphSpeedInputResponse AnimationSpeedContour::GetGraphSpeedForRequestedSpeedAndDirection(
    AnimationSpeedInformationTypes_RequestedSpeed const& arRequestedSpeedC,
    float afDirectionC,
    BSTObjectArena<AnimationSpeedInformationTypes_AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> const& arLastStateAdjustementMadeAC,
    AnimationSpeedInformationTypes_GraphSpeedInput& arGraphSpeedInput,
    BSTObjectArena<AnimationSpeedInformationTypes_AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>& arStateAdjustementToMakeA) const
{
    if (BSFixedString_QLength(&StateVariableToSet) != 0 && iStateToSet >= 0)
        BSTObjectArena_Add(&arStateAdjustementToMakeA, &StateVariableToSet, iStateToSet);

    if (BSFixedString_QLength(&EventToReachNode) != 0)
    {
        AnimationSpeedInformationTypes_AnimationStateAdjustment* adjustment =
            (AnimationSpeedInformationTypes_AnimationStateAdjustment*)BSTObjectArena_Reserve(&arStateAdjustementToMakeA);
        if (adjustment != 0)
        {
            BSFixedString_ctor_2(&adjustment->EventName, EventToReachNode);
            adjustment->iState = 0;
            adjustment->uType = 0x0; adjustment->uType_hi = 0x0;
        }
    }

    return vtable->Slot01(this, arRequestedSpeedC, afDirectionC, arLastStateAdjustementMadeAC,
        arGraphSpeedInput, arStateAdjustementToMakeA);
}
}   // namespace f4m_1416eb7d0

// @f4 0x1416eba80
// AnimationSpeedContour::AreDirectionsCloseEnoughToUseAsBin   animationspeedinformation.cpp:88
namespace f4m_1416eba90 {
void AreDirectionsCloseEnough(float a_first, float a_second);

// Callback: drops its first argument and hands the two floats on to AreDirectionsCloseEnough.
void AnimationSpeedContour_AreDirectionsCloseEnoughToUseAsBin(void* a_unused, float a_first, float a_second)
{
	AreDirectionsCloseEnough(a_first, a_second);
}
}   // namespace f4m_1416eba90

// @f4 0x1416ebaa0
// AnimationSpeedInformation::AnimationSpeedInformation   animationspeedinformation.cpp:305
namespace f4m_1416ebab0 {
extern char DAT_14382ccd0;

void* AnimationSpeedInformation_ctor(void* rcx)
{
    *(uint64_t*)((uint8_t*)rcx + 0x0c) = 0;
    *(uint32_t*)((uint8_t*)rcx + 0x14) = 0;
    *(void**)((uint8_t*)rcx + 0x18) = (void*)&DAT_14382ccd0;
    *(uint64_t*)((uint8_t*)rcx + 0x28) = 0;
    return rcx;
}
}   // namespace f4m_1416ebab0

// @f4 0x1416ebad0
// AnimationSpeedInformation::~AnimationSpeedInformation   animationspeedinformation.cpp:309
namespace f4m_1416ebae0 {
// src: reasoned layout: a list at +8
struct Owner_1416ebae0 {
    void* unk00;   // 00
    char list[8];  // 08
};

void BSTScatterTableKernel_NoOpFunctor();
void* BSTScatterTableBase_KillTable(void* list, void (*visit)(), bool flag);

// src: reasoned; runs BSTScatterTableBase_KillTable over the +8 list with the BSTScatterTableKernel_NoOpFunctor visitor. Name unknown.
void* AnimationSpeedInformation_dtor(Owner_1416ebae0* owner)
{
    return BSTScatterTableBase_KillTable(owner->list, BSTScatterTableKernel_NoOpFunctor, true);
}
}   // namespace f4m_1416ebae0

// @f4 0x1416ebd30
// AnimationSpeedInformation::GetContourForStateMachine   animationspeedinformation.cpp:343
namespace f4m_1416ebd40 {
struct Container_1416ebd40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void*    unk28;
};

void BSCRC32_GenerateCRC(uint32_t* out, void* key, int zero);
bool BSTScatterTableKernel_GetAt(Container_1416ebd40* container, void* unk, uint32_t count, void* key, void* out);

bool AnimationSpeedInformation_GetContourForStateMachine(Container_1416ebd40* container, void** key, void** out)
{
    void** keyArg = key;
    void* keyValue = *key;
    Container_1416ebd40* base = (Container_1416ebd40*)((uint8_t*)container + 8);
    void** outArg = out;

    uint32_t count;
    BSCRC32_GenerateCRC(&count, keyValue, 0);

    if (BSTScatterTableKernel_GetAt(base, (void*)base->unk20, count, keyArg, outArg))
    {
        if (*outArg != 0)
            return true;
    }

    return false;
}
}   // namespace f4m_1416ebd40

// @f4 0x1416ebdd0
// SaveLoadBinaryHelpers::LoadFixedString   animationspeedinformation.cpp:441
namespace f4m_1416ebde0 {
void LoadStringHelper_f();

void SaveLoadBinaryHelpers_LoadFixedString(void)
{
    LoadStringHelper_f();
    return;
}
}   // namespace f4m_1416ebde0

// @f4 0x1416ebde0
// SaveLoadBinaryHelpers::LoadStringA   animationspeedinformation.cpp:448
namespace f4m_1416ebdf0 {
void LoadStringHelper_2();

void SaveLoadBinaryHelpers_LoadStringA(void)
{
    LoadStringHelper_2();
    return;
}
}   // namespace f4m_1416ebdf0

// @f4 0x1416ec550
// BSScrapArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed> >::BSScrapArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed> ><BSTTuple<float,AnimationSpeedInformationTyp   bsscraparray.inl:84
namespace f4m_1416ec560 {
void BSTArray_ctor(void* apThis);

void* BSScrapArray_ctor(void* apThis)
{
	BSTArray_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1416ec560

// @f4 0x1416ec570
// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSScrapArrayAllocator>::BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSScrapArrayAllocator><BSTTuple<   bstarray.inl:121
namespace f4m_1416ec580 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The scrap-heap block of a BSTArray.  src: RTTI (BSScrapArrayAllocator)
class Unknown1416ec580ScrapAllocator {
public:
    void* scrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1416ec580Functor {
    const void* const* vtable;
    Unknown1416ec580ScrapAllocator* allocator;
};

void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const Unknown1416ec580Functor& functor, uint32_t count, uint32_t itemSize);

// A requested animation speed.  src: PC_PDB_2019 (AnimationSpeedInformationTypes::RequestedSpeed)
struct Unknown1416ec580RequestedSpeed {
    uint32_t value;
};

// A BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>.
struct Unknown1416ec580Tuple {
    Unknown1416ec580Tuple(const Unknown1416ec580Tuple& other) : first(other.first), second(other.second) {}

    float first;
    Unknown1416ec580RequestedSpeed second;
};

// A position in an array.
class Unknown1416ec580Iterator {
public:
    explicit Unknown1416ec580Iterator(Unknown1416ec580Tuple* item) : item(item) {}
    Unknown1416ec580Tuple& operator*() const { return *item; }
    Unknown1416ec580Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown1416ec580Iterator& other) const { return item != other.item; }

    Unknown1416ec580Tuple* item;
};

// A BSTArray of speeds on the heap allocator.
class Unknown1416ec580Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown1416ec580Iterator begin() const
    {
        Unknown1416ec580Tuple* first = nullptr;
        if (size) {
            first = static_cast<Unknown1416ec580Tuple*>(data);
        }
        return Unknown1416ec580Iterator(first);
    }
    Unknown1416ec580Iterator end() const
    {
        Unknown1416ec580Tuple* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown1416ec580Tuple*>(data) + size;
        }
        return Unknown1416ec580Iterator(last);
    }
};

// A BSTArray of speeds on the scrap allocator.
class Unknown1416ec580ScrapArray : public Unknown1416ec580ScrapAllocator, public BSTArrayBase {
public:
    // src: PC_PDB_2019 0x1416ec580 (BSTArray<BSTTuple<float, RequestedSpeed>, BSScrapArrayAllocator> copy from a heap array)
    Unknown1416ec580ScrapArray(const Unknown1416ec580Array& copy);

    void Reserve(uint32_t count)
    {
        Unknown1416ec580Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, functor, count, sizeof(Unknown1416ec580Tuple));
    }
};

// Builds the array as a copy of a heap array.
Unknown1416ec580ScrapArray::Unknown1416ec580ScrapArray(const Unknown1416ec580Array& copy)
{
    scrapHeap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    Reserve(copy.size);
    for (auto& item : copy) {
        Unknown1416ec580Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown1416ec580Tuple));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown1416ec580Tuple*>(data) + index) Unknown1416ec580Tuple(item);
        }
    }
}
}   // namespace f4m_1416ec580

// @f4 0x1416ec820
// ArrayQuickSortRecursive<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,TupleUtils::FirstObjectSortingFunctor<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSScrapArrayAllocator   bstarrayalg.inl:75
namespace f4m_1416ec830 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_f(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = ArrayPartitionRecursive(sorter, data, low, high);
            if (pivot != 0)
                ArrayQuickSortRecursive_f(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_1416ec830

// @f4 0x1416ec9b0
// FindFirstGreaterEqualSorted<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,TupleUtils::FirstObjectSortingFunctor<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSScrapArrayAlloc   bstarrayalg.inl:262
namespace f4m_1416ec9c0 {
// The scrap-heap block of a BSTArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    void* pScrapHeap;
    void* pData;
    uint32_t uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->pData)[auiIndex]; }
};

template <class T1, class T2>
struct BSTTuple {
    T1 First;
    T2 Second;
};

namespace AnimationSpeedInformationTypes {
struct RequestedSpeed {
    uint32_t uiValue;
};
} // namespace AnimationSpeedInformationTypes

namespace TupleUtils {
template <class T1, class T2>
struct FirstObjectSortingFunctor {
    bool operator()(const BSTTuple<T1, T2>& arLeft, const BSTTuple<T1, T2>& arRight) const {
        return arRight.First > arLeft.First;
    }
};
} // namespace TupleUtils

template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue,
                                         const Functor& arFunctor) {
    int iFound = -1;
    int iLow = 0;
    if (arArray.GetSize()) {
        int iHigh = static_cast<int>(arArray.GetSize()) - 1;
        while (iLow <= iHigh && iFound == -1) {
            const int iMid = ((iHigh - iLow) >> 1) + iLow;
            if (!arFunctor(arArray[iMid], arValue)) {
                if (arFunctor(arValue, arArray[iMid])) {
                    iHigh = iMid - 1;
                } else {
                    iFound = iMid;
                }
            } else {
                iLow = iMid + 1;
            }
        }
    }
    if (iFound == -1) {
        iFound = iLow;
    }
    return iFound;
}

typedef BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> SpeedTuple;

// src: PC_PDB_2019 0x1416ec9c0
template unsigned int
FindFirstGreaterEqualSorted<SpeedTuple, TupleUtils::FirstObjectSortingFunctor<float, AnimationSpeedInformationTypes::RequestedSpeed>,
                            BSScrapArrayAllocator, SpeedTuple>(
    const BSTArray<SpeedTuple, BSScrapArrayAllocator>& arArray, const SpeedTuple& arValue,
    const TupleUtils::FirstObjectSortingFunctor<float, AnimationSpeedInformationTypes::RequestedSpeed>& arFunctor);
}   // namespace f4m_1416ec9c0

// @f4 0x1416eca30
// FindFirstGreaterEqualSorted<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,TupleUtils::FirstObjectSortingFunctor<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSScrapArrayAlloc   bstarrayalg.inl:210
namespace f4m_1416eca40 {
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

class ScrapHeap;

// The block of a BSTArray that lives on a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* m_pHeap;
    void* m_pData;
    uint32_t m_uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->m_pData)[auiIndex]; }
};

namespace TupleUtils {
// Orders tuples by their first member.
template <class First, class Second>
struct FirstObjectSortingFunctor {
    bool operator()(const BSTTuple<First, Second>& arLeft, const BSTTuple<First, Second>& arRight) const
    {
        return arRight.first > arLeft.first;
    }
};
}

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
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
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x1416eca40
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}

namespace AnimationSpeedInformationTypes {
struct RequestedSpeed { float speed; };
}
typedef AnimationSpeedInformationTypes::RequestedSpeed RequestedSpeed;
typedef BSTTuple<float, RequestedSpeed> FloatTuple;

template unsigned int FindFirstGreaterEqualSorted<FloatTuple, TupleUtils::FirstObjectSortingFunctor<float, RequestedSpeed>, BSScrapArrayAllocator, FloatTuple>(
    const BSTArray<FloatTuple, BSScrapArrayAllocator>&, const FloatTuple&, const TupleUtils::FirstObjectSortingFunctor<float, RequestedSpeed>&, bool&);
}   // namespace f4m_1416eca40

// @f4 0x1416ecad0
// BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment,BSTObjectArenaScrapAlloc,16>::ForEach<<lambda_a63e848dcaa8a94aa4b04579832c7671> >   bstobjectarena.h:401
namespace f4m_1416ecae0 {
struct Element_1416ecae0 {
    void* key;          
    uint32_t id;        
    uint8_t flagC;      
    uint8_t flagD;      
    uint16_t unk0e;     
};

struct Chunk_1416ecae0 {
    Element_1416ecae0 elements[16];   
    Chunk_1416ecae0* next;            
};

struct Info_1416ecae0 {
    uint64_t unk00;     
    uint64_t unk08;     
    uint64_t unk10;     
    uint64_t unk18;     
    uint64_t unk20;     
    uint64_t unk28;     
    uint64_t unk30;     
    uint64_t unk38;     
    uint64_t unk40;     
    void* targetKey;    
    uint32_t targetId;  
};

struct State_1416ecae0 {
    uint8_t* flag;           
    Info_1416ecae0* info;    
};

struct Context_1416ecae0 {
    uint64_t unk00;              
    Chunk_1416ecae0* chunks;     
    uint64_t unk10;              
    uint64_t unk18;              
    uint64_t unk20;              
    uint64_t unk28;              
    Element_1416ecae0* current;  
    uint32_t remaining;          
};

int BSTObjectArena_ForEach(Context_1416ecae0* context, State_1416ecae0* state)
{
    Chunk_1416ecae0* chunk = context->chunks;
    uint32_t remaining = context->remaining;
    Element_1416ecae0* element = context->current;
    Element_1416ecae0* end = &chunk->elements[16];
    int result = 1;

    if (remaining != 0) {
        do {
            --remaining;
            if (result != 1)
                break;

            Info_1416ecae0* info = state->info;
            int value;
            if (element->key == info->targetKey
                && element->flagD != 0
                && element->flagC == 0
                && element->id == info->targetId) {
                value = result;
            } else {
                value = 0;
            }
            *state->flag = (uint8_t)value;
            result = (*state->flag == 0);

            ++element;
            if (element >= end) {
                chunk = chunk->next;
                if (chunk != 0) {
                    element = chunk->elements;
                    end = &chunk->elements[16];
                }
            }
        } while (remaining != 0);
    }

    return result;
}
}   // namespace f4m_1416ecae0

// @f4 0x1416ece10
// `anonymous namespace'::LoadStringHelper<BSStaticStringT<260> >   animationspeedinformation.cpp:410
namespace f4m_1416ece20 {
class Stream_1416ece20
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual int64_t Read(void* buffer, uint64_t size);     // +0x28

    void LoadStringHelper_2(void* out);

    int64_t position;                                      // 0x08
};

struct ScrapBuffer_1416ece20
{
    void* data;
};

void MemoryManager_AutoScrapBuffer_dtor(ScrapBuffer_1416ece20* self) throw();

void MemoryManager_AutoScrapBuffer_ctor(ScrapBuffer_1416ece20* self, uint32_t size, uint32_t alignment) throw();

void BSStringT_op_add(void* out, const char* text) throw();
extern const char DAT_142c4bb83[];

void Stream_1416ece20::LoadStringHelper_2(void* out)
{
    uint8_t length = 0;
    position += Read(&length, 1);
    if (!length)
    {
        BSStringT_op_add(out, DAT_142c4bb83);
        return;
    }
    ScrapBuffer_1416ece20 buffer;
    MemoryManager_AutoScrapBuffer_ctor(&buffer, length, 8);
    char* data = (char*)buffer.data;
    uint32_t n = length;
    position += Read(data, n);
    BSStringT_op_add(out, data);
    MemoryManager_AutoScrapBuffer_dtor(&buffer);
}
}   // namespace f4m_1416ece20

// @f4 0x1416ecf70
// NiBinaryStreamLoad<unsigned char>   nibinaryloadsave.h:36
namespace f4m_1416ecf80 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Op(void* apBuffer, unsigned __int64 auiSize);
	__int64 iPos;
};

void NiBinaryStreamLoad_f(Stream* apThis, void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, auiCount);
}
}   // namespace f4m_1416ecf80

// @f4 0x1416ecf90
// NiBinaryStreamSave<char>   nibinaryloadsave.h:92
namespace f4m_1416ecfa0 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual __int64 Op(const void* apBuffer, unsigned __int64 auiSize);
	__int64 iPos;
};

void NiBinaryStreamSave_f(Stream* apThis, const void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, auiCount);
}
}   // namespace f4m_1416ecfa0

// @f4 0x1416ecfb0
// NiBinaryStreamSave<unsigned char>   nibinaryloadsave.h:92
namespace f4m_1416ecfc0 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual __int64 Op(const void* apBuffer, unsigned __int64 auiSize);
	__int64 iPos;
};

void NiBinaryStreamSave_2(Stream* apThis, const void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, auiCount);
}
}   // namespace f4m_1416ecfc0

// @f4 0x1416ed050
// QuickSort<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,TupleUtils::FirstObjectSortingFunctor<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSScrapArrayAllocator>   bstarrayalg.inl:99
namespace f4m_1416ed060 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_f(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_f(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive(list, context, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_f(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                ArrayQuickSortRecursive_f(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_1416ed060

// @f4 0x1416ed0d0
// `anonymous namespace'::SaveStringHelper<BSStaticStringT<260> >   animationspeedinformation.cpp:399
namespace f4m_1416ed0e0 {
class NiBinaryStream
{
public:
    struct BufferInfo;
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(__int64 aiNumBytes) = 0;
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& arInfo);
    unsigned __int64 Write(const void* apBuffer, unsigned int auiBytes) { unsigned __int64 uiWritten = DoWrite(apBuffer, auiBytes); m_uiAbsoluteCurrentPos += uiWritten; return uiWritten; }
protected:
    virtual unsigned __int64 DoRead(void* apBuffer, unsigned __int64 auiBytes) = 0;
    virtual unsigned __int64 DoWrite(const void* apBuffer, unsigned __int64 auiBytes) = 0;
public:
    unsigned __int64 m_uiAbsoluteCurrentPos;
};

extern const char DAT_142c4bb83[];   // the empty string

template <class T, int N>
class FixedLengthMemoryManagementPol
{
public:
    T pMemberString[N];
};

template <class T, int N, template <class, int> class Policy>
class BSStringT : public Policy<T, N>
{
public:
    unsigned int length() const { if (sLen == 0xFFFF) return static_cast<unsigned int>(strlen(pString)); return sLen; }
    const T* c_str() const { return pString ? pString : DAT_142c4bb83; }
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

template <int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol> {};

namespace
{
    template <class T> void SaveStringHelper(NiBinaryStream& arStream, const T& arStringC);

    // Writes the string's length plus one as a byte (0 for an empty string), then the characters and the terminator.
    // src: PC_PDB_2019 0x1416ed0e0
    template <> void SaveStringHelper<BSStaticStringT<260> >(NiBinaryStream& arStream, const BSStaticStringT<260>& arStringC)
    {
        unsigned char ucsize = arStringC.length() ? static_cast<unsigned char>(arStringC.length() + 1) : 0;
        arStream.Write(&ucsize, 1);
        if (ucsize)
            arStream.Write(arStringC.c_str(), ucsize);
    }
}
}   // namespace f4m_1416ed0e0

// @f4 0x1416ed1a0
// `anonymous namespace'::SaveStringHelper<BSFixedString>   animationspeedinformation.cpp:399
namespace f4m_1416ed1b0 {
extern "C" int BSFixedString_QLength(void* self);
extern "C" void* BSFixedString_QString(void* self);

struct Cls_1416ed1b0 {
    void** vtbl;
    uint8_t unk08[8];
};

extern "C" void SaveStringHelper_f(Cls_1416ed1b0* self, void* arg)
{
    uint8_t flag;
    if (BSFixedString_QLength(arg)) {
        flag = static_cast<uint8_t>(BSFixedString_QLength(arg) + 1);
    } else {
        flag = 0;
    }
    void** vtbl = self->vtbl;
    uint64_t r = reinterpret_cast<uint64_t(*)(void*, uint8_t*, uint32_t)>(vtbl[6])(self, &flag, 1);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 8) += r;
    if (flag != 0) {
        void* p = BSFixedString_QString(arg);
        void** vtbl2 = self->vtbl;
        uint64_t r2 = reinterpret_cast<uint64_t(*)(void*, void*, uint32_t)>(vtbl2[6])(self, p, flag);
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 8) += r2;
    }
}
}   // namespace f4m_1416ed1b0

// @f4 0x1416ed220
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFix   bstscattertable.h:438
namespace f4m_1416ed230 {
struct FixedStr_1416ed230 {
    const void* pData;
};

extern "C" void BSFixedString_ctor_2(FixedStr_1416ed230* dst, const FixedStr_1416ed230* src);

struct RefObj_1416ed230 {
    virtual ~RefObj_1416ed230();
    volatile long refCount;
};

struct SmartPtr_1416ed230 {
    RefObj_1416ed230* ptr;

    __forceinline void InitFrom(const SmartPtr_1416ed230& o) {
        ptr = o.ptr;
        if (o.ptr) {
            _InterlockedIncrement(&o.ptr->refCount);
        }
    }

    __forceinline void Assign(const SmartPtr_1416ed230& o) {
        RefObj_1416ed230* old = ptr;
        RefObj_1416ed230* np = o.ptr;
        if (np != old) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old && (_InterlockedExchangeAdd(&old->refCount, -1) - 1) == 0) {
                delete old;
            }
        }
    }
};

struct ScatterEntry_1416ed230;
struct ScatterTable_1416ed230;

extern "C" void BSTScatterTableKernel_ConstructEntry(ScatterEntry_1416ed230* dst, ScatterEntry_1416ed230* next, const FixedStr_1416ed230* key, const SmartPtr_1416ed230* value);
extern ScatterEntry_1416ed230* BSTScatterTableKernel_GetNewEntry(ScatterTable_1416ed230* table, ScatterEntry_1416ed230* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry_1416ed230 {
    FixedStr_1416ed230 key;
    SmartPtr_1416ed230 value;
    ScatterEntry_1416ed230* next;

    __forceinline ScatterEntry_1416ed230(ScatterEntry_1416ed230* nextEntry, const FixedStr_1416ed230& newKey, const SmartPtr_1416ed230& newValue) {
        BSFixedString_ctor_2(&key, &newKey);
        value.InitFrom(newValue);
        next = nextEntry;
    }
};

struct ScatterTable_1416ed230 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1416ed230* sentinel;

    bool SetAt(ScatterEntry_1416ed230* entries, uint32_t hash, const FixedStr_1416ed230* key, const SmartPtr_1416ed230* value);
};

// src: PC_PDB_2019 0x1416ed230
bool ScatterTable_1416ed230::SetAt(ScatterEntry_1416ed230* entries, uint32_t hash, const FixedStr_1416ed230* key, const SmartPtr_1416ed230* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1416ed230* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1416ed230(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1416ed230* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value.Assign(*value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1416ed230* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_1416ed230* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1416ed230), entry, sizeof(ScatterEntry_1416ed230));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1416ed230

// @f4 0x1416ed3d0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixed   bstscattertable.h:1058
namespace f4m_1416ed3e0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1416ed3e0

// @f4 0x1416ed7d0
// BSScrapArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed> >::~BSScrapArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed> >
namespace f4m_1416ed7e0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1416ed7e0

// @f4 0x1416edd80
// AnimationSpeedContour::`scalar deleting destructor'
namespace f4m_1416edd90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void AnimationSpeedContour_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AnimationSpeedContour_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AnimationSpeedContour_dtor(apArg1, apArg2);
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
}   // namespace f4m_1416edd90

// @f4 0x1416ee100
// BSTCreateFactoryManager<BSFixedString,AnimationSpeedContour,32>::Create   bstcreatefactory.h:79
namespace f4m_1416ee110 {
struct BSFixedString;
struct AnimationSpeedContourManager;
struct AnimationSpeedContour;

struct AnimationSpeedContourVTable {
    void* destructor;
    AnimationSpeedContour* (__fastcall *Create)(AnimationSpeedContour* contour);  // src: PDB 1.10.155
};

struct AnimationSpeedContour {
    AnimationSpeedContourVTable* vftable;
};

AnimationSpeedContourManager* BSTSingletonImplicit_QInstance();  // BSTSingletonImplicit<...>::QInstance  // src: PDB 1.10.155
AnimationSpeedContour* BSTFactoryManager_GetFactory(AnimationSpeedContourManager* manager, const BSFixedString* identifier);  // BSTFactoryManager<...>::GetFactory  // src: PDB 1.10.155

// BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32>::Create  // src: PDB 1.10.155
AnimationSpeedContour* BSTCreateFactoryManager_Create(const BSFixedString* arIdentifier)
{
    AnimationSpeedContour* contour = BSTFactoryManager_GetFactory(BSTSingletonImplicit_QInstance(), arIdentifier);
    AnimationSpeedContour* result = contour;
    if (contour != nullptr)
        result = contour->vftable->Create(contour);
    return result;
}
}   // namespace f4m_1416ee110

// @f4 0x1416ee270
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<BSFixedString,BSTSmartPointer<AnimationSpeedContour,BSTSmar   bsthashmap.h:211
namespace f4m_1416ee280 {
struct HashTable;

void BSCRC32_GenerateCRC(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(hash, key, 0);
        return BSTScatterTableKernel_GetAt(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_1416ee280

// @f4 0x142ae0d70
// `anonymous namespace'::`dynamic initializer for 'fMaxDirectionAngleDifferenceToConsiderForSpeedSC''   animationspeedinformation.cpp:18
namespace f4m_142ae0d80 {
extern float DEG_90_f;
extern float fMaxDirectionAngleDifferenceToConsiderForSpeedSC_f;

void init_fMaxDirectionAngleDifferenceToConsiderForSpeedSC()
{
    fMaxDirectionAngleDifferenceToConsiderForSpeedSC_f = DEG_90_f;
}
}   // namespace f4m_142ae0d80
