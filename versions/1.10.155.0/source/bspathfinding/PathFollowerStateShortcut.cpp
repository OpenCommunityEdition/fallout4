#include "f4_common.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <atomic>
#include <float.h>

// @f4 0x142569390
// PathFollowerStateShortcut::PathFollowerStateShortcut   pathfollowerstateshortcut.cpp:47
namespace f4m_1425693a0 {
extern "C" void IPathFollowerState_ctor(void* self);
extern "C" void* DAT_143036960;

struct PathFollowerStateShortcut_1425693a0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
};

extern "C" PathFollowerStateShortcut_1425693a0* PathFollowerStateShortcut_ctor(PathFollowerStateShortcut_1425693a0* self)
{
    IPathFollowerState_ctor(self);
    self->vtable = &DAT_143036960;
    self->unk08 = 0xFFFFFFFFFFFFFFFFULL;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk10 = 0;
    self->unk18 = 0xFFFFFFFFFF7FFFFFULL;
    self->unk20 = 0xFFFFFFFFU;
    self->unk24 = 0;
    return self;
}
}   // namespace f4m_1425693a0

// @f4 0x142569830
// PathFollowerStateShortcut::SaveGame   pathfollowerstateshortcut.cpp:301
namespace f4m_142569840 {
class SaveDataStream
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void WriteUInt32(uint32_t value);
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void WriteBool(bool value);
};

struct SavedStateRecord {
    uint8_t unknown00[0x1c];
    uint32_t valueA;
    uint32_t valueB;
    bool flag;

    void Save(SaveDataStream* stream) const;
};

// src: reasoned name (writes two 32-bit fields and a flag to the save stream)
void SavedStateRecord::Save(SaveDataStream* stream) const
{
    stream->WriteUInt32(valueA);
    stream->WriteUInt32(valueB);
    stream->WriteBool(flag);
}
}   // namespace f4m_142569840

// @f4 0x142569880
// PathFollowerStateShortcut::LoadGame   pathfollowerstateshortcut.cpp:311
namespace f4m_142569890 {
struct Target_142569890 {
    uint8_t unk00[0x1c];
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
};

extern "C" void PathFollowerStateShortcut_LoadGame(Target_142569890* self, void* reader)
{
    void** vtable = *reinterpret_cast<void***>(reader);
    reinterpret_cast<void(*)(void*, uint32_t*)>(vtable[4])(reader, &self->unk1c);
    vtable = *reinterpret_cast<void***>(reader);
    reinterpret_cast<void(*)(void*, uint32_t*)>(vtable[4])(reader, &self->unk20);
    vtable = *reinterpret_cast<void***>(reader);
    reinterpret_cast<void(*)(void*, uint32_t*)>(vtable[10])(reader, &self->unk24);
}
}   // namespace f4m_142569890

// @f4 0x1425698d0
// PathFollowerStateShortcut::UpdateCanShortcut   pathfollowerstateshortcut.cpp:161
namespace f4m_1425698e0 {
struct Point3 {
  float x, y, z;
};
struct __declspec(align(16)) AlignedPoint {
  float x, y, z;
  __m128 load() const { return _mm_load_ps(&x); }
};
struct Waypoint {
  Point3 position;
  char pathData[60];
};
struct Path {
  char header[0x90];
  Waypoint *points;
  void *allocator;
  unsigned count;
};
struct AgentParameters {
  char actor[0xba];
  unsigned short movementFlags;
  char options[4];
  bool canShortcut() const { return ((movementFlags >> 7) & 1) != 0; }
  float radius;
  char abilities[0x18];
  unsigned char shortcutFlags;
};
struct MovementActor;
struct MovementActorMethods {
  void *baseMethods[23];
  unsigned (*identifier)(MovementActor *);
};
struct MovementActor {
  MovementActorMethods *methods;
  unsigned identifier() { return methods->identifier(this); }
};
struct FollowState {
  AlignedPoint position;
  char heading[16];
  AgentParameters *parameters;
  Path *path;
  MovementActor *actor;
  char progress[0x10];
  float waypoint;
};
extern unsigned __int64 DAT_145b5b6d8;
struct ShortcutTest {
  char query[0x18];
  float nextCheck;
  unsigned start, target;
  bool valid;
  int PathFollowerStateShortcut_CheckTraceResults();
  void PathFollowerStateShortcut_SubmitTrace(const AlignedPoint &, const Point3 &, float, unsigned);
  bool PathFollowerStateShortcut_UpdateCanShortcut(FollowState &state);
};

bool ShortcutTest::PathFollowerStateShortcut_UpdateCanShortcut(FollowState &state) {
  if (state.parameters && state.parameters->canShortcut() &&
      (state.parameters->shortcutFlags & 8) && state.path &&
      state.path->count > 2) {
    unsigned index = static_cast<unsigned>(state.waypoint);
    unsigned current = 0;
    if (index != 0)
      current = index;
    unsigned last = state.path->count - 1;
    if (current + 1 > last) {
      valid = false;
      start = target = ~0u;
      nextCheck = FLT_MAX;
    } else {
      float now = static_cast<float>(DAT_145b5b6d8) * 0.001f;
      if (current != start) {
        nextCheck = now;
        start = current;
        target = last;
        valid = false;
      }
      if (target >= current + 1 && target <= last) {
        switch (PathFollowerStateShortcut_CheckTraceResults()) {
        case 0:
          goto finished;
        case 2:
          --target;
          nextCheck = now + 0.5f;
          valid = false;
          break;
        case 1:
          valid = true;
          nextCheck = now + 1.0f;
          // A successful query schedules the next test before checking its
          // deadline.
        case -1:
          if (now >= nextCheck) {
            Waypoint *point = &state.path->points[target];
            if (point) {
              Point3 to = {point->position.x, point->position.y,
                           point->position.z + 128};
              AlignedPoint lift = {0, 0, 128};
              __m128 raised = _mm_add_ps(state.position.load(), lift.load());
              AlignedPoint from = {raised.m128_f32[0], raised.m128_f32[1],
                                   raised.m128_f32[2]};
              float x = to.x - from.x, y = to.y - from.y, z = to.z - from.z;
              if (!(x * x + y * y + z * z > 4096.0f * 4096.0f)) {
                float radius = 32.0f;
                unsigned actor = state.actor->identifier();
                if (state.parameters)
                  radius = state.parameters->radius;
                PathFollowerStateShortcut_SubmitTrace(from, to, radius, actor);
              } else {
                --target;
                nextCheck = now + 0.5f;
                valid = false;
              }
            }
          }
        }
      }
    }
  }
finished:
  return valid;
}
}   // namespace f4m_1425698e0

// @f4 0x142569de0
// PathFollowerStateShortcut::CheckTraceResults   pathfollowerstateshortcut.cpp:99
namespace f4m_142569df0 {
class bhkCollisionQueryRequest;

// Names a collision query whose results are picked up later; all bits set when there is none.
struct bhkCollisionQueryResultHandle {
    uint64_t m_uiHandle;
};

// The results of a collision query.
struct bhkCollisionQueryResult {
    bhkCollisionQueryResult() : m_pHits(0), m_uiHitCount(0), m_uiFilter(7) {}

    bool HasHit() const;

    void* m_pHits;
    uint32_t m_uiHitCount;
    uint32_t m_uiFilter;
};

namespace bhkCollisionQuery {
enum ResultsState {
    kResultsPending,
    kResultsReady,
    kResultsWaiting,
    kResultsInvalid
};

ResultsState GetResults(const bhkCollisionQueryResultHandle& aHandle, bhkCollisionQueryResult& aResult, bhkCollisionQueryRequest* apRequest);
}

// The path-following state that tries a straight shortcut and checks it with a collision trace.
class PathFollowerStateShortcut {
public:
    virtual ~PathFollowerStateShortcut();

private:
    enum TraceResult {
        kTraceWaiting = -1,
        kTraceNone,
        kTraceClear,
        kTraceBlocked
    };

    TraceResult CheckTraceResults();

    bhkCollisionQueryResultHandle m_hTrace;
};

// src: PC_PDB_2019 0x142569df0
PathFollowerStateShortcut::TraceResult PathFollowerStateShortcut::CheckTraceResults()
{
    TraceResult eResult = kTraceWaiting;
    if (m_hTrace.m_uiHandle != 0xFFFFFFFFFFFFFFFF) {
        bhkCollisionQueryResult result;
        switch (bhkCollisionQuery::GetResults(m_hTrace, result, 0)) {
        case bhkCollisionQuery::kResultsReady:
            eResult = result.HasHit() ? kTraceBlocked : kTraceClear;
            m_hTrace.m_uiHandle = 0xFFFFFFFFFFFFFFFF;
            break;
        case bhkCollisionQuery::kResultsWaiting:
            eResult = kTraceNone;
            break;
        case bhkCollisionQuery::kResultsInvalid:
            m_hTrace.m_uiHandle = 0xFFFFFFFFFFFFFFFF;
            eResult = kTraceNone;
            break;
        }
    }
    return eResult;
}
}   // namespace f4m_142569df0

// @f4 0x142569ec0
// PathFollowerStateShortcut::`scalar deleting destructor'
namespace f4m_142569ed0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void PathFollowerStateShortcut_dtor(void*, int);

void* PathFollowerStateShortcut_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    PathFollowerStateShortcut_dtor(apArg1, apArg2);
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
}   // namespace f4m_142569ed0

// @f4 0x142b40970
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b40980 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142b40980

// @f4 0x142b40990
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b409a0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b409a0

// @f4 0x142b409b0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142b409c0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142b409c0

// @f4 0x142b409d0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b409e0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b409e0

// @f4 0x142b409f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b40a00 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b40a00

// @f4 0x142b40a10
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b40a20 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b40a20

// @f4 0x142b40a30
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142b40a40 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1465951a4;
extern float DAT_1465951a8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1465951a4 = fBS2HkScaleSC_f;
	DAT_1465951a8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142b40a40

// @f4 0x142b40a60
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142b40a70 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_146595194;
extern float DAT_146595198;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_146595194 = fHk2BSScaleSC;
	DAT_146595198 = fHk2BSScaleSC;
}
}   // namespace f4m_142b40a70
