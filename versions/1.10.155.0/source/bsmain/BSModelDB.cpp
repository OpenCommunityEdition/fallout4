#include "bscore/bsassert.h"
#include "bscore/bscoremessage.h"
#include "bscore/bscoretypes.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsmodeldb.local.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

bool operator!=(const BSFixedString &, const char *);
int BSsprintf(char *, unsigned __int64, const char *, ...);
namespace BSModelDB { namespace { extern __declspec(thread) bool bForceRelease; } }

namespace BSModelDB {

const BSResource::ID NifExt(".nif");
SettingT<INISettingCollection> bForbidNifErrorMarkers("bForbidNifErrorMarkers:General", false);
BSFixedString ErrorObjectName("Meshes\\Marker_Error.NIF");

NameContext::~NameContext() {}

}  // namespace BSModelDB

namespace BSModelDB { namespace {

BSResource::ID NifID(".nif");

OutputModelInfoFunctor::OutputModelInfoFunctor(NiBinaryStream *apStream, unsigned int auiMinReferences) : pStream(apStream),
                                               uiMinReferences(auiMinReferences) {}

OutputModelInfoFunctor::~OutputModelInfoFunctor() {}

BSContainer::ForEachResult OutputModelInfoFunctor::operator()(const BSResource::ID &arID,
                                                            const BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,
                                                            BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>,
                                                            BSResource::EntryDB<DBTraits> > &arRHandleType) {
    NiNode *pNode = arRHandleType->QData();
    if (pNode)
        pNode->IncRefCount();
    if (pNode->GetRefCount() > uiMinReferences) {
        const char *pString = pNode->GetName().QString();
        BSsprintf(cTextLine, 388, "\t%4u\t%s\t%.02f\r\n", pNode->GetRefCount(), pString ? pString : "unnamed node",
            pNode->GetLocalTransform().m_fScale);
        if (pStream)
            pStream->PutS(cTextLine);
    }
    pNode->DecRefCount();
    return BSContainer::Continue;
}

}}  // namespace BSModelDB

namespace BSModelDB {

bool RegisterErrorStream(const BSResource::ID &arID) {
    return false;
}

BSModelProcessor::~BSModelProcessor() {}

void BSModelProcessor::PostCreate(const DBTraits::ArgsType &arArgs, const char *apNameText, NiPointer<NiNode> &arNode,
                                  unsigned int &aruiFlags) {
    aruiFlags = 0;
}

bool DBTraits::IsReleasable(const BSResource::ID &arID, const NiPointer<NiNode> &arPointer) {
    return bForceRelease || !arPointer || arPointer->GetRefCount() == 1;
}

void DBTraits::Destroy(NiPointer<NiNode> &arpNode) {
    arpNode = 0;
}

BSContainer::ForEachResult OnShutdownFunctor::operator()(const BSResource::ID &arID,
                                                       const BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,
                                                       BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>,
                                                       BSResource::EntryDB<DBTraits> > &arRHandleType) const {
    return BSContainer::Continue;
}

QueuedHandles::~QueuedHandles() {}

void QueuedHandles::OnErrorImpl(const BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,
                                BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>,
                                BSResource::EntryDB<DBTraits> > &arRHandleType, const BSFixedString &arFixedString,
                                BSResource::ErrorCode aeErrorCode) {
    if (bWarnOnError)
        BSWARNING(WARN_MODELS, "Could not load model %s\n", arFixedString != 0 ? arFixedString.QString() : "(null)");
}

}  // namespace BSModelDB
