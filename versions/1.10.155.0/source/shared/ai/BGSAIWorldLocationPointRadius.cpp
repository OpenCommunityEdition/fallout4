#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <float.h>
#include <xmmintrin.h>

// @f4 0x140007d40
// BGSAIWorldLocationPointRadius::BGSAIWorldLocationPointRadius   bgsaiworldlocationpointradius.cpp:51
namespace f4m_140007d40 {
// src: PC_PDB_2019 0x140007d40 (class layout from the same build)
class TESObjectCELL;
class TESWorldSpace;

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}

    float x, y, z;
};

extern NiPoint3 NiPoint3_INFINITY_POINT3;

class BGSAIWorldLocation
{
public:
    virtual ~BGSAIWorldLocation();
};

template <class T, class Base>
class BGSTypedItem : public Base
{
};

class BGSAIWorldLocationPointRadius : public BGSTypedItem<BGSAIWorldLocationPointRadius, BGSAIWorldLocation>
{
public:
    BGSAIWorldLocationPointRadius();

    NiPoint3 Point;                // 08
    TESObjectCELL* pParentCell;    // 18
    TESWorldSpace* pWorldSpace;    // 20
    float fRadius;                 // 28
    float fOrientation;            // 2C
    bool bShouldOrient;            // 30
    bool bPreferSoftPathing;       // 31
};

BGSAIWorldLocationPointRadius::BGSAIWorldLocationPointRadius()
    : Point(NiPoint3_INFINITY_POINT3), pParentCell(0), pWorldSpace(0), fRadius(0.0f), fOrientation(0.0f), bShouldOrient(false),
      bPreferSoftPathing(true)
{
}
}   // namespace f4m_140007d40

// @f4 0x140007d90
// BGSAIWorldLocationPointRadius::Clone   bgsaiworldlocationpointradius.cpp:121
namespace f4m_140007d90 {
struct BGSAIWorldLocationPointRadius;

struct BGSAIWorldLocationPointRadius
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    void* pParentCell; // +0x18
    void* pWorldSpace; // +0x20
    float fRadius; // +0x28
};

extern __declspec(thread) int etMemContextS;
void BGSAIWorldLocationPointRadius_Allocate(void*, void*, void*, float);

void BGSAIWorldLocationPointRadius_Clone(BGSAIWorldLocationPointRadius* apThis)
{
    int value = etMemContextS;
    etMemContextS = 0x70;
    BGSAIWorldLocationPointRadius_Allocate(&apThis->m8, apThis->pParentCell, apThis->pWorldSpace, apThis->fRadius);
    etMemContextS = value;
}
}   // namespace f4m_140007d90

// @f4 0x140007e00
// BGSAIWorldLocationPointRadius::GetRefDistanceSqFrom   bgsaiworldlocationpointradius.cpp:132
namespace f4m_140007e00 {
class IAIWorldLocation;
class TESObjectCELL;
class TESWorldSpace;

class TESObjectREFR {
public:
    char precedingFields[0xc0];
    struct OBJ_REFR {
        __declspec(align(16)) NiPoint3 angle;
        __declspec(align(16)) NiPoint3 location;
    } data;
};

class BGSAIWorldLocationPointRadius {
public:
    virtual ~BGSAIWorldLocationPointRadius();
    virtual IAIWorldLocation* Clone() const;
    virtual void RecycleChildren() const;
    virtual bool IsInSameWorld(TESObjectREFR* ref) const;
    virtual float GetRefDistanceSqFrom(TESObjectREFR* apThatRef) const;

    NiPoint3 Point;
    TESObjectCELL* pParentCell;
    TESWorldSpace* pWorldSpace;
    float fRadius, fOrientation;
    bool bShouldOrient, bPreferSoftPathing;
};

// src: PC_PDB_2019 0x140007e00
float BGSAIWorldLocationPointRadius::GetRefDistanceSqFrom(TESObjectREFR* apThatRef) const {
    float distance = FLT_MAX;
    if (IsInSameWorld(apThatRef)) {
        const NiPoint3& location = apThatRef->data.location;
        NiPoint3 delta = Point;
        delta.x -= location.x;
        delta.y -= location.y;
        delta.z -= location.z;
        distance = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    }
    return distance;
}
}   // namespace f4m_140007e00

// @f4 0x140007e80
// BGSAIWorldLocationPointRadius::IsRefAt   bgsaiworldlocationpointradius.cpp:148
namespace f4m_140007e80 {
// BGSAIWorldLocationPointRadius_IsRefAt: BGSAIWorldLocationPointRadius, virtual function slot 5 (point within radius test).

struct Actor_140007e80
{
    char pad[0xd0];
    float x;
    float y;
    float z;
};

class BGSAIWorldLocationPointRadius_140007e80
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual bool IsValid();
    virtual void V4();
    bool BGSAIWorldLocationPointRadius_IsRefAt(Actor_140007e80* ref);

    float x;
    float y;
    float z;
    char pad[0x14];
    float radius;
};

bool BGSAIWorldLocationPointRadius_140007e80::BGSAIWorldLocationPointRadius_IsRefAt(Actor_140007e80* ref)
{
    bool result = false;
    if (IsValid()) {
        float dz = ref->z - z;
        if (!((dz < 0.0f ? -dz : dz) > radius)) {
            float dx = ref->x - x;
            float dy = ref->y - y;
            result = dx * dx + dy * dy <= radius * radius;
        }
    }
    return result;
}
}   // namespace f4m_140007e80

// @f4 0x140007f10
// BGSAIWorldLocationPointRadius::GetOrientation   bgsaiworldlocationpointradius.cpp:166
namespace f4m_140007f10 {
// BGSAIWorldLocationPointRadius, virtual function slot 6 (src: RTTI):
// returns the float member at offset 0x2c.
class BGSAIWorldLocationPointRadius
{
public:
    virtual float BGSAIWorldLocationPointRadius_GetOrientation(void);

    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    float unk2c;
};

static_assert(offsetof(BGSAIWorldLocationPointRadius, unk2c) == 0x2c, "");

float BGSAIWorldLocationPointRadius::BGSAIWorldLocationPointRadius_GetOrientation(void)
{
    return unk2c;
}
}   // namespace f4m_140007f10

// @f4 0x140007f20
// BGSAIWorldLocationPointRadius::GetLocationCoord   bgsaiworldlocationpointradius.cpp:173
namespace f4m_140007f20 {
struct Object_140007f20
{
    uint8_t unk00[0x8];
    uint8_t value; // 0x08
};

// Returns the address of the member at offset 0x8.
uint8_t* BGSAIWorldLocationPointRadius_GetLocationCoord(Object_140007f20* object)
{
    return &object->value;
}
}   // namespace f4m_140007f20

// @f4 0x140007f30
// BGSAIWorldLocationPointRadius::GetParentCell   bgsaiworldlocationpointradius.cpp:179
namespace f4m_140007f30 {
struct Object_140007f30
{
    uint8_t unk00[0x18];
    uint64_t value; // 0x18
};

// Returns the 64-bit field at offset 0x18.
uint64_t BGSAIWorldLocationPointRadius_GetParentCell(const Object_140007f30* object)
{
    return object->value;
}
}   // namespace f4m_140007f30

// @f4 0x140007f40
// BGSAIWorldLocationPointRadius::GetWorldSpace   bgsaiworldlocationpointradius.cpp:185
namespace f4m_140007f40 {
struct Object_140007f40
{
    uint8_t unk00[0x20];
    uint64_t value; // 0x20
};

// Returns the 64-bit field at offset 0x20.
uint64_t BGSAIWorldLocationPointRadius_GetWorldSpace(const Object_140007f40* object)
{
    return object->value;
}
}   // namespace f4m_140007f40

// @f4 0x140007f50
// BGSAIWorldLocationPointRadius::IsMobile   bgsaiworldlocationpointradius.cpp:197
namespace f4m_140007f50 {
// Always answers false.
bool BGSAIWorldLocationPointRadius_IsMobile()
{
    return false;
}
}   // namespace f4m_140007f50

// @f4 0x140007f60
// BGSAIWorldLocationPointRadius::GetPathingShouldOrientAtEnd   bgsaiworldlocationpointradius.cpp:208
namespace f4m_140007f60 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

unsigned int BGSAIWorldLocationPointRadius_GetPathingShouldOrientAtEnd(UnkObject* self) {
    return self->unk30;
}
}   // namespace f4m_140007f60

// @f4 0x140007f70
// BGSAIWorldLocationPointRadius::GetPathingOrientAtEndTolerance   bgsaiworldlocationpointradius.cpp:219
namespace f4m_140007f70 {
extern float DAT_14371c308;
extern const float DEG_TO_RAD;

float BGSAIWorldLocationPointRadius_GetPathingOrientAtEndTolerance()
{
    return DEG_TO_RAD * DAT_14371c308;
}
}   // namespace f4m_140007f70

// @f4 0x140007f90
// BGSAIWorldLocationPointRadius::GetWorldLocation   bgsaiworldlocationpointradius.cpp:230
namespace f4m_140007f90 {
struct WorldLocationPosition {
  WorldLocationPosition(float x, float y, float z) : x(x), y(y), z(z) {}
  float x;
  float y;
  float z;
};
struct WorldLocationOutput {
  WorldLocationPosition position;
  void *space;
};
struct PointRadiusLocation {
  void **vtable;
  WorldLocationPosition position;
  float radius;
  void *cell;
  void *world;
};

// src: RTTI BGSAIWorldLocationPointRadius; reasoned position and space output.
bool CopyPointRadiusLocation(const PointRadiusLocation *location,
                              WorldLocationOutput *output) {
  void *space = location->cell;
  if (!space)
    space = location->world;
  WorldLocationPosition position(location->position.x, location->position.y,
                                  location->position.z);
  output->space = space;
  output->position = position;
  return space != 0;
}
}   // namespace f4m_140007f90

// @f4 0x140007fd0
// BGSAIWorldLocationPointRadius::GetPreferSoftPathing   bgsaiworldlocationpointradius.cpp:237
namespace f4m_140007fd0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
    uint8_t unk31;
};

unsigned int BGSAIWorldLocationPointRadius_GetPreferSoftPathing(UnkObject* self) {
    return self->unk31;
}
}   // namespace f4m_140007fd0

// @f4 0x140007fe0
// BGSAIWorldLocationPointRadius::SetRadius   bgsaiworldlocationpointradius.cpp:243
namespace f4m_140007fe0 {
// BGSAIWorldLocationPointRadius_SetRadius: float setter at offset 0x28.
// src: reasoned â€” movss setter shape.
struct Self140007fe0 {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    float value;
};
void BGSAIWorldLocationPointRadius_SetRadius(Self140007fe0* self, float v) { self->value = v; }
}   // namespace f4m_140007fe0

// @f4 0x140007ff0
// BGSAIWorldLocationPointRadius::Allocate   bgsaiworldlocationpointradius.cpp:59
namespace f4m_140007ff0 {
struct TESObjectREFR {
    bool IsActor() const { return (flags & 1) != 0; }

    uint8_t unk00[0x40];
    uint8_t flags;
    uint8_t unk41[0x87];
    void* parent;
};

struct Point3 {
    __forceinline Point3& operator=(const Point3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    int32_t x;
    int32_t y;
    int32_t z;
};

struct ImpactEvent {
    uint64_t unk00;
    Point3 position;
    uint32_t unk14;
    TESObjectREFR* ref;
    void* owner;
    float strength;
    float radius;
    bool active;
    bool clamped;
};

class EventPool {
public:
    virtual void Unk00();
    virtual ImpactEvent* Create();
};

extern EventPool* BGSAIWorldLocationPointRadius_LocFactory;
extern const float DAT_14371b450;
extern const float DAT_14371b438;

// Queues an impact event.
void BGSAIWorldLocationPointRadius_Allocate_2(const Point3* position, TESObjectREFR* ref, void* owner, float strength, float radius) {
    ImpactEvent* event = BGSAIWorldLocationPointRadius_LocFactory->Create();
    bool clamped = strength < DAT_14371b450;
    event->position = *position;
    event->ref = ref;
    event->owner = owner;
    if (clamped) {
        strength = DAT_14371b438;
    }
    event->strength = strength;
    event->active = true;
    event->clamped = clamped;
    event->radius = radius;
    if (ref) {
        if (!owner) {
            owner = ref->IsActor() ? 0 : ref->parent;
        }
        event->owner = owner;
        event->ref = ref->IsActor() ? ref : 0;
    }
}
}   // namespace f4m_140007ff0

// @f4 0x1400080c0
// BGSAIWorldLocationPointRadius::Allocate   bgsaiworldlocationpointradius.cpp:92
namespace f4m_1400080c0 {
// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }

    float x, y, z;
};

class TESWorldSpace;

// src: PC_PDB_2019 (TESObjectCELL; only the fields used here)
class TESObjectCELL
{
public:
    enum { CF_INTERIOR = 1 };

    bool IsInterior() const { return (sCellFlags & CF_INTERIOR) != 0; }
    TESWorldSpace* GetWorldSpace() const { return IsInterior() ? 0 : pWorldSpace; }

    char m_formData[0x40];      // 00 (TESForm, TESFullName and the grass locks)
    uint16_t sCellFlags;        // 40
    char m_cellData[0x86];      // 42
    TESWorldSpace* pWorldSpace; // C8
};

class IAIWorldLocation;

// src: reasoned name: the registered creator of a world-location type (BSTDerivedCreator, a factory entry)
class IAIWorldLocationCreator
{
public:
    virtual ~IAIWorldLocationCreator();
    virtual IAIWorldLocation* Create() const;
};

extern IAIWorldLocationCreator* BGSAIWorldLocationPointRadius_LocFactory;   // creator registered for BGSAIWorldLocationPointRadius

// src: PC_PDB_2019 (BGSAIWorldLocationPointRadius, Shared/AI/BGSAIWorldLocationPointRadius.h)
class BGSAIWorldLocationPointRadius
{
public:
    static BGSAIWorldLocationPointRadius* Allocate(const NiPoint3& arPoint, TESObjectCELL* apParentCell,
                                                   TESWorldSpace* apWorldSpace, float afRadius);

    void* m_vtable;                 // 00
    NiPoint3 Point;                 // 08
    TESObjectCELL* pParentCell;     // 18
    TESWorldSpace* pWorldSpace;     // 20
    float fRadius;                  // 28
    float fOrientation;             // 2C
    bool bShouldOrient;             // 30
    bool bPreferSoftPathing;        // 31
};

// src: PC_PDB_2019 0x1400080c0
BGSAIWorldLocationPointRadius* BGSAIWorldLocationPointRadius::Allocate(const NiPoint3& arPoint, TESObjectCELL* apParentCell,
                                                                       TESWorldSpace* apWorldSpace, float afRadius)
{
    BGSAIWorldLocationPointRadius* pLocation = (BGSAIWorldLocationPointRadius*)BGSAIWorldLocationPointRadius_LocFactory->Create();
    bool bTooSmall = afRadius < 25.0f;
    pLocation->Point = arPoint;
    pLocation->pParentCell = apParentCell;
    pLocation->pWorldSpace = apWorldSpace;
    pLocation->fRadius = bTooSmall ? 100.0f : afRadius;
    pLocation->bShouldOrient = false;
    pLocation->bPreferSoftPathing = bTooSmall;
    if (apParentCell) {
        pLocation->pWorldSpace = apWorldSpace ? apWorldSpace : apParentCell->GetWorldSpace();
        pLocation->pParentCell = apParentCell->IsInterior() ? apParentCell : 0;
    }
    return pLocation;
}
}   // namespace f4m_1400080c0

// @f4 0x140008180
// BGSAIWorldLocationPointRadius::SaveGame   bgsaiworldlocationpointradius.cpp:251
namespace f4m_140008180 {
// src: RTTI; the class whose virtual slot 24 this is.
class BGSAIWorldLocationPointRadius
{
public:
    virtual ~BGSAIWorldLocationPointRadius();

    float     unk08;    // 08
    float     unk0c;    // 0c
    float     unk10;    // 10
    uint32_t  unk14;    // 14
    void*     unk18;    // 18
    void*     unk20;    // 20
    float     unk28;    // 28
    float     unk2c;    // 2c
    uint8_t   unk30;    // 30
    uint8_t   unk31;    // 31
};

void BGSSaveGameBuffer_SaveFormID(void* writer, const void* value, bool flag);
void BGSSaveGameBuffer_ExpandBuffer(void* writer, uint32_t size);

// The writer the game serialises through: a buffer that grows on demand.
struct Writer
{
    uint32_t unk00;
    uint32_t unk04;
    uint8_t* data;      // 08
    uint32_t capacity;  // 10
    uint32_t used;      // 14
};

inline void WriterFloat(Writer* writer, float value)
{
    uint32_t end = writer->used + 4;
    if (end > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, end);

    *(float*)&writer->data[writer->used] = value;
    writer->used = end;
}

inline void WriterByte(Writer* writer, uint8_t value)
{
    uint32_t end = writer->used + 1;
    if (end > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, end);

    writer->data[writer->used] = value;
    writer->used = end;
}

inline void WriterVector(Writer* writer, float x, float y, float z)
{
    uint32_t end = writer->used + 12;
    if (end > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, end);

    float* at = (float*)&writer->data[writer->used];
    at[0] = x;
    at[1] = y;
    at[2] = z;
    writer->used = end;
}

void BGSAIWorldLocationPointRadius_SaveGame(BGSAIWorldLocationPointRadius* location, Writer* writer)
{
    float x = location->unk08;
    float y = location->unk0c;
    float z = location->unk10;
    WriterVector(writer, x, y, z);

    BGSSaveGameBuffer_SaveFormID(writer, location->unk18, false);
    BGSSaveGameBuffer_SaveFormID(writer, location->unk20, false);

    WriterFloat(writer, location->unk28);
    WriterFloat(writer, location->unk2c);
    WriterByte(writer, location->unk30);
    WriterByte(writer, location->unk31);
}
}   // namespace f4m_140008180

// @f4 0x1400082d0
// BGSAIWorldLocationPointRadius::LoadGame   bgsaiworldlocationpointradius.cpp:264
namespace f4m_1400082d0 {
class TESObjectCELL : public TESForm
{
public:
    virtual ~TESObjectCELL();
};

class TESWorldSpace : public TESForm
{
public:
    virtual ~TESWorldSpace();
};

struct Reader;

void BGSLoadGameBuffer_LoadDataEndian(Reader* reader, void* destination, uint32_t size, uint32_t align);
void BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* value);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form ID from the reader and resolves it.
inline TESForm* ReadForm(Reader* reader)
{
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &formID);
    return TESForm_GetFormByNumericID(formID);
}

// What the loader fills in for a cell reference.
struct CellLoadData
{
    uint64_t        unk00;
    uint32_t        unk08;
    uint32_t        unk0c;
    uint32_t        unk10;
    uint32_t        unk14;
    TESObjectCELL*  cell;        // 18
    TESWorldSpace*  worldSpace;  // 20
    uint32_t        unk28;
    uint32_t        unk2c;
    uint8_t         unk30;
    uint8_t         unk31;
};

void BGSAIWorldLocationPointRadius_LoadGame(CellLoadData* data, Reader* reader)
{
    BGSLoadGameBuffer_LoadDataEndian(reader, &data->unk08, 12, 4);

    data->cell = dynamic_cast<TESObjectCELL*>(ReadForm(reader));
    data->worldSpace = dynamic_cast<TESWorldSpace*>(ReadForm(reader));

    BGSLoadGameBuffer_LoadDataEndian(reader, &data->unk28, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &data->unk2c, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &data->unk30, 1, 1);
    return BGSLoadGameBuffer_LoadDataEndian(reader, &data->unk31, 1, 1);
}
}   // namespace f4m_1400082d0

// @f4 0x1400083e0
// BGSAIWorldLocationPointRadius::InitLoadGame   bgsaiworldlocationpointradius.cpp:277
namespace f4m_1400083e0 {
// BGSAIWorldLocationPointRadius virtual slot 26: empty implementation, returns immediately.
void BGSAIWorldLocationPointRadius_InitLoadGame() {
}
}   // namespace f4m_1400083e0

// @f4 0x1400083f0
// <lambda_b0fd01f3494bc01a6e499b93c145f7a9>::<lambda_b0fd01f3494bc01a6e499b93c145f7a9>   bsqueuedresourcecollection.h:216
namespace f4m_1400083f0 {
// Copies a 32-bit value from source to destination and returns the destination.
uint32_t* lambda_b0fd01f3_ctor(uint32_t* destination, const uint32_t* source)
{
    *destination = *source;
    return destination;
}
}   // namespace f4m_1400083f0

// @f4 0x140008400
// <lambda_b0fd01f3494bc01a6e499b93c145f7a9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140008400 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_b0fd01f3_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140008400

// @f4 0x140008480
// <lambda_75535eeea625fc707aa75a04133ee386>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140008480 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_75535eee_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140008480

// @f4 0x140008550
// <lambda_36fae11deaa3efe8e125d10093ff30a7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140008550 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_36fae11d_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140008550

// @f4 0x1400085a0
// <lambda_36fae11deaa3efe8e125d10093ff30a7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1400085a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_36fae11d(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1400085a0

// @f4 0x140008620
// <lambda_dbda1aecb494bdd1956ca5e7c0a2dc55>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140008620 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_dbda1aec_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140008620

// @f4 0x140008640
// <lambda_dbda1aecb494bdd1956ca5e7c0a2dc55>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140008640 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_dbda1aec(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140008640

// @f4 0x140008670
// BGSLoadGameBuffer::LoadFormID<TESWorldSpace>   bgsloadgamebuffer.h:123
namespace f4m_140008670 {
class TESWorldSpace : public TESForm {
};

bool BGSLoadGameBuffer_LoadFormID(void* stream, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: reasoned name (reads a form ID and resolves it to a worldspace)
bool ReadWorldSpace(void* stream, TESWorldSpace** worldSpace)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(stream, &formID);
    *worldSpace = dynamic_cast<TESWorldSpace*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace f4m_140008670

// @f4 0x1400086d0
// BGSSaveGameBuffer::SaveSimpleData<float>   bgssavegamebuffer.h:147
namespace f4m_1400086d0 {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* buffer, uint32_t requiredCapacity);

// src: byte-buffer append routine
void AppendFloat(void* buffer, float value)
{
    uint8_t* self = static_cast<uint8_t*>(buffer);
    uint32_t& size = *reinterpret_cast<uint32_t*>(self + 0x14);
    const uint32_t end = size + 4;

    if (end > *reinterpret_cast<uint32_t*>(self + 0x10))
        BGSSaveGameBuffer_ExpandBuffer(buffer, end);

    const uint32_t offset = size;
    uint8_t* data = *reinterpret_cast<uint8_t**>(self + 0x08);
    *reinterpret_cast<float*>(data + offset) = value;
    size = end;
}
}   // namespace f4m_1400086d0

// @f4 0x140008780
// BGSTypedItem<BGSAIWorldLocationPointRadius,BGSAIWorldLocation>::`scalar deleting destructor'
namespace f4m_140008780 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSAIWorldLocation_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSTypedItem_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSAIWorldLocation_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140008780

// @f4 0x1400087e0
// BGSAIWorldLocationPointRadius::`scalar deleting destructor'
namespace f4m_1400087e0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSAIWorldLocation_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSAIWorldLocationPointRadius_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSAIWorldLocation_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1400087e0

// @f4 0x140008860
// BGSAIWorldLocationPointRadius::GetRadius   bgsaiworldlocationpointradius.h:60
namespace f4m_140008860 {
// BGSAIWorldLocationPointRadius_GetRadius: float getter at offset 0x28.
// src: reasoned â€” movss getter shape.
struct Self140008860 {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    float value;
};
float BGSAIWorldLocationPointRadius_GetRadius(Self140008860* self) { return self->value; }
}   // namespace f4m_140008860

// @f4 0x140008870
// BGSWorldLocation::GetSpace   bgsworldlocation.h:46
namespace f4m_140008870 {
struct Object_140008870
{
    uint8_t unk00[0x10];
    uint64_t value; // 0x10
};

// Returns the 64-bit field at offset 0x10.
uint64_t BGSWorldLocation_GetSpace(const Object_140008870* object)
{
    return object->value;
}
}   // namespace f4m_140008870

// @f4 0x140008880
// TESObjectCELL::GetWorldSpace   tesobjectcell.h:1053
namespace f4m_140008880 {
struct AIWorldLocation  // src: field offsets from the executable
{
    uint8_t pad00[0x40];
    uint8_t flags;
    uint8_t pad41[0x87];
    void* linkedLocation;
};

// TESObjectCELL_GetWorldSpace: return the linked location unless the disabled bit is set.
void* TESObjectCELL_GetWorldSpace(AIWorldLocation* self)
{
    if (self->flags & 1)
        return nullptr;
    return self->linkedLocation;
}
}   // namespace f4m_140008880

// @f4 0x1400088a0
// BGSLoadGameBuffer::LoadData   bgsloadgamebuffer.h:87
namespace f4m_1400088a0 {
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, void*, int);

void BGSLoadGameBuffer_LoadData(void* apArg1, void* apArg2, void* apArg3)
{
    BGSLoadGameBuffer_LoadDataEndian(apArg1, apArg2, apArg3, 4);
}
}   // namespace f4m_1400088a0

// @f4 0x1400088b0
// BGSTypedItem<BGSAIWorldLocationPointRadius,BGSAIWorldLocation>::QType   bgstypeditem.h:46
namespace f4m_1400088b0 {
extern uint8_t BGSTypedItem_TypeName[];

// Returns the address of a static object.
void* BGSTypedItem_QType()
{
    return BGSTypedItem_TypeName;
}
}   // namespace f4m_1400088b0

// @f4 0x1400088c0
// BGSSaveGameBuffer::SaveData   bgssavegamebuffer.h:91
namespace f4m_1400088c0 {
struct ByteBuffer
{
    void* vtable;
    unsigned char* bytes;
    uint32_t capacity;
    uint32_t size;
};

void BGSSaveGameBuffer_ExpandBuffer(ByteBuffer* buffer, uint32_t requiredCapacity);
void BGSSaveGameBuffer_SaveDataEndian(ByteBuffer* buffer, const void* source, uint32_t byteCount,
                   uint32_t elementSize, uint32_t writeFlags);

void BGSSaveGameBuffer_SaveData(ByteBuffer* buffer, const float& source, uint32_t byteCount, uint32_t writeFlags)
{
    if (byteCount == sizeof(float))
    {
        const float value = source;
        const uint32_t newSize = buffer->size + byteCount;
        if (newSize > buffer->capacity)
            BGSSaveGameBuffer_ExpandBuffer(buffer, newSize);
        *reinterpret_cast<float __unaligned*>(buffer->bytes + buffer->size) = value;
        buffer->size = newSize;
    }
    else
    {
        BGSSaveGameBuffer_SaveDataEndian(buffer, &source, byteCount, sizeof(float), writeFlags);
    }
}
}   // namespace f4m_1400088c0

// @f4 0x14299fe50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_14299fe60 {
void destroy_MaxKeyValue();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue()
{
    return atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_14299fe60

// @f4 0x14299fe60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_14299fe70 {
void destroy_MaxKeyValue_2();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_2()
{
    return atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_14299fe70

// @f4 0x14299fe70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_14299fe80 {
void destroy_MaxKeyValue_3();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_3()
{
    return atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_14299fe80

// @f4 0x14299fe80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_14299fe90 {
void destroy_MaxKeyValue_4();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_4()
{
    return atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_14299fe90

// @f4 0x14299fe90
// `dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationPointRadius,BGSAIWorldLocation>::TypeName''   bgstypeditem.h:57
namespace f4m_14299fea0 {
void BSFixedString_ctor(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName();
extern uint64_t BGSTypedItem_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName() {
    BSFixedString_ctor(&BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_14299fea0

// @f4 0x14299feb0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_14299fec0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_14299fec0

// @f4 0x142b51620
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b51630 {
// Does nothing (an empty override or callback).
void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142b51630

// @f4 0x142b51630
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b51640 {
// Does nothing (an empty override or callback).
void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142b51640

// @f4 0x142b51640
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b51650 {
// Does nothing (an empty override or callback).
void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b51650

// @f4 0x142b51650
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b51660 {
// Does nothing (an empty override or callback).
void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b51660

// @f4 0x142b51660
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationPointRadius,BGSAIWorldLocation>::TypeName''
namespace f4m_142b51670 {
void BSFixedString_dtor(void* object);
extern char BGSTypedItem_TypeName;

void destroy_TypeName()
{
    BSFixedString_dtor(&BGSTypedItem_TypeName);
}
}   // namespace f4m_142b51670
