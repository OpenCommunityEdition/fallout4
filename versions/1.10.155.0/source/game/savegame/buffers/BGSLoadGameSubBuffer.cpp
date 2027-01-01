#include "game/savegame/bgssaveloaddefines.h"
#include "game/savegame/buffers/bgsloadgamesubbuffer.h"
#include "game/savegame/buffers/bgsloadgamesubbuffer.local.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"

BGSLoadGameSubBuffer::BGSLoadGameSubBuffer(BGSSaveFormBuffer &arBuffer) {
    CopyBuffer(&arBuffer);
}

void BGSSaveLoadQueuedSubBufferMap::LoadAllQueuedSubBuffers() {
    LoadQueuedSubBuffers(QUEUED_SUB_BUFFER_ANIMATION);
    LoadQueuedSubBuffers(QUEUED_SUB_BUFFER_CHAR_CONTROLLER);
    LoadQueuedSubBuffers(QUEUED_SUB_BUFFER_HAVOK_DATA);
}

namespace {

QueuedSubBufferLoadFunctor::QueuedSubBufferLoadFunctor(QUEUED_SUB_BUFFER_TYPE aeType) {
    eType = aeType;
}

}  // namespace
