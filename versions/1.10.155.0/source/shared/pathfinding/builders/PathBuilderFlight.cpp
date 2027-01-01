#include "f4_common.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <algorithm>
#include <type_traits>
#include <new>
#include "BSSpinLock.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "MemoryManager.h"

// @f4 0x14079b3f0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14079b400 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14079b400

// @f4 0x14079b440
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14079b450 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14079b450

// @f4 0x14079b4a0
// <lambda_29b99ba2b8456793b478c4165246fb4a>::operator()   aiprocess.h:1380
namespace f4m_14079b4b0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_29b99ba2_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_14079b4b0

// @f4 0x14079b4d0
// <lambda_214aefa346d83424ce5979675c81a273>::operator()   aiprocess.h:1395
namespace f4m_14079b4e0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_214aefa3_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_14079b4e0

// @f4 0x1407a1000
// PathBuilderFlight::GetMaximumHeightAtLocation   pathbuilderflight.cpp:1574
namespace f4m_1407a1010 {
extern "C" void* BSPathingLocation_GetCell(void* self);

struct Cls_1407a1010 {
    uint8_t unk00[0x10];
};

struct RefCounted_1407a1010 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool PathBuilderFlight_GetMaximumHeightAtLocation(Cls_1407a1010* self, void* a2, float a3, void* a4)
{
    void* r = BSPathingLocation_GetCell(&self->unk00[0x10]);
    RefCounted_1407a1010* rbx = *reinterpret_cast<RefCounted_1407a1010**>(r);
    if (rbx != nullptr) {
        _InterlockedIncrement(&rbx->refCount);
    }
    void* local = nullptr;
    void** vtbl = *reinterpret_cast<void***>(rbx);
    reinterpret_cast<void(*)(void*, void**)>(vtbl[6])(rbx, &local);
    void* rcx = local;
    void** vtbl2 = *reinterpret_cast<void***>(rcx);
    bool result = reinterpret_cast<bool(*)(void*, void*, float, void*)>(vtbl2[2])(rcx, a2, a3, a4);
    RefCounted_1407a1010* rcx2 = static_cast<RefCounted_1407a1010*>(local);
    if (rcx2 != nullptr) {
        if (_InterlockedDecrement(&rcx2->refCount) == 0) {
            void** vtbl3 = *reinterpret_cast<void***>(rcx2);
            reinterpret_cast<void(*)(void*, int)>(vtbl3[3])(rcx2, 1);
        }
    }
    if (_InterlockedDecrement(&rbx->refCount) == 0) {
        void** vtbl4 = *reinterpret_cast<void***>(rbx);
        reinterpret_cast<void(*)(void*, int)>(vtbl4[0])(rbx, 1);
    }
    return result;
}
}   // namespace f4m_1407a1010

// @f4 0x1407a13a0
// PathBuilderFlight::SmoothPositions   pathbuilderflight.cpp:1643
namespace f4m_1407a13b0 {
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
    NiPoint3& operator=(const NiPoint3& point) {
        x=point.x;
        y=point.y;
        z=point.z;
        return *this;
    }
    float x, y, z;
};
class PathingRequestFly;
struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class RefCountPolicy> class BSTSmartPointer {
public:
    T* pPtr;
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }
};
template<class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};
namespace PathBuilderFlight {
    void SmoothPositions(const BSTSmartPointer<PathingRequestFly,BSTSmartPointerIntrusiveRefCount>& aspRequest, BSScrapArray<NiPoint3>& arPositionsA);
}
// src: PC_PDB_2019 0x1407a13b0
void PathBuilderFlight::SmoothPositions(const BSTSmartPointer<PathingRequestFly,BSTSmartPointerIntrusiveRefCount>& aspRequest, BSScrapArray<NiPoint3>& arPositionsA) {
    unsigned int count=arPositionsA.size;
    if (count<=2)
        return;
    const char* request=reinterpret_cast<const char*>(aspRequest.pPtr);
    const NiPoint3 destPos=*reinterpret_cast<const NiPoint3*>(request+0x58);
    const float startHeight=*reinterpret_cast<const float*>(request+0x18);
    if (destPos.z>=startHeight)
        return;
    for (unsigned int index=count-1; index>0; --index) {
        NiPoint3 position=arPositionsA[index];
        const NiPoint3& next=index==arPositionsA.size-1 ? destPos : arPositionsA[index+1];
        if (next.z>position.z) {
            position.z=(next.z+arPositionsA[index-1].z)*0.5f;
            arPositionsA[index]=position;
        }
    }
}
}   // namespace f4m_1407a13b0

// @f4 0x1407a1a60
// PathBuilderFlight::GetMaxSpeeds   pathbuilderflight.cpp:198
namespace f4m_1407a1a70 {
struct QueryData {
    uint32_t queryState[28];
};

struct Point3 {
    float x, y, z;
};

struct ShapeQuery;
typedef bool (*ReadShape)(ShapeQuery*, QueryData&);

struct ShapeQuery {
    struct Dispatch {
        void (*baseOperations[10])();
        ReadShape readShape;
    };
    const Dispatch* dispatch;
};

struct ObjectRefCount {
    virtual ~ObjectRefCount();
    virtual void DeleteThis();

    volatile long handleState;

    void Release()
    {
        const long remaining = _InterlockedExchangeAdd(&handleState, -1) - 1;
        if ((remaining & 0x3ff) == 0)
            DeleteThis();
    }
};

struct ObjectReference {
    std::aligned_storage<0x1a, 2>::type formState;
    uint8_t formType;
    ObjectRefCount reference;
};

struct ObjectPtr {
    ObjectReference* object;

    void Release() const { object->reference.Release(); }
};

struct Actor : ObjectReference {
    std::aligned_storage<0xf8, 8>::type actorState;
    ShapeQuery shape;
};

struct QuerySettings {
    virtual ~QuerySettings();
    virtual float GetScale();
};

struct ActorQueryState {
    uint64_t queryState[32];
    QuerySettings* settings;
    uint64_t handleState[7];
    uint32_t actorHandle;
};

struct ActorQuery {
    ActorQueryState* state;
    void PathBuilderFlight_GetMaxSpeeds(float& height, float& offset);
};

bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, ObjectPtr* reference);
float IMovementState_GetMaxSpeed(ShapeQuery*);
float IMovementState_DenormalizeSpeed(ShapeQuery*, float scale);
void IMovementState_GetMaxRotationSpeed(ShapeQuery*, const QueryData& data, Point3& result);

void ActorQuery::PathBuilderFlight_GetMaxSpeeds(float& height, float& offset)
{
    height = 0.0f;
    offset = 0.0f;
    ObjectPtr reference = { 0 };
    BSPointerHandleManagerInterface_GetSmartPointer(&state->actorHandle, &reference);
    Actor* actor = 0;
    if (reference.object) {
        ObjectPtr retained = reference;
        QuerySettings* settings = state->settings;
        if (retained.object->formType == 0x41)
            actor = static_cast<Actor*>(retained.object);
        ShapeQuery* shape = &actor->shape;
        const float actorHeight = settings ? IMovementState_DenormalizeSpeed(shape, settings->GetScale())
                                           : IMovementState_GetMaxSpeed(shape);

        QueryData data;
        std::fill_n(data.queryState, 28, 0u);
        const ShapeQuery::Dispatch* dispatch = shape->dispatch;
        height = actorHeight;
        dispatch->readShape(shape, data);
        Point3 point;
        IMovementState_GetMaxRotationSpeed(shape, data, point);
        offset = point.z;
        retained.Release();
    }
}
}   // namespace f4m_1407a1a70

// @f4 0x1407a1b90
// PathBuilderFlight::AddAvoidNodesForLandingActors   pathbuilderflight.cpp:249
namespace f4m_1407a1ba0 {
class TESObjectREFR;
class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface;

template <class Interface>
class BSPointerHandleSmartPointer;

class BSPathingAvoidNodeArray;

template <class T>
class ActorHandleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T* begin() {
        T* pResult = 0;
        if (size) {
            pResult = static_cast<T*>(data);
        }
        return pResult;
    }

    T* end() {
        T* pResult = 0;
        if (size) {
            pResult = static_cast<T*>(data) + size;
        }
        return pResult;
    }

    template <class Functor>
    void ForEach(Functor&& arFunctor) {
        T* pIter = begin();
        T* pEnd = end();
        for (; pIter != pEnd; ++pIter) {
            T handle = *pIter;
            if (arFunctor(handle) != 1) {
                break;
            }
        }
    }
};

struct ProcessLists {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    ActorHandleArray<uint32_t> highActorHandles;
};

struct LandingActorFunctor {
    const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>& ref;
    BSPathingAvoidNodeArray& avoidNodes;

    LandingActorFunctor(
        const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>& arspRef,
        BSPathingAvoidNodeArray& arAvoidNodeA)
        : ref(arspRef), avoidNodes(arAvoidNodeA) {}

    uint32_t operator()(uint32_t& arHandle) const;
};

extern "C" ProcessLists* DAT_1458cee98;
extern "C" uint32_t lambda_1db7676f_op_call(const LandingActorFunctor* apFunctor, uint32_t* apHandle);

inline uint32_t LandingActorFunctor::operator()(uint32_t& arHandle) const {
    return lambda_1db7676f_op_call(this, &arHandle);
}

namespace PathBuilderFlight {
// src: PC_PDB_2019 0x1407a1ba0
void AddAvoidNodesForLandingActors(
    const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>& arspRef,
    BSPathingAvoidNodeArray& arAvoidNodeA) {
    ProcessLists* pLists = DAT_1458cee98;
    pLists->highActorHandles.ForEach(LandingActorFunctor(arspRef, arAvoidNodeA));
}
}
}   // namespace f4m_1407a1ba0

// @f4 0x1407a1ff0
// <lambda_14507834a8f40419df961c48be2b9d4f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407a2000 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_14507834_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407a2000

// @f4 0x1407a2070
// <lambda_465b419e7e0c05e7f77e1331ea52c2b4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407a2080 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_465b419e_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407a2080

// @f4 0x1407a2100
// <lambda_9a35fde6c4787b0cd53f72c4a479427c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407a2110 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1407a2110 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1407a2110 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1407a2110* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry1407a2110* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_9a35fde6_op_call(void* context, Entry1407a2110** item)
{
    EntryManager1407a2110* manager = DAT_1438ccfd0;
    Entry1407a2110* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1407a2110

// @f4 0x1407a2150
// <lambda_9a35fde6c4787b0cd53f72c4a479427c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407a2160 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9a35fde6(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407a2160

// @f4 0x1407a21d0
// <lambda_5683a629a22badda56381bcd83a3383f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407a21e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_5683a629_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407a21e0

// @f4 0x1407a21f0
// <lambda_5683a629a22badda56381bcd83a3383f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407a2200 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_5683a629(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407a2200

// @f4 0x1407a2260
// <lambda_16c74d9f662d807c254df0988a0be876>::operator()   aiprocess.h:1441
namespace f4m_1407a2270 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_16c74d9f_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1407a2270

// @f4 0x1407a22a0
// <lambda_625ab7973b6fbf07130e1d4262e5d175>::operator()   aiprocess.h:1453
namespace f4m_1407a22b0 {
void BSTArray_Add_2(void* apArg1);

int lambda_625ab797_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1407a22b0

// @f4 0x1407a22e0
// <lambda_db265b39aa8473a30655ac0853c1dbf7>::operator()   aiprocess.h:1441
namespace f4m_1407a22f0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_db265b39_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1407a22f0

// @f4 0x1407a2390
// BSTArray<BSPathingAvoidNode,BSTArrayHeapAllocator>::Add<NiPoint3,float,float>   bstarray.inl:653
namespace f4m_1407a23a0 {
// src: PC_PDB_2019 0x1407a23a0

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(NiPoint3 const& aOther) : x(aOther.x), y(aOther.y), z(aOther.z) {}

    float x;    // 0x00
    float y;    // 0x04
    float z;    // 0x08
};

class BSPathingAvoidNode
{
public:
    BSPathingAvoidNode(NiPoint3 aPosition, float aRadius, float aHeight)
        : position(aPosition), fRadius(aRadius), fHeight(aHeight), uiFlags(0) {}

    NiPoint3 position;   // 0x00
    NiPoint3 normal;     // 0x0c
    float fRadius;       // 0x18
    float fHeight;       // 0x1c
    uint32_t uiFlags;    // 0x20
};

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    template <class A, class B, class C>
    void ConstructItem(uint32_t index, A aP0, B aP1, C aP2)
    {
        T* pEntry = static_cast<T*>(data) + index;
        if (pEntry)
            new (pEntry) T(aP0, aP1, aP2);
    }

    template <class A, class B, class C>
    unsigned int Add(A aP0, B aP1, C aP2)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = base.AddUninitialized(functor, capacity, sizeof(T));
        if (index != uint32_t(-1))
            ConstructItem(index, aP0, aP1, aP2);
        return index;
    }

    BSTArrayBase base;  // 0x10
};

template unsigned int BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::Add<NiPoint3, float, float>(NiPoint3, float, float);
}   // namespace f4m_1407a23a0

// @f4 0x1407a2440
// BSTArray<PathBuilderFlight::ActionInfo,BSScrapArrayAllocator>::ConstructItems<PathBuilderFlight::ActionInfo const &>   bstarray.inl:1352
namespace f4m_1407a2450 {
// src: PC_PDB_2019 0x1407a2450
// BSTArray<PathBuilderFlight::ActionInfo,BSScrapArrayAllocator>::ConstructItems<PathBuilderFlight::ActionInfo const&>
// (Shared/Pathfinding/Builders/PathBuilderFlight.cpp)

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

struct NiQuaternion {
    float w, x, y, z;
    NiQuaternion() {}
    NiQuaternion(const NiQuaternion& o) : w(o.w), x(o.x), y(o.y), z(o.z) {}
};

class TESIdleForm;

namespace PathBuilderFlight {
class ActionInfo {
public:
    const TESIdleForm* pIdle;
    NiPoint3 Translation;
    NiQuaternion Rotation;
    float fDuration;
    float fAverageSpeed;
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* p = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) T(aP0);
        ++p;
    }
}

template void BSTArray<PathBuilderFlight::ActionInfo, BSScrapArrayAllocator>::ConstructItems<const PathBuilderFlight::ActionInfo&>(unsigned int, unsigned int, const PathBuilderFlight::ActionInfo&);
}   // namespace f4m_1407a2450

// @f4 0x1407a2640
// BSTArray<BSPathingAvoidNode,BSTArrayHeapAllocator>::ConstructItems<NiPoint3,float,float>   bstarray.inl:1380
namespace f4m_1407a2650 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};

class BSPathingAvoidNode {
    enum AVOID_NODE_TYPE { kPoint };
    NiPoint3 Point1, Point2;
    float fRadius, fCost;
    AVOID_NODE_TYPE eType;
public:
    BSPathingAvoidNode(const NiPoint3& point, float radius, float cost)
        : Point1(point), fRadius(radius), fCost(cost), eType(kPoint) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1, P2 aP2);
};

template<> template<>
// src: PC_PDB_2019 0x1407a2650
void BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::ConstructItems<NiPoint3, float, float>(
    unsigned aiStartIndex, unsigned aiCount, NiPoint3 aP0, float aP1, float aP2)
{
    BSPathingAvoidNode* next = static_cast<BSPathingAvoidNode*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSPathingAvoidNode(aP0, aP1, aP2);
}
}   // namespace f4m_1407a2650

// @f4 0x1407a27a0
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ForEach<<lambda_1db7676fbd2852e8a0e9941fb0a58241> >   bstarray.h:712
namespace f4m_1407a27b0 {
class Visitor
{
public:
    uint32_t lambda_1db7676f_op_call(uint32_t* value);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->lambda_1db7676f_op_call(&value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1407a27b0

// @f4 0x1407a2820
// AutoRegisterPathBuilderFactory<PathingRequestFly,PathBuilderFlight::PathBuilderFlyPath>::AutoRegisterPathBuilderFactory<PathingRequestFly,PathBuilderFlight::PathBuilderFlyPath>   bspathfind.h:553
namespace f4m_1407a2830 {
class PathingRequestFly;
class PathBuilderFlight
{
public:
    class PathBuilderFlyPath;
};

char* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestFly, PathBuilderFlight::PathBuilderFlyPath>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = BSTSingletonImplicit_QInstance() + 8;
    unsigned int hashOut;
    BSCRC32_GenerateCRC(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash(registry);
    }
}

template AutoRegisterPathBuilderFactory<PathingRequestFly, PathBuilderFlight::PathBuilderFlyPath>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_1407a2830

// @f4 0x1407a28e0
// AutoRegisterPathBuilderFactory<PathingRequestFlyAction,PathBuilderFlight::PathBuilderFlyActionPath>::AutoRegisterPathBuilderFactory<PathingRequestFlyAction,PathBuilderFlight::PathBuilderFlyActionPath>   bspathfind.h:553
namespace f4m_1407a28f0 {
void* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* out, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt(void* table, void* nodes, unsigned int hash, unsigned int* key, void** value, void* slot);
void BSTScatterTableBase_Rehash(void* table);

// One node of the pathing factory's class map.
struct PathBuilderFactoryNode {
    unsigned int key;
    void* value;
    PathBuilderFactoryNode* next;
};

// Open bucket table whose 64 nodes are stored inline in the object.
class PathBuilderFactoryTable {
public:
    unsigned int unk00;
    unsigned int bucketCount;
    unsigned int freeCount;
    unsigned int unk0C;
    PathBuilderFactoryNode* sentinel;
    PathBuilderFactoryNode nodes[64];
    PathBuilderFactoryNode* nodesPtr;
};

class PathingFactoryManager {
public:
    BSSpinLock lock;
    PathBuilderFactoryTable table;
};

// Vtable of AutoRegisterPathBuilderFactory<PathingRequestFlyAction,
// PathBuilderFlight::PathBuilderFlyActionPath>.  src: RTTI
extern char DAT_142d016d0;

__forceinline bool InsertWithGrow(PathBuilderFactoryTable* table, unsigned int hash, unsigned int* key, void** value)
{
    bool slot;
    while (!BSTScatterTableKernel_SetAt(table, table->nodesPtr, hash, key, value, &slot))
    {
        BSTScatterTableBase_Rehash(table);
    }
    return true;
}

// Installs the fly-action path-builder factory vtable and registers the class id
// with the pathing factory manager's class map.
// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestFlyAction, PathBuilderFlight::PathBuilderFlyActionPath>)
void* RegisterFlyActionPathBuilderFactory(void* object, unsigned int classID)
{
    unsigned int hashKey = classID;
    *(void**)object = &DAT_142d016d0;
    void* self = object;
    PathingFactoryManager* manager = (PathingFactoryManager*)BSTSingletonImplicit_QInstance();
    PathBuilderFactoryTable* table = &manager->table;
    unsigned int hash;
    BSCRC32_GenerateCRC(&hash, hashKey, 0);
    InsertWithGrow(table, hash, &classID, &self);
    return object;
}
}   // namespace f4m_1407a28f0

// @f4 0x1407a29a0
// AutoRegisterPathBuilderFactory<PathingRequestFlyHover,PathBuilderFlight::PathBuilderFlyHoverPath>::AutoRegisterPathBuilderFactory<PathingRequestFlyHover,PathBuilderFlight::PathBuilderFlyHoverPath>   bspathfind.h:553
namespace f4m_1407a29b0 {
class PathingRequestFlyHover;
class PathBuilderFlight
{
public:
    class PathBuilderFlyHoverPath;
};

char* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestFlyHover, PathBuilderFlight::PathBuilderFlyHoverPath>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = BSTSingletonImplicit_QInstance() + 8;
    unsigned int hashOut;
    BSCRC32_GenerateCRC(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash(registry);
    }
}

template AutoRegisterPathBuilderFactory<PathingRequestFlyHover, PathBuilderFlight::PathBuilderFlyHoverPath>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_1407a29b0

// @f4 0x1407a2a60
// AutoRegisterPathBuilderFactory<PathingRequestFlyLand,PathBuilderFlight::PathBuilderFlyLandPath>::AutoRegisterPathBuilderFactory<PathingRequestFlyLand,PathBuilderFlight::PathBuilderFlyLandPath>   bspathfind.h:553
namespace f4m_1407a2a70 {
class PathingRequestFlyLand;
class PathBuilderFlight
{
public:
    class PathBuilderFlyLandPath;
};

char* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestFlyLand, PathBuilderFlight::PathBuilderFlyLandPath>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = BSTSingletonImplicit_QInstance() + 8;
    unsigned int hashOut;
    BSCRC32_GenerateCRC(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash(registry);
    }
}

template AutoRegisterPathBuilderFactory<PathingRequestFlyLand, PathBuilderFlight::PathBuilderFlyLandPath>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_1407a2a70

// @f4 0x1407a2b20
// AutoRegisterPathBuilderFactory<PathingRequestFlyOrbit,PathBuilderFlight::PathBuilderFlyOrbitPath>::AutoRegisterPathBuilderFactory<PathingRequestFlyOrbit,PathBuilderFlight::PathBuilderFlyOrbitPath>   bspathfind.h:553
namespace f4m_1407a2b30 {
class PathingRequestFlyOrbit;
class PathBuilderFlight
{
public:
    class PathBuilderFlyOrbitPath;
};

char* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestFlyOrbit, PathBuilderFlight::PathBuilderFlyOrbitPath>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = BSTSingletonImplicit_QInstance() + 8;
    unsigned int hashOut;
    BSCRC32_GenerateCRC(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash(registry);
    }
}

template AutoRegisterPathBuilderFactory<PathingRequestFlyOrbit, PathBuilderFlight::PathBuilderFlyOrbitPath>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_1407a2b30

// @f4 0x1407a2be0
// AutoRegisterPathBuilderFactory<PathingRequestFlyTakeOff,PathBuilderFlight::PathBuilderFlyTakeOffPath>::AutoRegisterPathBuilderFactory<PathingRequestFlyTakeOff,PathBuilderFlight::PathBuilderFlyTakeOffP   bspathfind.h:553
namespace f4m_1407a2bf0 {
class PathingRequestFlyTakeOff;
class PathBuilderFlight
{
public:
    class PathBuilderFlyTakeOffPath;
};

char* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestFlyTakeOff, PathBuilderFlight::PathBuilderFlyTakeOffPath>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = BSTSingletonImplicit_QInstance() + 8;
    unsigned int hashOut;
    BSCRC32_GenerateCRC(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash(registry);
    }
}

template AutoRegisterPathBuilderFactory<PathingRequestFlyTakeOff, PathBuilderFlight::PathBuilderFlyTakeOffPath>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_1407a2bf0

// @f4 0x1407a2ca0
// BSScrapArray<PathBuilderFlight::ActionInfo>::BSScrapArray<PathBuilderFlight::ActionInfo>   bsscraparray.inl:35
namespace f4m_1407a2cb0 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void* storage;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<T, BSScrapArrayAllocator> for elements of 0x30 bytes.
struct ScrapRecordArray : BSScrapArrayAllocator, BSTArrayBase
{
};

BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* size);
bool BSTArrayBase_InitialReserve(BSTArrayBase* size, BSTArrayBase::IAllocatorFunctor* allocator,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array with room for initialCapacity elements.
ScrapRecordArray* BSScrapArray_ctor(ScrapRecordArray* array, uint32_t initialCapacity)
{
    array->heap = 0;
    array->storage = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    ScrapAllocatorFunctor allocator(array);
    const uint32_t elementSize = 0x30;
    BSTArrayBase_InitialReserve(array, &allocator, initialCapacity, elementSize);
    return array;
}
}   // namespace f4m_1407a2cb0

// @f4 0x1407a2d10
// BSScrapArray<NiPoint3>::BSScrapArray<NiPoint3>   bsscraparray.inl:35
namespace f4m_1407a2d20 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<NiPoint3>: a BSTArray<NiPoint3, BSScrapArrayAllocator>.
class NiPoint3ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    NiPoint3ScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
NiPoint3ScrapArray* NiPoint3ScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 12  /* sizeof(NiPoint3) */);
    return this;
}
}   // namespace f4m_1407a2d20

// @f4 0x1407a2d80
// BSScrapArray<NiPoint3>::BSScrapArray<NiPoint3>   bsscraparray.inl:48
namespace f4m_1407a2d90 {
void BSTArray_ctor(void* apThis);

void* BSScrapArray_ctor_2(void* apThis)
{
	BSTArray_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1407a2d90

// @f4 0x1407a2db0
// BSTArray<PathBuilderFlight::ActionInfo,BSScrapArrayAllocator>::BSTArray<PathBuilderFlight::ActionInfo,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_1407a2dc0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<PathBuilderFlight::ActionInfo, BSScrapArrayAllocator>
class PathBuilderFlight_ActionInfoScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    PathBuilderFlight_ActionInfoScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
PathBuilderFlight_ActionInfoScrapBSTArray* PathBuilderFlight_ActionInfoScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 48  /* sizeof(PathBuilderFlight::ActionInfo) */);
    return this;
}
}   // namespace f4m_1407a2dc0

// @f4 0x1407a2e20
// BSTArray<NiPoint3,BSScrapArrayAllocator>::BSTArray<NiPoint3,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_1407a2e30 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<NiPoint3, BSScrapArrayAllocator>
class NiPoint3ScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    NiPoint3ScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
NiPoint3ScrapBSTArray* NiPoint3ScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 12  /* sizeof(NiPoint3) */);
    return this;
}
}   // namespace f4m_1407a2e30

// @f4 0x1407a2e90
// BSTArray<NiPoint3,BSScrapArrayAllocator>::BSTArray<NiPoint3,BSScrapArrayAllocator>   bstarray.inl:72
namespace f4m_1407a2ea0 {
extern "C" {
    extern void* DAT_142c49db8[];
    void __fastcall BSTArrayBase_ctor(void* scrap);
    bool __fastcall BSTArrayBase_InitialReserve(void* scrap, void* functor, uint32_t count, uint32_t elemSz);
}

struct _1407a2ea0_Functor {
    void* vtbl;
    void* target;
};

struct _1407a2ea0_Arr {
    void* data;
    uint64_t f08;
    uint32_t f10;
    uint8_t pad14[4];
    uint32_t size;

    // src: reasoned name
    _1407a2ea0_Arr* __fastcall InitCap(uint32_t a, uint32_t b);
};

// Initializes scrap array fields and reserves capacity up to max(a, b).
_1407a2ea0_Arr* __fastcall _1407a2ea0_Arr::InitCap(uint32_t a, uint32_t b) {
    data = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&size);
    _1407a2ea0_Functor fn;
    fn.vtbl = DAT_142c49db8;
    size = 0;
    fn.target = this;
    if (BSTArrayBase_InitialReserve(&size, &fn, (a > b) ? a : b, 12)) {
        if (b != 0) {
            size = b;
        }
    }
    return this;
}
}   // namespace f4m_1407a2ea0

// @f4 0x1407a31b0
// BSScrapArray<PathBuilderFlight::ActionInfo>::~BSScrapArray<PathBuilderFlight::ActionInfo>
namespace f4m_1407a31c0 {
struct PathBuilderFlight_ActionInfo;  // PathBuilderFlight::ActionInfo
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<PathBuilderFlight::ActionInfo, BSScrapArrayAllocator>
struct PathBuilderFlight_ActionInfoArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void PathBuilderFlight_ActionInfoArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1407a31c0

// @f4 0x1407a31e0
// BSScrapList<PathBuilderFlight::ActionPathData>::~BSScrapList<PathBuilderFlight::ActionPathData>
namespace f4m_1407a31f0 {
extern "C" void BSTList_Clear(void* self);
extern "C" void MemoryManager_UpdateInitState(void* lock, void* owner);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void ScrapHeap_Deallocate(void* heap, void* ptr);
extern "C" int32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void BSScrapList_dtor(void* self)
{
    BSTList_Clear(self);
    void* ptr = *reinterpret_cast<void**>(self);
    if (ptr != nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
        ScrapHeap_Deallocate(heap, ptr);
        *reinterpret_cast<void**>(self) = nullptr;
    }
}
}   // namespace f4m_1407a31f0

// @f4 0x1407a3240
// BSTArray<PathBuilderFlight::ActionInfo,BSScrapArrayAllocator>::~BSTArray<PathBuilderFlight::ActionInfo,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1407a3250 {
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
}   // namespace f4m_1407a3250

// @f4 0x1407a3270
// BSTList<PathBuilderFlight::ActionPathData,BSTListScrapAllocator>::~BSTList<PathBuilderFlight::ActionPathData,BSTListScrapAllocator>   bstlist.inl:138
namespace f4m_1407a3280 {
extern "C" void BSTList_Clear(void* self);
extern "C" void MemoryManager_UpdateInitState(void* lock, void* owner);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void ScrapHeap_Deallocate(void* heap, void* ptr);
extern "C" int32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void BSTList_dtor(void* self)
{
    BSTList_Clear(self);
    void* ptr = *reinterpret_cast<void**>(self);
    if (ptr != nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
        ScrapHeap_Deallocate(heap, ptr);
        *reinterpret_cast<void**>(self) = nullptr;
    }
}
}   // namespace f4m_1407a3280

// @f4 0x1407a3330
// BSPathingAvoidNodeArray::~BSPathingAvoidNodeArray
namespace f4m_1407a3340 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct HandleList {
    void BSPathingAvoidNodeArray_dtor();

    void Clear() {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Destroys the list.
void HandleList::BSPathingAvoidNodeArray_dtor() {
    Clear();
    Clear();
    BSTArrayBase_dtor(&base);
    BSTArrayHeapAllocator_dtor(&allocator);
}
}   // namespace f4m_1407a3340

// @f4 0x1407a3420
// AutoRegisterPathBuilderFactory<PathingRequestFly,PathBuilderFlight::PathBuilderFlyPath>::`scalar deleting destructor'
namespace f4m_1407a3430 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterPathBuilderFactory_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d00;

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
}   // namespace f4m_1407a3430

// @f4 0x1407a3470
// AutoRegisterPathBuilderFactory<PathingRequestFlyAction,PathBuilderFlight::PathBuilderFlyActionPath>::`scalar deleting destructor'
namespace f4m_1407a3480 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterPathBuilderFactory_scalar_deleting_destructor_2(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d00;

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
}   // namespace f4m_1407a3480

// @f4 0x1407a34c0
// AutoRegisterPathBuilderFactory<PathingRequestFlyHover,PathBuilderFlight::PathBuilderFlyHoverPath>::`scalar deleting destructor'
namespace f4m_1407a34d0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterPathBuilderFactory_scalar_deleting_destructor_3(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d00;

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
}   // namespace f4m_1407a34d0

// @f4 0x1407a3510
// AutoRegisterPathBuilderFactory<PathingRequestFlyLand,PathBuilderFlight::PathBuilderFlyLandPath>::`scalar deleting destructor'
namespace f4m_1407a3520 {
struct MemoryManager;
struct PathBuilderFactoryVTable;

struct FlyLandPathBuilderFactory
{
    const PathBuilderFactoryVTable* vtable;

    FlyLandPathBuilderFactory* AutoRegisterPathBuilderFactory_scalar_deleting_destructor_4(uint32_t deletionFlags);
};

extern const PathBuilderFactoryVTable DAT_142c69d00;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

FlyLandPathBuilderFactory* FlyLandPathBuilderFactory::AutoRegisterPathBuilderFactory_scalar_deleting_destructor_4(uint32_t deletionFlags)
{
    vtable = &DAT_142c69d00;
    const uint32_t freeStorage = 1;
    if (deletionFlags & freeStorage)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1407a3520

// @f4 0x1407a3560
// AutoRegisterPathBuilderFactory<PathingRequestFlyOrbit,PathBuilderFlight::PathBuilderFlyOrbitPath>::`scalar deleting destructor'
namespace f4m_1407a3570 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterPathBuilderFactory_scalar_deleting_destructor_5(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d00;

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
}   // namespace f4m_1407a3570

// @f4 0x1407a35b0
// AutoRegisterPathBuilderFactory<PathingRequestFlyTakeOff,PathBuilderFlight::PathBuilderFlyTakeOffPath>::`scalar deleting destructor'
namespace f4m_1407a35c0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterPathBuilderFactory_scalar_deleting_destructor_6(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d00;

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
}   // namespace f4m_1407a35c0

// @f4 0x1407a3600
// BSPathingNode::`scalar deleting destructor'
namespace f4m_1407a3610 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);
void BSPathingNode_dtor(void*);

// BSPathingNode scalar deleting destructor  // src: PDB 1.10.155
void* BSPathingNode_scalar_deleting_destructor(void* self, unsigned int flags)
{
    BSPathingNode_dtor(self);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState((__int64)DAT_1438cc980, (__int64)&DAT_1438cce00);
        MemoryManager_Deallocate((__int64)DAT_1438cc980, (__int64)self, 0);
    }
    return self;
}
}   // namespace f4m_1407a3610

// @f4 0x1407a3670
// BSTArray<float,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_1407a3680 {
// The same machine code as BSTArray<uint,BSScrapArrayAllocator>::Add(uint&&) (0x140126580); the declarations below are named after that copy's types.

class ScrapHeap;

// BSTArray<uint, BSScrapArrayAllocator>
struct UintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_3(uint32_t&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t UintArrayScrap::BSTArray_Add_3(uint32_t&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(uint32_t));
    new (&static_cast<uint32_t*>(data)[index]) uint32_t(static_cast<uint32_t&&>(item));
    return index;
}
}   // namespace f4m_1407a3680

// @f4 0x1407a36d0
// BSTArray<PathBuilderFlight::ActionInfo,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1407a36e0 {
extern "C" void* DAT_142c49db8;
extern "C" void BSTArray_ConstructItems(void* self, uint32_t index, uint32_t count, void* item);

struct BSScrapArrayAllocator {
    uint8_t unk00[0x10];
    uint32_t size;
    uint32_t pad14;
    BSTArrayBase array;
};

extern "C" uint32_t BSTArray_Add_4(BSScrapArrayAllocator* self, void* item)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(self);
    *(void**)&functor = &DAT_142c49db8;
    uint32_t index = self->array.AddUninitialized(functor, self->size, 0x30);
    if (index != 0xFFFFFFFFU) {
        BSTArray_ConstructItems(self, index, 1, item);
    }
    return index;
}
}   // namespace f4m_1407a36e0

// @f4 0x1407a3770
// BSTList<PathBuilderFlight::ActionPathData,BSTListScrapAllocator>::AddBack   bstlist.inl:311
namespace f4m_1407a3780 {
extern "C" bool BSTList_CreateList(void* self);
extern "C" void* BSTList_CreateNode(void* self, void* value);

// One node of the circular doubly linked list.  src: reasoned name
struct LinkNode
{
    LinkNode* m_pNext;       // 0x00
    LinkNode* m_pPrev;       // 0x08
};

// An entry of the list.  src: reasoned name
struct LinkEntry
{
    LinkNode m_kNode;        // 0x00
};

// The list head holder.  src: reasoned name
struct LinkList
{
    LinkNode* m_pHead;       // 0x00
};

// src: reasoned name — appends the new entry before the head.
bool BSTList_AddBack(LinkList* self, LinkEntry* value)
{
    if (self->m_pHead || BSTList_CreateList(self))
    {
        LinkNode* node = (LinkNode*)BSTList_CreateNode(self, value);
        if (node)
        {
            node->m_pNext = self->m_pHead;
            node->m_pPrev = self->m_pHead->m_pPrev;
            self->m_pHead->m_pPrev->m_pNext = node;
            self->m_pHead->m_pPrev = node;
            return true;
        }
    }

    return false;
}
}   // namespace f4m_1407a3780

// @f4 0x1407a37e0
// BSTArray<float,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1407a37f0 {
class ScrapHeap;

// BSTArray<float, BSScrapArrayAllocator>
struct FloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(float) */);
}
}   // namespace f4m_1407a37f0

// @f4 0x1407a3820
// BSTArray<PathBuilderFlight::ActionInfo,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1407a3830 {
struct PathBuilderFlight_ActionInfo;  // PathBuilderFlight::ActionInfo
class ScrapHeap;

// BSTArray<PathBuilderFlight::ActionInfo, BSScrapArrayAllocator>
struct PathBuilderFlight_ActionInfoArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t PathBuilderFlight_ActionInfoArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(PathBuilderFlight::ActionInfo) */);
}
}   // namespace f4m_1407a3830

// @f4 0x1407a3860
// BSTListScrapAllocator<PathBuilderFlight::ActionPathData>::Allocate   bsscraplist.h:51
namespace f4m_1407a3870 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTListScrapAllocator_Allocate()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, 72, 8);
}
}   // namespace f4m_1407a3870

// @f4 0x1407a3e10
// BSTArray<PathBuilderFlight::ActionInfo,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1407a3e20 {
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
}   // namespace f4m_1407a3e20

// @f4 0x1407a3e40
// BSTArray<BSPathingNode,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1407a3e50 {
extern "C" void BSPathingNode_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
    uint64_t v8;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear_2(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSPathingNode_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_1407a3e50

// @f4 0x1407a3eb0
// BSTList<PathBuilderFlight::ActionPathData,BSTListScrapAllocator>::Clear   bstlist.inl:970
namespace f4m_1407a3ec0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_GetThreadScrapHeap(uint64_t);
void ScrapHeap_Deallocate(uint64_t, uint64_t);

void BSTList_Clear(int64_t *argument1)

{
  int64_t *value1;
  uint64_t value2;
  int64_t *value3;
  
  value1 = (int64_t *)*argument1;
  if (value1 != (int64_t *)0x0) {
    value3 = (int64_t *)*value1;
    if (value3 != value1) {
      do {
        value1 = (int64_t *)*value3;
        if (DAT_1438cce00 != 2) {
          MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
        }
        value2 = MemoryManager_GetThreadScrapHeap((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)));
        ScrapHeap_Deallocate((uint64_t)(value2),(uint64_t)(value3));
        value3 = value1;
      } while (value1 != (int64_t *)*argument1);
    }
    *(int64_t *)(*argument1 + 8) = *argument1;
    *(int64_t *)*argument1 = *argument1;
  }
  return;
}
}   // namespace f4m_1407a3ec0

// @f4 0x1407a3f30
// BSPathingSolution::ClearCurrentDetailedPath   bspathingsolution.h:655
namespace f4m_1407a3f40 {
struct Element_1407a3f40 {
    uint8_t unk00[0x48];
};

struct Owner_1407a3f40 {
    uint8_t unk00[0x88];
    uint64_t unk88;
    BSTArrayHeapAllocator allocator;
    uint32_t count;
};

void BSPathingNode_dtor(Element_1407a3f40* element);
void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* allocator);

void BSPathingSolution_ClearCurrentDetailedPath(Owner_1407a3f40* owner)
{
    Element_1407a3f40* data = (Element_1407a3f40*)owner->allocator.data;
    if (data != 0)
    {
        uint32_t count = owner->count;
        for (uint32_t i = 0; i < count; i++)
            BSPathingNode_dtor(&data[i]);
        BSTArrayHeapAllocator_Deallocate(&owner->allocator);
        owner->count = 0;
    }
    owner->unk88 = 0xffffffffffffffff;
}
}   // namespace f4m_1407a3f40

// @f4 0x1407a4040
// BSTList<PathBuilderFlight::ActionPathData,BSTListScrapAllocator>::CreateList   bstlist.inl:1057
namespace f4m_1407a4050 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate(void* self, uint32_t size, uint32_t align);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Node_1407a4050 {
    Node_1407a4050* next;
    Node_1407a4050* prev;
};

extern "C" bool BSTList_CreateList(Node_1407a4050** self)
{
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    Node_1407a4050* node = static_cast<Node_1407a4050*>(ScrapHeap_Allocate(heap, 0x48, 8));
    *self = node;
    if (node != nullptr) {
        node->next = node;
        node = *self;
        node->prev = node;
    }
    return *self != nullptr;
}
}   // namespace f4m_1407a4050

// @f4 0x1407a40b0
// BSTList<PathBuilderFlight::ActionPathData,BSTListScrapAllocator>::CreateNode   bstlist.inl:1095
namespace f4m_1407a40c0 {
namespace PathBuilderFlight
{
// One leg of a flight path: entry/action directions and positions and the
// distance travelled to reach it. // src: PC_PDB_2019 0x1407a40c0
class ActionPathData
{
public:
    NiPoint3 EntryDir;      // 0x00
    NiPoint3 EntryPos;      // 0x0C
    NiPoint3 ActionDir;     // 0x18
    NiPoint3 ActionEndPos;  // 0x24
    float fEntryDist;       // 0x30
};
} // namespace PathBuilderFlight

// src: PC_PDB_2019 0x1407a40c0
class BSTListScrapAllocator
{
};

// Node of an intrusive list, payload first allocated in a scrap heap. // src: PDB 1.10.155
template <class T>
class BSTListNode
{
public:
    BSTListNode<T>* pNext;  // 0x00
    BSTListNode<T>* pPrev;  // 0x08
    T Data;                 // 0x10
};

// src: PC_PDB_2019 0x1407a40c0
template <class T, class Alloc>
class BSTList : public Alloc
{
public:
    BSTListNode<T>* pList;  // 0x00

    // src: PC_PDB_2019 0x1407a40c0
    BSTListNode<T>* CreateNode(const T& aP0);
};

extern "C" unsigned char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(unsigned char*, unsigned int*);
extern "C" void* MemoryManager_GetThreadScrapHeap(void*);
extern "C" void* ScrapHeap_Allocate(void*, size_t, size_t);

// Allocates a node in the thread's scrap heap and copies the payload into it.
// src: PC_PDB_2019 0x1407a40c0
template <class T, class Alloc>
BSTListNode<T>* BSTList<T, Alloc>::CreateNode(const T& aP0)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    BSTListNode<T>* node = (BSTListNode<T>*)ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980),
        sizeof(BSTListNode<T>), __alignof(BSTListNode<T>));
    if (node != nullptr)
    {
        T* data = &node->Data;
        if (data != nullptr)
            *data = aP0;
    }
    return node;
}

template class BSTList<PathBuilderFlight::ActionPathData, BSTListScrapAllocator>;
}   // namespace f4m_1407a40c0

// @f4 0x1407a4170
// BSTListScrapAllocator<PathBuilderFlight::ActionPathData>::Deallocate   bsscraplist.h:58
namespace f4m_1407a4180 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTListScrapAllocator_Deallocate(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_1407a4180

// @f4 0x1407a41c0
// BSTList<PathBuilderFlight::ActionPathData,BSTListScrapAllocator>::DestroyList   bstlist.inl:1077
namespace f4m_1407a41d0 {
extern "C" void MemoryManager_UpdateInitState(void* lock, void* name);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* memoryManager);
extern "C" void ScrapHeap_Deallocate(void* scrapHeap, void* ptr);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

extern "C" void BSTList_DestroyList(void** self)
{
    void* ptr = *self;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* scrapHeap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(scrapHeap, ptr);
    *self = nullptr;
}
}   // namespace f4m_1407a41d0

// @f4 0x1407a4240
// BSTArray<BSPathingNode,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1407a4250 {
// BSPathingNode (72 bytes)
struct BSPathingNode {
    // BSPathingNode::~BSPathingNode  // src: modding community (Buffout 4 PDB)
    void BSPathingNode_dtor();

    uint8_t bytes[72];
};

// BSTArray<BSPathingNode, BSTArrayHeapAllocator>
struct BSPathingNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPathingNodeArray::DestructItems(uint32_t start, uint32_t count)
{
    BSPathingNode* item = &static_cast<BSPathingNode*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->BSPathingNode_dtor();
        ++item;
    }
}
}   // namespace f4m_1407a4250

// @f4 0x1407a42c0
// BSTArray<PathBuilderFlight::ActionInfo,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1407a42d0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 48);
}
}   // namespace f4m_1407a42d0

// @f4 0x1407a4300
// BSTArray<NiPoint3,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1407a4310 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_2(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_2(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 12);
}
}   // namespace f4m_1407a4310

// @f4 0x1407a4340
// BSTArray<NiPoint3,BSScrapArrayAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_1407a4350 {
extern const void* const DAT_142c49db8[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayForCByteEntries(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {DAT_142c49db8, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0xc) && count) {
        entries->size = count;
    }
}
}   // namespace f4m_1407a4350

// @f4 0x1407a43c0
// BSTList<PathBuilderFlight::ActionPathData,BSTListScrapAllocator>::Insert   bstlist.inl:622
namespace f4m_1407a43d0 {
class ScrapHeap;

struct Data_1407a43d0 {
    uint32_t unk00; 
    uint32_t unk04; 
    uint32_t unk08; 
    uint32_t unk0c; 
    uint32_t unk10; 
    uint32_t unk14; 
    uint32_t unk18; 
    uint32_t unk1c; 
    uint32_t unk20; 
    uint32_t unk24; 
    uint32_t unk28; 
    uint32_t unk2c; 
    uint32_t unk30; 
};

struct Node_1407a43d0 {
    Node_1407a43d0* previous; 
    Node_1407a43d0* next; 
    uint32_t unk10; 
    uint32_t unk14; 
    uint32_t unk18; 
    uint32_t unk1c; 
    uint32_t unk20; 
    uint32_t unk24; 
    uint32_t unk28; 
    uint32_t unk2c; 
    uint32_t unk30; 
    uint32_t unk34; 
    uint32_t unk38; 
    uint32_t unk3c; 
    uint32_t unk40; 
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

bool BSTList_CreateList(void* source);
void MemoryManager_UpdateInitState(void* lock, void* state);
void* ScrapHeap_Allocate(void* heap, uint32_t size, uint32_t alignment);

Node_1407a43d0** BSTList_Insert(Node_1407a43d0** source, Node_1407a43d0** out, Node_1407a43d0** list, const Data_1407a43d0* data)
{
    if (*source == 0)
    {
        if (!BSTList_CreateList(source))
        {
            *out = *source;
            return out;
        }
        *list = *source;
    }

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* heap = DAT_1438cc980.GetThreadScrapHeap();
    Node_1407a43d0* node = (Node_1407a43d0*)ScrapHeap_Allocate(heap, 0x48, 8);
    if (node == 0)
    {
        *out = *source;
        return out;
    }

    uint32_t* fields = &node->unk10;
    if (fields != 0)
    {
        fields[0] = data->unk00;
        fields[1] = data->unk04;
        fields[2] = data->unk08;
        fields[3] = data->unk0c;
        fields[4] = data->unk10;
        fields[5] = data->unk14;
        fields[6] = data->unk18;
        fields[7] = data->unk1c;
        fields[8] = data->unk20;
        fields[9] = data->unk24;
        fields[10] = data->unk28;
        fields[11] = data->unk2c;
        fields[12] = data->unk30;
    }

    Node_1407a43d0* head = *list;
    *out = node;
    node->previous = head;
    node->next = head->next;
    head->next->previous = node;
    head->next = node;
    return out;
}
}   // namespace f4m_1407a43d0

// @f4 0x1407a44d0
// BSPathingSolution::PresizePathingNodes   bspathingsolution.h:407
namespace f4m_1407a44e0 {
extern const void* const DAT_142c4a948[];
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase*, void*, uint32_t, uint32_t, uint32_t);
// src: REASONED from the nested heap array and reserve call.
bool ReserveNestedHeapArray_1407a44e0(uint8_t* fields, uint32_t count) {
    uint8_t* array = fields + 0x90;
    auto* storage = reinterpret_cast<BSTArrayHeapAllocator*>(array);
    auto* entries = reinterpret_cast<BSTArrayBase*>(array + 0x10);
    const void* callback[] = {DAT_142c4a948, array};
    return BSTArrayBase_SetAllocSize(entries, callback, storage->capacity, count, 72);
}
}   // namespace f4m_1407a44e0

// @f4 0x1407a4510
// BSPathingSolution::PresizeVirtualPathingNodes   bspathingsolution.h:303
namespace f4m_1407a4520 {
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;          // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

struct SmallArray_1407a4520 : public BSTSmallArrayHeapAllocator<0x70>
{
    BSTArrayBase base;          // 0x78
};

struct Owner_1407a4520
{
    char pad00[8];
    SmallArray_1407a4520 array; // 0x08

    void BSPathingSolution_PresizeVirtualPathingNodes(uint32_t newSize);
};

void Owner_1407a4520::BSPathingSolution_PresizeVirtualPathingNodes(uint32_t newSize)
{
    SmallArray_1407a4520* self = &array;
    uint32_t capacity = self->capacity & ~0x80000000;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x70> > functor(self);
    BSTArrayBase_SetAllocSize(&self->base, functor, capacity, newSize, 0x38);
}
}   // namespace f4m_1407a4520

// @f4 0x1407a46c0
// BSTArray<BSPathingNode,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1407a46d0 {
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
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 72);
}
}   // namespace f4m_1407a46d0

// @f4 0x1407a4700
// BSTArray<BSVirtualPathingNode,BSTSmallArrayHeapAllocator<112> >::SetAllocSize   bstarray.inl:451
namespace f4m_1407a4710 {
struct BSVirtualPathingNode;  // BSVirtualPathingNode

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>
struct BSVirtualPathingNodeArraySmall112 : BSTSmallArrayHeapAllocator<112>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSVirtualPathingNodeArraySmall112::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<112>> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 56  /* sizeof(BSVirtualPathingNode) */);
}
}   // namespace f4m_1407a4710

// @f4 0x142a66920
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a66930 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a66930

// @f4 0x142a66950
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a66960 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a66960

// @f4 0x142a66960
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a66970 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a66970

// @f4 0x142a66970
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a66980 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a66980

// @f4 0x142a66980
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a66990 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a66990

// @f4 0x142a66990
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a669a0 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a669a0

// @f4 0x142a669a0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a669b0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a669b0

// @f4 0x142a669c0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a669d0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a669d0

// @f4 0x142a669e0
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142a669f0 {
extern float DEG_1_f;
extern float DEG_360_f;

// Derives one global setting from another at startup.
void init_DEG_360()
{
    DEG_360_f = DEG_1_f * 360.0f;
}
}   // namespace f4m_142a669f0

// @f4 0x142a66a00
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142a66a10 {
extern float DEG_1_f;
extern float DEG_90_f;

// Derives one global setting from another at startup.
void init_DEG_90()
{
    DEG_90_f = DEG_1_f * 90.0f;
}
}   // namespace f4m_142a66a10

// @f4 0x142a66a20
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a66a30 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a66a30

// @f4 0x142a66a30
// PathBuilderFlight::`dynamic initializer for 'autoRegisterPathBuilderFlyActionPath''   pathbuilderflight.cpp:173
namespace f4m_142a66a40 {

extern unsigned char PathBuilderFlight_autoRegisterPathBuilderFlyActionPath[];

uint32_t PathingRequestFlyAction_GetClassType();
void AutoRegisterPathBuilderFactory_ctor(void*, uint32_t);
void atexit_f(void (*)());
void PathBuilderFlight_destroy_autoRegisterPathBuilderFlyActionPath();

void PathBuilderFlight_init_autoRegisterPathBuilderFlyActionPath()
{
    AutoRegisterPathBuilderFactory_ctor(PathBuilderFlight_autoRegisterPathBuilderFlyActionPath, PathingRequestFlyAction_GetClassType());
    atexit_f(PathBuilderFlight_destroy_autoRegisterPathBuilderFlyActionPath);
}
}   // namespace f4m_142a66a40

// @f4 0x142a66a60
// PathBuilderFlight::`dynamic initializer for 'autoRegisterPathBuilderFlyHoverPath''   pathbuilderflight.cpp:174
namespace f4m_142a66a70 {
extern char PathBuilderFlight_autoRegisterPathBuilderFlyHoverPath;
int PathingRequestFlyHover_GetClassType();
void AutoRegisterPathBuilderFactory_ctor_2(void* apThis, int aiValue);
void PathBuilderFlight_destroy_autoRegisterPathBuilderFlyHoverPath();
int atexit_f(void (*apFunc)());

void PathBuilderFlight_init_autoRegisterPathBuilderFlyHoverPath()
{
	AutoRegisterPathBuilderFactory_ctor_2(&PathBuilderFlight_autoRegisterPathBuilderFlyHoverPath, PathingRequestFlyHover_GetClassType());
	atexit_f(PathBuilderFlight_destroy_autoRegisterPathBuilderFlyHoverPath);
}
}   // namespace f4m_142a66a70

// @f4 0x142a66a90
// PathBuilderFlight::`dynamic initializer for 'autoRegisterPathBuilderFlyLandPath''   pathbuilderflight.cpp:176
namespace f4m_142a66aa0 {
extern char PathBuilderFlight_autoRegisterPathBuilderFlyLandPath;
int PathingRequestFlyLand_GetClassType();
void AutoRegisterPathBuilderFactory_ctor_3(void* apThis, int aiValue);
void PathBuilderFlight_destroy_autoRegisterPathBuilderFlyLandPath();
int atexit_f(void (*apFunc)());

void PathBuilderFlight_init_autoRegisterPathBuilderFlyLandPath()
{
	AutoRegisterPathBuilderFactory_ctor_3(&PathBuilderFlight_autoRegisterPathBuilderFlyLandPath, PathingRequestFlyLand_GetClassType());
	atexit_f(PathBuilderFlight_destroy_autoRegisterPathBuilderFlyLandPath);
}
}   // namespace f4m_142a66aa0

// @f4 0x142a66ac0
// PathBuilderFlight::`dynamic initializer for 'autoRegisterPathBuilderFlyOrbitPath''   pathbuilderflight.cpp:175
namespace f4m_142a66ad0 {
extern char PathBuilderFlight_autoRegisterPathBuilderFlyOrbitPath;
int PathingRequestFlyOrbit_GetClassType();
void AutoRegisterPathBuilderFactory_ctor_4(void* apThis, int aiValue);
void PathBuilderFlight_destroy_autoRegisterPathBuilderFlyOrbitPath();
int atexit_f(void (*apFunc)());

void PathBuilderFlight_init_autoRegisterPathBuilderFlyOrbitPath()
{
	AutoRegisterPathBuilderFactory_ctor_4(&PathBuilderFlight_autoRegisterPathBuilderFlyOrbitPath, PathingRequestFlyOrbit_GetClassType());
	atexit_f(PathBuilderFlight_destroy_autoRegisterPathBuilderFlyOrbitPath);
}
}   // namespace f4m_142a66ad0

// @f4 0x142a66af0
// PathBuilderFlight::`dynamic initializer for 'autoRegisterPathBuilderFlyPath''   pathbuilderflight.cpp:172
namespace f4m_142a66b00 {
extern char PathBuilderFlight_autoRegisterPathBuilderFlyPath;
int PathingRequestFly_GetClassType();
void AutoRegisterPathBuilderFactory_ctor_5(void* apThis, int aiValue);
void PathBuilderFlight_destroy_autoRegisterPathBuilderFlyPath();
int atexit_f(void (*apFunc)());

void PathBuilderFlight_init_autoRegisterPathBuilderFlyPath()
{
	AutoRegisterPathBuilderFactory_ctor_5(&PathBuilderFlight_autoRegisterPathBuilderFlyPath, PathingRequestFly_GetClassType());
	atexit_f(PathBuilderFlight_destroy_autoRegisterPathBuilderFlyPath);
}
}   // namespace f4m_142a66b00

// @f4 0x142a66b20
// PathBuilderFlight::`dynamic initializer for 'autoRegisterPathBuilderFlyTakeOffPath''   pathbuilderflight.cpp:177
namespace f4m_142a66b30 {
extern char PathBuilderFlight_autoRegisterPathBuilderFlyTakeOffPath;
int PathingRequestFlyTakeOff_GetClassType();
void AutoRegisterPathBuilderFactory_ctor_6(void* apThis, int aiValue);
void PathBuilderFlight_destroy_autoRegisterPathBuilderFlyTakeOffPath();
int atexit_f(void (*apFunc)());

void PathBuilderFlight_init_autoRegisterPathBuilderFlyTakeOffPath()
{
	AutoRegisterPathBuilderFactory_ctor_6(&PathBuilderFlight_autoRegisterPathBuilderFlyTakeOffPath, PathingRequestFlyTakeOff_GetClassType());
	atexit_f(PathBuilderFlight_destroy_autoRegisterPathBuilderFlyTakeOffPath);
}
}   // namespace f4m_142a66b30

// @f4 0x142a66b50
// `anonymous namespace'::`dynamic initializer for 'bFlightFavorXYCorrectionOnPathFailure''   pathbuilderflight.cpp:53
namespace f4m_142a66b60 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_143748470;   // INISetting "bFlightFavorXYCorrectionOnPathFailure:Pathfinding"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bFlightFavorXYCorrectionOnPathFailure();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bFlightFavorXYCorrectionOnPathFailure:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bFlightFavorXYCorrectionOnPathFailure:Pathfinding" (the key of the setting at DAT_143748470)
void InitINISetting_bFlightFavorXYCorrectionOnPathFailure_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143748470);
    etMemContextS = uiSaved;
    atexit_f(destroy_bFlightFavorXYCorrectionOnPathFailure);
}
}   // namespace f4m_142a66b60

// @f4 0x142a66bb0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a66bc0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a66bc0

// @f4 0x142a66c40
// `anonymous namespace'::`dynamic initializer for 'fFlightPathDefaultTurnSpeed''   pathbuilderflight.cpp:49
namespace f4m_142a66c50 {
extern float DEG_90_f;
extern float fFlightPathDefaultTurnSpeed_f;

void init_fFlightPathDefaultTurnSpeed()
{
    fFlightPathDefaultTurnSpeed_f = DEG_90_f;
}
}   // namespace f4m_142a66c50

// @f4 0x142a66c60
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a66c70 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a66c70

// @f4 0x142a66c80
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a66c90 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a66c90

// @f4 0x142a66ca0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a66cb0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a66cb0

// @f4 0x142a66cc0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a66cd0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a66cd0

// @f4 0x142a66ce0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a66cf0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a07714;
extern float DAT_145a07718;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a07714 = fBS2HkScaleSC_f;
    DAT_145a07718 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a66cf0

// @f4 0x142a66d10
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a66d20 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a07704;
extern float DAT_145a07708;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a07704 = fHk2BSScaleSC;
    DAT_145a07708 = fHk2BSScaleSC;
}
}   // namespace f4m_142a66d20

// @f4 0x142bbe650
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbe660 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bbe660() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bbe660

// @f4 0x142bbe6b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbe6c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbe6c0

// @f4 0x142bbe6c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbe6d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbe6d0

// @f4 0x142bbe6d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bbe6e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bbe6e0

// @f4 0x142bbe6e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bbe6f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bbe6f0

// @f4 0x142bbe6f0
// PathBuilderFlight::`dynamic atexit destructor for 'autoRegisterPathBuilderFlyActionPath''
namespace f4m_142bbe700 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* PathBuilderFlight_autoRegisterPathBuilderFlyActionPath;

void PathBuilderFlight_destroy_autoRegisterPathBuilderFlyActionPath()
{
    PathBuilderFlight_autoRegisterPathBuilderFlyActionPath = &DAT_142c69d00;
}
}   // namespace f4m_142bbe700

// @f4 0x142bbe700
// PathBuilderFlight::`dynamic atexit destructor for 'autoRegisterPathBuilderFlyHoverPath''
namespace f4m_142bbe710 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* PathBuilderFlight_autoRegisterPathBuilderFlyHoverPath;

void PathBuilderFlight_destroy_autoRegisterPathBuilderFlyHoverPath()
{
    PathBuilderFlight_autoRegisterPathBuilderFlyHoverPath = &DAT_142c69d00;
}
}   // namespace f4m_142bbe710

// @f4 0x142bbe710
// PathBuilderFlight::`dynamic atexit destructor for 'autoRegisterPathBuilderFlyLandPath''
namespace f4m_142bbe720 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* PathBuilderFlight_autoRegisterPathBuilderFlyLandPath;

void PathBuilderFlight_destroy_autoRegisterPathBuilderFlyLandPath()
{
    PathBuilderFlight_autoRegisterPathBuilderFlyLandPath = &DAT_142c69d00;
}
}   // namespace f4m_142bbe720

// @f4 0x142bbe720
// PathBuilderFlight::`dynamic atexit destructor for 'autoRegisterPathBuilderFlyOrbitPath''
namespace f4m_142bbe730 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* PathBuilderFlight_autoRegisterPathBuilderFlyOrbitPath;

void PathBuilderFlight_destroy_autoRegisterPathBuilderFlyOrbitPath()
{
    PathBuilderFlight_autoRegisterPathBuilderFlyOrbitPath = &DAT_142c69d00;
}
}   // namespace f4m_142bbe730

// @f4 0x142bbe730
// PathBuilderFlight::`dynamic atexit destructor for 'autoRegisterPathBuilderFlyPath''
namespace f4m_142bbe740 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* PathBuilderFlight_autoRegisterPathBuilderFlyPath;

void PathBuilderFlight_destroy_autoRegisterPathBuilderFlyPath()
{
    PathBuilderFlight_autoRegisterPathBuilderFlyPath = &DAT_142c69d00;
}
}   // namespace f4m_142bbe740

// @f4 0x142bbe740
// PathBuilderFlight::`dynamic atexit destructor for 'autoRegisterPathBuilderFlyTakeOffPath''
namespace f4m_142bbe750 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* PathBuilderFlight_autoRegisterPathBuilderFlyTakeOffPath;

void PathBuilderFlight_destroy_autoRegisterPathBuilderFlyTakeOffPath()
{
    PathBuilderFlight_autoRegisterPathBuilderFlyTakeOffPath = &DAT_142c69d00;
}
}   // namespace f4m_142bbe750

// @f4 0x142bbe750
// `anonymous namespace'::`dynamic atexit destructor for 'bFlightFavorXYCorrectionOnPathFailure''
namespace f4m_142bbe760 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bFlightFavorXYCorrectionOnPathFailure:Pathfinding".
extern SettingT<INISettingCollection> DAT_143748470;

// Exit-time destructor of the INI setting "bFlightFavorXYCorrectionOnPathFailure:Pathfinding".  src: STRING "bFlightFavorXYCorrectionOnPathFailure:Pathfinding" (the setting's key)
void DestroyINISetting_bFlightFavorXYCorrectionOnPathFailure_Pathfinding()
{
    DAT_143748470.~SettingT();
}
}   // namespace f4m_142bbe760
