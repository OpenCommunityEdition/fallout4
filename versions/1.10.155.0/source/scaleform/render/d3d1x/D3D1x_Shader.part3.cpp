#include "f4_common.h"
#include <new>
#include <string.h>
#include <d3d11.h>

// @f4 0x14233b050
// Scaleform::Render::PagedItemBuffer<Scaleform::Render::MultiKeyCollection<Scaleform::Render::VertexElement,Scaleform::Render::VertexFormat,32,8>::ValueItem,8>::AddItem   render_containers.h:669
namespace f4m_14233b060 {
extern void Render_PagedItemBuffer_ensureCountAvailable(uint64_t, uint64_t);

int64_t Render_PagedItemBuffer_AddItem(int64_t argument1)
{
  int *value1;
  int64_t value2;

  Render_PagedItemBuffer_ensureCountAvailable((uint64_t)(argument1), (uint64_t)(1));
  value2 = *(int64_t *)(argument1 + 8) +
           ((uint64_t)*(uint32_t *)(*(int64_t *)(argument1 + 8) + 8) * 5 + 2) * 8;
  if (value2 != 0) {
    *(uint64_t *)(value2 + 0x20) = 0;
  }
  value1 = (int *)(*(int64_t *)(argument1 + 8) + 8);
  *value1 = *value1 + 1;
  return value2;
}
}   // namespace f4m_14233b060
