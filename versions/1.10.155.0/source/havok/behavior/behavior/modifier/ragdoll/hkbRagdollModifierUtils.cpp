#include "f4_common.h"
#include "havok_base.h"

// @f4 0x141fcd300
// hkbRagdollModifierUtils::setRealTrackData   hkbragdollmodifierutils.cpp:475
namespace f4m_141fcd310 {
// Track headers follow the aligned master header in the same allocation.
class hkbGeneratorOutput
{
public:
    struct MasterHeader
    {
        int m_numBytes;
        int m_numTracks;
    };

    struct TrackHeader
    {
        enum { kDisabled = 0x10 };

        short m_capacity;
        short m_numData;
        short m_dataOffset;
        short m_elementSize;
        float m_onFraction;
        unsigned char m_flags;
        unsigned char m_type;
    };

    struct Tracks
    {
        __declspec(align(16)) MasterHeader m_masterHeader;

        TrackHeader* headers() { return reinterpret_cast<TrackHeader*>(this + 1); }
    };

    struct Track
    {
        TrackHeader* m_header;
        void* m_data;
    };

    Track getTrack(int trackId)
    {
        TrackHeader* header = &m_tracks->headers()[trackId];
        Track track = {header, reinterpret_cast<char*>(m_tracks) + header->m_dataOffset};
        return track;
    }

    Tracks* m_tracks;
    bool m_ownsTracks;
};

static_assert(sizeof(hkbGeneratorOutput) == 0x10, "Generator output size");
static_assert(sizeof(hkbGeneratorOutput::TrackHeader) == 0x10, "Generator track header size");
static_assert(sizeof(hkbGeneratorOutput::Tracks) == 0x10, "First track header offset");

class hkbRagdollModifierUtils
{
    static void setRealTrackData(hkbGeneratorOutput& output, int trackId, float value);
};

// src: PC_PDB_2019 0x141fcd310
void hkbRagdollModifierUtils::setRealTrackData(hkbGeneratorOutput& output, int trackId, float value)
{
    hkbGeneratorOutput::Tracks& tracks = *output.m_tracks;
    if (tracks.m_masterHeader.m_numTracks <= trackId ||
        (tracks.headers()[trackId].m_flags & hkbGeneratorOutput::TrackHeader::kDisabled))
        return;

    hkbGeneratorOutput::Track track = output.getTrack(trackId);
    if (track.m_header->m_capacity > 0)
    {
        *static_cast<float*>(track.m_data) = value;
        track.m_header->m_onFraction = 1.0f;
    }
}
}   // namespace f4m_141fcd310

// @f4 0x141fcd340
// hkMath::min2<int,int>   hkssemathfuncs.inl:856
namespace f4m_141fcd350 {
int hkMath_min2(int apArg1, int apArg2)
{
    return (apArg1 < apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_141fcd350

// @f4 0x141fcd350
// hkEnum<enum hkbGeneratorOutput::TrackTypes,signed char>::hkEnum<enum hkbGeneratorOutput::TrackTypes,signed char>   hkbasetypes.h:749
namespace f4m_141fcd360 {
struct Obj_141fcd360
{
    void* hkEnum_ctor();
};

void* Obj_141fcd360::hkEnum_ctor()
{
    return this;
}
}   // namespace f4m_141fcd360

// @f4 0x141fcd360
// hkFlags<enum hkbGeneratorOutput::TrackFlags,signed char>::hkFlags<enum hkbGeneratorOutput::TrackFlags,signed char>   hkbasetypes.h:792
namespace f4m_141fcd370 {
struct Obj_141fcd370
{
    void* hkFlags_ctor();
};

void* Obj_141fcd370::hkFlags_ctor()
{
    return this;
}
}   // namespace f4m_141fcd370

// @f4 0x141fcd370
// hkPointerMap<int,int,hkContainerHeapAllocator>::hkPointerMap<int,int,hkContainerHeapAllocator>   hkpointermap.h:120
namespace f4m_141fcd380 {
void hkMapBase_ctor(void*);

void* hkPointerMap_ctor(void* apArg1)
{
    hkMapBase_ctor(apArg1);
    return apArg1;
}
}   // namespace f4m_141fcd380

// @f4 0x141fcd3a0
// hkbRealToIntMap::hkbRealToIntMap   hkbragdollmodifierutils.cpp:97
namespace f4m_141fcd3b0 {
void hkMapBase_ctor(void*);

void* hkbRealToIntMap_ctor(void* apArg1)
{
    hkMapBase_ctor(apArg1);
    return apArg1;
}
}   // namespace f4m_141fcd3b0

// @f4 0x141fcd3c0
// hkbRealToIntMap::~hkbRealToIntMap
namespace f4m_141fcd3d0 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkbRealToIntMap_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_141fcd3d0

// @f4 0x141fcd450
// hkbRealToIntMap::hasKey   hkbragdollmodifierutils.cpp:113
namespace f4m_141fcd460 {
// src: PC_PDB_2019 0x141fcd460
// hkbRealToIntMap::hasKey(float key)
// The bit pattern of the float key is used as the map's integer key.

class Dummy;

struct RealIntMapStorage
{
    void* m_table;
    int m_numElements;
    int m_fieldC;
};

extern "C" {
Dummy* hkMapBase_findKey(const RealIntMapStorage* map, unsigned __int64 key);
}

union FloatBits
{
    float f;
    int i;
};

class hkbRealToIntMap
{
public:
    bool hasKey(float key);
    RealIntMapStorage m_map;
};

bool hkbRealToIntMap::hasKey(float key)
{
    FloatBits u;
    u.f = key;
    return (int)(__int64)hkMapBase_findKey(&m_map, u.i) <= m_map.m_fieldC;
}
}   // namespace f4m_141fcd460
