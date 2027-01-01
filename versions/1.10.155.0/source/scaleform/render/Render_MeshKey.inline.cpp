// The inline functions and templates of headers that the original's compiler wrote out for Render_MeshKey.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) MeshKey; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) MeshKeySet; } }
namespace Scaleform { namespace SIMD { namespace SSE { class __declspec(dllexport) InstructionSet; } } }
namespace Scaleform { namespace Render { class __declspec(dllexport) MeshBase; } }

#include <xmmintrin.h>
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_simd_sse.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_meshkey.h"
#include "scaleform/render/render_primitive.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template __m128 Scaleform::SIMD::SSE::InstructionSet::Constant<2147483647, 2147483647, 2147483647, 2147483647>();
template Scaleform::Render::MeshKey * Scaleform::Construct<Scaleform::Render::MeshKey>(void *);
template Scaleform::List<Scaleform::Render::MeshKey, Scaleform::Render::MeshKey>::List();
template Scaleform::Ptr<Scaleform::Render::MeshKeyManager>::Ptr(Scaleform::Render::MeshKeyManager *);
template void * Scaleform::NewOverrideBase<65>::operator new(unsigned __int64, Scaleform::MemoryHeap *);
template Scaleform::Render::MeshKeyManager * Scaleform::AtomicPtr<Scaleform::Render::MeshKeyManager>::operator=(Scaleform::Render::MeshKeyManager *);
template struct EmitConversion<Scaleform::AtomicPtr<Scaleform::Render::MeshKeyManager>, Scaleform::Render::MeshKeyManager *>;
template void Scaleform::List<Scaleform::Render::MeshKey, Scaleform::Render::MeshKey>::Clear();
template void Scaleform::List<Scaleform::Render::MeshKeySet, Scaleform::Render::MeshKeySet>::Clear();
template void Scaleform::Ptr<Scaleform::Render::MeshBase>::Clear();
template void Scaleform::Ptr<Scaleform::Render::MeshProvider>::Clear();
template Scaleform::Render::MeshKeyManager * Scaleform::AtomicOps<Scaleform::Render::MeshKeyManager *>::Exchange_NoSync(Scaleform::Render::MeshKeyManager *volatile *, Scaleform::Render::MeshKeyManager *);
template Scaleform::Render::MeshKeyManager * Scaleform::AtomicValueBase<Scaleform::Render::MeshKeyManager *>::Exchange_NoSync(Scaleform::Render::MeshKeyManager *);
template Scaleform::Render::MeshKey * Scaleform::List<Scaleform::Render::MeshKey, Scaleform::Render::MeshKey>::GetFirst();
template Scaleform::Render::MeshKeySet * Scaleform::List<Scaleform::Render::MeshKeySet, Scaleform::Render::MeshKeySet>::GetFirst();
template Scaleform::Render::MeshKeySet * Scaleform::List<Scaleform::Render::MeshKeySet, Scaleform::Render::MeshKeySet>::GetLast();
template bool Scaleform::List<Scaleform::Render::MeshKey, Scaleform::Render::MeshKey>::IsEmpty() const;
template bool Scaleform::List<Scaleform::Render::MeshKeySet, Scaleform::Render::MeshKeySet>::IsEmpty() const;
template bool Scaleform::List<Scaleform::Render::MeshKey, Scaleform::Render::MeshKey>::IsNull(Scaleform::Render::MeshKey const *) const;
template Scaleform::Render::MeshKeyManager * Scaleform::AtomicOps<Scaleform::Render::MeshKeyManager *>::Load_Acquire(Scaleform::Render::MeshKeyManager *const volatile *);
template Scaleform::Render::MeshKeyManager * Scaleform::AtomicValueBase<Scaleform::Render::MeshKeyManager *>::Load_Acquire() const;
template void Scaleform::List<Scaleform::Render::MeshKey, Scaleform::Render::MeshKey>::PushBack(Scaleform::Render::MeshKey *);
template void Scaleform::List<Scaleform::Render::MeshKeySet, Scaleform::Render::MeshKeySet>::PushBack(Scaleform::Render::MeshKeySet *);
template void Scaleform::List<Scaleform::Render::MeshKeySet, Scaleform::Render::MeshKeySet>::PushListToFront(Scaleform::List<Scaleform::Render::MeshKeySet, Scaleform::Render::MeshKeySet> &);
template void Scaleform::ListNode<Scaleform::Render::MeshKey>::RemoveNode();
template void Scaleform::ListNode<Scaleform::Render::MeshKeySet>::RemoveNode();
template void Scaleform::AtomicOps<Scaleform::Render::MeshKeyManager *>::Store_Release(Scaleform::Render::MeshKeyManager *volatile *, Scaleform::Render::MeshKeyManager *);
template void Scaleform::AtomicValueBase<Scaleform::Render::MeshKeyManager *>::Store_Release(Scaleform::Render::MeshKeyManager *);
template void Scaleform::Render::Matrix2x4<float>::Transform2x2(float *, float *) const;
