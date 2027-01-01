// The inline functions and templates of headers that the original's compiler wrote out for GFx_DisplayObjContainer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "scaleform/gfx/gfx_playerimpl.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_list.h"

template void Scaleform::List<Scaleform::GFx::MovieDefRootNode, Scaleform::GFx::MovieDefRootNode>::PushFront(Scaleform::GFx::MovieDefRootNode *);
template void Scaleform::List<Scaleform::GFx::MovieDefRootNode, Scaleform::GFx::MovieDefRootNode>::Remove(Scaleform::GFx::MovieDefRootNode *);
template void Scaleform::ArrayBase<Scaleform::ArrayData<unsigned char, Scaleform::AllocatorGH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>>::Resize(unsigned __int64);
template void Scaleform::ArrayData<unsigned char, Scaleform::AllocatorGH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
