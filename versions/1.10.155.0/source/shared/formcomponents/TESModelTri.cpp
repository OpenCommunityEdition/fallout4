#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/formcomponents/tesmodeltri.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\FormComponents\\TESModelTri.cpp"

void TESModelTri::SetModel(const char *apModel) {
    AutoMemContext tempMemContext(MC_GAME_FORMS, true, BS_FILE, 29);
    SetModelFixedString(apModel);
}
