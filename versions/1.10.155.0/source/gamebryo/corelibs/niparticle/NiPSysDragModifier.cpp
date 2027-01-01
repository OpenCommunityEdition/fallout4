#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysdragmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

namespace CreateNS_NiPSysDragModifier {

NiObject * Create() {
    return NiPSysDragModifier::CreateObject();
}

}  // namespace CreateNS_NiPSysDragModifier

bool NiPSysDragModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifier::RegisterStreamables(kStream);
}

bool NiPSysDragModifier::IsEqual(NiObject *pkObject) {
    return NiPSysModifier::IsEqual(pkObject) && !((m_pkDragObj && !static_cast<NiPSysDragModifier *>(pkObject)->m_pkDragObj)
        || (!m_pkDragObj && static_cast<NiPSysDragModifier *>(pkObject)->m_pkDragObj)) && (!m_pkDragObj
            || !static_cast<NiPSysDragModifier *>(pkObject)->m_pkDragObj
                || m_pkDragObj->IsEqual(static_cast<NiPSysDragModifier *>(pkObject)->m_pkDragObj))
                    && static_cast<NiPSysDragModifier *>(pkObject)->m_kDragAxis.x == m_kDragAxis.x
                        && static_cast<NiPSysDragModifier *>(pkObject)->m_kDragAxis.y == m_kDragAxis.y
                            && static_cast<NiPSysDragModifier *>(pkObject)->m_kDragAxis.z == m_kDragAxis.z
                                && static_cast<NiPSysDragModifier *>(pkObject)->m_fPercentage == m_fPercentage
                                    && static_cast<NiPSysDragModifier *>(pkObject)->m_fRange == m_fRange
                                        && static_cast<NiPSysDragModifier *>(pkObject)->m_fFalloff == m_fFalloff;
}
