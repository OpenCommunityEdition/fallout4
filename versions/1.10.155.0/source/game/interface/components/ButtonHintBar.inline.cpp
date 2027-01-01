// The inline functions and templates of headers that the original's compiler wrote out for ButtonHintBar.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { class __declspec(dllexport) Value; } }
class __declspec(dllexport) BSGFxObject;
class __declspec(dllexport) ButtonHintBar;

#include <memory>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmenu/components/bsgfxfunctionhandler.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/components/buttonhintbar.h"
#include "scaleform/gfx/gfx_player.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#endif

template unsigned int BSTArray<std::unique_ptr<BSGFxFunctionBase, std::default_delete<BSGFxFunctionBase>>, BSTArrayHeapAllocator>::Add<BSTFunction<ButtonHintBar> *>(BSTFunction<ButtonHintBar> *);
template void UsesBSGFXFunctionHandler::AddFunction<ButtonHintBar>(ButtonHintBar &, void (ButtonHintBar::*)(Scaleform::GFx::FunctionHandler::Params const &), BSFixedStringCS const &);
template void BSTArray<std::unique_ptr<BSGFxFunctionBase, std::default_delete<BSGFxFunctionBase>>, BSTArrayHeapAllocator>::ConstructItems<BSTFunction<ButtonHintBar> *>(unsigned int, unsigned int, BSTFunction<ButtonHintBar> *);
template BSTFunction<ButtonHintBar>::BSTFunction(ButtonHintBar &, void (ButtonHintBar::*)(Scaleform::GFx::FunctionHandler::Params const &), BSFixedStringCS const &, Scaleform::GFx::Value const &);
template std::_Unique_ptr_base<BSGFxFunctionBase, std::default_delete<BSGFxFunctionBase>, 1>::_Unique_ptr_base(BSGFxFunctionBase *);
template std::default_delete<BSGFxFunctionBase>::default_delete();
template std::unique_ptr<BSGFxFunctionBase, std::default_delete<BSGFxFunctionBase>>::unique_ptr(BSGFxFunctionBase *);
template BSTFunction<ButtonHintBar>::~BSTFunction();
template unsigned int BSTArray<std::unique_ptr<BSGFxFunctionBase, std::default_delete<BSGFxFunctionBase>>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTFunction<ButtonHintBar>::CallFlashFunction(Scaleform::GFx::FunctionHandler::Params const &);

#ifdef BETAVERSION
template ButtonHintBar & mustDerefHelper::mustDerefT<ButtonHintBar>(ButtonHintBar *, char const *);
#endif
