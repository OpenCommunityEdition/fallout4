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

// @f4 0x14233b110
// Scaleform::Render::D3D1x::ShaderInterface::BeginScene   d3d1x_shader.cpp:277
namespace f4m_14233b120 {
// Object whose virtual slots are reset below.  src: reasoned name
struct ResetTarget;

// Virtual table prefix of the reset target.  src: reasoned name
struct ResetTargetVtbl {
    void* pad000[23];                                  // +0x00 .. +0xb7
    void (*slot0b8)(ResetTarget*, int, int, int);      // +0xb8
    void* pad0c0[36];                                  // +0xc0 .. +0x1df
    void (*slot1e0)(ResetTarget*, int, int, int);      // +0x1e0
    void* pad1e8[3];                                   // +0x1e8 .. +0x1ff
    void (*slot200)(ResetTarget*, int, int, int);      // +0x200
    void* pad208[4];                                   // +0x208 .. +0x227
    void (*slot228)(ResetTarget*, int, int, int);      // +0x228
};

struct ResetTarget {
    ResetTargetVtbl* vtable;
};

// Owner of the reset target.  src: reasoned name
struct ResetOwner;

// Subsystem that holds the reset target.  src: reasoned name
struct ResetSubsystem {
    char pad000[0x38690];
    ResetTarget* target;
};

// Owner of the subsystem.  src: reasoned name
struct ResetOwner {
    char pad000[0x1148];
    ResetSubsystem* subsystem;
    char pad1150[0x28];
    void* handle1178;   // +0x1178
    void* handle1180;   // +0x1180
    void* handle1188;   // +0x1188
};

// Clears the target's virtual state and the owner's handles.  src: reasoned name
void D3D1x_ShaderInterface_BeginScene(ResetOwner* self)
{
    ResetSubsystem* subsystem = *(ResetSubsystem**)((char*)self + 0x1148);
    ResetTarget* target = subsystem->target;

    target->vtable->slot228(target, 0, 0, 0);
    target->vtable->slot200(target, 0, 0, 0);
    target->vtable->slot0b8(target, 0, 0, 0);
    target->vtable->slot1e0(target, 0, 0, 0);

    self->handle1178 = 0;
    self->handle1188 = 0;
    self->handle1180 = 0;
}
}   // namespace f4m_14233b120

// @f4 0x14233b1a0
// Scaleform::Render::D3D1x::ShaderManager::BeginScene   d3d1x_shader.cpp:447
namespace f4m_14233b1b0 {
// Does nothing (an empty override or callback).
void D3D1x_ShaderManager_BeginScene()
{
}
}   // namespace f4m_14233b1b0

// @f4 0x14233b320
// Scaleform::Render::D3D1x::ShaderManager::EndScene   d3d1x_shader.cpp:452
namespace f4m_14233b330 {
// Does nothing (an empty override or callback).
void D3D1x_ShaderManager_EndScene()
{
}
}   // namespace f4m_14233b330
