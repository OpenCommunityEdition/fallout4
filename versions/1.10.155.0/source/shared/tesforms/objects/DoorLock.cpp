#include "bscore/bsscraparray.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/tesforms/objects/doorlock.h"
#include "shared/tesforms/objects/doorlock.local.h"
#include "shared/tesforms/objects/teskey.h"

bool DoorLock::IsLocked() const {
    return (LockData.cFlags &1) != 0;
}

const BSScrapArray<TESKey *> &GatherKeysFunctor::QKeyData() const {
    return AllKeysA;
}
