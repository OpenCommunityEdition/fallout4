#include "bsmenu/components/bsgfxobject.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/gfx/gfx_playerimpl.h"
#include "scaleform/kernel/sf_memory.h"

BSGFxObject::BSGFxObjectInit::BSGFxObjectInit(const char *apActionScriptClass, Scaleform::GFx::Value *apConstructorParamsA,
                                              unsigned int aConstructorParamsCount) : ActionScriptClass(apActionScriptClass),
                                              pConstructorParamsA(apConstructorParamsA), ConstructorParamsCount(aConstructorParamsCount) {}

BSGFxObject::BSGFxObject() {}

Scaleform::GFx::Value BSGFxObject::GetMemberObjectByPath(const char *apMemberName) const {
    return AcquireFlashObjectByMemberName(*this, apMemberName);
}

Scaleform::GFx::Movie &BSGFxObject::GetParentMovie() {
    return *pObjectInterface->GetMovieImpl();
}

bool BSGFxObject::Invoke(const char *name, Scaleform::GFx::Value *presult, const Scaleform::GFx::Value *pargs, unsigned int nargs) {
    return pObjectInterface->Invoke(const_cast<char *>(mValue.pString), presult, name, pargs, nargs, (Type & VTC_TypeMask) == 10);
}

bool BSGFxObject::Invoke(const char *name, Scaleform::GFx::Value *presult) {
    return pObjectInterface->Invoke(const_cast<char *>(mValue.pString), presult, name, 0, 0, (Type & VTC_TypeMask) == 10);
}

bool BSGFxObject::HasMember(const char *name) const {
    return pObjectInterface->HasMember(const_cast<char *>(mValue.pString), name, (Type & VTC_TypeMask) == 10);
}

bool BSGFxObject::GetMember(const char *name, Scaleform::GFx::Value *pval) const {
    return pObjectInterface->GetMember(const_cast<char *>(mValue.pString), name, pval, (Type & VTC_TypeMask) == 10);
}

bool BSGFxObject::SetMember(const char *name, const Scaleform::GFx::Value &val) {
    return pObjectInterface->SetMember(const_cast<char *>(mValue.pString), name, val, (Type & VTC_TypeMask) == 10);
}

bool BSGFxObject::SetMember(const char *name, const BSGFxObject &val) {
    return pObjectInterface->SetMember(const_cast<char *>(mValue.pString), name, val, (Type & VTC_TypeMask) == 10);
}

void BSGFxObject::SetElement(unsigned int idx, const Scaleform::GFx::Value &val) {
    pObjectInterface->SetElement(const_cast<char *>(mValue.pString), idx, val);
}
