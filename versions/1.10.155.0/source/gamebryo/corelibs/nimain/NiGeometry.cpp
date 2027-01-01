#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nigeometry.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

void NiGeometry::CalculateNormals() {
    m_spModelData->CalculateNormals();
}

void NiGeometry::UpdateDownwardPass(NiUpdateData &UpdateData, unsigned int uFlags) {
    NiAVObject::UpdateDownwardPass(UpdateData, uFlags);
    if (UpdateData.QFlags() & 1)
        UpdatePropertyControllers(UpdateData);
}

unsigned int NiGeometry::GetRenderableTris(unsigned int auiLODMode) {
    return 0;
}
