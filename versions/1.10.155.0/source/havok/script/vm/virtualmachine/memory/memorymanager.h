#pragma once
#include "havok/havokenums.h"
#include "havok/script/vm/virtualmachine/memory/memorychunk.h"

namespace hkbInternal { struct lua_State; }
namespace hkbInternal { namespace hks { class ChunkHeader; }}

namespace hkbInternal {

namespace hks {

class MemoryManager {
public:
    enum ChunkColor {
        WHITE,
        BLACK,
    };
    unsigned __int64 getOccupiedMemory() const { return m_used; }
    unsigned __int64 getHighWaterMark() const { return m_highwatermark; }

    void * (*getAllocator(void ** ud))(void *, void *, unsigned __int64, unsigned __int64) {
        if (ud)
            *ud = m_allocatorUd;
        return m_allocator;
    }

    void setAllocator(void * (*allocator)(void *, void *, unsigned __int64, unsigned __int64), void * ud) {
        m_allocator = allocator;
        m_allocatorUd = ud;
    }

private:
    void * externalAllocate(void * ptr, unsigned __int64 oldSize, unsigned __int64 newSize) {
        return m_allocator(m_allocatorUd, ptr, oldSize, newSize);
    }

public:
    void init(void * (*)(void *, void *, unsigned __int64, unsigned __int64), void *);
    void shutdown();
    void releaseAllMethods();
    void * allocate(unsigned __int64, hkbInternal::hks::AllocTypes);
    void * allocateNonSweptMemory(unsigned __int64, hkbInternal::hks::AllocTypes);
    void * allocateNoHeader(unsigned __int64, hkbInternal::hks::AllocTypes);
    hkbInternal::lua_State * allocateMainState();
    void initializeSweep();
    int sweep(int, int, int, int);
    void setNewAllocations(hkbInternal::hks::MemoryManager::ChunkColor color) { m_chunkColor = color; }
    void * allocateExternal(unsigned __int64 size) { return externalAllocate(0, 0, size); }
    void freeExternal(void * ptr, unsigned __int64 size) { externalAllocate(ptr, size, 0); }
    void SweepChunk(hkbInternal::hks::ChunkHeader *);
    int isSweeping();
    void release(void *, const unsigned __int64, hkbInternal::hks::AllocTypes);
    void checkChunkAndReleaseIfMethod(hkbInternal::hks::ChunkHeader *);
private:
    void * (*m_allocator)(void *, void *, unsigned __int64, unsigned __int64);  // 0x0
    void * m_allocatorUd;  // 0x8
    hkbInternal::hks::MemoryManager::ChunkColor m_chunkColor;  // 0x10
    unsigned __int64 m_used;  // 0x18
    unsigned __int64 m_highwatermark;  // 0x20
    hkbInternal::hks::ChunkList m_allocationList;  // 0x28
    hkbInternal::hks::ChunkList m_sweepList;  // 0x38
    hkbInternal::hks::ChunkHeader * m_lastKeptChunk;  // 0x48
    hkbInternal::lua_State * m_state;  // 0x50
};

}  // namespace hks

}  // namespace hkbInternal
