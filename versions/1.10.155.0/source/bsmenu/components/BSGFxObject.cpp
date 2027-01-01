#include "bsmenu/components/bsgfxobject.h"
#include "bssystem/bsfixedstring.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/gfx/gfx_playerimpl.h"
#include "scaleform/kernel/sf_memory.h"

BSGFxObject::BSGFxObjectInit::BSGFxObjectInit(const char *apActionScriptClass, Scaleform::GFx::Value *apConstructorParamsA,
                                              unsigned int aConstructorParamsCount) : ActionScriptClass(apActionScriptClass),
                                              pConstructorParamsA(apConstructorParamsA), ConstructorParamsCount(aConstructorParamsCount) {}

BSGFxObject::BSGFxObject() {}

namespace {

Scaleform::GFx::Value ConstructActionScriptObject(Scaleform::GFx::Movie &arParentMovie, const BSGFxObject::BSGFxObjectInit &arObjectInit) {
    Scaleform::GFx::Value kValue;
    arParentMovie.CreateObject(&kValue, arObjectInit.ActionScriptClass.QString(), arObjectInit.pConstructorParamsA,
        arObjectInit.ConstructorParamsCount);
    return kValue;
}

}  // namespace

Scaleform::GFx::Value BSGFxObject::GetMember(const char *apMemberName) const {
    Scaleform::GFx::Value gfxMember;
    GetMember(apMemberName, &gfxMember);
    return gfxMember;
}

Scaleform::GFx::Value BSGFxObject::GetMemberObjectByPath(const char *apMemberName) const {
    return AcquireFlashObjectByMemberName(*this, apMemberName);
}

const char *BSGFxObject::GetMemberString(const char *apMemberName) const {
    Scaleform::GFx::Value kValue;
    GetMember(apMemberName, &kValue);
    return kValue.GetString();
}

bool BSGFxObject::GetMemberBool(const char *apMemberName) const { return GetMember(apMemberName).GetBool(); }

int BSGFxObject::GetMemberInt(const char *apMemberName) const {
    Scaleform::GFx::Value gfxMember = GetMember(apMemberName);
    if (gfxMember.IsUInt())
        return gfxMember.GetUInt();
    else if (gfxMember.IsNumber())
        return static_cast<int>(gfxMember.GetNumber());
    return gfxMember.GetInt();
}

unsigned int BSGFxObject::GetMemberUInt(const char *apMemberName) const {
    Scaleform::GFx::Value gfxMember = GetMember(apMemberName);
    if (gfxMember.IsInt())
        return gfxMember.GetInt();
    else if (gfxMember.IsNumber())
        return static_cast<unsigned int>(gfxMember.GetNumber());
    return gfxMember.GetUInt();
}

float BSGFxObject::GetMemberFloat(const char *apMemberName) const {
    Scaleform::GFx::Value gfxMember;
    GetMember(apMemberName, &gfxMember);
    float fValue;
    if (gfxMember.IsInt()) {
        fValue = gfxMember.GetInt();
    } else if (gfxMember.IsUInt())
        fValue = static_cast<unsigned int>(gfxMember.GetInt());
    else
        fValue = gfxMember.GetNumber();
    return fValue;
}

void BSGFxObject::SetMemberBool(const char *apMemberName, bool aValue) {
    SetMember(apMemberName, Scaleform::GFx::Value(aValue));
}

void BSGFxObject::SetMemberFloat(const char *apMemberName, float aValue) {
    SetMember(apMemberName, Scaleform::GFx::Value(static_cast<double>(aValue)));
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
