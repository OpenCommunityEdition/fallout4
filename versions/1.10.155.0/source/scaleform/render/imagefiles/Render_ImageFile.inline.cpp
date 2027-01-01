// The inline functions and templates of headers that the original's compiler wrote out for Render_ImageFile.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/imagefiles/render_imagefile.h"
#include "scaleform/render/render_image.h"

template Scaleform::Array<Scaleform::Render::ImageFileHandler *, 2, Scaleform::ArrayDefaultPolicy>::Array<Scaleform::Render::ImageFileHandler *, 2, Scaleform::ArrayDefaultPolicy>();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::ImageFileHandler *, Scaleform::AllocatorGH<Scaleform::Render::ImageFileHandler *, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase<Scaleform::ArrayData<Scaleform::Render::ImageFileHandler *, Scaleform::AllocatorGH<Scaleform::Render::ImageFileHandler *, 2>, Scaleform::ArrayDefaultPolicy>>();
template Scaleform::ArrayData<Scaleform::Render::ImageFileHandler *, Scaleform::AllocatorGH<Scaleform::Render::ImageFileHandler *, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData<Scaleform::Render::ImageFileHandler *, Scaleform::AllocatorGH<Scaleform::Render::ImageFileHandler *, 2>, Scaleform::ArrayDefaultPolicy>();
template Scaleform::ArrayDataBase<Scaleform::Render::ImageFileHandler *, Scaleform::AllocatorGH<Scaleform::Render::ImageFileHandler *, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase<Scaleform::Render::ImageFileHandler *, Scaleform::AllocatorGH<Scaleform::Render::ImageFileHandler *, 2>, Scaleform::ArrayDefaultPolicy>();
template Scaleform::Ptr<Scaleform::Render::ImageSource>::Ptr(Scaleform::Render::ImageSource &);
template Scaleform::Array<Scaleform::Render::ImageFileHandler *, 2, Scaleform::ArrayDefaultPolicy>::~Array<Scaleform::Render::ImageFileHandler *, 2, Scaleform::ArrayDefaultPolicy>();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::ImageFileHandler *, Scaleform::AllocatorGH<Scaleform::Render::ImageFileHandler *, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase<Scaleform::ArrayData<Scaleform::Render::ImageFileHandler *, Scaleform::AllocatorGH<Scaleform::Render::ImageFileHandler *, 2>, Scaleform::ArrayDefaultPolicy>>();
template Scaleform::ArrayData<Scaleform::Render::ImageFileHandler *, Scaleform::AllocatorGH<Scaleform::Render::ImageFileHandler *, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData<Scaleform::Render::ImageFileHandler *, Scaleform::AllocatorGH<Scaleform::Render::ImageFileHandler *, 2>, Scaleform::ArrayDefaultPolicy>();
template Scaleform::ArrayDataBase<Scaleform::Render::ImageFileHandler *, Scaleform::AllocatorGH<Scaleform::Render::ImageFileHandler *, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform::Render::ImageFileHandler *, Scaleform::AllocatorGH<Scaleform::Render::ImageFileHandler *, 2>, Scaleform::ArrayDefaultPolicy>();
template Scaleform::Render::ImageFileHandler *& Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::ImageFileHandler *, Scaleform::AllocatorGH<Scaleform::Render::ImageFileHandler *, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::Render::ImageFileHandler *const & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::ImageFileHandler *, Scaleform::AllocatorGH<Scaleform::Render::ImageFileHandler *, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64) const;
template Scaleform::Render::ImageSource * Scaleform::Ptr<Scaleform::Render::ImageSource>::operator->() const;
template void Scaleform::ConstructorMov<Scaleform::Render::ImageFileHandler *>::Construct(void *, Scaleform::Render::ImageFileHandler *const &);
template void Scaleform::ConstructorMov<Scaleform::Render::ImageFileHandler *>::Destruct(Scaleform::Render::ImageFileHandler **);
template void Scaleform::ConstructorMov<Scaleform::Render::ImageFileHandler *>::DestructArray(Scaleform::Render::ImageFileHandler **, unsigned __int64);
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Render::ImageFileHandler *, Scaleform::AllocatorGH<Scaleform::Render::ImageFileHandler *, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::ImageFileHandler *, Scaleform::AllocatorGH<Scaleform::Render::ImageFileHandler *, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template bool Scaleform::ConstructorMov<Scaleform::Render::ImageFileHandler *>::IsMovable();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::ImageFileHandler *, Scaleform::AllocatorGH<Scaleform::Render::ImageFileHandler *, 2>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::Render::ImageFileHandler *const &);
template void Scaleform::ArrayData<Scaleform::Render::ImageFileHandler *, Scaleform::AllocatorGH<Scaleform::Render::ImageFileHandler *, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::Render::ImageFileHandler *const &);
template void Scaleform::ArrayDataBase<Scaleform::Render::ImageFileHandler *, Scaleform::AllocatorGH<Scaleform::Render::ImageFileHandler *, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Render::ImageFileHandler *, Scaleform::AllocatorGH<Scaleform::Render::ImageFileHandler *, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
