#include <windows.h>
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/bsshadertextureset.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

namespace BSTextureDB { BSResource::ErrorCode WaitFor(const BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>, BSResource::EntryDB<DBTraits> > &, bool); }
extern __declspec(thread) bool bAllowDegrade;

void BSShaderTextureSet::SetAllowDegradeOverride(bool aAllowDegrade) {
    bAllowDegrade = aAllowDegrade;
}

void BSTextureSet::LoadBinary(NiStream &kStream) {
    NiObject::LoadBinary(kStream);
}

void BSTextureSet::LinkObject(NiStream &kStream) {
    NiObject::LinkObject(kStream);
}

bool BSTextureSet::RegisterStreamables(NiStream &kStream) {
    return NiObject::RegisterStreamables(kStream);
}

void BSTextureSet::SaveBinary(NiStream &kStream) {
    NiObject::SaveBinary(kStream);
}

bool BSTextureSet::IsEqual(NiObject *pkObject) {
    return NiObject::IsEqual(pkObject);
}

void BSTextureSet::GetTexture(const BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,
                              BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
                              BSResource::EntryDB<BSTextureDB::DBTraits> > &arPrefetchedHandle, BSShaderProperty::TextureTypeEnum aiType,
                              NiPointer<NiTexture> &aspTexture, bool abSRGB) const {
    if (arPrefetchedHandle && BSTextureDB::WaitFor(arPrefetchedHandle, true) == BSResource::EC_NONE)
        aspTexture = arPrefetchedHandle->QData();
    else
        GetTexture(aiType, aspTexture, abSRGB);
}

bool BSTextureSet::CompareTextureNames(const BSTextureSet *apLhs, const BSTextureSet *apRhs, BSShaderProperty::TextureTypeEnum aeType) {
    const char *pTextureFilename = apLhs->GetTextureFilename(aeType);
    const char *pTextureFilename2 = apRhs->GetTextureFilename(aeType);
    return pTextureFilename == pTextureFilename2 || (pTextureFilename && pTextureFilename2 && _stricmp(pTextureFilename,
        pTextureFilename2) == 0);
}

namespace CreateNS_BSShaderTextureSet {

NiObject *Create() {
    return BSShaderTextureSet::CreateObject();
}

}  // namespace CreateNS_BSShaderTextureSet

void BSShaderTextureSet::LinkObject(NiStream &kStream) {
    NiObject::LinkObject(kStream);
}

bool BSShaderTextureSet::RegisterStreamables(NiStream &kStream) {
    return NiObject::RegisterStreamables(kStream);
}

bool BSShaderTextureSet::IsEqual(NiObject *apObject) {
    return false;
}

const char *BSShaderTextureSet::GetTextureFilename(BSShaderProperty::TextureTypeEnum aiType) const {
    return pTextureNames[aiType].QString();
}

const BSFixedString &BSShaderTextureSet::GetTextureFilenameFS(BSShaderProperty::TextureTypeEnum aiType) const {
    return pTextureNames[aiType];
}
