// The inline functions and templates of headers that the original's compiler wrote out for HUDCompassMarker.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { class __declspec(dllexport) Value; } }
class __declspec(dllexport) HUDCompassDirectionMarker;
class __declspec(dllexport) HUDCompassMarker;
class __declspec(dllexport) HUDMarkerData;

#include <memory>
#include <xmemory0>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsstring.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmenu/components/bsgfxdisplayobject.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/interface/hud/hudcompassmarker.h"
#include "game/interface/hud/hudmarkerdata.h"
#include "game/interface/uiutils.h"
#include "scaleform/gfx/gfx_player.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#endif

template BSGFxDisplayObject * std::addressof<BSGFxDisplayObject>(BSGFxDisplayObject &);
template std::default_delete<BSGFxDisplayObject> && std::forward<std::default_delete<BSGFxDisplayObject>>(std::default_delete<BSGFxDisplayObject> &);
template BSStaticStringT<32>::BSStaticStringT();
template BSStringT<char, 32, ::FixedLengthMemoryManagementPol>::BSStringT();
template FixedLengthMemoryManagementPol<char, 32>::FixedLengthMemoryManagementPol();
template std::_Unique_ptr_base<BSGFxDisplayObject, std::default_delete<BSGFxDisplayObject>, 1>::_Unique_ptr_base(BSGFxDisplayObject *);
template std::default_delete<BSGFxDisplayObject>::default_delete();
template std::unique_ptr<BSGFxDisplayObject, std::default_delete<BSGFxDisplayObject>>::unique_ptr(std::nullptr_t);
template std::unique_ptr<BSGFxDisplayObject, std::default_delete<BSGFxDisplayObject>>::unique_ptr(BSGFxDisplayObject *);
template std::unique_ptr<BSGFxDisplayObject, std::default_delete<BSGFxDisplayObject>>::unique_ptr();
template BSStringT<char, 32, ::FixedLengthMemoryManagementPol>::~BSStringT();
template FixedLengthMemoryManagementPol<char, 32>::~FixedLengthMemoryManagementPol();
template std::unique_ptr<BSGFxDisplayObject, std::default_delete<BSGFxDisplayObject>>::~unique_ptr();
template std::unique_ptr<BSGFxDisplayObject, std::default_delete<BSGFxDisplayObject>> & std::unique_ptr<BSGFxDisplayObject, std::default_delete<BSGFxDisplayObject>>::operator=(std::unique_ptr<BSGFxDisplayObject, std::default_delete<BSGFxDisplayObject>> &&);
template BSGFxDisplayObject * std::unique_ptr<BSGFxDisplayObject, std::default_delete<BSGFxDisplayObject>>::operator->() const;
template BSGFxDisplayObject & std::unique_ptr<BSGFxDisplayObject, std::default_delete<BSGFxDisplayObject>>::operator*() const;
template void std::default_delete<BSGFxDisplayObject>::operator()(BSGFxDisplayObject *) const;
template unsigned __int64 FixedLengthMemoryManagementPol<char, 32>::Allocate(unsigned __int64, char *&);
template void BSStringT<char, 32, ::FixedLengthMemoryManagementPol>::CopyFrom(unsigned __int64, char const *, unsigned __int64);
template void FixedLengthMemoryManagementPol<char, 32>::Deallocate(char *&);
template void BSStringT<char, 32, ::FixedLengthMemoryManagementPol>::Init();
template unsigned __int64 BSStringT<char, 32, ::FixedLengthMemoryManagementPol>::QMaxLength() const;
template char const * BSStringT<char, 32, ::FixedLengthMemoryManagementPol>::QString() const;
template int BSStringT<char, 32, ::FixedLengthMemoryManagementPol>::SPrintF(char const *, ...);
template bool BSStringT<char, 32, ::FixedLengthMemoryManagementPol>::Set(char const *, unsigned __int64);
template void BSStringT<char, 32, ::FixedLengthMemoryManagementPol>::SetLength(unsigned __int64);
template void BSStringT<char, 32, ::FixedLengthMemoryManagementPol>::SetMaxLength(unsigned __int64);
template int BSStringT<char, 32, ::FixedLengthMemoryManagementPol>::VSPrintF(char const *, char *);
template void std::unique_ptr<BSGFxDisplayObject, std::default_delete<BSGFxDisplayObject>>::_Delete();
template std::default_delete<BSGFxDisplayObject> & std::_Unique_ptr_base<BSGFxDisplayObject, std::default_delete<BSGFxDisplayObject>, 1>::get_deleter();
template BSGFxDisplayObject * std::pointer_traits<BSGFxDisplayObject *>::pointer_to(BSGFxDisplayObject &);
template BSGFxDisplayObject * std::unique_ptr<BSGFxDisplayObject, std::default_delete<BSGFxDisplayObject>>::release();
template void std::unique_ptr<BSGFxDisplayObject, std::default_delete<BSGFxDisplayObject>>::reset(BSGFxDisplayObject *);

#ifdef BETAVERSION
template BSGFxDisplayObject & mustDerefHelper::mustDerefT<std::unique_ptr<BSGFxDisplayObject, std::default_delete<BSGFxDisplayObject>>>(std::unique_ptr<BSGFxDisplayObject, std::default_delete<BSGFxDisplayObject>> const &, char const *);
template BSGFxDisplayObject & mustDerefHelper::mustDerefT<BSGFxDisplayObject>(BSGFxDisplayObject *, char const *);
template BSGFxDisplayObject * std::unique_ptr<BSGFxDisplayObject, std::default_delete<BSGFxDisplayObject>>::get() const;
#endif
