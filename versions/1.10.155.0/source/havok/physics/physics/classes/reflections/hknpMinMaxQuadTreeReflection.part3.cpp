#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141e0a290
// hknpMinMaxQuadTree::operator new   hknpminmaxquadtree.h:56
namespace f4m_141e0a2a0 {
// src: PC_PDB_2019 0x141e0a2a0
class hknpMinMaxQuadTree {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hknpMinMaxQuadTree::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e0a2a0

// @f4 0x141e0a2a0
// hknpMinMaxQuadTree::operator delete   hknpminmaxquadtree.h:56
namespace f4m_141e0a2b0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpMinMaxQuadTree_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x30));
  }
  return;
}
}   // namespace f4m_141e0a2b0
