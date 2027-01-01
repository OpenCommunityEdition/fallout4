#include "bscore/bstarray.h"
#include "game/script/eventhandlers/bgsgamescripttrackedstatseventhandler.local.h"

namespace GameScript { namespace Internal {

bool StatsEventList::QEmpty() const {
    return Objects.QSize() == 0;
}

}}  // namespace GameScript::Internal
