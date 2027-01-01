#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/pathfinding/navmesh/navmesh.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/objects/bgsmovablestatic.h"
#include "shared/tesforms/objects/tesobjectstat.h"

namespace { BaseFormComponent *GetComponentsBGSMovableStatic(TESForm *, unsigned int); }

BGSDefaultObject ExplodableCar_DO("ExplodableCar_DO", 4, "Keyword indicating explodable cars.");

namespace {

RegisterComponentAccessFunction BGSMovableStaticRegister(38, GetComponentsBGSMovableStatic);

}  // namespace

BGSMovableStatic::BGSMovableStatic() {
    SetFormType(MSTT_ID);
    pSoundLoop = 0;
}

BGSMovableStatic::~BGSMovableStatic() {}

void BGSMovableStatic::InitializeData() {
    pSoundLoop = 0;
}
