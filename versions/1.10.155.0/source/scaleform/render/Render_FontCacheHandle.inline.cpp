// The inline functions and templates of headers that the original's compiler wrote out for Render_FontCacheHandle.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) FontCacheHandle; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) FontCacheHandleManager; } }

#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/render/render_fontcachehandle.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template void * Scaleform::NewOverrideBase<75>::operator new(unsigned __int64, Scaleform::MemoryHeap *);
template void Scaleform::NewOverrideBase<75>::operator delete(void *);
template Scaleform::Render::FontCacheHandleManager * Scaleform::AtomicPtr<Scaleform::Render::FontCacheHandleManager>::operator=(Scaleform::Render::FontCacheHandleManager *);
template struct EmitConversion<Scaleform::AtomicPtr<Scaleform::Render::FontCacheHandleManager>, Scaleform::Render::FontCacheHandleManager *>;
template void Scaleform::List<Scaleform::Render::FontCacheHandle, Scaleform::Render::FontCacheHandle>::Clear();
template Scaleform::Render::FontCacheHandleManager * Scaleform::AtomicOps<Scaleform::Render::FontCacheHandleManager *>::Exchange_NoSync(Scaleform::Render::FontCacheHandleManager *volatile *, Scaleform::Render::FontCacheHandleManager *);
template Scaleform::Render::FontCacheHandleManager * Scaleform::AtomicValueBase<Scaleform::Render::FontCacheHandleManager *>::Exchange_NoSync(Scaleform::Render::FontCacheHandleManager *);
template Scaleform::Render::FontCacheHandle * Scaleform::List<Scaleform::Render::FontCacheHandle, Scaleform::Render::FontCacheHandle>::GetFirst();
template bool Scaleform::List<Scaleform::Render::FontCacheHandle, Scaleform::Render::FontCacheHandle>::IsEmpty() const;
template bool Scaleform::List<Scaleform::Render::FontCacheHandle, Scaleform::Render::FontCacheHandle>::IsNull(Scaleform::Render::FontCacheHandle const *) const;
template Scaleform::Render::FontCacheHandleManager * Scaleform::AtomicOps<Scaleform::Render::FontCacheHandleManager *>::Load_Acquire(Scaleform::Render::FontCacheHandleManager *const volatile *);
template Scaleform::Render::FontCacheHandleManager * Scaleform::AtomicValueBase<Scaleform::Render::FontCacheHandleManager *>::Load_Acquire() const;
template void Scaleform::List<Scaleform::Render::FontCacheHandle, Scaleform::Render::FontCacheHandle>::PushBack(Scaleform::Render::FontCacheHandle *);
template void Scaleform::ListNode<Scaleform::Render::FontCacheHandle>::RemoveNode();
template void Scaleform::AtomicOps<Scaleform::Render::FontCacheHandleManager *>::Store_Release(Scaleform::Render::FontCacheHandleManager *volatile *, Scaleform::Render::FontCacheHandleManager *);
template void Scaleform::AtomicValueBase<Scaleform::Render::FontCacheHandleManager *>::Store_Release(Scaleform::Render::FontCacheHandleManager *);
