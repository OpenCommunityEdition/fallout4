#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <string.h>
#include <stdint.h>
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include <stddef.h>

// @f4 0x141c40590
// NiPathController::LoadBinary   nipathcontroller.cpp:656
namespace f4m_141c405a0 {
// The part of the writer's vtable this function uses.  src: reasoned name
struct ChunkWriter;

struct ChunkWriterVtable
{
    void* m_pUnused[0x28 / 8];
    unsigned long long (*m_pWrite)(ChunkWriter* aSelf, const void* aData, unsigned int aSize);
};

// The writer the chunk fields are handed to.  src: reasoned name
struct ChunkWriter
{
    ChunkWriterVtable* m_pVtable;  // +0x00
    unsigned long long m_uiOffset; // +0x08
};

// The record that carries the writer.  src: reasoned name
struct ChunkRecord
{
    char pad0[0x398];
    ChunkWriter* m_pWriter;  // +0x398
};

// The chunk data being written.  src: reasoned name
struct Chunk
{
    char pad0[0x84];
    char m_data[0x08];
};

extern "C" void NiTimeController_LoadBinary(void* aChunk);
extern "C" void NiStream_ReadLinkID(ChunkRecord* aRecord);

// Writes one field of the chunk through the record's writer.
// src: reasoned name
static __forceinline void WriteField(ChunkRecord* aRecord, Chunk* aChunk, unsigned int aOffset, unsigned int aSize)
{
    ChunkWriter* writer = aRecord->m_pWriter;
    writer->m_uiOffset += writer->m_pVtable->m_pWrite(writer, (char*)aChunk + aOffset, aSize);
}

// Writes the chunk's five fields and flushes the record twice.
// src: reasoned name
void NiPathController_LoadBinary(Chunk* aChunk, ChunkRecord* aRecord)
{
    NiTimeController_LoadBinary(aChunk);
    WriteField(aRecord, aChunk, 0x48, 2);
    WriteField(aRecord, aChunk, 0x84, 4);
    WriteField(aRecord, aChunk, 0x74, 4);
    WriteField(aRecord, aChunk, 0x78, 4);
    WriteField(aRecord, aChunk, 0x7C, 2);
    NiStream_ReadLinkID(aRecord);
    NiStream_ReadLinkID(aRecord);
}
}   // namespace f4m_141c405a0
