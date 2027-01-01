#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bshavokmigration/bhkragdolltemplate.h"
#include "bshavokmigration/bhkragdolltemplate.local.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "bhkRagdollTemplate.cpp"

NiImplementRTTI(bhkRagdollTemplateData, NiObject);

NiImplementRTTI(bhkRagdollTemplate, NiExtraData);

bhkRagdollTemplateData::bhkRagdollTemplateData(const BSFixedString &arFixedString, unsigned int auiValue) {
    ObjectName = arFixedString;
}

void bhkRagdollTemplateData::SetObjectName(const BSFixedString &arObjectName) {
    ObjectName = arObjectName;
}

namespace CreateNS_bhkRagdollTemplateData {

NiObject *Create() {
    return bhkRagdollTemplateData::CreateObject();
}

}  // namespace CreateNS_bhkRagdollTemplateData

NiObject *bhkRagdollTemplateData::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_EXTRADATA, true, BS_FILE, 257);
    return new bhkRagdollTemplateData;
}

void bhkRagdollTemplateData::LinkObject(NiStream &arStream) {
    NiObject::LinkObject(arStream);
}

bool bhkRagdollTemplateData::RegisterStreamables(NiStream &arStream) {
    if (!NiObject::RegisterStreamables(arStream))
        return false;
    arStream.RegisterFixedString(ObjectName);
    return true;
}

bhkRagdollTemplate::bhkRagdollTemplate() {
}

NiObject *bhkRagdollTemplate::CreateClone(NiCloningProcess &arCloningProcess) {
    return this;
}

void bhkRagdollTemplate::CopyMembers(bhkRagdollTemplate *pDest, NiCloningProcess &arCloneData) {
    NiExtraData::CopyMembers(pDest, arCloneData);
}

void bhkRagdollTemplate::LoadBinary(NiStream &arStream) {
    NiExtraData::LoadBinary(arStream);
    int iValue = 0;
    NiStreamLoadBinary(arStream, iValue);
    RagdollTemplateA.SetSize(iValue);
    bool bResult = iValue < 0 || iValue > 0;
    if (bResult) {
        unsigned int uiValue = 0;
        do {
            arStream.ReadLinkID();
            ++uiValue;
        } while (uiValue < iValue);
    }
}

namespace CreateNS_bhkRagdollTemplate {

NiObject *Create() {
    return bhkRagdollTemplate::CreateObject();
}

}  // namespace CreateNS_bhkRagdollTemplate

namespace {

ExtractRagdollTemplateFunctor::ExtractRagdollTemplateFunctor(BSTArray<NiPointer<bhkRagdollTemplateData>,
                                                             BSTArrayHeapAllocator> &arDestArray) : rRagdollTemplateA(arDestArray),
                                                             bRagdollFound(false) {}

bool ExtractRagdollTemplateFunctor::QWasRagdollDataFound() const {
    return bRagdollFound;
}

}  // namespace
