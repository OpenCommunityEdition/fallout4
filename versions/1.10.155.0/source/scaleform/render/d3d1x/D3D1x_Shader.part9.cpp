#include "f4_common.h"
#include <new>
#include <string.h>
#include <d3d11.h>

// @f4 0x14233b770
// Scaleform::Hash<Scaleform::Render::SourceFormatHash,Scaleform::Render::ResultFormat,Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>,Scaleform::AllocatorLH<Scaleform::Render::SourceFormat   sf_hash.h:1321
namespace f4m_14233b780 {
struct Entry_14233b780
{
    char pad000[0x10];
    uint64_t first;     // 0x10
    uint64_t second;    // 0x18
    uint64_t third;     // 0x20
    char pad028[0x38 - 0x28];
};

struct Value_14233b780
{
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

struct Table_14233b780
{
    char* data;         // 0x00
    int64_t Scaleform_HashSetBase_findIndexAlt(void* key, Value_14233b780* out);
    bool Scaleform_Hash_Get(void* key, Value_14233b780* out);
};

bool Table_14233b780::Scaleform_Hash_Get(void* key, Value_14233b780* out)
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt(key, out);
    if (index >= 0)
    {
        Entry_14233b780* entry = (Entry_14233b780*)(data + 0x20 + index * sizeof(Entry_14233b780));
        if (entry)
        {
            if (out)
            {
                out->first = entry->first;
                out->second = entry->second;
                out->third = entry->third;
            }
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14233b780

// @f4 0x14233b8c0
// Scaleform::Render::D3D1x::ShaderManager::GetShaderVersion   d3d1x_shader.h:136
namespace f4m_14233b8d0 {
struct Obj {
    char m_pad[0x37168];
    int m_value;
};

int D3D1x_ShaderManager_GetShaderVersion(Obj* self) { return self->m_value; }
}   // namespace f4m_14233b8d0

// @f4 0x14233b8d0
// Scaleform::Render::PagedItemBuffer<Scaleform::Render::MultiKeyCollection<Scaleform::Render::VertexElement,Scaleform::Render::VertexFormat,32,8>::ValueItem,8>::Page::GetSize   render_containers.h:598
namespace f4m_14233b8e0 {
struct Object_14233b8e0
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t PagedItemBuffer_Page_GetSize(const Object_14233b8e0* object)
{
    return object->value;
}
}   // namespace f4m_14233b8e0
