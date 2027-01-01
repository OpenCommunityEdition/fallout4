// The inline functions and templates of headers that the original's compiler wrote out for DebrisRenderer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsdevices/xprefsettings.h"
#include "bsmain/setting.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/nvflex/debrisnode.h"

template NiPointer<NVFlex::DebrisNode>::NiPointer(NiPointer<NVFlex::DebrisNode> const &);
template NiPointer<NVFlex::DebrisNode>::NiPointer<NVFlex::DebrisNode>();
template SettingT<INIPrefSettingCollection>::SettingT(char const *, bool);
template NiPointer<NVFlex::DebrisNode>::~NiPointer<NVFlex::DebrisNode>();
template NiPointer<NVFlex::DebrisNode> & NiPointer<NVFlex::DebrisNode>::operator=(NiPointer<NVFlex::DebrisNode> const &);
template NiPointer<NVFlex::DebrisNode> & NiPointer<NVFlex::DebrisNode>::operator=(NVFlex::DebrisNode *);
template bool SettingT<INIPrefSettingCollection>::operator!() const;
template NVFlex::DebrisNode * NiPointer<NVFlex::DebrisNode>::operator->() const;
template NVFlex::DebrisNode * NiPointer<NVFlex::DebrisNode>::Acquire(NVFlex::DebrisNode *);
template void NiPointer<NVFlex::DebrisNode>::Release(NVFlex::DebrisNode *);
