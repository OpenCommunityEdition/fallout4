#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <Windows.h>
#include <string.h>
#include <stdlib.h>

// @f4 0x14230a930
// Scaleform::GFx::Stream::GetFileName   gfx_stream.h:150
namespace f4m_14230a940 {
// GFx_Stream_GetFileName: returns the address of the sub-object at offset 0x30.
// src: reasoned name from the field access shape.
struct Unk14230a940 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    char  value30;
};

void* GFx_Stream_GetFileName(Unk14230a940* self) {
    return &self->value30;
}
}   // namespace f4m_14230a940

// @f4 0x14230c230
// Scaleform::GFx::LoadProcess::IsLoadingFontShapes   gfx_loadprocess.h:254
namespace f4m_14230c240 {
// Always true (a trivial override).
bool GFx_LoadProcess_IsLoadingFontShapes()
{
    return true;
}
}   // namespace f4m_14230c240
