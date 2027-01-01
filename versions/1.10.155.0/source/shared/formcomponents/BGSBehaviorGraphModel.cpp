#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/bgsbehaviorgraphmodel.h"
#include "shared/formcomponents/tesmodel.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\FormComponents\\BGSBehaviorGraphModel.cpp"

void BGSBehaviorGraphModel::SetModel(const char *apModel) {
    AutoMemContext tempMemContext(MC_GAME_FORMS, true, BS_FILE, 28);
    SetModelFixedString(apModel);
}
