// The inline functions and templates of headers that the original's compiler wrote out for HUDMeterBase.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <memory>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstoptional.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"

template std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> BSGFxObject::AcquireOptionalMember<BSGFxShaderFXTarget>(char const *);
template std::default_delete<BSGFxShaderFXTarget> && std::forward<std::default_delete<BSGFxShaderFXTarget>>(std::default_delete<BSGFxShaderFXTarget> &);
template BSTOptional<BSFixedStringCS>::BSTOptional();
template std::_Unique_ptr_base<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>, 1>::_Unique_ptr_base(BSGFxShaderFXTarget *, std::default_delete<BSGFxShaderFXTarget>);
template std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>::unique_ptr(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &&);
template std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>::unique_ptr();
template std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> & std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>::operator=(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &&);
template void BSTOptional<BSFixedStringCS>::Create(BSFixedStringCS const &);
template bool BSTOptional<BSFixedStringCS>::IsEqualValue(BSFixedStringCS const &) const;
template void BSTOptional<BSFixedStringCS>::OnCreated();
template void const * BSTOptional<BSFixedStringCS>::QBuffer() const;
template BSFixedStringCS const & BSTOptional<BSFixedStringCS>::QValue() const;
template void BSTOptional<BSFixedStringCS>::SetValue(BSFixedStringCS const &);
template bool BSTOptional<BSFixedStringCS>::SetValueIfDifferent(BSFixedStringCS const &);
template BSGFxShaderFXTarget * std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>::get() const;
template BSGFxShaderFXTarget * std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>::release();
template void std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>::reset(BSGFxShaderFXTarget *);
