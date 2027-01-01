#include "game/misc/miscstatssl.local.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"

namespace MiscStatManager { namespace {

SaveStatVisitor::SaveStatVisitor(BGSSaveGameBuffer &arBuffer) : rBuffer(arBuffer) {}

}}  // namespace MiscStatManager
