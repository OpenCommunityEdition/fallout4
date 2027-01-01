// The inline functions and templates of headers that the original's compiler wrote out for GameMenuBase.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) HUDModeType;
class __declspec(dllexport) IMenu;

#include <memory>
#include "bscore/bstarray.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsingleton.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsmenu/imenu.h"
#include "game/interface/components/buttonhintbar.h"
#include "game/interface/flatscreenmodel.h"
#include "game/interface/hud/hudmodes.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_refcount.h"

template std::default_delete<ButtonHintBar> && std::forward<std::default_delete<ButtonHintBar>>(std::default_delete<ButtonHintBar> &);
template void BSGFxObject::make_unique_ptr<ButtonHintBar, BSGFxShaderFXTarget, char const *>(std::unique_ptr<ButtonHintBar, std::default_delete<ButtonHintBar>> &, BSGFxShaderFXTarget &, char const *&);
template BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSGFxShaderFXTarget *>::BSTArrayConstIterator(BSGFxShaderFXTarget *const *);
template BSTOptional<HUDModeType>::BSTOptional<HUDModeType>();
template std::_Unique_ptr_base<ButtonHintBar, std::default_delete<ButtonHintBar>, 1>::_Unique_ptr_base(ButtonHintBar *);
template std::default_delete<ButtonHintBar>::default_delete<ButtonHintBar>();
template std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>::unique_ptr(std::nullptr_t);
template std::unique_ptr<ButtonHintBar, std::default_delete<ButtonHintBar>>::unique_ptr(std::nullptr_t);
template std::unique_ptr<ButtonHintBar, std::default_delete<ButtonHintBar>>::unique_ptr(ButtonHintBar *);
template BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::~BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSGFxShaderFXTarget *>::~BSTArrayConstIterator<BSGFxShaderFXTarget *>();
template BSTOptional<HUDModeType>::~BSTOptional<HUDModeType>();
template std::unique_ptr<ButtonHintBar, std::default_delete<ButtonHintBar>>::~unique_ptr<ButtonHintBar, std::default_delete<ButtonHintBar>>();
template std::unique_ptr<ButtonHintBar, std::default_delete<ButtonHintBar>> & std::unique_ptr<ButtonHintBar, std::default_delete<ButtonHintBar>>::operator=(std::unique_ptr<ButtonHintBar, std::default_delete<ButtonHintBar>> &&);
template bool BSTArrayConstIterator<BSGFxShaderFXTarget *>::operator!=(BSTArrayConstIterator<BSGFxShaderFXTarget *> const &) const;
template Scaleform::Ptr<Scaleform::GFx::Movie>::operator Scaleform::GFx::Movie *() const;
template BSGFxShaderFXTarget *const & BSTArrayConstIterator<BSGFxShaderFXTarget *>::operator*() const;
template BSTArrayConstIterator<BSGFxShaderFXTarget *> & BSTArrayConstIterator<BSGFxShaderFXTarget *>::operator++();
template void std::default_delete<ButtonHintBar>::operator()(ButtonHintBar *) const;
template void BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTOptional<HUDModeType>::ClearValue();
template void BSTOptional<HUDModeType>::Create(HUDModeType const &);
template void BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTOptional<HUDModeType>::DestructValue();
template void BSTOptional<HUDModeType>::OnCreated();
template void BSTOptional<HUDModeType>::OnDestructed();
template void * BSTOptional<HUDModeType>::QBuffer();
template bool BSTOptional<HUDModeType>::QHasValue() const;
template FlatScreenModel & BSTSingletonSDM<FlatScreenModel, BSTSingletonSDMOpStaticBuffer>::QInstance();
template FlatScreenModel & BSTSingletonSDMBase<BSTSDMTraits<FlatScreenModel, BSTSingletonSDMOpStaticBuffer<FlatScreenModel>>>::QInstance();
template HUDModeType & BSTOptional<HUDModeType>::QValue();
template void BSTOptional<HUDModeType>::SetValue(HUDModeType const &);
template void std::unique_ptr<ButtonHintBar, std::default_delete<ButtonHintBar>>::_Delete();
template BSTArrayConstIterator<BSGFxShaderFXTarget *> BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSGFxShaderFXTarget *> BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator>::end() const;
template ButtonHintBar * std::unique_ptr<ButtonHintBar, std::default_delete<ButtonHintBar>>::get() const;
template std::default_delete<ButtonHintBar> & std::_Unique_ptr_base<ButtonHintBar, std::default_delete<ButtonHintBar>, 1>::get_deleter();
template ButtonHintBar * std::unique_ptr<ButtonHintBar, std::default_delete<ButtonHintBar>>::release();
template void std::unique_ptr<ButtonHintBar, std::default_delete<ButtonHintBar>>::reset(ButtonHintBar *);
