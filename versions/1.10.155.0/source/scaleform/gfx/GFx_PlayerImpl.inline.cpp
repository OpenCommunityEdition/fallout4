// The inline functions and templates of headers that the original's compiler wrote out for GFx_PlayerImpl.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { class __declspec(dllexport) AccelerometerEventId; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) Bool3W; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) ClippingEvent; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Color; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) EventId; } }
namespace Scaleform { namespace GFx { struct __declspec(dllexport) FocusGroupDescr; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) FontManagerStates; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) IMECandidateListStyle; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) Interfaces; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) MouseCursorEvent; } }
namespace Scaleform { namespace GFx { struct __declspec(dllexport) ProcessFocusKeyInfo; } }
namespace Scaleform { namespace Render { namespace ContextImpl { class __declspec(dllexport) RTHandle; } } }
namespace Scaleform { struct __declspec(dllexport) StatDesc; }
namespace Scaleform { namespace GFx { class __declspec(dllexport) StateBagImpl; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) StatusEventId; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) TreeNodeArray; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) Viewport; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Viewport; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) TabIndexSortFunctor; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) MovieImpl; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) InteractiveObject; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) InputEventsQueue; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) CharacterHandle; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) DisplayObjectBase; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) MovieDataDef; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) IMEManagerBase; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) InputEventsQueueEntry; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) LoadStates; } }
namespace Scaleform { namespace Render { namespace ContextImpl { class __declspec(dllexport) Entry; } } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) MouseState; } }
namespace Scaleform { namespace Render { namespace ContextImpl { class __declspec(dllexport) Context; } } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) FontResource; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Font; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) TreeRoot; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) State; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) Value; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) TreeNode; } }
namespace Scaleform { class __declspec(dllexport) KeyModifiers; }
namespace Scaleform { namespace GFx { class __declspec(dllexport) DrawingContext; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) DisplayObject; } }
namespace Scaleform { namespace GFx { class __declspec(dllexport) KeyboardState; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ScreenToWorld; } }

#include <new>
#include "scaleform/gfx/gfx_asimemanager.h"
#include "scaleform/gfx/gfx_asmovierootbase.h"
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/gfx/gfx_displayobjcontainer.h"
#include "scaleform/gfx/gfx_displayobject.h"
#include "scaleform/gfx/gfx_drawingcontext.h"
#include "scaleform/gfx/gfx_event.h"
#include "scaleform/gfx/gfx_fontlib.h"
#include "scaleform/gfx/gfx_fontmanager.h"
#include "scaleform/gfx/gfx_fontresource.h"
#include "scaleform/gfx/gfx_imagecreator.h"
#include "scaleform/gfx/gfx_imageresource.h"
#include "scaleform/gfx/gfx_input.h"
#include "scaleform/gfx/gfx_interactiveobject.h"
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_loaderimpl.h"
#include "scaleform/gfx/gfx_log.h"
#include "scaleform/gfx/gfx_moviedef.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/gfx/gfx_playerimpl.h"
#include "scaleform/gfx/gfx_types.h"
#include "scaleform/gfx/ime/gfx_imemanager.h"
#include "scaleform/kernel/sf_alg.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_ampinterface.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_keycodes.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_log.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_stats.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_context.h"
#include "scaleform/render/render_drawableimage.h"
#include "scaleform/render/render_font.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_matrix3x4.h"
#include "scaleform/render/render_matrix4x4.h"
#include "scaleform/render/render_point3.h"
#include "scaleform/render/render_screentoworld.h"
#include "scaleform/render/render_shapedatafloat.h"
#include "scaleform/render/render_threadcommandqueue.h"
#include "scaleform/render/render_treenode.h"
#include "scaleform/render/render_treeshape.h"
#include "scaleform/render/render_twips.h"
#include "scaleform/render/render_types2d.h"
#include "scaleform/render/render_viewport.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template Scaleform::Ptr<Scaleform::GFx::ImageResource>::Ptr(Scaleform::Ptr<Scaleform::GFx::ImageResource> &);
template float const Scaleform::Alg::Abs<float>(float);
template void Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::Add<Scaleform::GFx::StateBagImpl::StatePtr>(void *, Scaleform::GFx::StateBagImpl::StatePtr const &);
template void Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Font>, 2>, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>>>::Add<Scaleform::Ptr<Scaleform::Render::Font>>(void *, Scaleform::Ptr<Scaleform::Render::Font> const &);
template unsigned char const Scaleform::Alg::Clamp<unsigned char>(unsigned char, unsigned char, unsigned char);
template Scaleform::Render::TreeContainer::NodeData * Scaleform::Construct<Scaleform::Render::TreeContainer::NodeData>(void *);
template Scaleform::Render::TreeRoot::NodeData * Scaleform::Construct<Scaleform::Render::TreeRoot::NodeData>(void *);
template Scaleform::Render::TreeContainer::NodeData * Scaleform::ConstructAlt<Scaleform::Render::TreeContainer::NodeData, Scaleform::Render::TreeContainer::NodeData>(void *, Scaleform::Render::TreeContainer::NodeData const &);
template Scaleform::Render::TreeRoot::NodeData * Scaleform::ConstructAlt<Scaleform::Render::TreeRoot::NodeData, Scaleform::Render::TreeRoot::NodeData>(void *, Scaleform::Render::TreeRoot::NodeData const &);
template int Scaleform::GFx::G_Get3WayFlag<22>(unsigned long);
template int Scaleform::GFx::G_Get3WayFlag<24>(unsigned long);
template int Scaleform::GFx::G_Get3WayFlag<30>(unsigned long);
template bool Scaleform::GFx::G_Is3WayFlagTrue<22>(unsigned long);
template bool Scaleform::GFx::G_Is3WayFlagTrue<24>(unsigned long);
template bool Scaleform::GFx::G_Is3WayFlagTrue<30>(unsigned long);
template bool Scaleform::GFx::G_IsFlagSet<1>(unsigned long);
template bool Scaleform::GFx::G_IsFlagSet<8>(unsigned long);
template bool Scaleform::GFx::G_IsFlagSet<256>(unsigned long);
template bool Scaleform::GFx::G_IsFlagSet<65536>(unsigned long);
template bool Scaleform::GFx::G_IsFlagSet<1048576>(unsigned long);
template bool Scaleform::GFx::G_IsFlagSet<2097152>(unsigned long);
template bool Scaleform::GFx::G_IsFlagSet<1024>(unsigned long);
template bool Scaleform::GFx::G_IsFlagSet<262144>(unsigned long);
template bool Scaleform::GFx::G_IsFlagSet<128>(unsigned long);
template void Scaleform::GFx::G_Set3WayFlag<24>(unsigned long &, int);
template void Scaleform::GFx::G_Set3WayFlag<26>(unsigned long &, int);
template void Scaleform::GFx::G_Set3WayFlag<30>(unsigned long &, int);
template void Scaleform::GFx::G_SetFlag<1>(unsigned long &, bool);
template void Scaleform::GFx::G_SetFlag<2>(unsigned long &, bool);
template void Scaleform::GFx::G_SetFlag<4>(unsigned long &, bool);
template void Scaleform::GFx::G_SetFlag<8>(unsigned long &, bool);
template void Scaleform::GFx::G_SetFlag<16>(unsigned long &, bool);
template void Scaleform::GFx::G_SetFlag<256>(unsigned long &, bool);
template void Scaleform::GFx::G_SetFlag<1048576>(unsigned long &, bool);
template void Scaleform::GFx::G_SetFlag<32>(unsigned long &, bool);
template void Scaleform::GFx::G_SetFlag<512>(unsigned long &, bool);
template void Scaleform::GFx::G_SetFlag<64>(unsigned long &, bool);
template void Scaleform::GFx::G_SetFlag<1024>(unsigned long &, bool);
template void Scaleform::GFx::G_SetFlag<16384>(unsigned long &, bool);
template void Scaleform::GFx::G_SetFlag<262144>(unsigned long &, bool);
template void Scaleform::GFx::G_SetFlag<128>(unsigned long &, bool);
template Scaleform::GFx::StateBagImpl::StatePtr const * Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::Get<Scaleform::GFx::State::StateType>(Scaleform::GFx::State::StateType const &) const;
template int Scaleform::Alg::IRound<float>(float);
template unsigned char const Scaleform::Alg::Max<unsigned char>(unsigned char, unsigned char);
template float const Scaleform::Alg::Max<float>(float, float);
template unsigned char const Scaleform::Alg::Min<unsigned char>(unsigned char, unsigned char);
template float const Scaleform::Alg::Min<float>(float, float);
template double const Scaleform::Alg::Min<double>(double, double);
template int Scaleform::Render::PixelsToTwips<int>(int);
template Scaleform::Render::Point<float> Scaleform::Render::PixelsToTwips<Scaleform::Render::Point<float>>(Scaleform::Render::Point<float>);
template void Scaleform::Alg::QuickSort<Scaleform::ArrayDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327, Scaleform::ArrayDefaultPolicy>, Scaleform::GFx::AutoTabSortFunctor>(Scaleform::ArrayDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327, Scaleform::ArrayDefaultPolicy> &, Scaleform::GFx::AutoTabSortFunctor);
template void Scaleform::Alg::QuickSort<Scaleform::ArrayDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327, Scaleform::ArrayDefaultPolicy>, Scaleform::GFx::TabIndexSortFunctor>(Scaleform::ArrayDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327, Scaleform::ArrayDefaultPolicy> &, Scaleform::GFx::TabIndexSortFunctor);
template void Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::Remove<Scaleform::GFx::State::StateType>(Scaleform::GFx::State::StateType const &);
template void Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::RemoveAlt<Scaleform::GFx::State::StateType>(Scaleform::GFx::State::StateType const &);
template void Scaleform::HashSet<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Font>, 2>, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>>>::Set<Scaleform::Render::Font *>(Scaleform::Render::Font *const &);
template void Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Font>, 2>, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>>>::Set<Scaleform::Render::Font *>(void *, Scaleform::Render::Font *const &);
template void Scaleform::HashSet<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::Set<Scaleform::GFx::StateBagImpl::StatePtr>(Scaleform::GFx::StateBagImpl::StatePtr const &);
template void Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::Set<Scaleform::GFx::StateBagImpl::StatePtr>(void *, Scaleform::GFx::StateBagImpl::StatePtr const &);
template void Scaleform::Alg::Swap<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>>(Scaleform::Ptr<Scaleform::GFx::InteractiveObject> &, Scaleform::Ptr<Scaleform::GFx::InteractiveObject> &);
template void Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Font>, 2>, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>>>::add<Scaleform::Render::Font *>(void *, Scaleform::Render::Font *const &, unsigned __int64);
template void Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::add<Scaleform::GFx::StateBagImpl::StatePtr>(void *, Scaleform::GFx::StateBagImpl::StatePtr const &, unsigned __int64);
template void Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Font>, 2>, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>>>::add<Scaleform::Ptr<Scaleform::Render::Font>>(void *, Scaleform::Ptr<Scaleform::Render::Font> const &, unsigned __int64);
template __int64 Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::findIndex<Scaleform::GFx::State::StateType>(Scaleform::GFx::State::StateType const &) const;
template __int64 Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Font>, 2>, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>>>::findIndexCore<Scaleform::Render::Font *>(Scaleform::Render::Font *const &, unsigned __int64) const;
template __int64 Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::findIndexCore<Scaleform::GFx::StateBagImpl::StatePtr>(Scaleform::GFx::StateBagImpl::StatePtr const &, unsigned __int64) const;
template __int64 Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::findIndexCore<Scaleform::GFx::State::StateType>(Scaleform::GFx::State::StateType const &, unsigned __int64) const;
template Scaleform::GFx::ASStringHash<Scaleform::GFx::MovieImpl::StickyVarNode *>::ASStringHash();
template Scaleform::GFx::ASStringHashBase<Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::HashUncachedLH<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor, 324>>::ASStringHashBase();
template Scaleform::Array<Scaleform::GFx::MovieImpl::MDKillListEntry, 327, Scaleform::ArrayDefaultPolicy>::Array();
template Scaleform::Array<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 2, Scaleform::ArrayDefaultPolicy>::Array();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::MovieImpl::FontDesc, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::FontDesc, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::MovieImpl::IndirectTransPair, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::IndirectTransPair, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::MovieImpl::LevelInfo, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::LevelInfo, 327>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::MovieImpl::MDKillListEntry, Scaleform::AllocatorGH<Scaleform::GFx::MovieImpl::MDKillListEntry, 327>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, 327>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayDataCC<Scaleform::GFx::ASString, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 323>, Scaleform::ArrayDefaultPolicy>>::ArrayBase(Scaleform::GFx::ASString const &);
template Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::GFx::DisplayObject *, Scaleform::AllocatorDH<Scaleform::GFx::DisplayObject *, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase(Scaleform::MemoryHeap *);
template Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327>, Scaleform::ArrayDefaultPolicy>>::ArrayBase(Scaleform::MemoryHeap *);
template Scaleform::ArrayCC<Scaleform::GFx::ASString, 323, Scaleform::ArrayDefaultPolicy>::ArrayCC(Scaleform::GFx::ASString const &);
template Scaleform::ArrayDH<Scaleform::GFx::DisplayObject *, 2, Scaleform::ArrayDefaultPolicy>::ArrayDH(Scaleform::MemoryHeap *);
template Scaleform::ArrayDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327, Scaleform::ArrayDefaultPolicy>::ArrayDH(Scaleform::MemoryHeap *);
template Scaleform::ArrayData<Scaleform::GFx::MovieImpl::FontDesc, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::FontDesc, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayData<Scaleform::GFx::MovieImpl::IndirectTransPair, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::IndirectTransPair, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayData<Scaleform::GFx::MovieImpl::LevelInfo, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::LevelInfo, 327>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayData<Scaleform::GFx::MovieImpl::MDKillListEntry, Scaleform::AllocatorGH<Scaleform::GFx::MovieImpl::MDKillListEntry, 327>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, 327>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayDataBase<Scaleform::GFx::DisplayObject *, Scaleform::AllocatorDH<Scaleform::GFx::DisplayObject *, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::GFx::MovieImpl::FontDesc, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::FontDesc, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::GFx::MovieImpl::IndirectTransPair, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::IndirectTransPair, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::GFx::MovieImpl::LevelInfo, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::LevelInfo, 327>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::GFx::MovieImpl::MDKillListEntry, Scaleform::AllocatorGH<Scaleform::GFx::MovieImpl::MDKillListEntry, 327>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, 327>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::GFx::ASString, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 323>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::ArrayDataCC<Scaleform::GFx::ASString, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 323>, Scaleform::ArrayDefaultPolicy>::ArrayDataCC(Scaleform::GFx::ASString const &);
template Scaleform::ArrayDataDH<Scaleform::GFx::DisplayObject *, Scaleform::AllocatorDH<Scaleform::GFx::DisplayObject *, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataDH(Scaleform::MemoryHeap *);
template Scaleform::ArrayDataDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327>, Scaleform::ArrayDefaultPolicy>::ArrayDataDH(Scaleform::MemoryHeap *);
template Scaleform::ArrayLH<Scaleform::GFx::MovieImpl::FontDesc, 2, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::ArrayLH<Scaleform::GFx::MovieImpl::IndirectTransPair, 2, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::ArrayLH<Scaleform::GFx::MovieImpl::LevelInfo, 327, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::ArrayLH<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, 327, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::ArrayLH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327, Scaleform::ArrayDefaultPolicy>::ArrayLH();
template Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeContainer::NodeData, Scaleform::Render::TreeNode::NodeData>::ContextData_ImplMixin(Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeContainer::NodeData, Scaleform::Render::TreeNode::NodeData> const &);
template Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeContainer::NodeData, Scaleform::Render::TreeNode::NodeData>::ContextData_ImplMixin(Scaleform::Render::ContextImpl::EntryData::EntryType);
template Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeRoot::NodeData, Scaleform::Render::TreeContainer::NodeData>::ContextData_ImplMixin(Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeRoot::NodeData, Scaleform::Render::TreeContainer::NodeData> const &);
template Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeRoot::NodeData, Scaleform::Render::TreeContainer::NodeData>::ContextData_ImplMixin(Scaleform::Render::ContextImpl::EntryData::EntryType);
template Scaleform::Render::ContextImpl::DisplayHandle<Scaleform::Render::TreeRoot>::DisplayHandle(Scaleform::Render::TreeRoot *);
template Scaleform::Render::ContextImpl::DisplayHandle<Scaleform::Render::TreeRoot>::DisplayHandle();
template Scaleform::Hash<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF>, Scaleform::HashSet<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF>>>::Hash();
template Scaleform::HashLH<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor, 324, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF>>::HashLH();
template Scaleform::HashSet<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF>>::HashSet();
template Scaleform::HashSet<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::HashSet();
template Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::HashSetBase();
template Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Font>, 2>, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>>>::HashSetBase();
template Scaleform::HashUncachedLH<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor, 324>::HashUncachedLH();
template Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>::HashsetCachedEntry(Scaleform::GFx::StateBagImpl::StatePtr const &, __int64);
template Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>::HashsetCachedEntry(Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp> const &);
template Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>>::HashsetCachedEntry(Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>> const &);
template Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>>::HashsetCachedEntry(Scaleform::Ptr<Scaleform::Render::Font> const &, __int64);
template Scaleform::List<Scaleform::GFx::DrawingContext, Scaleform::GFx::DrawingContext>::List();
template Scaleform::List<Scaleform::GFx::MovieDefRootNode, Scaleform::GFx::MovieDefRootNode>::List();
template Scaleform::GFx::LogBase<Scaleform::GFx::StateBagImpl>::LogBase();
template Scaleform::Render::Matrix2x4<float>::Matrix2x4(float, float, float, float, float, float, float, float);
template Scaleform::Render::Matrix3x4<float>::Matrix3x4(float, float, float, float, float, float, float, float, float, float, float, float);
template Scaleform::Render::Point3<float>::Point3(float, float, float);
template Scaleform::Render::Point3<float>::Point3();
template Scaleform::Ptr<Scaleform::Render::ContextImpl::RTHandle::HandleData>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>::Ptr(Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf> const &);
template Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>::Ptr(Scaleform::GFx::ASIntervalTimerIntf *);
template Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::ASMovieRootBase>::Ptr(Scaleform::GFx::ASMovieRootBase *);
template Scaleform::Ptr<Scaleform::GFx::ASMovieRootBase>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::AccelerometerInterface>::Ptr(Scaleform::GFx::AccelerometerInterface &);
template Scaleform::Ptr<Scaleform::GFx::ActionControl>::Ptr();
template Scaleform::Ptr<Scaleform::AmpStats>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::CharacterHandle>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::DisplayObjContainer>::Ptr(Scaleform::Ptr<Scaleform::GFx::DisplayObjContainer> const &);
template Scaleform::Ptr<Scaleform::Render::DrawableImageContext>::Ptr(Scaleform::Render::DrawableImageContext *);
template Scaleform::Ptr<Scaleform::GFx::ExternalInterface>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::FSCommandHandler>::Ptr();
template Scaleform::Ptr<Scaleform::Render::Font>::Ptr(Scaleform::Ptr<Scaleform::Render::Font> const &);
template Scaleform::Ptr<Scaleform::Render::Font>::Ptr(Scaleform::Render::Font *);
template Scaleform::Ptr<Scaleform::GFx::FontLib>::Ptr(Scaleform::GFx::FontLib &);
template Scaleform::Ptr<Scaleform::GFx::FontLib>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::FontManagerStates>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::FontMap>::Ptr(Scaleform::GFx::FontMap &);
template Scaleform::Ptr<Scaleform::GFx::FontMap>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::FontProvider>::Ptr(Scaleform::GFx::FontProvider &);
template Scaleform::Ptr<Scaleform::GFx::FontProvider>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::FontResource>::Ptr(Scaleform::Ptr<Scaleform::GFx::FontResource> const &);
template Scaleform::Ptr<Scaleform::GFx::FontResource>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::GeolocationInterface>::Ptr(Scaleform::GFx::GeolocationInterface &);
template Scaleform::Ptr<Scaleform::GFx::IMEManagerBase>::Ptr(Scaleform::GFx::IMEManagerBase &);
template Scaleform::Ptr<Scaleform::GFx::ImageFileHandlerRegistry>::Ptr(Scaleform::GFx::ImageFileHandlerRegistry &);
template Scaleform::Ptr<Scaleform::GFx::ImageResource>::Ptr(Scaleform::GFx::ImageResource *);
template Scaleform::Ptr<Scaleform::GFx::LoadStates>::Ptr();
template Scaleform::Ptr<Scaleform::Log>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::LogState>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::MemoryContext>::Ptr(Scaleform::GFx::MemoryContext *);
template Scaleform::Ptr<Scaleform::GFx::MovieDataDef>::Ptr(Scaleform::GFx::MovieDataDef &);
template Scaleform::Ptr<Scaleform::GFx::MovieDef>::Ptr(Scaleform::Ptr<Scaleform::GFx::MovieDef> const &);
template Scaleform::Ptr<Scaleform::GFx::MovieDef>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::MultitouchInterface>::Ptr(Scaleform::GFx::MultitouchInterface &);
template Scaleform::Ptr<Scaleform::GFx::MultitouchInterface>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::State>::Ptr(Scaleform::Ptr<Scaleform::GFx::State> const &);
template Scaleform::Ptr<Scaleform::GFx::State>::Ptr(Scaleform::GFx::State *);
template Scaleform::Ptr<Scaleform::GFx::StateBagImpl>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::TestStream>::Ptr(Scaleform::GFx::TestStream &);
template Scaleform::Ptr<Scaleform::GFx::Translator>::Ptr(Scaleform::GFx::Translator &);
template Scaleform::Ptr<Scaleform::GFx::Translator>::Ptr();
template Scaleform::Ptr<Scaleform::Render::TreeContainer>::Ptr();
template Scaleform::Ptr<Scaleform::Render::TreeNode>::Ptr(Scaleform::Ptr<Scaleform::Render::TreeNode> const &);
template Scaleform::Ptr<Scaleform::Render::TreeNode>::Ptr();
template Scaleform::Ptr<Scaleform::Render::TreeRoot>::Ptr();
template Scaleform::Ptr<Scaleform::Render::TreeShape>::Ptr(Scaleform::Render::TreeShape &);
template Scaleform::Ptr<Scaleform::Render::TreeShape>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::UserEventHandler>::Ptr();
template Scaleform::RefCountBase<Scaleform::GFx::Movie, 327>::RefCountBase();
template Scaleform::RefCountBase<Scaleform::GFx::StateBagImpl, 2>::RefCountBase();
template Scaleform::RefCountBaseNTS<Scaleform::GFx::FontManagerStates, 327>::RefCountBaseNTS();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 327>::RefCountBaseStatImpl();
template Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>::WeakPtr();
template Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF>>::ConstIterator::ConstIterator(Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF>> const *, __int64);
template Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF>>::Iterator::Iterator(Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF>> const *, __int64);
template Scaleform::GFx::ASStringHash<Scaleform::GFx::MovieImpl::StickyVarNode *>::~ASStringHash();
template Scaleform::GFx::ASStringHashBase<Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::HashUncachedLH<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor, 324>>::~ASStringHashBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::MovieImpl::FontDesc, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::FontDesc, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::MovieImpl::IndirectTransPair, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::IndirectTransPair, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::MovieImpl::LevelInfo, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::LevelInfo, 327>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::MovieImpl::MDKillListEntry, Scaleform::AllocatorGH<Scaleform::GFx::MovieImpl::MDKillListEntry, 327>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, 327>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorLH<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayDataCC<Scaleform::GFx::ASString, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 323>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::GFx::DisplayObject *, Scaleform::AllocatorDH<Scaleform::GFx::DisplayObject *, 2>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327>, Scaleform::ArrayDefaultPolicy>>::~ArrayBase();
template Scaleform::ArrayCC<Scaleform::GFx::ASString, 323, Scaleform::ArrayDefaultPolicy>::~ArrayCC();
template Scaleform::ArrayDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327, Scaleform::ArrayDefaultPolicy>::~ArrayDH();
template Scaleform::ArrayData<Scaleform::GFx::MovieImpl::FontDesc, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::FontDesc, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayData<Scaleform::GFx::MovieImpl::IndirectTransPair, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::IndirectTransPair, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayData<Scaleform::GFx::MovieImpl::LevelInfo, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::LevelInfo, 327>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayData<Scaleform::GFx::MovieImpl::MDKillListEntry, Scaleform::AllocatorGH<Scaleform::GFx::MovieImpl::MDKillListEntry, 327>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, 327>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayData<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorLH<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayData();
template Scaleform::ArrayDataBase<Scaleform::GFx::DisplayObject *, Scaleform::AllocatorDH<Scaleform::GFx::DisplayObject *, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::GFx::MovieImpl::FontDesc, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::FontDesc, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::GFx::MovieImpl::IndirectTransPair, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::IndirectTransPair, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::GFx::MovieImpl::LevelInfo, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::LevelInfo, 327>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::GFx::MovieImpl::MDKillListEntry, Scaleform::AllocatorGH<Scaleform::GFx::MovieImpl::MDKillListEntry, 327>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, 327>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorLH<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayDataBase<Scaleform::GFx::ASString, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 323>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase();
template Scaleform::ArrayDataCC<Scaleform::GFx::ASString, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 323>, Scaleform::ArrayDefaultPolicy>::~ArrayDataCC();
template Scaleform::ArrayDataDH<Scaleform::GFx::DisplayObject *, Scaleform::AllocatorDH<Scaleform::GFx::DisplayObject *, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataDH();
template Scaleform::ArrayDataDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327>, Scaleform::ArrayDefaultPolicy>::~ArrayDataDH();
template Scaleform::ArrayLH<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>, 2, Scaleform::ArrayDefaultPolicy>::~ArrayLH();
template Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeContainer::NodeData, Scaleform::Render::TreeNode::NodeData>::~ContextData_ImplMixin();
template Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeRoot::NodeData, Scaleform::Render::TreeContainer::NodeData>::~ContextData_ImplMixin();
template Scaleform::Hash<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF>, Scaleform::HashSet<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF>>>::~Hash();
template Scaleform::HashLH<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor, 324, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF>>::~HashLH();
template Scaleform::HashSet<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF>>::~HashSet();
template Scaleform::HashSet<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::~HashSet();
template Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::~HashSetBase();
template Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Font>, 2>, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>>>::~HashSetBase();
template Scaleform::HashUncachedLH<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor, 324>::~HashUncachedLH();
template Scaleform::GFx::LogBase<Scaleform::GFx::StateBagImpl>::~LogBase();
template Scaleform::Ptr<Scaleform::Render::ContextImpl::RTHandle::HandleData>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::ASMovieRootBase>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::AccelerometerInterface>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::CharacterHandle>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::DrawableImageContext>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::ExternalInterface>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::FSCommandHandler>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::Font>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::FontLib>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::FontManagerStates>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::FontMap>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::FontProvider>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::FontResource>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::GeolocationInterface>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::IMEManagerBase>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::ImageFileHandlerRegistry>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::MemoryContext>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::MovieDataDef>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::MovieDef>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::MultitouchInterface>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::State>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::StateBagImpl>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::TestStream>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::Translator>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::TreeRoot>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::TreeShape>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::UserEventHandler>::~Ptr();
template Scaleform::RefCountBase<Scaleform::GFx::KeyboardState, 2>::~RefCountBase();
template Scaleform::RefCountBase<Scaleform::GFx::Movie, 327>::~RefCountBase();
template Scaleform::RefCountBase<Scaleform::GFx::StateBagImpl, 2>::~RefCountBase();
template Scaleform::RefCountBaseNTS<Scaleform::GFx::FontManagerStates, 327>::~RefCountBaseNTS();
template Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 327>::~RefCountBaseStatImpl();
template Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>::~WeakPtr();
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 322>::operator new(unsigned __int64, Scaleform::MemoryHeap *);
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 327>::operator new(unsigned __int64, Scaleform::MemoryHeap *);
template void Scaleform::NewOverrideBase<322>::operator delete(void *);
template void Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl, 327>::operator delete(void *);
template Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeContainer::NodeData, Scaleform::Render::TreeNode::NodeData> & Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeContainer::NodeData, Scaleform::Render::TreeNode::NodeData>::operator=(Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeContainer::NodeData, Scaleform::Render::TreeNode::NodeData> const &);
template Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeRoot::NodeData, Scaleform::Render::TreeContainer::NodeData> & Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeRoot::NodeData, Scaleform::Render::TreeContainer::NodeData>::operator=(Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeRoot::NodeData, Scaleform::Render::TreeContainer::NodeData> const &);
template void Scaleform::Render::ContextImpl::DisplayHandle<Scaleform::Render::TreeRoot>::operator=(Scaleform::Render::ContextImpl::DisplayHandle<Scaleform::Render::TreeRoot> const &);
template Scaleform::Ptr<Scaleform::Render::ContextImpl::RTHandle::HandleData> const & Scaleform::Ptr<Scaleform::Render::ContextImpl::RTHandle::HandleData>::operator=(Scaleform::Ptr<Scaleform::Render::ContextImpl::RTHandle::HandleData> const &);
template Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf> const & Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>::operator=(Scaleform::GFx::ASIntervalTimerIntf *);
template Scaleform::Ptr<Scaleform::GFx::ASMovieRootBase> const & Scaleform::Ptr<Scaleform::GFx::ASMovieRootBase>::operator=(Scaleform::Ptr<Scaleform::GFx::ASMovieRootBase> const &);
template Scaleform::Ptr<Scaleform::GFx::ASMovieRootBase> const & Scaleform::Ptr<Scaleform::GFx::ASMovieRootBase>::operator=(Scaleform::GFx::ASMovieRootBase *);
template Scaleform::Ptr<Scaleform::GFx::ActionControl> const & Scaleform::Ptr<Scaleform::GFx::ActionControl>::operator=(Scaleform::GFx::ActionControl &);
template Scaleform::Ptr<Scaleform::AmpMovieObjectDesc> const & Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>::operator=(Scaleform::AmpMovieObjectDesc &);
template Scaleform::Ptr<Scaleform::GFx::CharacterHandle> const & Scaleform::Ptr<Scaleform::GFx::CharacterHandle>::operator=(Scaleform::GFx::CharacterHandle *);
template Scaleform::Ptr<Scaleform::Render::DrawableImageContext> const & Scaleform::Ptr<Scaleform::Render::DrawableImageContext>::operator=(Scaleform::Render::DrawableImageContext &);
template Scaleform::Ptr<Scaleform::GFx::ExternalInterface> const & Scaleform::Ptr<Scaleform::GFx::ExternalInterface>::operator=(Scaleform::GFx::ExternalInterface &);
template Scaleform::Ptr<Scaleform::GFx::FSCommandHandler> const & Scaleform::Ptr<Scaleform::GFx::FSCommandHandler>::operator=(Scaleform::GFx::FSCommandHandler &);
template Scaleform::Ptr<Scaleform::Render::Font> const & Scaleform::Ptr<Scaleform::Render::Font>::operator=(Scaleform::Ptr<Scaleform::Render::Font> const &);
template Scaleform::Ptr<Scaleform::Render::Font> const & Scaleform::Ptr<Scaleform::Render::Font>::operator=(Scaleform::Render::Font *);
template Scaleform::Ptr<Scaleform::GFx::FontManagerStates> const & Scaleform::Ptr<Scaleform::GFx::FontManagerStates>::operator=(Scaleform::GFx::FontManagerStates &);
template Scaleform::Ptr<Scaleform::GFx::FontManagerStates> const & Scaleform::Ptr<Scaleform::GFx::FontManagerStates>::operator=(Scaleform::GFx::FontManagerStates *);
template Scaleform::Ptr<Scaleform::GFx::FontResource> const & Scaleform::Ptr<Scaleform::GFx::FontResource>::operator=(Scaleform::GFx::FontResource *);
template Scaleform::Ptr<Scaleform::GFx::ImageResource> const & Scaleform::Ptr<Scaleform::GFx::ImageResource>::operator=(Scaleform::GFx::ImageResource &);
template Scaleform::Ptr<Scaleform::GFx::LoadStates> const & Scaleform::Ptr<Scaleform::GFx::LoadStates>::operator=(Scaleform::GFx::LoadStates &);
template Scaleform::Ptr<Scaleform::Log> const & Scaleform::Ptr<Scaleform::Log>::operator=(Scaleform::Log *);
template Scaleform::Ptr<Scaleform::GFx::LogState> const & Scaleform::Ptr<Scaleform::GFx::LogState>::operator=(Scaleform::GFx::LogState &);
template Scaleform::Ptr<Scaleform::GFx::MovieDef> const & Scaleform::Ptr<Scaleform::GFx::MovieDef>::operator=(Scaleform::GFx::MovieDef *);
template Scaleform::Ptr<Scaleform::GFx::State> const & Scaleform::Ptr<Scaleform::GFx::State>::operator=(Scaleform::Ptr<Scaleform::GFx::State> const &);
template Scaleform::Ptr<Scaleform::GFx::StateBagImpl> const & Scaleform::Ptr<Scaleform::GFx::StateBagImpl>::operator=(Scaleform::GFx::StateBagImpl &);
template Scaleform::Ptr<Scaleform::GFx::StateBagImpl> const & Scaleform::Ptr<Scaleform::GFx::StateBagImpl>::operator=(Scaleform::GFx::StateBagImpl *);
template Scaleform::Ptr<Scaleform::Render::TreeContainer> const & Scaleform::Ptr<Scaleform::Render::TreeContainer>::operator=(Scaleform::Render::TreeContainer &);
template Scaleform::Ptr<Scaleform::Render::TreeContainer> const & Scaleform::Ptr<Scaleform::Render::TreeContainer>::operator=(Scaleform::Render::TreeContainer *);
template Scaleform::Ptr<Scaleform::Render::TreeRoot> const & Scaleform::Ptr<Scaleform::Render::TreeRoot>::operator=(Scaleform::Render::TreeRoot &);
template Scaleform::Ptr<Scaleform::Render::TreeRoot> const & Scaleform::Ptr<Scaleform::Render::TreeRoot>::operator=(Scaleform::Render::TreeRoot *);
template Scaleform::Ptr<Scaleform::Render::TreeShape> const & Scaleform::Ptr<Scaleform::Render::TreeShape>::operator=(Scaleform::Ptr<Scaleform::Render::TreeShape> const &);
template Scaleform::Ptr<Scaleform::Render::TreeShape> const & Scaleform::Ptr<Scaleform::Render::TreeShape>::operator=(Scaleform::Render::TreeShape *);
template Scaleform::Ptr<Scaleform::GFx::UserEventHandler> const & Scaleform::Ptr<Scaleform::GFx::UserEventHandler>::operator=(Scaleform::GFx::UserEventHandler &);
template Scaleform::Ptr<Scaleform::WeakPtrProxy> const & Scaleform::Ptr<Scaleform::WeakPtrProxy>::operator=(Scaleform::Ptr<Scaleform::WeakPtrProxy> const &);
template Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject> & Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>::operator=(Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject> const &);
template bool Scaleform::Ptr<Scaleform::Render::Font>::operator==(Scaleform::Render::Font *) const;
template bool Scaleform::Ptr<Scaleform::GFx::FontResource>::operator==(Scaleform::GFx::FontResource *) const;
template bool Scaleform::Ptr<Scaleform::GFx::InteractiveObject>::operator==(Scaleform::GFx::InteractiveObject *) const;
template bool Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF>>::ConstIterator::operator==(Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF>>::ConstIterator const &) const;
template struct Emit<bool (Scaleform::GFx::StateBagImpl::StatePtr::*)(const Scaleform::GFx::StateBagImpl::StatePtr &) const, &Scaleform::GFx::StateBagImpl::StatePtr::operator==>;
template struct Emit<bool (Scaleform::GFx::StateBagImpl::StatePtr::*)(Scaleform::GFx::State::StateType) const, &Scaleform::GFx::StateBagImpl::StatePtr::operator==>;
template bool Scaleform::Render::Rect<float>::operator!=(Scaleform::Render::Rect<float> const &) const;
template bool Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF>>::ConstIterator::operator!=(Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF>>::ConstIterator const &) const;
template Scaleform::GFx::MovieImpl::FontDesc & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::MovieImpl::FontDesc, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::FontDesc, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::GFx::MovieImpl::FontDesc const & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::MovieImpl::FontDesc, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::FontDesc, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64) const;
template Scaleform::GFx::MovieImpl::IndirectTransPair & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::MovieImpl::IndirectTransPair, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::IndirectTransPair, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::GFx::MovieImpl::LevelInfo & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::MovieImpl::LevelInfo, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::LevelInfo, 327>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::GFx::MovieImpl::MDKillListEntry & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::MovieImpl::MDKillListEntry, Scaleform::AllocatorGH<Scaleform::GFx::MovieImpl::MDKillListEntry, 327>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf> & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, 327>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::Ptr<Scaleform::GFx::InteractiveObject> & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::Ptr<Scaleform::GFx::InteractiveObject> & Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::GFx::DisplayObject *& Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::GFx::DisplayObject *, Scaleform::AllocatorDH<Scaleform::GFx::DisplayObject *, 2>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::Ptr<Scaleform::GFx::InteractiveObject> & Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64);
template Scaleform::Ptr<Scaleform::GFx::InteractiveObject> const & Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327>, Scaleform::ArrayDefaultPolicy>>::operator[](unsigned __int64) const;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::ContextImpl::RTHandle::HandleData>, Scaleform::Render::ContextImpl::RTHandle::HandleData *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::ASIMEManager>, Scaleform::GFx::ASIMEManager *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, Scaleform::GFx::ASIntervalTimerIntf *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::ASMovieRootBase>, Scaleform::GFx::ASMovieRootBase *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::AccelerometerInterface>, Scaleform::GFx::AccelerometerInterface *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::DrawableImageContext>, Scaleform::Render::DrawableImageContext *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::Render::Font *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::FontLib>, Scaleform::GFx::FontLib *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::FontManager>, Scaleform::GFx::FontManager *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::FontMap>, Scaleform::GFx::FontMap *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::FontProvider>, Scaleform::GFx::FontProvider *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::FontResource>, Scaleform::GFx::FontResource *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::GeolocationInterface>, Scaleform::GFx::GeolocationInterface *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::IMEManagerBase>, Scaleform::GFx::IMEManagerBase *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::MultitouchInterface>, Scaleform::GFx::MultitouchInterface *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::State>, Scaleform::GFx::State *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::StateBagImpl>, Scaleform::GFx::StateBagImpl *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::TestStream>, Scaleform::GFx::TestStream *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::Translator>, Scaleform::GFx::Translator *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::TreeShape>, Scaleform::Render::TreeShape *>;
template Scaleform::Render::ContextImpl::RTHandle::HandleData * Scaleform::Ptr<Scaleform::Render::ContextImpl::RTHandle::HandleData>::operator->() const;
template Scaleform::GFx::ASIntervalTimerIntf * Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>::operator->() const;
template Scaleform::GFx::AccelerometerInterface * Scaleform::Ptr<Scaleform::GFx::AccelerometerInterface>::operator->() const;
template Scaleform::GFx::ActionControl * Scaleform::Ptr<Scaleform::GFx::ActionControl>::operator->() const;
template Scaleform::GFx::CharacterHandle * Scaleform::Ptr<Scaleform::GFx::CharacterHandle>::operator->() const;
template Scaleform::Render::DrawableImageContext * Scaleform::Ptr<Scaleform::Render::DrawableImageContext>::operator->() const;
template Scaleform::Render::Font * Scaleform::Ptr<Scaleform::Render::Font>::operator->() const;
template Scaleform::GFx::FontManager * Scaleform::Ptr<Scaleform::GFx::FontManager>::operator->() const;
template Scaleform::GFx::FontManagerStates * Scaleform::Ptr<Scaleform::GFx::FontManagerStates>::operator->() const;
template Scaleform::GFx::FontResource * Scaleform::Ptr<Scaleform::GFx::FontResource>::operator->() const;
template Scaleform::GFx::GeolocationInterface * Scaleform::Ptr<Scaleform::GFx::GeolocationInterface>::operator->() const;
template Scaleform::GFx::IMEManagerBase * Scaleform::Ptr<Scaleform::GFx::IMEManagerBase>::operator->() const;
template Scaleform::GFx::MovieDataDef * Scaleform::Ptr<Scaleform::GFx::MovieDataDef>::operator->() const;
template Scaleform::GFx::MultitouchInterface * Scaleform::Ptr<Scaleform::GFx::MultitouchInterface>::operator->() const;
template Scaleform::GFx::State * Scaleform::Ptr<Scaleform::GFx::State>::operator->() const;
template Scaleform::GFx::StateBagImpl * Scaleform::Ptr<Scaleform::GFx::StateBagImpl>::operator->() const;
template Scaleform::Render::TreeRoot * Scaleform::Ptr<Scaleform::Render::TreeRoot>::operator->() const;
template Scaleform::Render::TreeShape * Scaleform::Ptr<Scaleform::Render::TreeShape>::operator->() const;
template Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor> * Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF>>::Iterator::operator->() const;
template Scaleform::Render::Point<float> const Scaleform::Render::Point<float>::operator*(Scaleform::Render::Point<float> const &) const;
template Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor> & Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF>>::Iterator::operator*() const;
template void Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF>>::ConstIterator::operator++();
template Scaleform::Render::Point3<float> const Scaleform::Render::Point3<float>::operator-(Scaleform::Render::Point3<float> const &) const;
template unsigned __int64 Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>::operator()(Scaleform::Ptr<Scaleform::Render::Font> const &) const;
template struct Emit<unsigned __int64 (Scaleform::GFx::StateBagImpl::StatePtrHashOp::*)(const Scaleform::GFx::StateBagImpl::StatePtr &) const, &Scaleform::GFx::StateBagImpl::StatePtrHashOp::operator()>;
template struct Emit<unsigned __int64 (Scaleform::GFx::StateBagImpl::StatePtrHashOp::*)(Scaleform::GFx::State::StateType) const, &Scaleform::GFx::StateBagImpl::StatePtrHashOp::operator()>;
template void * Scaleform::AllocatorBaseGH<327>::Alloc(void const *, unsigned __int64, char const *, unsigned int);
template float Scaleform::Render::Rect<float>::Area() const;
template Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF>>::Iterator Scaleform::Hash<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF>, Scaleform::HashSet<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF>>>::Begin();
template Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF>>::Iterator Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF>>::Begin();
template Scaleform::Render::Point<float> Scaleform::Render::Rect<float>::BottomLeft() const;
template Scaleform::Render::Point<float> Scaleform::Render::Rect<float>::BottomRight() const;
template Scaleform::Render::Point<float> Scaleform::Render::Rect<float>::Center() const;
template void Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::CheckExpand(void *);
template void Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Font>, 2>, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>>>::CheckExpand(void *);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::MovieImpl::FontDesc, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::FontDesc, 2>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::MovieImpl::IndirectTransPair, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::IndirectTransPair, 2>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::MovieImpl::MDKillListEntry, Scaleform::AllocatorGH<Scaleform::GFx::MovieImpl::MDKillListEntry, 327>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, 327>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327>, Scaleform::ArrayDefaultPolicy>>::Clear();
template void Scaleform::Hash<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF>, Scaleform::HashSet<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF>>>::Clear();
template void Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::Clear();
template void Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Font>, 2>, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>>>::Clear();
template void Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>::Clear();
template void Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>>::Clear();
template void Scaleform::List<Scaleform::GFx::DrawingContext, Scaleform::GFx::DrawingContext>::Clear();
template void Scaleform::Ptr<Scaleform::Render::ContextImpl::RTHandle::HandleData>::Clear();
template void Scaleform::Ptr<Scaleform::GFx::CharacterHandle>::Clear();
template void Scaleform::ConstructorMov<Scaleform::GFx::DisplayObject *>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::GFx::DisplayObject *>::Construct(void *, Scaleform::GFx::DisplayObject *const &);
template void Scaleform::ConstructorMov<Scaleform::GFx::MovieImpl::FontDesc>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::GFx::MovieImpl::FontDesc>::Construct(void *, Scaleform::GFx::MovieImpl::FontDesc const &);
template void Scaleform::ConstructorMov<Scaleform::GFx::MovieImpl::IndirectTransPair>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::GFx::MovieImpl::IndirectTransPair>::Construct(void *, Scaleform::GFx::MovieImpl::IndirectTransPair const &);
template void Scaleform::ConstructorMov<Scaleform::GFx::MovieImpl::MDKillListEntry>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::GFx::MovieImpl::MDKillListEntry>::Construct(void *, Scaleform::GFx::MovieImpl::MDKillListEntry const &);
template void Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>>::Construct(void *);
template void Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>>::Construct(void *, Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf> const &);
template void Scaleform::ConstructorMov<Scaleform::GFx::DisplayObject *>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::GFx::MovieImpl::FontDesc>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::GFx::MovieImpl::IndirectTransPair>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::GFx::MovieImpl::MDKillListEntry>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>>::ConstructArray(void *, unsigned __int64);
template Scaleform::Render::ContextImpl::EntryData * Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeContainer::NodeData, Scaleform::Render::TreeNode::NodeData>::ConstructCopy(Scaleform::Render::LinearHeap &) const;
template Scaleform::Render::ContextImpl::EntryData * Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeRoot::NodeData, Scaleform::Render::TreeContainer::NodeData>::ConstructCopy(Scaleform::Render::LinearHeap &) const;
template bool Scaleform::Render::Rect<float>::Contains(Scaleform::Render::Rect<float> const &) const;
template void Scaleform::ConstructorMov<Scaleform::GFx::MovieImpl::LevelInfo>::CopyArrayBackward(Scaleform::GFx::MovieImpl::LevelInfo *, Scaleform::GFx::MovieImpl::LevelInfo const *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::GFx::MovieImpl::FontDesc>::CopyArrayForward(Scaleform::GFx::MovieImpl::FontDesc *, Scaleform::GFx::MovieImpl::FontDesc const *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::GFx::MovieImpl::IndirectTransPair>::CopyArrayForward(Scaleform::GFx::MovieImpl::IndirectTransPair *, Scaleform::GFx::MovieImpl::IndirectTransPair const *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::GFx::MovieImpl::LevelInfo>::CopyArrayForward(Scaleform::GFx::MovieImpl::LevelInfo *, Scaleform::GFx::MovieImpl::LevelInfo const *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::GFx::MovieImpl::MDKillListEntry>::CopyArrayForward(Scaleform::GFx::MovieImpl::MDKillListEntry *, Scaleform::GFx::MovieImpl::MDKillListEntry const *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>>::CopyArrayForward(Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf> *, Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf> const *, unsigned __int64);
template void Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeContainer::NodeData, Scaleform::Render::TreeNode::NodeData>::CopyTo(void *) const;
template void Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeRoot::NodeData, Scaleform::Render::TreeContainer::NodeData>::CopyTo(void *) const;
template void Scaleform::Render::Point3<float>::Cross(Scaleform::Render::Point3<float> const &, Scaleform::Render::Point3<float> const &);
template void Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeContainer::NodeData, Scaleform::Render::TreeNode::NodeData>::Destroy();
template void Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeRoot::NodeData, Scaleform::Render::TreeContainer::NodeData>::Destroy();
template void Scaleform::ConstructorMov<Scaleform::GFx::DisplayObject *>::Destruct(Scaleform::GFx::DisplayObject **);
template void Scaleform::ConstructorMov<Scaleform::GFx::MovieImpl::FontDesc>::Destruct(Scaleform::GFx::MovieImpl::FontDesc *);
template void Scaleform::ConstructorMov<Scaleform::GFx::MovieImpl::IndirectTransPair>::Destruct(Scaleform::GFx::MovieImpl::IndirectTransPair *);
template void Scaleform::ConstructorMov<Scaleform::GFx::MovieImpl::MDKillListEntry>::Destruct(Scaleform::GFx::MovieImpl::MDKillListEntry *);
template void Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>>::Destruct(Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf> *);
template void Scaleform::ConstructorMov<Scaleform::GFx::DisplayObject *>::DestructArray(Scaleform::GFx::DisplayObject **, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::GFx::MovieImpl::FontDesc>::DestructArray(Scaleform::GFx::MovieImpl::FontDesc *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::GFx::MovieImpl::IndirectTransPair>::DestructArray(Scaleform::GFx::MovieImpl::IndirectTransPair *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::GFx::MovieImpl::MDKillListEntry>::DestructArray(Scaleform::GFx::MovieImpl::MDKillListEntry *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>>::DestructArray(Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf> *, unsigned __int64);
template void Scaleform::ConstructorMov<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>>::DestructArray(Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject> *, unsigned __int64);
template float Scaleform::Render::Point3<float>::Dot(Scaleform::Render::Point3<float> const &) const;
template float Scaleform::Render::Point3<float>::Dot(float, float, float) const;
template Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp> & Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::E(unsigned __int64);
template Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp> const & Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::E(unsigned __int64) const;
template Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>> & Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Font>, 2>, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>>>::E(unsigned __int64);
template Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>> const & Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Font>, 2>, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>>>::E(unsigned __int64) const;
template Scaleform::Render::Rect<float> Scaleform::Render::Matrix3x4<float>::EncloseTransform(Scaleform::Render::Rect<float> const &) const;
template void Scaleform::Render::Matrix3x4<float>::EncloseTransform(Scaleform::Render::Rect<float> *, Scaleform::Render::Rect<float> const &) const;
template Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF>>::Iterator Scaleform::Hash<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF>, Scaleform::HashSet<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF>>>::End();
template Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF>>::Iterator Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF>>::End();
template Scaleform::Render::Rect<float> & Scaleform::Render::Rect<float>::Expand(float, float);
template Scaleform::Render::Rect<float> & Scaleform::Render::Rect<float>::Expand(float, float, float, float);
template Scaleform::Render::Rect<float> & Scaleform::Render::Rect<float>::ExpandToPoint(Scaleform::Render::Point<float> const &);
template Scaleform::Render::Rect<float> & Scaleform::Render::Rect<float>::ExpandToPoint(float, float);
template void Scaleform::AllocatorBaseGH<327>::Free(void *);
template void Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>::Free();
template void Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>>::Free();
template unsigned __int64 Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>::GetCachedHash(unsigned __int64) const;
template unsigned __int64 Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>>::GetCachedHash(unsigned __int64) const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::GFx::DisplayObject *, Scaleform::AllocatorDH<Scaleform::GFx::DisplayObject *, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::GFx::MovieImpl::FontDesc, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::FontDesc, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::GFx::MovieImpl::IndirectTransPair, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::IndirectTransPair, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::GFx::MovieImpl::MDKillListEntry, Scaleform::AllocatorGH<Scaleform::GFx::MovieImpl::MDKillListEntry, 327>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, 327>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 2>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327>, Scaleform::ArrayDefaultPolicy>::GetCapacity() const;
template Scaleform::GFx::DrawingContext * Scaleform::List<Scaleform::GFx::DrawingContext, Scaleform::GFx::DrawingContext>::GetFirst();
template Scaleform::Render::DrawableImageContext * Scaleform::Ptr<Scaleform::Render::DrawableImageContext>::GetPtr() const;
template Scaleform::GFx::FileOpenerBase * Scaleform::Ptr<Scaleform::GFx::FileOpenerBase>::GetPtr() const;
template Scaleform::GFx::LoadStates * Scaleform::Ptr<Scaleform::GFx::LoadStates>::GetPtr() const;
template Scaleform::GFx::MovieDef * Scaleform::Ptr<Scaleform::GFx::MovieDef>::GetPtr() const;
template Scaleform::GFx::MovieDefBindStates * Scaleform::Ptr<Scaleform::GFx::MovieDefBindStates>::GetPtr() const;
template Scaleform::Render::ShapeDataFloat * Scaleform::Ptr<Scaleform::Render::ShapeDataFloat>::GetPtr() const;
template Scaleform::GFx::StateBagImpl * Scaleform::Ptr<Scaleform::GFx::StateBagImpl>::GetPtr() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::MovieImpl::FontDesc, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::FontDesc, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::MovieImpl::IndirectTransPair, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::IndirectTransPair, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::MovieImpl::LevelInfo, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::LevelInfo, 327>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::MovieImpl::MDKillListEntry, Scaleform::AllocatorGH<Scaleform::GFx::MovieImpl::MDKillListEntry, 327>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, 327>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::GFx::DisplayObject *, Scaleform::AllocatorDH<Scaleform::GFx::DisplayObject *, 2>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327>, Scaleform::ArrayDefaultPolicy>>::GetSize() const;
template float Scaleform::Render::Rect<float>::HCenter() const;
template Scaleform::Render::Rect<float> & Scaleform::Render::Rect<float>::HClamp(float, float);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::MovieImpl::LevelInfo, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::LevelInfo, 327>, Scaleform::ArrayDefaultPolicy>>::InsertAt(unsigned __int64, Scaleform::GFx::MovieImpl::LevelInfo const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327>, Scaleform::ArrayDefaultPolicy>>::InsertAt(unsigned __int64, Scaleform::Ptr<Scaleform::GFx::InteractiveObject> const &);
template Scaleform::Render::Rect<float> & Scaleform::Render::Rect<float>::Intersect(Scaleform::Render::Rect<float> const &);
template Scaleform::Render::Rect<float> & Scaleform::Render::Rect<float>::Intersect(float, float, float, float);
template bool Scaleform::Render::Rect<float>::Intersects(Scaleform::Render::Rect<float> const &) const;
template struct Emit<bool (Scaleform::GFx::InputEventsQueueEntry::MouseEntry::*)() const, &Scaleform::GFx::InputEventsQueueEntry::MouseEntry::IsAnyButtonPressed>;
template struct Emit<bool (Scaleform::GFx::InputEventsQueueEntry::MouseEntry::*)() const, &Scaleform::GFx::InputEventsQueueEntry::MouseEntry::IsButtonsStateChanged>;
template bool Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>::IsEmpty() const;
template bool Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>>::IsEmpty() const;
template bool Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>, Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>, Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::MovieImpl::StickyVarNode *, Scaleform::GFx::ASStringHashFunctor>::NodeHashF>>::ConstIterator::IsEnd() const;
template bool Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>::IsEndOfChain() const;
template struct Emit<bool (Scaleform::GFx::InputEventsQueueEntry::MouseEntry::*)() const, &Scaleform::GFx::InputEventsQueueEntry::MouseEntry::IsLeftButton>;
template struct Emit<bool (Scaleform::GFx::InputEventsQueueEntry::MouseEntry::*)() const, &Scaleform::GFx::InputEventsQueueEntry::MouseEntry::IsMouseWheel>;
template bool Scaleform::ConstructorMov<Scaleform::GFx::DisplayObject *>::IsMovable();
template bool Scaleform::ConstructorMov<Scaleform::GFx::MovieImpl::FontDesc>::IsMovable();
template bool Scaleform::ConstructorMov<Scaleform::GFx::MovieImpl::IndirectTransPair>::IsMovable();
template bool Scaleform::ConstructorMov<Scaleform::GFx::MovieImpl::MDKillListEntry>::IsMovable();
template bool Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>>::IsMovable();
template bool Scaleform::Render::Rect<float>::IsNormal() const;
template bool Scaleform::List<Scaleform::GFx::DrawingContext, Scaleform::GFx::DrawingContext>::IsNull(Scaleform::GFx::DrawingContext const *) const;
template bool Scaleform::Render::Rect<float>::IsNull() const;
template struct Emit<bool (Scaleform::Render::DrawableImageContext::*)() const, &Scaleform::Render::DrawableImageContext::IsShutdownComplete>;
template bool Scaleform::GFx::LogBase<Scaleform::GFx::StateBagImpl>::IsVerboseActionErrors() const;
template float Scaleform::Render::Point3<float>::Magnitude() const;
template void Scaleform::Render::Point3<float>::Normalize();
template void Scaleform::Render::Matrix4x4<float>::OrthoOffCenterLH(float, float, float, float, float, float);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::MovieImpl::FontDesc, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::FontDesc, 2>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::GFx::MovieImpl::FontDesc const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::MovieImpl::IndirectTransPair, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::IndirectTransPair, 2>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::GFx::MovieImpl::IndirectTransPair const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::MovieImpl::MDKillListEntry, Scaleform::AllocatorGH<Scaleform::GFx::MovieImpl::MDKillListEntry, 327>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::GFx::MovieImpl::MDKillListEntry const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, 327>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf> const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 2>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::Ptr<Scaleform::GFx::InteractiveObject> const &);
template void Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::GFx::DisplayObject *, Scaleform::AllocatorDH<Scaleform::GFx::DisplayObject *, 2>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::GFx::DisplayObject *const &);
template void Scaleform::ArrayData<Scaleform::GFx::MovieImpl::FontDesc, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::FontDesc, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::GFx::MovieImpl::FontDesc const &);
template void Scaleform::ArrayData<Scaleform::GFx::MovieImpl::IndirectTransPair, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::IndirectTransPair, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::GFx::MovieImpl::IndirectTransPair const &);
template void Scaleform::ArrayData<Scaleform::GFx::MovieImpl::MDKillListEntry, Scaleform::AllocatorGH<Scaleform::GFx::MovieImpl::MDKillListEntry, 327>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::GFx::MovieImpl::MDKillListEntry const &);
template void Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, 327>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf> const &);
template void Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::Ptr<Scaleform::GFx::InteractiveObject> const &);
template void Scaleform::ArrayDataDH<Scaleform::GFx::DisplayObject *, Scaleform::AllocatorDH<Scaleform::GFx::DisplayObject *, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::GFx::DisplayObject *const &);
template void Scaleform::List<Scaleform::GFx::DrawingContext, Scaleform::GFx::DrawingContext>::PushBack(Scaleform::GFx::DrawingContext *);
template void * Scaleform::AllocatorBaseGH<327>::Realloc(void *, unsigned __int64, char const *, unsigned int);
template struct Emit<void (Scaleform::Render::TreeNodeArray::ArrayData::*)(), &Scaleform::Render::TreeNodeArray::ArrayData::Release>;
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::MovieImpl::FontDesc, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::FontDesc, 2>, Scaleform::ArrayDefaultPolicy>>::RemoveAt(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::MovieImpl::IndirectTransPair, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::IndirectTransPair, 2>, Scaleform::ArrayDefaultPolicy>>::RemoveAt(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::MovieImpl::LevelInfo, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::LevelInfo, 327>, Scaleform::ArrayDefaultPolicy>>::RemoveAt(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::MovieImpl::MDKillListEntry, Scaleform::AllocatorGH<Scaleform::GFx::MovieImpl::MDKillListEntry, 327>, Scaleform::ArrayDefaultPolicy>>::RemoveAt(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, 327>, Scaleform::ArrayDefaultPolicy>>::RemoveAt(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327>, Scaleform::ArrayDefaultPolicy>>::RemoveAt(unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::DisplayObject *, Scaleform::AllocatorDH<Scaleform::GFx::DisplayObject *, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::MovieImpl::FontDesc, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::FontDesc, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::MovieImpl::IndirectTransPair, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::IndirectTransPair, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::MovieImpl::MDKillListEntry, Scaleform::AllocatorGH<Scaleform::GFx::MovieImpl::MDKillListEntry, 327>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, 327>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327>, Scaleform::ArrayDefaultPolicy>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::GFx::DisplayObject *, Scaleform::AllocatorDH<Scaleform::GFx::DisplayObject *, 2>, Scaleform::ArrayDefaultPolicy>>::Resize(unsigned __int64);
template void Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327>, Scaleform::ArrayDefaultPolicy>>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::GFx::MovieImpl::FontDesc, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::FontDesc, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::GFx::MovieImpl::IndirectTransPair, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::IndirectTransPair, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::GFx::MovieImpl::MDKillListEntry, Scaleform::AllocatorGH<Scaleform::GFx::MovieImpl::MDKillListEntry, 327>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, 327>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayDataDH<Scaleform::GFx::DisplayObject *, Scaleform::AllocatorDH<Scaleform::GFx::DisplayObject *, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::DisplayObject *, Scaleform::AllocatorDH<Scaleform::GFx::DisplayObject *, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::MovieImpl::FontDesc, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::FontDesc, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::MovieImpl::IndirectTransPair, Scaleform::AllocatorLH<Scaleform::GFx::MovieImpl::IndirectTransPair, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::GFx::MovieImpl::MDKillListEntry, Scaleform::AllocatorGH<Scaleform::GFx::MovieImpl::MDKillListEntry, 327>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ASIntervalTimerIntf>, 327>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 2>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const *, unsigned __int64);
template unsigned __int64 Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>::SDBM_Hash(void const *, unsigned __int64, unsigned __int64);
template void Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>::SetCachedHash(unsigned __int64);
template void Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>>::SetCachedHash(unsigned __int64);
template void Scaleform::Render::Rect<float>::SetHeight(float);
template void Scaleform::Render::Matrix2x4<float>::SetMatrix(float, float, float, float, float, float, float, float);
template void Scaleform::Render::Point3<float>::SetPoint(float, float, float);
template void Scaleform::Render::Rect<float>::SetRect(Scaleform::Render::Point<float> const &, Scaleform::Render::Point<float> const &);
template void Scaleform::Render::Rect<float>::SetWidth(float);
template Scaleform::Render::Point<float> Scaleform::Render::Rect<float>::TopLeft() const;
template Scaleform::Render::Point<float> Scaleform::Render::Rect<float>::TopRight() const;
template Scaleform::Render::Point<float> Scaleform::Render::Matrix3x4<float>::Transform(Scaleform::Render::Point<float> const &) const;
template void Scaleform::Render::Matrix3x4<float>::Transform(Scaleform::Render::Point<float> *, Scaleform::Render::Point<float> const &) const;
template Scaleform::Render::Matrix2x4<float> Scaleform::Render::Matrix2x4<float>::Translation(float, float);
template float const & Scaleform::Render::Matrix3x4<float>::Tx() const;
template float const & Scaleform::Render::Matrix3x4<float>::Ty() const;
template float Scaleform::Render::Rect<float>::VCenter() const;
template Scaleform::Render::Rect<float> & Scaleform::Render::Rect<float>::VClamp(float, float);
template void Scaleform::Render::Matrix3x4<float>::View(Scaleform::Render::Point3<float> const &, Scaleform::Render::Point3<float> const &, Scaleform::Render::Point3<float> const &);
template void Scaleform::Render::Matrix3x4<float>::ViewLH(Scaleform::Render::Point3<float> const &, Scaleform::Render::Point3<float> const &, Scaleform::Render::Point3<float> const &);
template void Scaleform::Render::Matrix3x4<float>::ViewRH(Scaleform::Render::Point3<float> const &, Scaleform::Render::Point3<float> const &, Scaleform::Render::Point3<float> const &);
template void Scaleform::HashSetBase<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::GFx::StateBagImpl::StatePtrHashOp, Scaleform::AllocatorGH<Scaleform::GFx::StateBagImpl::StatePtr, 2>, Scaleform::HashsetCachedEntry<Scaleform::GFx::StateBagImpl::StatePtr, Scaleform::GFx::StateBagImpl::StatePtrHashOp>>::setRawCapacity(void *, unsigned __int64);
template void Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::Render::Font>, 2>, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::Font>, Scaleform::FixedSizeHash<Scaleform::Ptr<Scaleform::Render::Font>>>>::setRawCapacity(void *, unsigned __int64);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) Scaleform::GFx::InteractiveObject::FillTabableParams(); }
void EmitCall2(void *p) { ::new (p) Scaleform::GFx::MovieImpl::IndirectTransPair(); }
void EmitCall3(void *p) { ::new (p) Scaleform::Render::TreeContainer::NodeData(); }
void EmitCall4(void *p) { ::new (p) Scaleform::Render::TreeRoot::NodeData(); }
void EmitCall5(void *p, Scaleform::GFx::ASStringManager * a0) { ::new (p) Scaleform::GFx::MovieImpl::ReturnValueHolder(a0); }
void EmitCall6(void *p, const Scaleform::GFx::StateBagImpl::StatePtr & a0) { ::new (p) Scaleform::GFx::StateBagImpl::StatePtr(a0); }
void EmitCall7(void *p, Scaleform::GFx::State * a0) { ::new (p) Scaleform::GFx::StateBagImpl::StatePtr(a0); }
void EmitCall8(void *p) { ::new (p) Scaleform::GFx::DisplayObjectBase::TopMostDescr(); }
void EmitCall9(Scaleform::GFx::MovieImpl::ReturnValueHolder *p) { p->Scaleform::GFx::MovieImpl::ReturnValueHolder::~ReturnValueHolder(); }
#pragma inline_depth()
