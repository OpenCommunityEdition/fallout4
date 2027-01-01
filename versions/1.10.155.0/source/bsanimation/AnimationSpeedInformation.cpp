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

// @f4 0x1416eb4c0
// AnimationSpeedInformationTypes::RequestedSpeed::RequestedSpeed   animationspeedinformation.cpp:33
namespace f4m_1416eb4d0 {
struct Integer {
    int value;
};

Integer* AnimationSpeedInformationTypes_RequestedSpeed_ctor(Integer* integer)
{
    integer->value = 0;
    return integer;
}
}   // namespace f4m_1416eb4d0

// @f4 0x1416eb4d0
// AnimationSpeedInformationTypes::RequestedSpeed::RequestedSpeed   animationspeedinformation.cpp:38
namespace f4m_1416eb4e0 {
struct Object_1416eb4e0
{
    Object_1416eb4e0* AnimationSpeedInformationTypes_RequestedSpeed_ctor_2(float value);

    float value; // 0x00
};

// Constructor.
Object_1416eb4e0* Object_1416eb4e0::AnimationSpeedInformationTypes_RequestedSpeed_ctor_2(float value)
{
    this->value = value;
    return this;
}
}   // namespace f4m_1416eb4e0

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

// @f4 0x1416ec660
// BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment,BSTObjectArenaScrapAlloc,16>::Add<BSFixedString const &,int const >   bstobjectarena.h:207
namespace f4m_1416ec670 {
struct ObjectHandle
{
    void* object;
};

struct ObjectEntry
{
    ObjectHandle handle;
    uint32_t key;
    bool removed;
    bool active;
};

struct EntryPool
{
    void* allocator;
    void* allocationContext;
    void** tailLink;
    void* currentBlock;
    void* freeBlocks;
    ObjectEntry* nextEntry;
    void* firstBlock;
    uint32_t entryCount;
};

ObjectEntry* BSTObjectArena_Reserve(EntryPool* pool);
ObjectHandle* BSFixedString_ctor_2(ObjectHandle* target, const ObjectHandle* source);

uint32_t BSTObjectArena_Add(EntryPool* pool, const ObjectHandle& handle, uint32_t key)
{
    ObjectEntry* entry = BSTObjectArena_Reserve(pool);
    if (entry)
    {
        BSFixedString_ctor_2(&entry->handle, &handle);
        entry->key = key;
        entry->removed = false;
        entry->active = true;
    }
    return pool->entryCount - 1;
}
}   // namespace f4m_1416ec670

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

// @f4 0x1416ec8b0
// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSScrapArrayAllocator>::ConstructItems<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed> const &>   bstarray.inl:1352
namespace f4m_1416ec8c0 {
class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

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
// src: PC_PDB_2019 0x1416ec8c0
void BSTArray<Entry, BSScrapArrayAllocator>::ConstructItems<const Entry&>(
    unsigned aiStartIndex, unsigned aiCount, const Entry& aP0)
{
    Entry* next = static_cast<Entry*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Entry(aP0);
}
}   // namespace f4m_1416ec8c0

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

// @f4 0x1416ecb70
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<AnimationSpeedContour> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBas   bstscattertable.h:342
namespace f4m_1416ecb80 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_2(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_2(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_1416ecb80

// @f4 0x1416ecbe0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFix   bstscattertable.h:342
namespace f4m_1416ecbf0 {
// BSTScatterTableKernel_GetAt: looks a 64-bit key up in the chain of the bucket of the given hash in a scatter table; when it is
// there, assigns its value (a reference-counted pointer) to the caller's. Returns whether it was found.
// The table is a private stand-in of BSTScatterTable (field names after CommonLibF4 BSTHashMap.h); the counted object
// and its pointer are private stand-ins (BSTSmartPointer-style: the last release deletes the object).

class RefCounted
{
public:
    virtual ~RefCounted();

    long refCount;
};

template <class T>
class CountedPointer
{
public:
    CountedPointer& operator=(T* ptr)
    {
        T* old = _ptr;
        if (ptr != old)
        {
            if (ptr)
                _InterlockedIncrement(&ptr->refCount);
            _ptr = ptr;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }

    CountedPointer& operator=(const CountedPointer& other) { return *this = other._ptr; }

    T* _ptr;
};

class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        CountedPointer<RefCounted> value;
        Entry* next;
    };

    bool BSTScatterTableKernel_GetAt(Entry* table, uint32_t hash, const uint64_t& key, CountedPointer<RefCounted>& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
};

bool ScatterTable::BSTScatterTableKernel_GetAt(Entry* table, uint32_t hash, const uint64_t& key,
                                 CountedPointer<RefCounted>& value) const
{
    Entry* result = 0;
    if (table)
    {
        Entry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace f4m_1416ecbf0

// @f4 0x1416ecc80
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<AnimationSpeedContour> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<   bstscattertable.h:962
namespace f4m_1416ecc90 {
// BSTScatterTableBase_KillTable_2: empties a scatter table keyed by fixed strings that keeps its entries in a fixed block inside the
// table: hands each entry in use (its key and value) to the callback, marks it free and destroys its key; when asked,
// also lets go of the entry block. Every slot is free afterwards. The table is a private stand-in of BSTScatterTable
// (field names after CommonLibF4 BSTHashMap.h); BSFixedString's destructor is bound by name.

class BSFixedString
{
public:
    ~BSFixedString();

    uint8_t unknown000[0x8];
};

class ScatterTable
{
public:
    struct Pair
    {
        BSFixedString key;
        void* value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    typedef void (*EntryCallback)(BSFixedString* key, void** value);

    void BSTScatterTableBase_KillTable_2(EntryCallback callback, bool release);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    unsigned char unknown010[0x308];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_KillTable_2(EntryCallback callback, bool release)
{
    if (entries)
    {
        Entry* entry = entries;
        uint32_t count = capacity;
        while (count--)
        {
            if (entry->next)
            {
                callback(&entry->pair.key, &entry->pair.value);
                entry->next = 0;
                entry->pair.~Pair();
            }
            ++entry;
        }
        if (release)
        {
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeIndex = capacity;
}
}   // namespace f4m_1416ecc90

// @f4 0x1416ecd20
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixed   bstscattertable.h:962
namespace f4m_1416ecd30 {
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;  // 00
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// An intrusively reference-counted object with a virtual destructor.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();

    volatile long refCount;  // 08
};

// Smart pointer that releases its object when the last reference goes away.
struct RefCountedPtr_1416ecd30
{
    RefCountedObject* object;

    ~RefCountedPtr_1416ecd30()
    {
        RefCountedObject* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0) {
            delete current;
        }
    }
};

// One slot of a hash table keyed by string.
struct HashEntry
{
    BSFixedString key;    // 00
    RefCountedPtr_1416ecd30 value;  // 08
    HashEntry* next;      // 10
};

typedef void (*HashEntryVisitor)(HashEntry* entry, RefCountedPtr_1416ecd30* value);

// String-keyed hash table of reference-counted objects.
struct HashTable
{
    uint32_t pad00;       // 00
    uint32_t capacity;    // 04
    uint32_t free;        // 08
    uint32_t good;        // 0C
    HashEntry* sentinel;  // 10
    uint64_t pad18;       // 18
    HashEntry* entries;   // 20
};

// Destroys every used slot (after handing it to the visitor) and optionally releases the slot storage.
void BSTScatterTableBase_KillTable(HashTable* table, HashEntryVisitor visitor, bool release)
{
    HashEntry* entry = table->entries;
    if (entry) {
        uint32_t count = table->capacity;
        while (count) {
            --count;
            if (entry->next) {
                visitor(entry, &entry->value);
                RefCountedObject* object = entry->value.object;
                entry->next = 0;
                if (object && _InterlockedDecrement(&object->refCount) == 0) {
                    delete object;
                }
                entry->key.~BSFixedString();
            }
            ++entry;
        }
        if (release) {
            HashEntry* storage = table->entries;
            GetMemoryManager().Deallocate(storage, false);
            table->capacity = 0;
            table->entries = 0;
        }
    } else {
        table->capacity = 0;
    }
    table->free = table->capacity;
    table->good = table->capacity;
}
}   // namespace f4m_1416ecd30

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

// @f4 0x1416ecfd0
// NiStreamLoadBinary<char>   nibinarystream.h:158
namespace f4m_1416ecfe0 {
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

void NiStreamLoadBinary_f(Stream* apThis, void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, auiCount);
}
}   // namespace f4m_1416ecfe0

// @f4 0x1416ecff0
// NiStreamLoadBinary<unsigned char>   nibinarystream.h:151
namespace f4m_1416ed000 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;

    void NiStreamLoadBinary_2(void* buffer);
};

// Reads 1 bytes and moves on by what was read.
void Stream::NiStreamLoadBinary_2(void* buffer)
{
    position += Read(buffer, 1);
}
}   // namespace f4m_1416ed000

// @f4 0x1416ed010
// NiStreamSaveBinary<char const >   nibinarystream.h:171
namespace f4m_1416ed020 {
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

void NiStreamSaveBinary_f(Stream* apThis, const void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, auiCount);
}
}   // namespace f4m_1416ed020

// @f4 0x1416ed030
// NiStreamSaveBinary<unsigned char>   nibinarystream.h:164
namespace f4m_1416ed040 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;

    void NiStreamSaveBinary_2(void* buffer);
};

// Reads 1 bytes and moves on by what was read.
void Stream::NiStreamSaveBinary_2(void* buffer)
{
    position += Read(buffer, 1);
}
}   // namespace f4m_1416ed040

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

// @f4 0x1416ed460
// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSTArrayHeapAllocator>::BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1416ed470 {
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
RecordArray* BSTArray_ctor_2(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_1416ed470

// @f4 0x1416ed5e0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount> >::BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<AnimationSpeedCon   bstscattertable.h:1611
namespace f4m_1416ed5f0 {
extern "C" void BSFixedString_ctor_2(void* self);

struct Cls_1416ed5f0 {
    void* vtable;
    void* ref;
};

struct RefCounted_1416ed5f0 {
    uint64_t unk00;
    volatile long refCount;
};

extern "C" Cls_1416ed5f0* BSTScatterTableDefaultKVStorage_ctor(Cls_1416ed5f0* self, void* a2, void** src)
{
    BSFixedString_ctor_2(self);
    self->ref = *src;
    void* p = *src;
    if (p != nullptr) {
        _InterlockedIncrement(&static_cast<RefCounted_1416ed5f0*>(p)->refCount);
    }
    return self;
}
}   // namespace f4m_1416ed5f0

// @f4 0x1416ed620
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BSTSmartPointer<Animatio   bstscattertable.h:70
namespace f4m_1416ed630 {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct BSFixedString_140de1590 {
    void* data;
};

struct RefCounted_140de1590 {
    void** vtable;
    volatile long refCount;
};

struct Target_140de1590 {
    BSFixedString_140de1590 str;
    RefCounted_140de1590* ptr;
    void* unk10;
};

extern "C" Target_140de1590* BSTScatterTableEntry_ctor(Target_140de1590* self, void* param_rdx, const void* param_r8, RefCounted_140de1590** param_r9)
{
    BSFixedString_ctor_2(&self->str, param_r8);
    RefCounted_140de1590* obj = *param_r9;
    self->ptr = obj;
    RefCounted_140de1590* obj2 = *param_r9;
    if (obj2 != nullptr) {
        _InterlockedIncrement(&obj2->refCount);
    }
    self->unk10 = param_rdx;
    return self;
}
}   // namespace f4m_1416ed630

// @f4 0x1416ed760
// AnimationSpeedInformationTypes::AnimationStateAdjustment::AnimationStateAdjustment   animationspeedinformation.h:115
namespace f4m_1416ed770 {
void BSFixedString_ctor_2(void* object, void* source);

struct Object_1416ed770 {
    void* unk00;          // 00
    unsigned int value;   // 08
    unsigned char flagA;  // 0c
    unsigned char flagB;  // 0d
};

// src: reasoned; copies the base part (BSFixedString_ctor_2), then clears the value and flags; returns the object. Name unknown.
Object_1416ed770* AnimationSpeedInformationTypes_AnimationStateAdjustment_ctor(Object_1416ed770* object, void* source)
{
    BSFixedString_ctor_2(object, source);
    object->value = 0;
    object->flagA = 0;
    object->flagB = 0;
    return object;
}
}   // namespace f4m_1416ed770

// @f4 0x1416ed790
// AnimationSpeedInformationTypes::AnimationStateAdjustment::AnimationStateAdjustment   animationspeedinformation.h:112
namespace f4m_1416ed7a0 {
// A shared, interned game string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    void* data;
};

namespace AnimationSpeedInformationTypes {
// Two flags: not applied yet, enabled.  src: reasoned (stored as one 16-bit 0x100)
struct AdjustmentFlags {
    AdjustmentFlags() : applied(false), enabled(true) {}

    bool applied;
    bool enabled;
};

// A speed adjustment for one animation state.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct AnimationStateAdjustment {
    AnimationStateAdjustment(const BSFixedString& stateName, int adjustment);

    BSFixedString stateName;
    int adjustment;
    AdjustmentFlags flags;
};

// src: modding community (Buffout 4 PDB)
AnimationStateAdjustment::AnimationStateAdjustment(const BSFixedString& stateName, int adjustment) :
    stateName(stateName), adjustment(adjustment)
{
}
}
}   // namespace f4m_1416ed7a0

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

// @f4 0x1416ed800
// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1416ed810 {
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

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1416ed810

// @f4 0x1416ed830
// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1416ed840 {
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed;  // BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1416ed840

// @f4 0x1416ed930
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<AnimationSpeedContour> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<   bstscattertable.h:1024
namespace f4m_1416ed940 {
struct NamedScatterEntry;

// One slot of the table: a BSFixedString key, its value and the chain link.
struct NamedScatterEntry {
    const char* key;
    void* value;
    NamedScatterEntry* next;
};

// A scatter table keyed by BSFixedString whose slots live in a fixed inline buffer.
struct NamedScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    char storage[0x308];
    NamedScatterEntry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_2(NamedScatterEntry* entry, void** value);
void BSFixedString_dtor(NamedScatterEntry* key);  // BSFixedString destructor

// src: reasoned name (destroys every used slot and empties the table)
void BSTScatterTableBase_dtor(NamedScatterTable* table)
{
    NamedScatterEntry* entry = table->entries;
    if (entry) {
        uint32_t count = table->capacity;
        while (count) {
            --count;
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->value);
                entry->next = 0;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }
        table->capacity = 0;
        table->free = 0;
        table->entries = 0;
        table->lastFree = 0;
    } else {
        table->capacity = 0;
        table->free = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_1416ed940

// @f4 0x1416ed9f0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<AnimationSpeedCo
namespace f4m_1416eda00 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x8.  src: reasoned name
struct Holder {
    char unknown000[0x8];
    RefObject* object;

    void BSTScatterTableDefaultKVStorage_dtor();
};

void BSFixedString_dtor(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::BSTScatterTableDefaultKVStorage_dtor()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    BSFixedString_dtor(this);
}
}   // namespace f4m_1416eda00

// @f4 0x1416eda30
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<BSFixedString,BSTSmartPointer<Animati   bstscattertable.h:73
namespace f4m_1416eda40 {
struct SharedObject {
    virtual void Destroy(unsigned flags);
    volatile long references;
};

struct FixedString {
    const char* text;
};

struct NamedResource {
    FixedString name;
    SharedObject* object;
    void* cachedData;
};

extern "C" void BSFixedString_dtor(FixedString*);

void BSTScatterTableEntry_dtor(NamedResource* resource)
{
    resource->cachedData = 0;
    SharedObject* object = resource->object;
    if (object && _InterlockedDecrement(&object->references) == 0)
        object->Destroy(1);
    BSFixedString_dtor(&resource->name);
}
}   // namespace f4m_1416eda40

// @f4 0x1416edad0
// BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1416edae0 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted1416edae0 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer1416edae0 {
    RefCounted1416edae0* object;

    SmartPointer1416edae0* BSTSmartPointer_op_assign(const SmartPointer1416edae0& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer1416edae0* SmartPointer1416edae0::BSTSmartPointer_op_assign(const SmartPointer1416edae0& other)
{
    RefCounted1416edae0* newObject = other.object;
    RefCounted1416edae0* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_1416edae0

// @f4 0x1416edb10
// BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1416edb20 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_op_assign_2(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_op_assign_2(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_1416edb20

// @f4 0x1416edc30
// BSTScatterTableEntry<BSFixedString,IBSTCreator<AnimationSpeedContour> const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1416edc40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace f4m_1416edc40

// @f4 0x1416edc90
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1416edca0 {
struct MemoryManager;
struct FixedString;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);
void BSFixedString_dtor(FixedString* string);

struct FixedString
{
    const char* data;
};

struct SharedObject
{
    virtual void* Destroy(uint32_t flags);

    long referenceCount;

    void Release()
    {
        if (_InterlockedDecrement(&referenceCount) == 0)
            Destroy(1);
    }
};

struct NamedObject
{
    FixedString name;
    SharedObject* object;
    void* association;

    NamedObject* BSTScatterTableEntry_scalar_deleting_destructor_2(uint32_t destructionFlags);
};

NamedObject* NamedObject::BSTScatterTableEntry_scalar_deleting_destructor_2(uint32_t destructionFlags)
{
    association = 0;
    if (object)
        object->Release();
    BSFixedString_dtor(&name);
    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1416edca0

// @f4 0x1416edd10
// BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_1416edd20 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

struct ReferencedObject;
struct ReferencedObjectDispatch
{
    void (*Destroy)(ReferencedObject* object, uint32_t deleteFlags);
};

struct ReferencedObject
{
    const ReferencedObjectDispatch* dispatch;
    volatile long referenceCount;
};

struct ObjectReference
{
    ReferencedObject* object;

    void Release()
    {
        ReferencedObject* current = object;
        if (current && !_InterlockedDecrement(&current->referenceCount))
            current->dispatch->Destroy(current, 1);
    }

    ObjectReference* BSTSmartPointer_scalar_deleting_destructor(uint32_t deleteFlags);
};

ObjectReference* ObjectReference::BSTSmartPointer_scalar_deleting_destructor(uint32_t deleteFlags)
{
    Release();
    if (deleteFlags & 1)
        ReleaseMemory(this);
    return this;
}
}   // namespace f4m_1416edd20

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

// @f4 0x1416eddf0
// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1416ede00 {
// The same machine code as BSTArray<BSTPoint2<int,BSTPointDefaultOps<int>>,BSScrapArrayAllocator>::Add(BSTPoint2<int,BSTPointDefaultOps<int>>&) (0x140d4ada0); the declarations below are named after that copy's types.

// BSTPoint2<int,BSTPointDefaultOps<int>>
struct BSTPoint2IntBSTPointDefaultOpsInt {
    BSTPoint2IntBSTPointDefaultOpsInt(const BSTPoint2IntBSTPointDefaultOpsInt& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};
class ScrapHeap;

// BSTArray<BSTPoint2<int,BSTPointDefaultOps<int>>, BSScrapArrayAllocator>
struct BSTPoint2IntBSTPointDefaultOpsIntArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t BSTArray_Add(const BSTPoint2IntBSTPointDefaultOpsInt& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTPoint2IntBSTPointDefaultOpsIntArrayScrap::BSTArray_Add(const BSTPoint2IntBSTPointDefaultOpsInt& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTPoint2IntBSTPointDefaultOpsInt));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTPoint2IntBSTPointDefaultOpsInt*>(data)[index]) BSTPoint2IntBSTPointDefaultOpsInt(item);
    }
    return index;
}
}   // namespace f4m_1416ede00

// @f4 0x1416ede60
// BSTArray<BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1416ede70 {
struct Counted {
    uint64_t field_00;
    uint32_t refCount;
};

struct CountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_2(CountedArray* array, Counted** value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        Counted** slot = &static_cast<Counted**>(array->allocator.data)[index];
        if (slot) {
            *slot = *value;
            if (*value) {
                _InterlockedIncrement(reinterpret_cast<long*>(&(*value)->refCount));
            }
        }
    }
    return index;
}
}   // namespace f4m_1416ede70

// @f4 0x1416eded0
// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1416edee0 {
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed;  // BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>
class ScrapHeap;

// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>, BSScrapArrayAllocator>
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>) */);
}
}   // namespace f4m_1416edee0

// @f4 0x1416edf10
// BSTArray<BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1416edf20 {
struct BSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_1416edf20

// @f4 0x1416edf50
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1416edf60 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1416edf60

// @f4 0x1416edfa0
// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1416edfb0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1416edfb0

// @f4 0x1416edfd0
// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1416edfe0 {
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed;  // BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>

// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1416edfe0

// @f4 0x1416ee000
// BSTArray<BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1416ee010 {
struct RefCounted
{
    virtual void DeleteThis(uint32_t freeMemory);
    volatile long refCount;
};

struct RefArray
{
    RefCounted** entries;
    uint32_t unknown08;
    uint32_t unknown0c;
    uint32_t count;

    void BSTArray_Clear_2(bool freeStorage);
};

void BSTArrayHeapAllocator_Deallocate(RefArray* array);

// Releases every reference held by the array, optionally freeing its storage, and empties it.
void RefArray::BSTArray_Clear_2(bool freeStorage)
{
    RefCounted** entry = entries;
    if (entry)
    {
        if (count)
        {
            size_t remaining = count;
            do
            {
                RefCounted* object = *entry;
                if (object && _InterlockedDecrement(&object->refCount) == 0)
                {
                    object->DeleteThis(1);
                }
                ++entry;
                --remaining;
            } while (remaining);
        }
        if (freeStorage)
        {
            BSTArrayHeapAllocator_Deallocate(this);
        }
        count = 0;
    }
}
}   // namespace f4m_1416ee010

// @f4 0x1416ee0b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFix   bstscattertable.h:209
namespace f4m_1416ee0c0 {
struct RefCounted
{
    uint8_t unknown000[8];
    long refCount;
};

struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void BSFixedString_ctor_2(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void BSTScatterTableKernel_ConstructEntry(TargetObject* object, void* value, void* context, RefCounted** source)
{
    if (object == NULL)
        return;
    BSFixedString_ctor_2(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement(&(*source)->refCount);
    object->unknown010 = value;
}
}   // namespace f4m_1416ee0c0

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

// @f4 0x1416ee150
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1416ee160 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1416ee160

// @f4 0x1416ee1b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFix   bstscattertable.h:211
namespace f4m_1416ee1c0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};
inline void* operator new(unsigned __int64, void* apWhere) throw()
{
	return apWhere;
}

void BSTScatterTableKernel_DestructEntry(void** apThis)
{
	apThis[2] = 0;
	RefCounted* pObject = static_cast<RefCounted*>(apThis[1]);
	if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
		pObject->Dtor(1);
	reinterpret_cast<BSFixedString*>(apThis)->~BSFixedString();
}
}   // namespace f4m_1416ee1c0

// @f4 0x1416ee210
// BSTArray<BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1416ee220 {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray_1416ee220
{
    NiRefObject** data;  // 00
};

void BSTArray_DestructItems(RefObjectPtrArray_1416ee220* a_array, uint32_t a_start, uint32_t a_count)
{
    NiRefObject** iter = a_array->data + a_start;
    for (uint32_t i = 0; i < a_count; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}
}   // namespace f4m_1416ee220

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

// @f4 0x1416ee2d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<AnimationSpeedContour> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBas   bstscattertable.h:301
namespace f4m_1416ee2e0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_3(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_3(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1416ee2e0

// @f4 0x1416ee330
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFix   bstscattertable.h:301
namespace f4m_1416ee340 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_4(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_4(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1416ee340

// @f4 0x1416ee390
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<AnimationSpeedContour> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<   bstscattertable.h:1133
namespace f4m_1416ee3a0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_1416ee3a0 { uint64_t key; void* value; Entry_1416ee3a0* next; };

struct Table_1416ee3a0 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1416ee3a0* sentinel;
    uint8_t pad18[0x300];
    Entry_1416ee3a0* entries;

    __forceinline Entry_1416ee3a0* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_1416ee3a0* result = 0;
        if (entries) {
            Entry_1416ee3a0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table get: copies the mapped value out when the key is present)
bool ScatterTableGet_1416ee3a0(Table_1416ee3a0* table, const uint64_t& key, void*& value)
{
    Entry_1416ee3a0* entry = table->find(key);
    bool found = entry != 0;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace f4m_1416ee3a0

// @f4 0x1416ee430
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixed   bstscattertable.h:1133
namespace f4m_1416ee440 {
// Real name: BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,
// BSTSmartPointer<AnimationSpeedContour>, ...>, 8>::GetAtImpl  // src: PDB 1.10.155

struct AnimationSpeedContour;

struct SmartPtr {
	void* object;
};

struct ScatterTableBase {
	char pad[0x20];
	void* pTable;
};

// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t data, uint32_t seed);

// BSTScatterTableKernel<...>::GetAt<BSTSmartPointer<AnimationSpeedContour> >  // src: PDB 1.10.155
bool BSTScatterTableKernel_GetAt(ScatterTableBase* table, void* pTable, uint32_t hash,
	const BSFixedString* key, SmartPtr* value);

bool BSTScatterTableBase_GetAtImpl(ScatterTableBase* self, const BSFixedString* aKey, SmartPtr* aValue) {
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, (uint64_t)aKey->pData, 0);
	return BSTScatterTableKernel_GetAt(self, self->pTable, hash, aKey, aValue);
}
}   // namespace f4m_1416ee440

// @f4 0x1416ee490
// BSTFactoryManager<BSFixedString,IBSTCreator<AnimationSpeedContour>,32,BSTSingletonImplicit>::GetFactory   bstfactory.h:124
namespace f4m_1416ee4a0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_1416ee4a0 { uint64_t key; void* value; Entry_1416ee4a0* next; };

struct Table_1416ee4a0 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1416ee4a0* sentinel;
    uint8_t pad18[0x300];
    Entry_1416ee4a0* entries;

    __forceinline Entry_1416ee4a0* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_1416ee4a0* result = 0;
        if (entries) {
            Entry_1416ee4a0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_1416ee4a0 {
    uint8_t pad0[0x8];
    Table_1416ee4a0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_1416ee4a0(Owner_1416ee4a0* table, const uint64_t& key)
{
    void* value = 0;
    Entry_1416ee4a0* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_1416ee4a0

// @f4 0x1416ee520
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFix   bstscattertable.h:236
namespace f4m_1416ee530 {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_1416ee530

// @f4 0x1416ee600
// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1416ee610 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1416ee610 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1416ee610::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1416ee610

// @f4 0x1416ee660
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<AnimationSpeedContour> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBas   bstscattertable.h:148
namespace f4m_1416ee670 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_1416ee670

// @f4 0x1416ee670
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFix   bstscattertable.h:148
namespace f4m_1416ee680 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1416ee680

// @f4 0x1416ee680
// BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<AnimationSpeedContour>,32,BSTSingletonImplicit> >::QInstance   bstsingleton.h:412
namespace f4m_1416ee690 {
// src: PC_PDB_2019 0x1416ee690
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<AnimationSpeedContour>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class AnimationSpeedContour;
class BSFixedString { const char* m_data; };

// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_14382ccd4;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_14382ccd4), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<AnimationSpeedContour>, 32, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_145b03200;
extern uint32_t DAT_145b03538;
extern FactoryInstance DAT_145b03210;
void QInstance_10_destroy_instance();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_145b03200;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_145b03200, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_145b03200;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_145b03538 & 1))
    {
        DAT_145b03538 |= 1;
        new (&DAT_145b03210) FactoryInstance;
        atexit(QInstance_10_destroy_instance);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_145b03200 = 2;
    }
    return DAT_145b03210;
}
}   // namespace f4m_1416ee690

// @f4 0x1416ee800
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixed   bstscattertable.h:916
namespace f4m_1416ee810 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_1416ee810

// @f4 0x1416ee910
// BSTArray<BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1416ee920 {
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
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_1416ee920

// @f4 0x1416ee960
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFix   bstscattertable.h:370
namespace f4m_1416ee970 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1416ee970

// @f4 0x1416eeab0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixed   bstscattertable.h:1077
namespace f4m_1416eeac0 {
struct HashMap_1416eeac0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1416eeac0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1416eeac0* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_1416eeac0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1416eeac0

// @f4 0x142ae0cf0
// `dynamic initializer for 'DEG_120''   bscoremath.h:53
namespace f4m_142ae0d00 {
extern float DEG_1_f;
extern float DEG_120_f;

// Derives one global setting from another at startup.
void init_DEG_120()
{
    DEG_120_f = DEG_1_f * 120.0f;
}
}   // namespace f4m_142ae0d00

// @f4 0x142ae0d10
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ae0d20 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ae0d20

// @f4 0x142ae0d30
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ae0d40 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ae0d40

// @f4 0x142ae0d50
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142ae0d60 {
extern float DEG_1_f;
extern float DEG_90_f;

// Derives one global setting from another at startup.
void init_DEG_90()
{
    DEG_90_f = DEG_1_f * 90.0f;
}
}   // namespace f4m_142ae0d60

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

// @f4 0x142ae0d90
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ae0da0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ae0da0

// @f4 0x142bfc770
// `anonymous namespace'::`dynamic atexit destructor for 'fSameBinAdjustmentFactorS''
namespace f4m_142bfc780 {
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
extern void* DAT_14382ccb8;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fSameBinAdjustment:Animation" (the key of the setting at DAT_14382ccb8)
void DestroyINISetting_fSameBinAdjustment_Animation()
{
	DAT_14382ccb8 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_14382ccb8));
	Setting_dtor(&DAT_14382ccb8);
}
}   // namespace f4m_142bfc780

// @f4 0x142bfc7b0
// `BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<AnimationSpeedContour>,32,BSTSingletonImplicit> >::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142bfc7c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b03218;
void BSTScatterTableBase_dtor(void *object);

void QInstance_10_destroy_instance() { BSTScatterTableBase_dtor(&DAT_145b03218); }
}   // namespace f4m_142bfc7c0
