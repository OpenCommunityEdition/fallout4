#include "bscore/bsassert.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "game/savegame/bgssaveloadfile.h"
#include "game/savegame/bgssaveloadgame.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"

unsigned __int64 LoadGameDataFromFileFunction(BGSSaveLoadFile *, void *, unsigned __int64);
#undef BS_FILE
#define BS_FILE "SaveGame\\Buffers\\BGSLoadGameBuffer.cpp"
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
    AutoMemContext memContext(MC_GAME_SAVELOAD, true, BS_FILE, 48);
    iBufferSize = aiSize;
    BSASSERT(50, !Buffer.QBufferPtr(), "Buffer should be empty in BGSLoadGameBuffer::Load()");
    Buffer.AllocateBuffer(iBufferSize);
    apFile->Read(Buffer.QBufferPtr(), iBufferSize);
}
