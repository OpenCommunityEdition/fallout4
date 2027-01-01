#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "game/savegame/bgssaveloadfile.h"
#include "game/savegame/bgssaveloadgame.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"

unsigned __int64 LoadGameDataFromFileFunction(BGSSaveLoadFile *, void *, unsigned __int64);
extern MEM_CONTEXT etMemContextS;
extern BGSSaveLoadGame *pSaveLoadGame;

BGSLoadGameBuffer::BGSLoadGameBuffer() : iBufferSize(0), iBufferPosition(0) {}

unsigned char BGSLoadGameBuffer::GetVersion() {
    return pSaveLoadGame->GetCurrentMinorVersion();
}

void BGSLoadGameBuffer::Load(BGSSaveLoadFile *apFile) {
    LoadGameDataFromFileFunction(apFile, &iBufferSize, 4);
    Load(apFile, iBufferSize);
}

void BGSLoadGameBuffer::Load(BGSSaveLoadFile *apFile, unsigned int aiSize) {
    AutoMemContext memContext(MC_GAME_SAVELOAD, true, __FILE__, __LINE__);
    iBufferSize = aiSize;
    Buffer.AllocateBuffer(aiSize);
    apFile->Read(Buffer.QBufferPtr(), iBufferSize);
}
