// The inline functions and templates of headers that the original's compiler wrote out for GFx_DisplayList.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { class __declspec(dllexport) DisplayList; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) ASConstString; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) ASString; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) CharPosInfo; } }
namespace Scaleform { namespace GFx { struct __declspec(dllexport) CharPosInfoFlags; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) DisplayObjectBase; } }

#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/gfx/gfx_charposinfo.h"
#include "scaleform/gfx/gfx_displaylist.h"
#include "scaleform/gfx/gfx_displayobject.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_filters.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned __int64 Scaleform::Alg::LowerBound<Scaleform::GFx::DisplayList::DepthToIndexContainer, int, int (*)(Scaleform::GFx::DisplayList::DepthToIndexMapElem const &, int)>(Scaleform::GFx::DisplayList::DepthToIndexContainer const &, int const &, int (*)(Scaleform::GFx::DisplayList::DepthToIndexMapElem const &, int));
template unsigned __int64 Scaleform::Alg::LowerBound<Scaleform::ArrayLH<Scaleform::GFx::DisplayList::DisplayEntry, 2, Scaleform::ArrayDefaultPolicy>, int, int (*)(Scaleform::GFx::DisplayList::DisplayEntry const &, int)>(Scaleform::ArrayLH<Scaleform::GFx::DisplayList::DisplayEntry, 2, Scaleform::ArrayDefaultPolicy> const &, int const &, int (*)(Scaleform::GFx::DisplayList::DisplayEntry const &, int));
template unsigned __int64 Scaleform::Alg::LowerBoundSliced<Scaleform::ArrayLH<Scaleform::GFx::DisplayList::DisplayEntry, 2, Scaleform::ArrayDefaultPolicy>, int, int (*)(Scaleform::GFx::DisplayList::DisplayEntry const &, int)>(Scaleform::ArrayLH<Scaleform::GFx::DisplayList::DisplayEntry, 2, Scaleform::ArrayDefaultPolicy> const &, unsigned __int64, unsigned __int64, int const &, int (*)(Scaleform::GFx::DisplayList::DisplayEntry const &, int));
template void Scaleform::Alg::Swap<unsigned int>(unsigned int &, unsigned int &);
template Scaleform::ArrayLH<Scaleform::GFx::DisplayList::DepthToIndexMapElem, 2, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::ArrayLH<Scaleform::GFx::DisplayList::DisplayEntry, 2, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::Render::FilterSet * Scaleform::Ptr<Scaleform::Render::FilterSet>::GetPtr() const;
template struct Emit<unsigned __int64 (Scaleform::GFx::DisplayList::DepthToIndexContainer::*)() const, &Scaleform::GFx::DisplayList::DepthToIndexContainer::GetSize>;
template struct Emit<bool (Scaleform::GFx::DisplayList::DisplayEntry::*)() const, &Scaleform::GFx::DisplayList::DisplayEntry::IsInRenderTree>;
template struct Emit<bool (Scaleform::GFx::DisplayList::DisplayEntry::*)() const, &Scaleform::GFx::DisplayList::DisplayEntry::IsMaskedTreeNode>;
