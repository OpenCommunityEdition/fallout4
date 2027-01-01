#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bshavok/bhkcollisionfilterdefs.h"
#include "bshavokmigration/bhkmigrationworld.h"
#include "bshavokmigration/bhknicollisionobject.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niobject.h"

namespace { bool ConvertLayerSystems(NiAVObject &, COL_LAYER); }
#undef BS_FILE
#define BS_FILE "BSHavokMigration.cpp"

namespace BSHavokMigration {

bool ConvertToNpSystem(NiAVObject &ar3d) {
    bhkNiCollisionObject::ResetSim(&ar3d, true);
    NiUpdateData kUpdateData;
    ar3d.Update(kUpdateData);
    ConvertLayerSystems(ar3d, L_CHARCONTROLLER);
    ConvertLayerSystems(ar3d, L_UNIDENTIFIED);
    return false;
}

void InitSDM() {
    AutoMemContext memContext(MC_HAVOK_SYSTEM, true, BS_FILE, 639);
    bhkMigrationWorld::InitSystem();
}

}  // namespace BSHavokMigration
