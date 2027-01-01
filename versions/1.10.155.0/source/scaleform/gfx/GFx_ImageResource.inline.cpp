// The inline functions and templates of headers that the original's compiler wrote out for GFx_ImageResource.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "scaleform/gfx/gfx_imageresource.h"
#include "scaleform/gfx/gfx_imageresource.local.h"
#include "scaleform/kernel/sf_refcount.h"

template Scaleform::Ptr<Scaleform::GFx::ImageFileInfo>::Ptr<Scaleform::GFx::ImageFileInfo>();
template Scaleform::Ptr<Scaleform::GFx::ImageFileInfoKeyData>::Ptr(Scaleform::GFx::ImageFileInfoKeyData &);
template Scaleform::RefCountBase<Scaleform::GFx::ImageFileInfoKeyData, 2>::RefCountBase<Scaleform::GFx::ImageFileInfoKeyData, 2>();
template Scaleform::Ptr<Scaleform::GFx::ImageFileInfoKeyData>::~Ptr<Scaleform::GFx::ImageFileInfoKeyData>();
template Scaleform::RefCountBase<Scaleform::GFx::ImageFileInfoKeyData, 2>::~RefCountBase<Scaleform::GFx::ImageFileInfoKeyData, 2>();
template Scaleform::Ptr<Scaleform::GFx::ImageFileInfo> const & Scaleform::Ptr<Scaleform::GFx::ImageFileInfo>::operator=(Scaleform::GFx::ImageFileInfo *);
template Scaleform::GFx::ImageFileInfoKeyData * Scaleform::Ptr<Scaleform::GFx::ImageFileInfoKeyData>::GetPtr() const;
