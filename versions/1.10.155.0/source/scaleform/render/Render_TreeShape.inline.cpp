// The inline functions and templates of headers that the original's compiler wrote out for Render_TreeShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) SortKey; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) MeshKey; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) TreeCacheNode; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Renderer2DImpl; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) OrigScale9ParentState; } }

#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_bundle.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_meshkey.h"
#include "scaleform/render/render_primitive.h"
#include "scaleform/render/render_states.h"
#include "scaleform/render/render_treecachenode.h"
#include "scaleform/render/renderer2dimpl.h"

template Scaleform::Ptr<Scaleform::Render::Scale9GridData>::Ptr(Scaleform::Render::Scale9GridData &);
template Scaleform::Ptr<Scaleform::Render::MeshBase>::Ptr<Scaleform::Render::MeshBase>();
template Scaleform::Ptr<Scaleform::Render::MeshKey>::Ptr<Scaleform::Render::MeshKey>();
template Scaleform::Ptr<Scaleform::Render::PrimitiveFill>::Ptr(Scaleform::Render::PrimitiveFill &);
template Scaleform::RefCountBase<Scaleform::Render::Scale9GridData, 2>::RefCountBase(Scaleform::RefCountBase<Scaleform::Render::Scale9GridData, 2> const &);
template Scaleform::RefCountBase<Scaleform::Render::Scale9GridData, 2>::RefCountBase<Scaleform::Render::Scale9GridData, 2>();
template Scaleform::Ptr<Scaleform::Render::Scale9GridData>::~Ptr<Scaleform::Render::Scale9GridData>();
template Scaleform::Ptr<Scaleform::Render::Bundle>::~Ptr<Scaleform::Render::Bundle>();
template Scaleform::Ptr<Scaleform::Render::MeshBase>::~Ptr<Scaleform::Render::MeshBase>();
template Scaleform::Ptr<Scaleform::Render::MeshKey>::~Ptr<Scaleform::Render::MeshKey>();
template Scaleform::Ptr<Scaleform::Render::PrimitiveFill>::~Ptr<Scaleform::Render::PrimitiveFill>();
template Scaleform::RefCountBase<Scaleform::Render::Scale9GridData, 2>::~RefCountBase<Scaleform::Render::Scale9GridData, 2>();
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 68>::operator new(unsigned __int64, Scaleform::MemAddressStub *);
template Scaleform::Ptr<Scaleform::Render::Scale9GridData> const & Scaleform::Ptr<Scaleform::Render::Scale9GridData>::operator=(Scaleform::Render::Scale9GridData *);
template Scaleform::Ptr<Scaleform::Render::MeshBase> const & Scaleform::Ptr<Scaleform::Render::MeshBase>::operator=(Scaleform::Render::MeshBase &);
template Scaleform::Ptr<Scaleform::Render::MeshKey> const & Scaleform::Ptr<Scaleform::Render::MeshKey>::operator=(Scaleform::Render::MeshKey &);
template Scaleform::Ptr<Scaleform::Render::MeshKey> const & Scaleform::Ptr<Scaleform::Render::MeshKey>::operator=(Scaleform::Render::MeshKey *);
template Scaleform::Ptr<Scaleform::Render::Bundle>::operator Scaleform::Render::Bundle *() const;
template Scaleform::Ptr<Scaleform::Render::MeshBase>::operator Scaleform::Render::MeshBase *() const;
template Scaleform::Render::Bundle * Scaleform::Ptr<Scaleform::Render::Bundle>::operator->() const;
template Scaleform::Render::MeshBase * Scaleform::Ptr<Scaleform::Render::MeshBase>::operator->() const;
template Scaleform::Render::MeshKey * Scaleform::Ptr<Scaleform::Render::MeshKey>::operator->() const;
template void Scaleform::Ptr<Scaleform::Render::Bundle>::Clear();
template void Scaleform::Ptr<Scaleform::Render::MeshKey>::Clear();
template float Scaleform::Render::Matrix2x4<float>::GetDeterminant() const;
template Scaleform::Render::TreeCacheNode * Scaleform::List<Scaleform::Render::TreeCacheNode, Scaleform::Render::TreeCacheNode>::GetFirst();
template Scaleform::Render::Bundle * Scaleform::Ptr<Scaleform::Render::Bundle>::GetPtr() const;
template Scaleform::Render::MeshBase * Scaleform::Ptr<Scaleform::Render::MeshBase>::GetPtr() const;
template Scaleform::Render::PrimitiveFill * Scaleform::Ptr<Scaleform::Render::PrimitiveFill>::GetPtr() const;
template bool Scaleform::List<Scaleform::Render::TreeCacheNode, Scaleform::Render::TreeCacheNode>::IsEmpty() const;
template bool Scaleform::List<Scaleform::Render::TreeCacheNode, Scaleform::Render::TreeCacheNode>::IsNull(Scaleform::Render::TreeCacheNode const *) const;
template void Scaleform::ListNode<Scaleform::Render::TreeCacheNode>::RemoveNode();
template Scaleform::Render::Matrix2x4<float> Scaleform::Render::Matrix2x4<float>::Scaling(float);
