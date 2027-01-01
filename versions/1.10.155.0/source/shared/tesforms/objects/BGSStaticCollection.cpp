#include "bsmain/bsmodeldb.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bsshader/bsfadenode.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/objects/bgsstaticcollection.h"
#include "shared/tesforms/objects/bgsstaticcollection.local.h"

namespace {

SettingT<INISettingCollection> bUsePreCreatedSCOL("bUsePreCreatedSCOL:General", true);
SettingT<INISettingCollection> bMergeSCOLHavokShapes("bMergeHavokShape:General", true);

}  // namespace

SettingT<INISettingCollection> bCombineStaticCollectionArtOnClone("bCombineStaticCollectionArtOnClone:General", true);

const NiRTTI *BGSStaticCollection::RootFacade::GetRTTI() const {
    return &ms_RTTI;
}

BGSStaticCollection::RootFacade::RootFacade() {}

void BGSStaticCollection::RootFacade::SetRootHandle(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,
                                                    BSResource::EntryDBTraits<BSModelDB::DBTraits,
                                                    BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,
                                                    BSResource::EntryDB<BSModelDB::DBTraits> > &&amHandle) {
    RootHandle = amHandle;
}

bool BGSStaticCollection::GetOrCreateBaseModel(BSResource::EntryDB<BSModelDB::DBTraits>::HandleType &aHandle, bool abMergeShapes,
                                               bool abLOD) const {
    typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelDB;
    BSResource::ID id;
    GenerateNIFID(id, abMergeShapes);
    return ModelDB::QInstance().RequestUserCreate(id, aHandle) != BSResource::EC_NONE &&
           ModelDB::QInstance().DemandUserCreate(aHandle,
                                                 [this, abMergeShapes, abLOD](NiPointer<NiNode> &arDest) { arDest = Build3D(abLOD, abMergeShapes); });
}

namespace {

QueuedBGSStaticCollection::~QueuedBGSStaticCollection() {}

void QueuedBGSStaticCollection::SetCollectionHandle(BSResource::EntryDB<BSModelDB::DBTraits>::HandleType &&arHandle) {
    hCollectionHandle = std::move(arHandle);
}

}  // namespace
