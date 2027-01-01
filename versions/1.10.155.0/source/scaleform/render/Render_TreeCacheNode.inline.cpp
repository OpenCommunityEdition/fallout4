// The inline functions and templates of headers that the original's compiler wrote out for Render_TreeCacheNode.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) CacheEffectChain; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Cxform; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) TreeCacheNode; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) BundleIterator; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) BundleEntryRange; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) SortKey; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Renderer2DImpl; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) TreeCacheContainer; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) TreeCacheMeshBase; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) BundleEntry; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Bundle; } }

#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_bundle.h"
#include "scaleform/render/render_cacheeffect.h"
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_cxform.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_treecachenode.h"
#include "scaleform/render/renderer2dimpl.h"

template Scaleform::Ptr<Scaleform::Render::Bundle>::Ptr();
template void Scaleform::Render::DepthUpdateArrayPOD<Scaleform::Render::TreeCacheNode *>::Clear();
template Scaleform::Render::TreeCacheNode * Scaleform::Render::DepthUpdateArrayPOD<Scaleform::Render::TreeCacheNode *>::Get(unsigned int) const;
template unsigned int Scaleform::Render::DepthUpdateArrayPOD<Scaleform::Render::TreeCacheNode *>::GetDepthUsed() const;
template void Scaleform::ListNode<Scaleform::Render::TreeCacheNode>::InsertNodeAfter(Scaleform::Render::TreeCacheNode *);
template void Scaleform::Render::DepthUpdateArrayPOD<Scaleform::Render::TreeCacheNode *>::Link(unsigned int, Scaleform::Render::TreeCacheNode **, Scaleform::Render::TreeCacheNode *);
template void Scaleform::Render::Matrix2x4<float>::SetMatrix(float const *);
