#include "bscore/bscoretypes.h"
#include "bsmain/bscullingprocess.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "shared/distantterrain/bgsterrainchunk.h"
#include "shared/distantterrain/bgsterrainchunk.local.h"
#include "shared/distantterrain/bgsterrainmanager.h"
#include "shared/distantterrain/bgsterrainnode.h"

namespace {

CountTerrainChunkFunc::CountTerrainChunkFunc(BGSTerrainManager *apManager) : pManager(apManager), uiCount(0) {}

BSContainer::ForEachResult CountTerrainChunkFunc::operator()(const BSResource::ID &arID, const BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSBtrDB::DBTraits> > &arRHandleType) {
    if (arRHandleType->QData() && arRHandleType->QData()->GetOwningNode() && arRHandleType->QData()->GetOwningNode()->QManager() == pManager)
        ++uiCount;
    return BSContainer::Continue;
}

}  // namespace

namespace BGSBtrDB { namespace {

UpdateMultiBoundVisibilityFunctor::UpdateMultiBoundVisibilityFunctor(const NiCamera *apCamera, BSCullingProcess &aCullProc) : kCullProc(aCullProc), pCamera(apCamera) {}

UpdateMultiBoundVisibilityFunctor::~UpdateMultiBoundVisibilityFunctor() {}

AttachWaterFunctor::AttachWaterFunctor(bool abAttach) : bAttach(abAttach) {}

AttachWaterFunctor::~AttachWaterFunctor() {}

SetMapModeFunctor::SetMapModeFunctor(bool abSet) : bSet(abSet) {}

SetMapModeFunctor::~SetMapModeFunctor() {}

BSContainer::ForEachResult SetMapModeFunctor::operator()(const BSResource::ID &arID, const BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *, BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>, BSResource::EntryDB<DBTraits> > &arRHandleType) {
    return BSContainer::Continue;
}

}}  // namespace BGSBtrDB

namespace BGSBtrDB {

OutputModelInfoFunctor::OutputModelInfoFunctor(NiBinaryStream *apStream, unsigned int auiMinReferences) : pStream(apStream), uiMinReferences(auiMinReferences) {}

OutputModelInfoFunctor::~OutputModelInfoFunctor() {}

}  // namespace BGSBtrDB
