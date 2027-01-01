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

// @f4 0x142b51650
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b51660 {
// Does nothing (an empty override or callback).
void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b51660
