#include "bscore/bscoretypes.h"
#include "bsmain/bscullingprocess.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "shared/distantterrain/bgsdistantobjectblock.h"
#include "shared/distantterrain/bgsdistantobjectblock.local.h"

namespace { extern unsigned int uiTotalBlocksAttached; }
namespace { extern unsigned int uiTotalBlocksCreated; }

unsigned int BGSDistantObjectBlock::QTotalAttached() {
    return uiTotalBlocksAttached;
}

unsigned int BGSDistantObjectBlock::QTotalCreated() {
    return uiTotalBlocksCreated;
}

namespace BGSBtoDB { namespace {

UpdateMultiBoundVisibilityFunctor::UpdateMultiBoundVisibilityFunctor(const NiCamera *apCamera, BSCullingProcess &aCullProc) : kCullProc(aCullProc), kViewPoint(apCamera->GetWorldTransform().m_Translate) {}

UpdateMultiBoundVisibilityFunctor::~UpdateMultiBoundVisibilityFunctor() {}

DisableBlockVisibilityFunctor::DisableBlockVisibilityFunctor() {}

DisableBlockVisibilityFunctor::~DisableBlockVisibilityFunctor() {}

EnableBlockVisibilityFunctor::EnableBlockVisibilityFunctor() {}

EnableBlockVisibilityFunctor::~EnableBlockVisibilityFunctor() {}

SetMapModeFunctor::SetMapModeFunctor(bool abSet) : bSet(abSet) {}

SetMapModeFunctor::~SetMapModeFunctor() {}

BSContainer::ForEachResult SetMapModeFunctor::operator()(const BSResource::ID &arID, const BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *, BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>, BSResource::EntryDB<DBTraits> > &arRHandleType) const {
    return BSContainer::Continue;
}

}}  // namespace BGSBtoDB

void BGSDistantObjectBlock::OnLoadFinished() {
    bDoneLoading = true;
}

namespace BGSBtoDB {

OutputModelInfoFunctor::OutputModelInfoFunctor(NiBinaryStream *apStream, unsigned int auiMinReferences) : pStream(apStream), uiMinReferences(auiMinReferences) {}

OutputModelInfoFunctor::~OutputModelInfoFunctor() {}

}  // namespace BGSBtoDB
