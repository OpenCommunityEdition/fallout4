#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <float.h>

// @f4 0x140390c60
// BGSWorldLocation::GetCell   bgsworldlocation.cpp:40
namespace f4m_140390c70 {
// addr: 0x140390c70
// src: PC_PDB_2019 0x140390c70
// src: public symbol name, PC_PDB_2019 0x140390c70

// BGSWorldLocation::GetCell

class TESObjectCELL_140390c70;

class TESForm_140390c70
{
public:
    unsigned char pad00[0x1a];
    unsigned char cFormType;  // +0x1a

    int GetFormType() const { return cFormType; }
};

class TESWorldSpace_140390c70 : public TESForm_140390c70
{
public:
    TESObjectCELL_140390c70* TESWorldSpace_GetCellFromKey(unsigned int auiKey) const;
};

struct NiPoint3_140390c70
{
    float x;
    float y;
    float z;
};

inline int FastFloor(float afValue)
{
    float fWhole = static_cast<float>(static_cast<int>(afValue));
    if (!(afValue - fWhole >= 0.0f))
        fWhole -= 1.0f;
    return static_cast<int>(fWhole);
}

class BGSWorldLocation_140390c70
{
public:
    NiPoint3_140390c70 Point;   // +0x00
    TESForm_140390c70* pSpace;  // +0x10

    TESObjectCELL_140390c70* BGSWorldLocation_GetCell() const;
};

TESObjectCELL_140390c70* BGSWorldLocation_140390c70::BGSWorldLocation_GetCell() const
{
    if (pSpace != nullptr)
    {
        int iType = pSpace->GetFormType();
        if (iType == 0x3f)
            return reinterpret_cast<TESObjectCELL_140390c70*>(pSpace);
        if (iType == 0x4a)
        {
            int iX = FastFloor(Point.x) >> 12;
            int iY = FastFloor(Point.y) >> 12;
            return static_cast<TESWorldSpace_140390c70*>(pSpace)->TESWorldSpace_GetCellFromKey((iX << 16) | (iY & 0xffff));
        }
    }
    return nullptr;
}
}   // namespace f4m_140390c70

// @f4 0x140390cf0
// BGSWorldLocation::GetCellOrWorld   bgsworldlocation.cpp:67
namespace f4m_140390d00 {
struct Node_140390d00 {
    uint8_t unk00[0x1a];
    uint8_t type;
};

struct Holder_140390d00 {
    uint8_t unk00[0x10];
    Node_140390d00* node;
};

extern "C" bool BGSWorldLocation_GetCellOrWorld(Holder_140390d00* self, Node_140390d00** outA, Node_140390d00** outB)
{
    Node_140390d00* node = self->node;
    if (node == nullptr) {
        return false;
    }
    uint32_t type = node->type;
    if (type == 0x4A) {
        *outB = node;
        *outA = nullptr;
        return true;
    }
    if (type == 0x3F) {
        *outA = node;
        *outB = nullptr;
        return true;
    }
    return false;
}
}   // namespace f4m_140390d00

// @f4 0x140390d90
// BGSWorldLocation::GetDistanceSquared   bgsworldlocation.cpp:116
namespace f4m_140390da0 {
struct SpacePosition
{
    float x;
    float y;
    float z;
    uint32_t unk0C;
    void* space;

    float BGSWorldLocation_GetDistanceSquared(const SpacePosition& other) const;
};

// Squared distance to another position in the same space; FLT_MAX across spaces.
float SpacePosition::BGSWorldLocation_GetDistanceSquared(const SpacePosition& other) const
{
    if (space != other.space)
        return FLT_MAX;
    float dx = other.x - x;
    float dy = other.y - y;
    float dz = other.z - z;
    return dx * dx + dy * dy + dz * dz;
}
}   // namespace f4m_140390da0

// @f4 0x140390e30
// BGSWorldLocation::GetModifiedDistanceSquared   bgsworldlocation.cpp:141
namespace f4m_140390e40 {
struct Vec3_140390e40
{
    float x, y, z;
};

struct Position_140390e40
{
    float x, y, z;
    float pad0c;
    void* cell;             // 0x10
};

extern float DAT_142c48d68;

float BGSWorldLocation_GetModifiedDistanceSquared(const Position_140390e40* a, const Position_140390e40* b, const Vec3_140390e40* scale)
{
    if (a->cell != b->cell)
        return DAT_142c48d68;
    float dx = (b->x - a->x) * scale->x;
    float dy = (b->y - a->y) * scale->y;
    float dz = (b->z - a->z) * scale->z;
    return dx * dx + dy * dy + dz * dz;
}
}   // namespace f4m_140390e40

// @f4 0x140390ef0
// BGSWorldLocation::SaveGame   bgsworldlocation.cpp:198
namespace f4m_140390f00 {
struct Buffer {
    uint8_t pad0[0x8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

struct Vec3Holder {
    float x;
    float y;
    float z;
    uint32_t unused;
    void* next;
};

void BGSSaveGameBuffer_ExpandBuffer(Buffer*, uint32_t);
void BGSSaveGameBuffer_SaveFormID(Buffer*, void*, int);

void BGSWorldLocation_SaveGame(Vec3Holder* src, Buffer* buf)
{
    float x = src->x;
    float y = src->y;
    float z = src->z;
    uint32_t newSize = buf->size + 12;
    if (newSize > buf->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buf, newSize);
    }
    float* dst = (float*)(buf->data + buf->size);
    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
    buf->size = newSize;
    BGSSaveGameBuffer_SaveFormID(buf, src->next, 0);
}
}   // namespace f4m_140390f00

// @f4 0x140390f90
// BGSWorldLocation::LoadGame   bgsworldlocation.cpp:208
namespace f4m_140390fa0 {
// BGSWorldLocation_LoadGame: loads the record from a save buffer: reads its first 12 bytes, then a form
// id; keeps the form only when it is of type 0x4A, or of type 0x3F with bit 0 of its flags
// set.

struct SavedForm
{
    unsigned char pad00[0x1a];
    unsigned char formType;
    unsigned char pad1b[0x25];
    unsigned char flags;
};

struct SaveBuffer
{
    void BGSLoadGameBuffer_LoadDataEndian(void* a_data, unsigned int a_size, unsigned int a_elementSize);
    void BGSLoadGameBuffer_LoadFormID(unsigned int* a_formID);
};

SavedForm* TESForm_GetFormByNumericID(unsigned int a_formID);

struct SavedFormRecord
{
    void BGSWorldLocation_LoadGame(SaveBuffer* a_buffer);

    unsigned char data[0x10];
    SavedForm* form;
};

void SavedFormRecord::BGSWorldLocation_LoadGame(SaveBuffer* a_buffer)
{
    a_buffer->BGSLoadGameBuffer_LoadDataEndian(this, 12, 4);
    unsigned int formID = 0;
    a_buffer->BGSLoadGameBuffer_LoadFormID(&formID);
    SavedForm* loaded = TESForm_GetFormByNumericID(formID);
    form = loaded;
    if (loaded) {
        unsigned int type = loaded->formType;
        switch (type) {
        case 0x3f:
            if (loaded->flags & 1) {
                return;
            }
            break;
        case 0x4a:
            return;
        }
        form = 0;
    }
}
}   // namespace f4m_140390fa0

// @f4 0x1429cb0f0
// `dynamic initializer for 'BGSWorldLocation::INVALID''   bgsworldlocation.cpp:25
namespace f4m_1429cb100 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float BGSWorldLocation_INVALID;
extern float DAT_1459d669c;
extern float DAT_1459d66a0;

void init_INVALID()
{
    BGSWorldLocation_INVALID = NiPoint3_ZERO;
    DAT_1459d669c = DAT_145c08da4;
    DAT_1459d66a0 = DAT_145c08da8;
}
}   // namespace f4m_1429cb100

// @f4 0x1429cb140
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429cb150 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429cb150

// @f4 0x1429cb150
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429cb160 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429cb160

// @f4 0x142b68670
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b68680 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142b68680

// @f4 0x142b68680
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b68690 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b68690
