#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x141f52d50
// hkbPoseStoringGeneratorOutputListener::handleOutput   hkbposestoringgeneratoroutputlistener.cpp:36
namespace f4m_141f52d60 {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

// The copy wrapper takes a source pointer and forwards to memcpy.
extern "C" void hkString_memCpy(void* destination, const void* source, int byteCount);

class hkbNode;

class hkbGeneratorOutput
{
public:
    enum TrackId { TRACK_WORLD_FROM_MODEL, TRACK_EXTRACTED_MOTION, TRACK_POSE };

    __forceinline bool hasTrack(TrackId id) const
    {
        return m_tracks->m_numTracks > id && !(m_tracks->m_headers[id].m_flags & TRACK_DISABLED);
    }

    __forceinline int getNumPoseBones() const { return m_tracks->m_headers[TRACK_POSE].m_numData; }

    __forceinline const hkQsTransformf* getTransformTrack(TrackId id) const
    {
        return reinterpret_cast<const hkQsTransformf*>(reinterpret_cast<const char*>(m_tracks) +
                                                       m_tracks->m_headers[id].m_dataOffset);
    }

private:
    enum { TRACK_DISABLED = 0x10 };

    struct TrackHeader
    {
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
        int m_numBytes;
        int m_numTracks;
        unsigned char m_masterHeaderPadding[8];
        TrackHeader m_headers[3];
    };

    Tracks* m_tracks;
    bool m_deleteTracks;
};

struct StoredPoseAllocator
{
    __forceinline hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hkbPoseStoringGeneratorOutputListener : public hkReferencedObject
{
public:
    virtual void handleOutput(const hkbNode& node, const hkbGeneratorOutput& output);

private:
    struct StoredPose : public hkReferencedObject
    {
        const hkbNode* m_node;
        hkArray<hkQsTransformf, StoredPoseAllocator> m_poseLocal;
        hkQsTransformf m_worldFromModel;
        hkBool m_hasPose;
    };

    void recomputeNodeToIndexMap();

    hkArray<StoredPose*> m_poses;
    hkBool m_nodeToIndexMapDirty;
    hkMapBase<hkUint64, hkUint64> *m_nodeToIndexMap;
};

// src: PC_PDB_2019 0x141f52d60
void hkbPoseStoringGeneratorOutputListener::handleOutput(const hkbNode& node, const hkbGeneratorOutput& output)
{
    if (m_nodeToIndexMapDirty)
        recomputeNodeToIndexMap();

    const int index = static_cast<int>(m_nodeToIndexMap->getWithDefault(reinterpret_cast<hkUint64>(&node), ~hkUint64(0)));
    if (index == -1)
        return;

    StoredPose& pose = *m_poses[index];
    if (pose.m_poseLocal.getSize() != (output.hasTrack(hkbGeneratorOutput::TRACK_POSE) ? output.getNumPoseBones() : 0))
        pose.m_poseLocal.setSize(output.hasTrack(hkbGeneratorOutput::TRACK_POSE) ? output.getNumPoseBones() : 0);

    const bool hasPose = output.hasTrack(hkbGeneratorOutput::TRACK_POSE);
    if (hasPose)
        hkString_memCpy(pose.m_poseLocal.begin(), output.getTransformTrack(hkbGeneratorOutput::TRACK_POSE),
                      output.getNumPoseBones() * static_cast<int>(sizeof(hkQsTransformf)));

    pose.m_worldFromModel = *output.getTransformTrack(hkbGeneratorOutput::TRACK_WORLD_FROM_MODEL);
    pose.m_hasPose = hasPose;
}
}   // namespace f4m_141f52d60

// @f4 0x141f53020
// hkPointerMap<hkbNode const *,int,hkContainerHeapAllocator>::`scalar deleting destructor'
namespace f4m_141f53030 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMapBase_dtor(uint64_t);
extern void hkMapBase_clearAndDeallocate(uint64_t, uint64_t);

int64_t hkPointerMap_scalar_deleting_destructor(int64_t argument1,uint32_t argument2)
{
  int64_t value1;

  hkMapBase_clearAndDeallocate((uint64_t)(argument1), (uint64_t)(hkContainerHeapAllocator_s_alloc));
  hkMapBase_dtor((uint64_t)(argument1));
  if (((argument2 & 1) != 0) && (argument1 != 0)) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace f4m_141f53030
