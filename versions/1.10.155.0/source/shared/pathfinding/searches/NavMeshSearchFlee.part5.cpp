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
