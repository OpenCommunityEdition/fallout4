#include "bssystem/bsstorage.h"
#include "game/script/eventhandlers/bgsgamescriptmenueventhandler.local.h"

namespace GameScript { bool SaveEmptySet(BSStorage &); }

namespace GameScript { namespace Internal {

bool EventRegistrationObjectList::SaveEmpty(BSStorage &arStorage) {
    return SaveEmptySet(arStorage);
}

}}  // namespace GameScript::Internal
