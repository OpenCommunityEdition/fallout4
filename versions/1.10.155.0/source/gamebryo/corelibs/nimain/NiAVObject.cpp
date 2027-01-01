#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

void NiAVObject::DetachParent() {
    m_pkParent = 0;
}

void NiAVObject::SetMaterialNeedsUpdate(bool __formal) {
}

void NiAVObject::SetDefaultMaterialNeedsUpdateFlag(bool __formal) {
}

void NiAVObject::PerformOp(PerformOpFunc &arOperation) {
    arOperation(this);
}

void NiAVObject::UpdateControllers(NiUpdateData &arData) {
    if (static_cast<unsigned char>(arData.QFlags()) & 1) {
        for (NiTimeController * pkControl = m_spControllers; pkControl; pkControl = pkControl->GetNext())
            pkControl->Update(arData);
    }
}

bool NiAVObject::HasTransformController() const {
    NiTimeController * pkCtrl = m_spControllers;
    if (pkCtrl) {
        do {
            if (pkCtrl->IsTransformController())
                return true;
            pkCtrl = pkCtrl->GetNext();
        } while (pkCtrl);
    }
    return false;
}

void NiAVObject::OnVisible(NiCullingProcess &__formal) {
}

void NiAVObject::ProcessClone(NiCloningProcess &kCloning) {
    NiObjectNET::ProcessClone(kCloning);
    if (m_spCollisionObject)
        m_spCollisionObject->ProcessClone(kCloning);
}
