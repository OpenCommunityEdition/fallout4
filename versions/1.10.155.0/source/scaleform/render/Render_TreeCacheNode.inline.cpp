// The inline functions and templates of headers that the original's compiler wrote out for Render_TreeCacheNode.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) BundleEntry; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) BundleEntryRangeMatcher; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) BundleIterator; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) CacheEffectChain; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Cxform; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) FixedSizeArrayRect2F; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) SortKey; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) TransformArgs; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) BundleEntryRange; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) TreeCacheRoot; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) TreeCacheNode; } }
namespace Scaleform { namespace SIMD { namespace SSE { class __declspec(dllexport) InstructionSet; } } }
namespace Scaleform { namespace Render { class __declspec(dllexport) TreeContainer; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Renderer2DImpl; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) TreeCacheContainer; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) TreeCacheMeshBase; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Bundle; } }

#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_simd_sse.h"
#include "scaleform/render/render_bundle.h"
#include "scaleform/render/render_cacheeffect.h"
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_cxform.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_matrix3x4.h"
#include "scaleform/render/render_statebag.h"
#include "scaleform/render/render_states.h"
#include "scaleform/render/render_treecachenode.h"
#include "scaleform/render/render_treenode.h"
#include "scaleform/render/render_types2d.h"
#include "scaleform/render/renderer2dimpl.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template Scaleform::Render::BlendState const * Scaleform::Render::TreeNode::NodeData::GetState<Scaleform::Render::BlendState>() const;
template Scaleform::Render::BlendState const * Scaleform::Render::StateBag::GetState<Scaleform::Render::BlendState>() const;
template Scaleform::Render::ProjectionMatrix3DState const * Scaleform::Render::TreeNode::NodeData::GetState<Scaleform::Render::ProjectionMatrix3DState>() const;
template Scaleform::Render::ProjectionMatrix3DState const * Scaleform::Render::StateBag::GetState<Scaleform::Render::ProjectionMatrix3DState>() const;
template Scaleform::Render::UserDataState const * Scaleform::Render::TreeNode::NodeData::GetState<Scaleform::Render::UserDataState>() const;
template Scaleform::Render::UserDataState const * Scaleform::Render::StateBag::GetState<Scaleform::Render::UserDataState>() const;
template Scaleform::Render::ViewMatrix3DState const * Scaleform::Render::TreeNode::NodeData::GetState<Scaleform::Render::ViewMatrix3DState>() const;
template Scaleform::Render::ViewMatrix3DState const * Scaleform::Render::StateBag::GetState<Scaleform::Render::ViewMatrix3DState>() const;
template Scaleform::Render::FixedSizeArray<Scaleform::Render::Rect2F>::FixedSizeArray();
template Scaleform::Ptr<Scaleform::Render::Bundle>::Ptr();
template Scaleform::Render::FixedSizeArray<Scaleform::Render::Rect2F>::~FixedSizeArray();
template Scaleform::Render::Rect2F & Scaleform::Render::FixedSizeArray<Scaleform::Render::Rect2F>::operator[](unsigned __int64);
template Scaleform::Render::Rect<float> & Scaleform::Render::FixedSizeArray<Scaleform::Render::Rect<float>>::operator[](unsigned __int64);
template struct EmitConversion<Scaleform::Render::Matrix3x4<float>, float const *>;
template void Scaleform::Render::DepthUpdateArrayPOD<Scaleform::Render::TreeCacheNode *>::Clear();
template void Scaleform::Render::FixedSizeArray<Scaleform::Render::Rect2F>::Clear();
template float const * Scaleform::Render::Matrix3x4<float>::Data() const;
template Scaleform::Render::TreeCacheNode * Scaleform::Render::DepthUpdateArrayPOD<Scaleform::Render::TreeCacheNode *>::Get(unsigned int) const;
template unsigned int Scaleform::Render::DepthUpdateArrayPOD<Scaleform::Render::TreeCacheNode *>::GetDepthUsed() const;
template unsigned __int64 Scaleform::Render::FixedSizeArray<Scaleform::Render::Rect2F>::GetSize() const;
template unsigned __int64 Scaleform::Render::FixedSizeArray<Scaleform::Render::Rect<float>>::GetSize() const;
template void Scaleform::ListNode<Scaleform::Render::TreeCacheNode>::InsertNodeAfter(Scaleform::Render::TreeCacheNode *);
template bool Scaleform::Render::Rect<float>::IntersectRect(Scaleform::Render::Rect<float> *, Scaleform::Render::Rect<float> const &) const;
template void Scaleform::Render::DepthUpdateArrayPOD<Scaleform::Render::TreeCacheNode *>::Link(unsigned int, Scaleform::Render::TreeCacheNode **, Scaleform::Render::TreeCacheNode *);
template void Scaleform::Render::Matrix2x4<float>::SetMatrix(float const *);
