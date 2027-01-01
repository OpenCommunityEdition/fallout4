// The inline functions and templates of headers that the original's compiler wrote out for GFx_ImageSupport.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/render/imagefiles/render_imagefileutil.h"

template void Scaleform::Alg::Swap<Scaleform::Render::ImageScanlineBuffer<2048> *>(Scaleform::Render::ImageScanlineBuffer<2048> *&, Scaleform::Render::ImageScanlineBuffer<2048> *&);
template Scaleform::ArrayDataBase<unsigned char, Scaleform::AllocatorLH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<unsigned char, Scaleform::AllocatorLH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>();
template unsigned char const & Scaleform::ArrayBase<Scaleform::ArrayData<unsigned char, Scaleform::AllocatorLH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64) const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<unsigned char, Scaleform::AllocatorLH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
