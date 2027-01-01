#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niparticles.h"
#include "gamebryo/corelibs/nimain/niparticlesdata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/niparticle/nimeshpsysdata.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"
#include "gamebryo/corelibs/niparticle/nipsysmeshupdatemodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "NiPSysMeshUpdateModifier.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysMeshUpdateModifier::NiPSysMeshUpdateModifier() {}

NiObject *NiPSysMeshUpdateModifier::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_PARTICLES, true, __FILE__, __LINE__);
    NiPSysMeshUpdateModifier *pPSysMeshUpdateModifier = new NiPSysMeshUpdateModifier;
    CopyMembers(pPSysMeshUpdateModifier, kCloning);
    return pPSysMeshUpdateModifier;
}

namespace CreateNS_NiPSysMeshUpdateModifier {

NiObject *Create() {
    return NiPSysMeshUpdateModifier::CreateObject();
}

}  // namespace CreateNS_NiPSysMeshUpdateModifier

NiObject *NiPSysMeshUpdateModifier::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_PARTICLES, true, BS_FILE, 150);
    return new NiPSysMeshUpdateModifier;
}

void NiPSysMeshUpdateModifier::LoadBinary(NiStream &kStream) {
    NiPSysModifier::LoadBinary(kStream);
    m_uiOrder = 6500;
    kStream.ReadMultipleLinkIDs();
}

bool NiPSysMeshUpdateModifier::RegisterStreamables(NiStream &kStream) {
    if (!NiPSysModifier::RegisterStreamables(kStream))
        return false;
    for (unsigned int ui = 0; ui < m_kMeshes.GetSize(); ++ui) {
        if (m_kMeshes.GetAt(ui))
            m_kMeshes.GetAt(ui)->RegisterStreamables(kStream);
    }
    return true;
}

void NiPSysMeshUpdateModifier::SaveBinary(NiStream &kStream) {
    NiPSysModifier::SaveBinary(kStream);
    unsigned int uiSize = m_kMeshes.GetSize();
    NiStreamSaveBinary(kStream, uiSize);
    for (unsigned int ui = 0; ui < uiSize; ++ui)
        kStream.SaveLinkID(m_kMeshes.GetAt(ui));
}

void NiPSysMeshUpdateModifier::PostLinkObject(NiStream &kStream) {
    NiObject::PostLinkObject(kStream);
    NiMeshPSysData *pkMeshData = static_cast<NiMeshPSysData *>(m_pkTarget->QModelData());
    if (pkMeshData->GetFillPoolsOnLoad()) {
        for (unsigned int uiGen = 0; uiGen < pkMeshData->GetNumGenerations(); ++uiGen) {
            if (uiGen < m_kMeshes.GetAllocatedSize() && m_kMeshes.GetAt(uiGen))
                pkMeshData->FillPool(uiGen, m_kMeshes.GetAt(uiGen));
        }
    }
}
