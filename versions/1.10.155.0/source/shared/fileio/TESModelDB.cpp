#include "bscore/bsassert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/iomanager.h"
#include "bsmain/queuedfiles.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/fileio/tesmodeldb.h"
#include "shared/fileio/tesmodeldb.local.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/misc/bgsgrassmanager.local.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\FileIO\\TESModelDB.cpp"
namespace TESModelDB { void QueueTextureSet(TESModel *, QueuedFile *, unsigned int); }
namespace BSModelDB { BSResource::ErrorCode Request(const char *, BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>, BSResource::EntryDB<DBTraits> > &, const DBTraits::ArgsType &, unsigned int); }

namespace TESModelDB { namespace {

NameContext::~NameContext() {}

}}  // namespace TESModelDB

namespace TESModelDB {

BSResource::ErrorCode Request(TESModel *apTESModel, BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,
                              BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,
                              BSResource::EntryDB<BSModelDB::DBTraits> > &arResult, QueuedFile *apParent,
                              const BSModelDB::DBTraits::ArgsType &arArgs) {
    BSASSERT(165, apParent != 0, "Must have parent to queue texture set like this.");
    QueueTextureSet(apTESModel, apParent, arArgs.uiLoadLevel);
    return BSModelDB::Request(apTESModel->GetModel(), arResult, arArgs, apParent->GetPriority());
}

void TESQueuedHandles::AddRequest(TESModel *apTESModel, const char *apAlternateName, const BSModelDB::DBTraits::ArgsType &arArgs) {
    QueueTextureSet(apTESModel, this, arArgs.uiLoadLevel);
    BSModelDB::QueuedHandles::AddRequest(apAlternateName, arArgs);
}

void TESQueuedHandles::AddRequest(TESModel *apTESModel, const BSModelDB::DBTraits::ArgsType &arArgs) {
    AddRequest(apTESModel, apTESModel->GetModel(), arArgs);
}

}  // namespace TESModelDB
