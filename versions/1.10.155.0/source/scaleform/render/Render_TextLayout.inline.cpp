// The inline functions and templates of headers that the original's compiler wrote out for Render_TextLayout.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_arraystaticbuff.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_font.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_textlayout.h"

template Scaleform::ArrayBase<Scaleform::ArrayData<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 74>, Scaleform::ArrayDefaultPolicy>>::ArrayBase<Scaleform::ArrayData<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 74>, Scaleform::ArrayDefaultPolicy>>();
template Scaleform::ArrayData<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 74>, Scaleform::ArrayDefaultPolicy>::ArrayData<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 74>, Scaleform::ArrayDefaultPolicy>();
template Scaleform::ArrayDataBase<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 74>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 74>, Scaleform::ArrayDefaultPolicy>();
template Scaleform::ArrayLH_POD<unsigned char, 74, Scaleform::ArrayDefaultPolicy>::ArrayLH_POD<unsigned char, 74, Scaleform::ArrayDefaultPolicy>();
template Scaleform::ArrayStaticBuffPOD<unsigned char, 1024, 2>::ArrayStaticBuffPOD(Scaleform::MemoryHeap *);
template Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Font *, 32, 2>::ArrayStaticBuffPOD(Scaleform::MemoryHeap *);
template Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Image *, 32, 2>::ArrayStaticBuffPOD(Scaleform::MemoryHeap *);
template Scaleform::ArrayStaticBuffPOD<Scaleform::RefCountImpl *, 32, 2>::ArrayStaticBuffPOD(Scaleform::MemoryHeap *);
template Scaleform::RefCountBase<Scaleform::Render::TextLayout, 74>::RefCountBase<Scaleform::Render::TextLayout, 74>();
template Scaleform::ArrayBase<Scaleform::ArrayData<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 74>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase<Scaleform::ArrayData<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 74>, Scaleform::ArrayDefaultPolicy>>();
template Scaleform::ArrayData<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 74>, Scaleform::ArrayDefaultPolicy>::~ArrayData<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 74>, Scaleform::ArrayDefaultPolicy>();
template Scaleform::ArrayDataBase<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 74>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 74>, Scaleform::ArrayDefaultPolicy>();
template Scaleform::RefCountBase<Scaleform::Render::TextLayout, 74>::~RefCountBase<Scaleform::Render::TextLayout, 74>();
template unsigned char & Scaleform::ArrayBase<Scaleform::ArrayData<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 74>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template unsigned char const & Scaleform::ArrayBase<Scaleform::ArrayData<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 74>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64) const;
template unsigned char const & Scaleform::ArrayStaticBuffPOD<unsigned char, 1024, 2>::operator[](unsigned __int64) const;
template Scaleform::Render::Font *& Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Font *, 32, 2>::operator[](unsigned __int64);
template Scaleform::Render::Font *const & Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Font *, 32, 2>::operator[](unsigned __int64) const;
template Scaleform::Render::Image *& Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Image *, 32, 2>::operator[](unsigned __int64);
template Scaleform::Render::Image *const & Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Image *, 32, 2>::operator[](unsigned __int64) const;
template Scaleform::RefCountImpl *& Scaleform::ArrayStaticBuffPOD<Scaleform::RefCountImpl *, 32, 2>::operator[](unsigned __int64);
template Scaleform::RefCountImpl *const & Scaleform::ArrayStaticBuffPOD<Scaleform::RefCountImpl *, 32, 2>::operator[](unsigned __int64) const;
template void Scaleform::ArrayBase<Scaleform::ArrayData<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 74>, Scaleform::ArrayDefaultPolicy>>::Clear();
template unsigned __int64 Scaleform::ArrayDataBase<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 74>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayStaticBuffPOD<unsigned char, 1024, 2>::GetSize() const;
template unsigned __int64 Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Font *, 32, 2>::GetSize() const;
template unsigned __int64 Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Image *, 32, 2>::GetSize() const;
template unsigned __int64 Scaleform::ArrayStaticBuffPOD<Scaleform::RefCountImpl *, 32, 2>::GetSize() const;
template void * Scaleform::AllocatorBaseLH<74>::Realloc(void *, unsigned __int64, char const *, unsigned int);
template void Scaleform::ArrayDataBase<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 74>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 74>, Scaleform::ArrayDefaultPolicy>>::Resize(unsigned __int64);
template void Scaleform::ArrayData<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 74>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayDataBase<unsigned char, Scaleform::AllocatorLH_POD<unsigned char, 74>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
