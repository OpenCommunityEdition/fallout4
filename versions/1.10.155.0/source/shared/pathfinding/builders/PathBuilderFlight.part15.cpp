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
