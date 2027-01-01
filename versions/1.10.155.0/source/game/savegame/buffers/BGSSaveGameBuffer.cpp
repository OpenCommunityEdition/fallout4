#include "game/savegame/bgssaveloadmanager.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"

extern BGSSaveLoadManager *pSaveLoadManager;

BGSSaveGameBuffer::BGSSaveGameBuffer() : iBufferSize(0), iBufferPosition(0) {}

unsigned char BGSSaveGameBuffer::GetVersion() const {
    return pSaveLoadManager->GetMinorVersion();
}
