#include "game/savegame/bgssaveloaddefines.h"
#include "game/savegame/buffers/bgsloadgamesubbuffer.local.h"

namespace {

QueuedSubBufferLoadFunctor::QueuedSubBufferLoadFunctor(QUEUED_SUB_BUFFER_TYPE aeType) {
    eType = aeType;
}

}  // namespace
