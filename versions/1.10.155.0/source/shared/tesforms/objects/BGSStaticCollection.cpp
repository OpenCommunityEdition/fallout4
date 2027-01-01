#include "bsmain/bsmodeldb.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/objects/bgsstaticcollection.h"
#include "shared/tesforms/objects/bgsstaticcollection.local.h"

namespace {

SettingT<INISettingCollection> bUsePreCreatedSCOL("bUsePreCreatedSCOL:General", true);
SettingT<INISettingCollection> bMergeSCOLHavokShapes("bMergeHavokShape:General", true);

}  // namespace

SettingT<INISettingCollection> bCombineStaticCollectionArtOnClone("bCombineStaticCollectionArtOnClone:General", true);

void BGSStaticCollection::RootFacade::SetRootHandle(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,
                                                    BSResource::EntryDBTraits<BSModelDB::DBTraits,
                                                    BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,
                                                    BSResource::EntryDB<BSModelDB::DBTraits> > &&amHandle) {
    RootHandle = amHandle;
}

namespace {

QueuedBGSStaticCollection::~QueuedBGSStaticCollection() {}

}  // namespace
