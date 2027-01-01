#include <windows.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceutil.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/bsshadertextureset.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

extern bool bAllowDegrade;
namespace BSTextureDB { BSResource::ErrorCode RequestStreamerPrefetch(const char *apNameText, BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > &aResult, bool abIsCubeMap, unsigned int auiLoadLevel, unsigned int auiPriority, bool abIsSRGB, bool aAllowDegrade); }
#undef BS_FILE
#define BS_FILE "BSShaderTextureSet.cpp"
namespace BSTextureDB { BSResource::ErrorCode WaitFor(const BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>, BSResource::EntryDB<DBTraits> > &, bool); }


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

void BSTextureSet::AttemptPrefetch(BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,
    BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
    BSResource::EntryDB<BSTextureDB::DBTraits> > *apOutHandles, const BSTextureSet::PrefetchArgs *apArgsA, unsigned int auiArgCount,
    unsigned int auiPriority) const {
    if (auiArgCount) {
        const PrefetchArgs *pPrefetchArgs = apArgsA;
        unsigned __int64 remaining = auiArgCount;
        do {
            BSShaderProperty::TextureTypeEnum itype = pPrefetchArgs->eTextureType;
            bool bSRGB = pPrefetchArgs->bSRGB;
            const char *pname = GetTextureFilename(itype);
            if (pname) {
                BSTextureDB::NameContext ctx(pname);
                const char *resolved = ctx.QName();
                BSTextureDB::RequestStreamerPrefetch(resolved, apOutHandles[itype], itype == BSShaderProperty::TEXTYPE_ENV,
                    NiTexture::QLoadLevel(), auiPriority, bSRGB, bAllowDegrade);
            }
            ++pPrefetchArgs;
        } while (--remaining);
    } else {
        return;
    }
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

NiObject *BSShaderTextureSet::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 147);
    return new BSShaderTextureSet;
}

namespace CreateNS_BSShaderTextureSet {

NiObject *Create() {
    return BSShaderTextureSet::CreateObject();
}

}  // namespace CreateNS_BSShaderTextureSet

void BSShaderTextureSet::LoadBinary(NiStream &kStream) {
    NiObject::LoadBinary(kStream);
    int iValue = 0;
    NiStreamLoadBinary(kStream, iValue);
    for (int i = 0; i < iValue; ++i)
        kStream.LoadCStringAsFixedString(pTextureNames[i]);
}

void BSShaderTextureSet::LinkObject(NiStream &kStream) {
    NiObject::LinkObject(kStream);
}

bool BSShaderTextureSet::RegisterStreamables(NiStream &kStream) {
    return NiObject::RegisterStreamables(kStream);
}

void BSShaderTextureSet::SaveBinary(NiStream &kStream) {
    NiObject::SaveBinary(kStream);
    int iValue = 10;
    NiStreamSaveBinary(kStream, iValue);
    for (unsigned int i = 0; i < 10; ++i)
        kStream.SaveCString(pTextureNames[i].QString());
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

void BSShaderTextureSet::GetTexture(BSShaderProperty::TextureTypeEnum aiType, NiPointer<NiTexture> &aspTexture, bool abSRGB) const {
    const char *pcfilename = GetTextureFilename(aiType);
    bool bResult = pcfilename && *pcfilename;
    if (bResult) {
        BSShaderManager::GetTexture(pcfilename, true, aspTexture, aiType == BSShaderProperty::TEXTYPE_ENV, abSRGB, bAllowDegrade);
        return;
    }
    aspTexture = *(abSRGB ? &BSGraphics::gState.pDefaultTextureDiffuseMap : &BSGraphics::gState.pDefaultTextureNormalMap);
}

void BSShaderTextureSet::SetTextureFilename(BSShaderProperty::TextureTypeEnum aiType, const char *apFilename) {
    if (apFilename && *apFilename) {
        pTextureNames[aiType] << apFilename;
        return;
    }
    pTextureNames[aiType] = BSFixedString::QEmptyString();
}

void BSShaderTextureSet::CopyTextureFileNames(const BSShaderTextureSet &arRhs) {
    for (int i = 0; i < 10; ++i)
        pTextureNames[i] = arRhs.pTextureNames[i];
}
