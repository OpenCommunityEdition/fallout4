#include "f4_common.h"
#include <stdint.h>
#include <d3d11.h>

// @f4 0x1423386c0
// Scaleform::Render::MeshCacheItem::MeshBaseContent::GetMeshCount   render_meshcache.h:178
namespace f4m_1423386d0 {
struct Record_1423386d0
{
    int unk00;
    int unk04;
    int unk08;
};
int MeshCacheItem_MeshBaseContent_GetMeshCount(const Record_1423386d0* record)
{
    return record->unk08;
}
}   // namespace f4m_1423386d0
