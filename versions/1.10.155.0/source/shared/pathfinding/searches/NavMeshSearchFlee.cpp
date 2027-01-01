#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include <cstdint>

// @f4 0x1407891c0
// NavMeshSearchFlee::NavMeshSearchFlee   navmeshsearchflee.cpp:42
namespace f4m_1407891d0 {
struct Object
{
	void** pVtable;
	char pad08[0x160];
	unsigned __int64 u168;
	char pad170[0x30];
	unsigned char u1a0;
};
extern void* DAT_142d00260[];
void AStarSearch_ctor(Object* apThis);

Object* NavMeshSearchFlee_ctor(Object* apThis)
{
	AStarSearch_ctor(apThis);
	apThis->pVtable = DAT_142d00260;
	apThis->u168 = 0;
	apThis->u1a0 = 0;
	return apThis;
}
}   // namespace f4m_1407891d0

// @f4 0x140789200
// NavMeshSearchFlee::~NavMeshSearchFlee   navmeshsearchflee.cpp:47
namespace f4m_140789210 {
extern "C" void* DAT_142d00260;
extern "C" void AStarSearch_dtor(void* self);

struct RefObj_140789210 {
    void* vtable;
    volatile long refCount;
};

struct Cls_140789210 {
    void* vtable;
    uint8_t unk08[0x160];
    RefObj_140789210* refObj;
};

extern "C" void NavMeshSearchFlee_dtor(Cls_140789210* self)
{
    self->vtable = &DAT_142d00260;
    RefObj_140789210* p = self->refObj;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(p, 1);
        }
    }
    AStarSearch_dtor(self);
}
}   // namespace f4m_140789210

// @f4 0x140789250
// NavMeshSearchFlee::BuildNodePath   navmeshsearchflee.cpp:62
namespace f4m_140789260 {
extern float DAT_142c4b1d0;

struct NiBound {
    void SetCenter(const NiPoint3& c)
    {
        center.x = c.x;
        center.y = c.y;
        center.z = c.z;
    }

    NiPoint3 center;
    float radius;
};

struct NiRefObject {
    virtual void DeleteThis(uint32_t flags);

    uint32_t refCount;
};

struct TargetObject : NiRefObject {
    bool HasFlag(uint32_t mask) const { return (flags & mask) > 0; }

    NiPoint3 position;
    uint8_t field_1c[0x3c];
    NiPoint3 field_58;
    uint8_t field_64[0x1e];
    uint8_t flags;
    uint8_t field_83[0x15];
    void* parent;
    uint8_t field_a0[0x1a];
    uint8_t field_ba;
    uint8_t field_bb[0x85];
    float radius;
};

struct KeySource {
    virtual void vfunc_00();
    virtual uint32_t GetKey();
};

struct TrackInfo {
    KeySource* source;
    uint16_t id;
    uint16_t field_0a;
    uint32_t field_0c;
    uint32_t field_10;
    uint32_t field_14;
    uint32_t field_18;
};

struct TrackPoint {
    uint8_t field_00[0x10];
    NiPoint3 position;
    uint8_t field_1c[0x4];
};

struct TrackList {
    TrackPoint& operator[](uint32_t index) { return static_cast<TrackPoint*>(allocator.data)[index]; }

    void* field_00;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};

struct Tracker {
    float GetLimit() const
    {
        float limit = target->radius * 0.5f;
        if (limit >= DAT_142c4b1d0) {
            limit = DAT_142c4b1d0;
        }
        return limit;
    }

    uint8_t field_000[0x120];
    void* entry;
    uint8_t field_128[0x40];
    TargetObject* target;
    KeySource* source;
    uint16_t id;
    uint16_t field_17a;
    uint32_t field_17c;
    uint32_t field_180;
    uint32_t field_184;
    uint32_t field_188;
    uint32_t field_18c;
    NiBound bound;
    bool hasCenter;
    NiPoint3 center;
};

static inline float DistanceSquared(const NiPoint3& a, const NiPoint3& b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    return dx * dx + dy * dy + dz * dz;
}

extern NiPoint3 NiPoint3_ZERO;

void BSPathingAvoidNodeArray_ComputeCenter(void* node, NiPoint3* point, NiPoint3* center);
void* AStarSearch_AddNode(Tracker* tracker, uint32_t key, TrackInfo* info, float delay, float duration);
void NavMeshSearchFlee_SetNodeData(Tracker* tracker, void* entry, KeySource* source, uint16_t id);
bool AStarSearch_Search(Tracker* tracker, TrackList* list, void* context, bool flag);

bool NavMeshSearchFlee_BuildNodePath(Tracker* tracker, TargetObject** targetRef, TrackInfo* info, TrackList* list, void* context)
{
    TargetObject* newTarget = *targetRef;
    TargetObject* oldTarget = tracker->target;
    if (newTarget != oldTarget) {
        if (newTarget) {
            _InterlockedIncrement(reinterpret_cast<long*>(&newTarget->refCount));
        }
        tracker->target = newTarget;
        if (oldTarget && _InterlockedDecrement(reinterpret_cast<long*>(&oldTarget->refCount)) == 0) {
            oldTarget->DeleteThis(1);
        }
    }

    tracker->source = info->source;
    tracker->id = info->id;
    tracker->field_180 = info->field_10;
    tracker->field_184 = info->field_14;
    tracker->field_188 = info->field_18;

    NiPoint3 position = (*targetRef)->position;
    tracker->bound.SetCenter(NiPoint3_ZERO);
    tracker->bound.radius = (*targetRef)->radius;
    if (tracker->target->parent) {
        BSPathingAvoidNodeArray_ComputeCenter(tracker->target->parent, &position, &tracker->bound.center);
    }

    uint32_t typeBits = info->source->GetKey() << 16;
    uint32_t key = info->id | typeBits;
    void* entry = AStarSearch_AddNode(tracker, key, info, 0.0f, 0.0f);
    if (!tracker->entry) {
        tracker->entry = entry;
    }
    NavMeshSearchFlee_SetNodeData(tracker, entry, info->source, info->id);

    if (!(*targetRef)->HasFlag(2)) {
        tracker->hasCenter = true;
        tracker->center = tracker->target->field_58;
    }

    bool result = AStarSearch_Search(tracker, list, context, tracker->target->field_ba & 1);
    if (!result && list->array.size != 0) {
        NiPoint3 last = (*list)[list->array.size - 1].position;
        float limit = tracker->GetLimit();
        if (DistanceSquared(position, last) > limit * limit) {
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_140789260

// @f4 0x140789ee0
// BSTSmartPointer<PathingRequestFlee,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_140789ef0 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted140789ef0 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer140789ef0 {
    RefCounted140789ef0* object;

    SmartPointer140789ef0* BSTSmartPointer_op_assign(const SmartPointer140789ef0& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer140789ef0* SmartPointer140789ef0::BSTSmartPointer_op_assign(const SmartPointer140789ef0& other)
{
    RefCounted140789ef0* newObject = other.object;
    RefCounted140789ef0* oldObject = object;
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
}   // namespace f4m_140789ef0

// @f4 0x140789f30
// NavMeshSearchFlee::`scalar deleting destructor'
namespace f4m_140789f40 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x160];
    Object2* m168; // +0x168
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142d00260[];
extern unsigned char DAT_1438cc980[];
void* AStarSearch_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* NavMeshSearchFlee_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d00260;
    if (apArg1->m168 != 0)
    {
        Object2* value = apArg1->m168;
        if (_InterlockedDecrement((long*)&apArg1->m168->m8) == 0)
        {
            value->vf0(1);
        }
    }
    AStarSearch_dtor(apArg1);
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
}   // namespace f4m_140789f40

// @f4 0x142a65c60
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a65c70 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a65c70

// @f4 0x142a65c80
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a65c90 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a65c90

// @f4 0x142a65ca0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a65cb0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a65cb0

// @f4 0x142a65cc0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a65cd0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a65cd0

// @f4 0x142a65ce0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a65cf0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a65cf0
