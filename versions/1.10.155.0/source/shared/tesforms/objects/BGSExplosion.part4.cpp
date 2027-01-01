#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <new>
#include <stddef.h>
#include "BSSimpleList.h"

// @f4 0x1402edfb0
// TESFile::GetChunkDataStructStream<BGSExplosionData>   tesfile.h:638
namespace f4m_1402edfc0 {
struct PluginFile;
struct RecordDestination;

struct ChunkView
{
    void* data;
    uint16_t type;
};

struct ScratchBuffer
{
    void* data;
    uint32_t length;
    ChunkView view;
};

struct PluginFile
{
    uint8_t readerState[0x2b0];
    uint16_t chunkType;
    uint8_t chunkState[6];
    uint32_t chunkLength;

    bool TESFile_GetChunkDataStructStream(RecordDestination* destination);
};

void BSStreamer_ScrapAllocator_Allocate(ScratchBuffer* buffer);
void BSStreamer_ScrapAllocator_Free(ScratchBuffer* buffer);
bool TESFile_GetChunkData(PluginFile* reader, void* destination, uint32_t bytes);
void BGSExplosionData_LoadFrom(RecordDestination* destination, ScratchBuffer* buffer);

inline bool ReadChunk(PluginFile* reader, const ChunkView& view, uint32_t bytes)
{
    return TESFile_GetChunkData(reader, view.data, bytes);
}

bool PluginFile::TESFile_GetChunkDataStructStream(RecordDestination* destination)
{
    ScratchBuffer buffer;
    buffer.length = chunkLength;
    BSStreamer_ScrapAllocator_Allocate(&buffer);

    buffer.view.data = buffer.data;
    buffer.view.type = chunkType;
    const bool loaded = ReadChunk(this, buffer.view, buffer.length);
    if (loaded)
    {
        BGSExplosionData_LoadFrom(destination, &buffer);
    }
    BSStreamer_ScrapAllocator_Free(&buffer);
    return loaded;
}
}   // namespace f4m_1402edfc0
