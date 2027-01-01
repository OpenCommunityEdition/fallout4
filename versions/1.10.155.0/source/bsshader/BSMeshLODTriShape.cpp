#include "bsshader/bsmeshlodtrishape.h"
#include "gamebryo/corelibs/nimain/niobject.h"

namespace CreateNS_BSMeshLODTriShape {

NiObject *Create() {
    return BSMeshLODTriShape::CreateObject();
}

}  // namespace CreateNS_BSMeshLODTriShape
