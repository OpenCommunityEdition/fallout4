// The inline functions and templates of headers that the original's compiler wrote out for GFx_LoadProcess.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "scaleform/gfx/gfx_loadprocess.h"
#include "scaleform/gfx/gfx_log.h"
#include "scaleform/gfx/gfx_moviedef.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_atomic.h"

template Scaleform::Array<Scaleform::GFx::ExecuteTag *, 2, Scaleform::ArrayConstPolicy<32, 16, 0>>::Array<Scaleform::GFx::ExecuteTag *, 2, Scaleform::ArrayConstPolicy<32, 16, 0>>();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::ExecuteTag *, Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *, 2>, Scaleform::ArrayConstPolicy<32, 16, 0>>>::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::ExecuteTag *, Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *, 2>, Scaleform::ArrayConstPolicy<32, 16, 0>>>();
template Scaleform::ArrayConstPolicy<32, 16, 0>::ArrayConstPolicy<32, 16, 0>();
template Scaleform::ArrayData<Scaleform::GFx::ExecuteTag *, Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *, 2>, Scaleform::ArrayConstPolicy<32, 16, 0>>::ArrayData<Scaleform::GFx::ExecuteTag *, Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *, 2>, Scaleform::ArrayConstPolicy<32, 16, 0>>();
template Scaleform::ArrayDataBase<Scaleform::GFx::ExecuteTag *, Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *, 2>, Scaleform::ArrayConstPolicy<32, 16, 0>>::ArrayDataBase<Scaleform::GFx::ExecuteTag *, Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *, 2>, Scaleform::ArrayConstPolicy<32, 16, 0>>();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::ExecuteTag *, Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *, 2>, Scaleform::ArrayConstPolicy<32, 16, 0>>>::~ArrayBase<Scaleform::ArrayData<Scaleform::GFx::ExecuteTag *, Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *, 2>, Scaleform::ArrayConstPolicy<32, 16, 0>>>();
template Scaleform::ArrayData<Scaleform::GFx::ExecuteTag *, Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *, 2>, Scaleform::ArrayConstPolicy<32, 16, 0>>::~ArrayData<Scaleform::GFx::ExecuteTag *, Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *, 2>, Scaleform::ArrayConstPolicy<32, 16, 0>>();
template Scaleform::ArrayDataBase<Scaleform::GFx::ExecuteTag *, Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *, 2>, Scaleform::ArrayConstPolicy<32, 16, 0>>::~ArrayDataBase<Scaleform::GFx::ExecuteTag *, Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *, 2>, Scaleform::ArrayConstPolicy<32, 16, 0>>();
template Scaleform::GFx::LogBase<Scaleform::GFx::LoadProcess>::~LogBase<Scaleform::GFx::LoadProcess>();
template Scaleform::GFx::FontDataUseNode * Scaleform::AtomicPtr<Scaleform::GFx::FontDataUseNode>::operator=(Scaleform::GFx::FontDataUseNode *);
template Scaleform::GFx::ResourceDataNode * Scaleform::AtomicPtr<Scaleform::GFx::ResourceDataNode>::operator=(Scaleform::GFx::ResourceDataNode *);
template Scaleform::GFx::ImportData * Scaleform::AtomicPtr<Scaleform::GFx::ImportData>::operator=(Scaleform::GFx::ImportData *);
template Scaleform::GFx::ExecuteTag *& Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::ExecuteTag *, Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *, 2>, Scaleform::ArrayConstPolicy<32, 16, 0>>>::operator[](unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::ExecuteTag *, Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *, 2>, Scaleform::ArrayConstPolicy<32, 16, 0>>>::Clear();
template void Scaleform::ConstructorMov<Scaleform::GFx::ExecuteTag *>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::GFx::ExecuteTag *>::ConstructArray(void *, unsigned __int64);
template bool Scaleform::GFx::LogBase<Scaleform::GFx::LoadProcess>::IsVerboseActionErrors() const;
template void Scaleform::ArrayData<Scaleform::GFx::ExecuteTag *, Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *, 2>, Scaleform::ArrayConstPolicy<32, 16, 0>>::Resize(unsigned __int64);
template void Scaleform::AtomicOps<Scaleform::GFx::FontDataUseNode *>::Store_Release(Scaleform::GFx::FontDataUseNode *volatile *, Scaleform::GFx::FontDataUseNode *);
template void Scaleform::AtomicOps<Scaleform::GFx::ResourceDataNode *>::Store_Release(Scaleform::GFx::ResourceDataNode *volatile *, Scaleform::GFx::ResourceDataNode *);
template void Scaleform::AtomicOps<Scaleform::GFx::ImportData *>::Store_Release(Scaleform::GFx::ImportData *volatile *, Scaleform::GFx::ImportData *);
template void Scaleform::AtomicValueBase<Scaleform::GFx::FontDataUseNode *>::Store_Release(Scaleform::GFx::FontDataUseNode *);
template void Scaleform::AtomicValueBase<Scaleform::GFx::ResourceDataNode *>::Store_Release(Scaleform::GFx::ResourceDataNode *);
template void Scaleform::AtomicValueBase<Scaleform::GFx::ImportData *>::Store_Release(Scaleform::GFx::ImportData *);
