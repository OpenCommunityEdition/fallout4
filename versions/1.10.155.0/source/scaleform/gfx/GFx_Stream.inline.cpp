// The inline functions and templates of headers that the original's compiler wrote out for GFx_Stream.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "scaleform/gfx/gfx_log.h"
#include "scaleform/gfx/gfx_stream.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"

template Scaleform::Array<char, 2, Scaleform::ArrayDefaultPolicy>::Array<char, 2, Scaleform::ArrayDefaultPolicy>();
template Scaleform::ArrayBase<Scaleform::ArrayData<char, Scaleform::AllocatorGH<char, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase<Scaleform::ArrayData<char, Scaleform::AllocatorGH<char, 2>, Scaleform::ArrayDefaultPolicy>>();
template Scaleform::ArrayData<char, Scaleform::AllocatorGH<char, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData<char, Scaleform::AllocatorGH<char, 2>, Scaleform::ArrayDefaultPolicy>();
template Scaleform::ArrayDataBase<char, Scaleform::AllocatorGH<char, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase<char, Scaleform::AllocatorGH<char, 2>, Scaleform::ArrayDefaultPolicy>();
template Scaleform::ArrayBase<Scaleform::ArrayData<char, Scaleform::AllocatorGH<char, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase<Scaleform::ArrayData<char, Scaleform::AllocatorGH<char, 2>, Scaleform::ArrayDefaultPolicy>>();
template Scaleform::ArrayData<char, Scaleform::AllocatorGH<char, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData<char, Scaleform::AllocatorGH<char, 2>, Scaleform::ArrayDefaultPolicy>();
template Scaleform::ArrayDataBase<char, Scaleform::AllocatorGH<char, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<char, Scaleform::AllocatorGH<char, 2>, Scaleform::ArrayDefaultPolicy>();
template Scaleform::GFx::LogBase<Scaleform::GFx::Stream>::~LogBase<Scaleform::GFx::Stream>();
template char & Scaleform::ArrayBase<Scaleform::ArrayData<char, Scaleform::AllocatorGH<char, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template void Scaleform::ConstructorMov<char>::Construct(void *, char const &);
template void Scaleform::ConstructorMov<char>::Destruct(char *);
template void Scaleform::ConstructorMov<char>::DestructArray(char *, unsigned __int64);
template unsigned __int64 Scaleform::ArrayDataBase<char, Scaleform::AllocatorGH<char, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<char, Scaleform::AllocatorGH<char, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template bool Scaleform::ConstructorMov<char>::IsMovable();
template bool Scaleform::GFx::LogBase<Scaleform::GFx::Stream>::IsVerboseActionErrors() const;
template void Scaleform::ArrayBase<Scaleform::ArrayData<char, Scaleform::AllocatorGH<char, 2>, Scaleform::ArrayDefaultPolicy>>::PushBack(char const &);
template void Scaleform::ArrayData<char, Scaleform::AllocatorGH<char, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(char const &);
template void Scaleform::ArrayDataBase<char, Scaleform::AllocatorGH<char, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<char, Scaleform::AllocatorGH<char, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
