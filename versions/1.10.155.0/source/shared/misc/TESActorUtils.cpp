#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesraceform.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace ActorUtils {

bool IsImmobile(const TESObjectREFR &arRef) {
    TESNPC *pnpc = static_cast<TESNPC *>((arRef.GetFormTypeAsChar() == ACHR_ID ? &arRef : 0) ? arRef.GetObjectReference() : 0);
    return pnpc && pnpc->GetRace() && pnpc->GetRace()->IsImmobile();
}

}  // namespace ActorUtils
