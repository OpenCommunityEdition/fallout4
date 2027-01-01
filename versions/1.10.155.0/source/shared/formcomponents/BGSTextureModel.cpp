#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/bgstexturemodel.h"
#include "shared/formcomponents/tesmodel.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\FormComponents\\BGSTextureModel.cpp"

void BGSTextureModel::SetModel(const char *apModel) {
    AutoMemContext tempMemContext(MC_GAME_FORMS, true, BS_FILE, 29);
    SetModelFixedString(apModel);
}
