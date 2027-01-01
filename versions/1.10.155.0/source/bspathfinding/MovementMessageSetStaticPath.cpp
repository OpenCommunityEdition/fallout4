#include "bspathfinding/movementmessage.h"
#include "bspathfinding/movementmessagesetstaticpath.h"
#include "bssystem/bstsmartpointer.h"

MovementMessageSetStaticPath::MovementMessageSetStaticPath() {}

MovementMessageSetStaticPath::MovementMessageSetStaticPath(bool abStaticPath) : bStaticPath(abStaticPath) {}

MovementMessageSetStaticPath::~MovementMessageSetStaticPath() {}
