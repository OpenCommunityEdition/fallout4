// The inline functions and templates of headers that the original's compiler wrote out for GFx_DrawText.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/render/render_types2d.h"

template void * Scaleform::NewOverrideBase<325>::operator new(unsigned __int64, Scaleform::MemoryHeap *);
template void Scaleform::NewOverrideBase<325>::operator delete(void *);
template Scaleform::Render::Size<float> & Scaleform::Render::Size<float>::Expand(float);
template Scaleform::Render::Size<float> & Scaleform::Render::Size<float>::Expand(float, float);
