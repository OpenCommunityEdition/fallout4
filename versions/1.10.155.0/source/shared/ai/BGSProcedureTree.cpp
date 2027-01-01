#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/bgsproceduretree.h"
#include "shared/ai/iproceduretreeitem.h"

void BGSProcedureTreeSimultaneousExecState::ChildInfo::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    if (pExecState)
        pExecState->InitLoadGame(apLoadGameBuffer);
}
