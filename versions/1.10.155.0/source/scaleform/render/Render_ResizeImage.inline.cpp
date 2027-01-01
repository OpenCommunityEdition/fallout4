// The inline functions and templates of headers that the original's compiler wrote out for Render_ResizeImage.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) ImageFilterLut; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) LinearInterpolator; } }

#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_arrayunsafe.h"
#include "scaleform/render/render_resizeimage.h"

template Scaleform::ArrayUnsafe<unsigned char, 2>::ArrayUnsafe<unsigned char, 2>();
template Scaleform::ArrayUnsafe<int, 2>::ArrayUnsafe<int, 2>();
template Scaleform::ArrayUnsafeBase<unsigned char, Scaleform::AllocatorGH<unsigned char, 2>>::ArrayUnsafeBase<unsigned char, Scaleform::AllocatorGH<unsigned char, 2>>();
template Scaleform::ArrayUnsafeBase<int, Scaleform::AllocatorGH<int, 2>>::ArrayUnsafeBase<int, Scaleform::AllocatorGH<int, 2>>();
template Scaleform::ArrayUnsafeBase<unsigned char, Scaleform::AllocatorGH<unsigned char, 2>>::~ArrayUnsafeBase<unsigned char, Scaleform::AllocatorGH<unsigned char, 2>>();
template Scaleform::ArrayUnsafeBase<int, Scaleform::AllocatorGH<int, 2>>::~ArrayUnsafeBase<int, Scaleform::AllocatorGH<int, 2>>();
template unsigned char & Scaleform::ArrayUnsafeBase<unsigned char, Scaleform::AllocatorGH<unsigned char, 2>>::operator[](unsigned __int64);
template short & Scaleform::ArrayUnsafeBase<short, Scaleform::AllocatorGH<short, 2>>::operator[](unsigned __int64);
template short const & Scaleform::ArrayUnsafeBase<short, Scaleform::AllocatorGH<short, 2>>::operator[](unsigned __int64) const;
template int & Scaleform::ArrayUnsafeBase<int, Scaleform::AllocatorGH<int, 2>>::operator[](unsigned __int64);
template void Scaleform::ConstructorMov<short>::Construct(void *);
template void Scaleform::ConstructorMov<int>::Construct(void *);
template void Scaleform::ConstructorMov<short>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<int>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<short>::DestructArray(short *, unsigned __int64);
template unsigned __int64 Scaleform::ArrayUnsafeBase<short, Scaleform::AllocatorGH<short, 2>>::GetSize() const;
template void Scaleform::ArrayUnsafeBase<unsigned char, Scaleform::AllocatorGH<unsigned char, 2>>::Reserve(unsigned __int64, unsigned __int64);
template void Scaleform::ArrayUnsafeBase<short, Scaleform::AllocatorGH<short, 2>>::Reserve(unsigned __int64, unsigned __int64);
template void Scaleform::ArrayUnsafeBase<int, Scaleform::AllocatorGH<int, 2>>::Reserve(unsigned __int64, unsigned __int64);
template void Scaleform::ArrayUnsafeBase<unsigned char, Scaleform::AllocatorGH<unsigned char, 2>>::Resize(unsigned __int64, unsigned __int64);
template void Scaleform::ArrayUnsafeBase<short, Scaleform::AllocatorGH<short, 2>>::Resize(unsigned __int64, unsigned __int64);
template void Scaleform::ArrayUnsafeBase<int, Scaleform::AllocatorGH<int, 2>>::Resize(unsigned __int64, unsigned __int64);
