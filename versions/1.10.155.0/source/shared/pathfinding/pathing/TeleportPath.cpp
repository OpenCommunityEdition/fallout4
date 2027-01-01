#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/pathfinding/pathing/teleportpath.h"

TeleportPath::TeleportPath() {
    bWorldMapOnly = false;
}

TeleportPath::~TeleportPath() {}

TeleportPath::TeleportPath(const TeleportPath &aPath) {
    aPath.Spaces.CopyTo(Spaces);
    aPath.Doors.CopyTo(Doors);
    Start.x = aPath.Start.x;
    Start.y = aPath.Start.y;
    Start.z = aPath.Start.z;
    End.x = aPath.End.x;
    End.y = aPath.End.y;
    End.z = aPath.End.z;
    bWorldMapOnly = aPath.bWorldMapOnly;
}

TeleportPath &TeleportPath::operator=(const TeleportPath &aPath) {
    aPath.Spaces.CopyTo(Spaces);
    aPath.Doors.CopyTo(Doors);
    Start = aPath.Start;
    End = aPath.End;
    bWorldMapOnly = aPath.bWorldMapOnly;
    return *this;
}

void TeleportPath::Clear() {
    Spaces.Clear(true);
    Doors.Clear(true);
    bWorldMapOnly = false;
}
