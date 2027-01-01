#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "shared/tesforms/world/tesobjectrefr_sync.local.h"

namespace TESObjectREFRSync {

NiAVObject *REFRSyncController::GetAVTarget() const {
    return static_cast<NiAVObject *>(m_pkTarget);
}

}  // namespace TESObjectREFRSync
