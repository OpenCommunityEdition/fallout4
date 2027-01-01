// The inline functions and templates of headers that the original's compiler wrote out for ContainerMenuBase.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) Inventory3DManager;
class __declspec(dllexport) InventoryUserUIInterface;
namespace Scaleform { namespace GFx { class __declspec(dllexport) Value; } }
class __declspec(dllexport) IMenu;
class __declspec(dllexport) InputEvent;

#include <memory>
#include <xmemory0>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bsdevices/bsinputevent.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsmenu/imenu.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/aiprocess.h"
#include "game/interface/inventory3dmanager.h"
#include "game/interface/inventoryuseruiinterface.h"
#include "game/interface/menus/containermenubase.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template unsigned int BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::Add<ContainerMenuBase::FXQuantityMenu *>(ContainerMenuBase::FXQuantityMenu *);
template void InventoryUserUIInterface::AddEntries<ContainerMenuBase::IValidFunc, ContainerMenuBase::ItemSorter>(ContainerMenuBase::IValidFunc const &, ContainerMenuBase::ItemSorter const &);
template int BSCompare<float>(float, float);
template void BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::ConstructItems<ContainerMenuBase::FXQuantityMenu *>(unsigned int, unsigned int, ContainerMenuBase::FXQuantityMenu *);
template void InventoryUserUIInterface::UpdateInventory_Full<ContainerMenuBase::IValidFunc, ContainerMenuBase::ItemSorter>(ContainerMenuBase::IValidFunc const &, ContainerMenuBase::ItemSorter const &);
template ContainerMenuBase::FXQuantityMenu * std::addressof<ContainerMenuBase::FXQuantityMenu>(ContainerMenuBase::FXQuantityMenu &);
template std::default_delete<ContainerMenuBase::FXQuantityMenu> && std::forward<std::default_delete<ContainerMenuBase::FXQuantityMenu>>(std::default_delete<ContainerMenuBase::FXQuantityMenu> &);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, BSGFxShaderFXTarget, char const[20]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, BSGFxShaderFXTarget &, char const (&)[20]);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, BSGFxShaderFXTarget, char const[25]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, BSGFxShaderFXTarget &, char const (&)[25]);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, BSGFxShaderFXTarget, char const[27]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, BSGFxShaderFXTarget &, char const (&)[27]);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, BSGFxShaderFXTarget, char const[30]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, BSGFxShaderFXTarget &, char const (&)[30]);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, BSGFxShaderFXTarget, char const[54]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, BSGFxShaderFXTarget &, char const (&)[54]);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, BSGFxShaderFXTarget, char const[60]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, BSGFxShaderFXTarget &, char const (&)[60]);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Movie, char const[22]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Movie &, char const (&)[22]);
template void BSGFxObject::make_unique_ptr<ContainerMenuBase::FXQuantityMenu, BSGFxShaderFXTarget, char const[24]>(std::unique_ptr<ContainerMenuBase::FXQuantityMenu, std::default_delete<ContainerMenuBase::FXQuantityMenu>> &, BSGFxShaderFXTarget &, char const (&)[24]);
template BSTArray<TESBoundObject const *, BSTArrayHeapAllocator>::BSTArray();
template std::_Unique_ptr_base<ContainerMenuBase::FXQuantityMenu, std::default_delete<ContainerMenuBase::FXQuantityMenu>, 1>::_Unique_ptr_base(ContainerMenuBase::FXQuantityMenu *);
template std::default_delete<ContainerMenuBase::FXQuantityMenu>::default_delete();
template std::unique_ptr<ContainerMenuBase::FXQuantityMenu, std::default_delete<ContainerMenuBase::FXQuantityMenu>>::unique_ptr(ContainerMenuBase::FXQuantityMenu *);
template std::unique_ptr<ContainerMenuBase::FXQuantityMenu, std::default_delete<ContainerMenuBase::FXQuantityMenu>>::unique_ptr();
template BSTArray<TESBoundObject const *, BSTArrayHeapAllocator>::~BSTArray();
template BSTEventSink<InvInterfaceStateChangeEvent>::~BSTEventSink();
template std::unique_ptr<ContainerMenuBase::FXQuantityMenu, std::default_delete<ContainerMenuBase::FXQuantityMenu>>::~unique_ptr();
template std::unique_ptr<ContainerMenuBase::FXQuantityMenu, std::default_delete<ContainerMenuBase::FXQuantityMenu>> & std::unique_ptr<ContainerMenuBase::FXQuantityMenu, std::default_delete<ContainerMenuBase::FXQuantityMenu>>::operator=(std::unique_ptr<ContainerMenuBase::FXQuantityMenu, std::default_delete<ContainerMenuBase::FXQuantityMenu>> &&);
template ContainerMenuBase::FXQuantityMenu * std::unique_ptr<ContainerMenuBase::FXQuantityMenu, std::default_delete<ContainerMenuBase::FXQuantityMenu>>::operator->() const;
template ContainerMenuBase::FXQuantityMenu & std::unique_ptr<ContainerMenuBase::FXQuantityMenu, std::default_delete<ContainerMenuBase::FXQuantityMenu>>::operator*() const;
template void std::default_delete<ContainerMenuBase::FXQuantityMenu>::operator()(ContainerMenuBase::FXQuantityMenu *) const;
template void BSTArray<TESBoundObject const *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<TESBoundObject const *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTEventSource<InvInterfaceStateChangeEvent>::RegisterSink(BSTEventSink<InvInterfaceStateChangeEvent> *);
template void BSTEventSource<InvInterfaceStateChangeEvent>::UnregisterSink(BSTEventSink<InvInterfaceStateChangeEvent> *);
template void std::unique_ptr<ContainerMenuBase::FXQuantityMenu, std::default_delete<ContainerMenuBase::FXQuantityMenu>>::_Delete();
template ContainerMenuBase::FXQuantityMenu * std::unique_ptr<ContainerMenuBase::FXQuantityMenu, std::default_delete<ContainerMenuBase::FXQuantityMenu>>::get() const;
template std::default_delete<ContainerMenuBase::FXQuantityMenu> & std::_Unique_ptr_base<ContainerMenuBase::FXQuantityMenu, std::default_delete<ContainerMenuBase::FXQuantityMenu>, 1>::get_deleter();
template ContainerMenuBase::FXQuantityMenu * std::pointer_traits<ContainerMenuBase::FXQuantityMenu *>::pointer_to(ContainerMenuBase::FXQuantityMenu &);
template ContainerMenuBase::FXQuantityMenu * std::unique_ptr<ContainerMenuBase::FXQuantityMenu, std::default_delete<ContainerMenuBase::FXQuantityMenu>>::release();
template void std::unique_ptr<ContainerMenuBase::FXQuantityMenu, std::default_delete<ContainerMenuBase::FXQuantityMenu>>::reset(ContainerMenuBase::FXQuantityMenu *);

#ifdef BETAVERSION
template void InventoryUserUIInterface::UpdateInventory_Partial<ContainerMenuBase::IValidFunc, ContainerMenuBase::ItemSorter>(BSTArray<TESBoundObject const *, BSTArrayHeapAllocator> const &, ContainerMenuBase::IValidFunc const &, ContainerMenuBase::ItemSorter const &);
#endif
