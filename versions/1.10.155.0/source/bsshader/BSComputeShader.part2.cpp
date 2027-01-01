#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <functional>
#include "BSTArray.h"
#include "NiRefObject.h"
#include <new>
#include <string.h>

// @f4 0x1428dcd80
// BSComputeShader::Run   bscomputeshader.cpp:39
namespace f4m_1428dcd90 {
// Target: BSComputeShader_Run (100 bytes)
namespace BSGraphics {
class ComputeShader { public: unsigned int id; };
struct Renderer {
    void RunComputeShader(ComputeShader* shader, unsigned int x, unsigned int y, unsigned int z);
};
}

extern "C" BSGraphics::Renderer BSGraphics_gRenderer;

struct Entry {
    BSGraphics::ComputeShader* value;
    Entry* next;
};

struct ShaderSet {
    char pad0[0x2c];
    unsigned int capacity;
    char pad30[0x8];
    Entry* sentinel;
    char pad40[0x8];
    Entry* entries;

    Entry* Find(unsigned int key) {
        Entry* found = nullptr;
        if (entries) {
            Entry* e = &entries[(unsigned long long)((capacity - 1) & key)];
            if (e && e->next) {
                do {
                    if (e->value->id == key) { found = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return found;
    }

    void Dispatch(unsigned int key, unsigned int x, unsigned int y, unsigned int z);
};

// src: reasoned name (looks up compute shader by id and dispatches it)
void ShaderSet::Dispatch(unsigned int key, unsigned int x, unsigned int y, unsigned int z) {
    BSGraphics::ComputeShader* shader = nullptr;
    Entry* p = Find(key);
    if (p) shader = p->value;
    BSGraphics_gRenderer.RunComputeShader(shader, x, y, z);
}
}   // namespace f4m_1428dcd90

// @f4 0x1428dcdf0
// BSComputeShader::LoadTechniquesFromStream   bscomputeshader.cpp:106
namespace f4m_1428dce00 {
struct CacheStream {
  void *resource;
  bool available;
};
struct CacheInput {
  void *owner;
  CacheStream stream;
};
struct ShaderRecord {
  unsigned id;
};
struct ShaderSlot {
  ShaderRecord *value;
  ShaderSlot *next;
  void set(ShaderRecord *record, ShaderSlot *link) {
    value = record;
    next = link;
  }
};
struct ShaderTable {
  unsigned state, capacity, available, cursor;
  ShaderSlot *end;
  void *allocator;
  ShaderSlot *entries;
};
struct ShaderCache {
  unsigned char header[0x28];
  ShaderTable shaders;
};
struct ShaderManager;
extern ShaderManager BSGraphics_gRenderer;
extern ShaderRecord *BSGraphics_Renderer_CreateComputeShaderFromStream(ShaderManager *, CacheInput *);
extern void BSIOStreamTraits_Read(CacheStream *, void *, unsigned);
extern void BSTScatterTableBase_Rehash(ShaderTable *);

inline bool insertRecord(ShaderTable &table, ShaderRecord *record,
                         unsigned hash) {

  ShaderSlot *entries = table.entries;
  if (!entries)
    return false;
  unsigned mask = table.capacity - 1;
  ShaderSlot *bucket = entries + (size_t(hash) & mask);
  if (!bucket->next) {
    bucket->set(record, table.end);
    --table.available;
    return true;
  }
  ShaderSlot *slot = bucket;
  do {
    if (slot->value->id == record->id) {
      slot->value = record;
      return true;
    }
    slot = slot->next;
  } while (slot != table.end);
  unsigned remaining = table.available;
  ShaderSlot *freeSlot = 0;
  if (!remaining)
    return false;
  do {
    table.cursor = (table.cursor - 1) & mask;
    ShaderSlot *probe = entries + table.cursor;
    if (!probe->next)
      freeSlot = probe;
  } while (!freeSlot);
  table.available = static_cast<unsigned>(remaining - 1);
  ShaderSlot *home = entries + (size_t(table.capacity - 1) & bucket->value->id);
  if (bucket == home) {
    freeSlot->set(record, bucket->next);
    bucket->next = freeSlot;
  } else {
    while (home->next != bucket)
      home = home->next;
    memcpy_s(freeSlot, sizeof(*freeSlot), bucket, sizeof(*bucket));
    home->next = freeSlot;
    bucket->next = table.end;
    bucket->value = record;
  }
  return true;
}

unsigned BSComputeShader_LoadTechniquesFromStream(ShaderCache *cache, CacheInput *input) {

  if (input->stream.available) {
    unsigned version = 0, flags = 0, platform = 0, type = 0, count = 0;
    BSIOStreamTraits_Read(&input->stream, &version, sizeof(version));
    BSIOStreamTraits_Read(&input->stream, &flags, sizeof(flags));
    BSIOStreamTraits_Read(&input->stream, &platform, sizeof(platform));
    BSIOStreamTraits_Read(&input->stream, &type, sizeof(type));
    BSIOStreamTraits_Read(&input->stream, &count, sizeof(count));
    for (unsigned i = 0; i < count; ++i) {
      ShaderRecord *record = BSGraphics_Renderer_CreateComputeShaderFromStream(&BSGraphics_gRenderer, input);
      if (!record)
        continue;
      ShaderTable &table = cache->shaders;
      unsigned hash = record->id;
      while (!insertRecord(table, record, hash))
        BSTScatterTableBase_Rehash(&table);
    }
  }
  return cache->shaders.capacity - cache->shaders.available;
}
}   // namespace f4m_1428dce00

// @f4 0x1428dd050
// BSComputeShader::FreeComputeShaders   bscomputeshader.cpp:137
namespace f4m_1428dd060 {
extern unsigned char BSGraphics_gRenderer[];
extern void __fastcall BSGraphics_Renderer_DestroyShader(void* renderer, void* shader); // src: PDB 1.10.155 BSGraphics::Renderer::DestroyShader

// One entry of the compute-shader scatter table.
struct ComputeShaderEntry {
    void* shader;
    void* next;
};

// BSShaderTechniqueIDMap::MapType<BSGraphics::ComputeShader *>.  src: PDB 1.10.155
struct ComputeShaderMapType {
    unsigned char unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void* pTerminator;
    unsigned char unk18;
    ComputeShaderEntry* pTable;
    unsigned __int64 unk28;
};

// BSComputeShader.  src: PDB 1.10.155
struct BSComputeShader {
    void* vtable;
    unsigned int refCount;
    unsigned int unk0c;
    void* unk10;
    void* unk18;
    const char* pFXPFilename;
    ComputeShaderMapType ComputeShaderMap;
};

// BSComputeShader::FreeComputeShaders  // src: PDB 1.10.155
void BSComputeShader_FreeComputeShaders(BSComputeShader* self)
{
    ComputeShaderEntry* entry = self->ComputeShaderMap.pTable;
    if (entry != nullptr)
    {
        for (unsigned int count = self->ComputeShaderMap.uiSize; count != 0; ++entry)
        {
            --count;
            if (entry->next != nullptr)
            {
                BSGraphics_Renderer_DestroyShader(BSGraphics_gRenderer, entry->shader);
                entry->next = nullptr;
            }
        }
    }
    else
    {
        self->ComputeShaderMap.uiSize = 0;
    }

    unsigned int size = self->ComputeShaderMap.uiSize;
    self->ComputeShaderMap.uiFree = size;
    self->ComputeShaderMap.uiLastFree = size;
}
}   // namespace f4m_1428dd060
