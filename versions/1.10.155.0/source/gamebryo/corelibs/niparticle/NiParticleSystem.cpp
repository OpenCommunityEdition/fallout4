#include <float.h>
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/niparticles.h"
#include "gamebryo/corelibs/nimain/niparticlesdata.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nimain/nitlistbase.h"
#include "gamebryo/corelibs/nimain/nitpointerlist.h"
#include "gamebryo/corelibs/nimain/nitpointerlistbase.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"
#include "gamebryo/corelibs/niparticle/nipsysdata.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierctlr.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiParticleSystem::NiParticleSystem() : fLODEmitScale(1.0f), fLODLastEmitScale(1.0f), fLODSizeScale(1.0f), fEmitScale(1.0f),
                                   m_fLastTime(-FLT_MAX), m_bResetSystem(false), m_bDynamicBounds(false), m_bWorldSpace(true) {}

NiParticleSystem::NiParticleSystem(unsigned short usMaxNumParticles, bool bHasColors, bool bHasRotations,
    bool bWorldSpace) : NiParticles(new NiPSysData(usMaxNumParticles, bHasColors, bHasRotations)), m_bWorldSpace(bWorldSpace) {
    fLODEmitScale = 1.0f;
    fLODLastEmitScale = 1.0f;
    fLODSizeScale = 1.0f;
    fEmitScale = 1.0f;
    m_fLastTime = -FLT_MAX;
    m_bResetSystem = false;
    m_bDynamicBounds = false;
}

NiParticleSystem::NiParticleSystem(NiPSysData *pkData, bool bWorldSpace) : NiParticles(pkData), fLODEmitScale(1.0f),
                                   fLODLastEmitScale(1.0f), fLODSizeScale(1.0f), fEmitScale(1.0f), m_fLastTime(-FLT_MAX),
                                   m_bResetSystem(false), m_bDynamicBounds(false), m_bWorldSpace(bWorldSpace) {}

void NiParticleSystem::UpdateSystem(float fTime) {
    Do_UpdateSystem(fTime);
}

void NiParticleSystem::UpdateSystemTransform(NiUpdateData &arUpdateData) {
    if (m_bWorldSpace) {
        m_kWorld.m_Translate = NiPoint3::ZERO;
        m_kWorld.m_Rotate = NiMatrix3::IDENTITY;
        m_kWorld.m_fScale = (m_pkParent ? m_pkParent->GetWorldTransform().m_fScale : 1.0f) * m_kLocal.m_fScale;
    } else {
        BSGeometry::UpdateWorldData(&arUpdateData);
    }
}

void NiParticleSystem::UpdateWorldData(NiUpdateData *) {
}

void NiParticleSystem::SetSelectiveUpdateFlags(bool &bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool &bRigid) {
    bSelectiveUpdate = true;
    bRigid = false;
    SetSelectiveUpdate(bSelectiveUpdate);
    m_uFlags = m_uFlags | 0xC;
    SetSelectiveUpdateRigid(bRigid);
}

void NiParticleSystem::FindMinBeginKeyTimeRecursive(NiAVObject *pkObject, float &fMinTime) {
    if (!pkObject)
        return;
    if (pkObject->IsKindOf(&ms_RTTI)) {
        for (NiTimeController *pkCtlr = pkObject->GetControllers(); pkCtlr; pkCtlr = pkCtlr->GetNext()) {
            if (pkCtlr->IsKindOf(&NiPSysModifierCtlr::ms_RTTI) && pkCtlr->GetBeginKeyTime() < fMinTime)
                fMinTime = pkCtlr->GetBeginKeyTime();
        }
    } else if (pkObject->IsNode()) {
        for (unsigned int ui = 0; ui < static_cast<NiNode *>(pkObject)->GetArrayCount(); ++ui) {
            NiAVObject *pkChild = static_cast<NiNode *>(pkObject)->GetAt(ui);
            if (pkChild)
                FindMinBeginKeyTimeRecursive(pkChild, fMinTime);
        }
    }
}

namespace CreateNS_NiParticleSystem {

NiObject *Create() {
    return NiParticleSystem::CreateObject();
}

}  // namespace CreateNS_NiParticleSystem

void NiParticleSystem::LoadBinary(NiStream &kStream) {
    NiParticles::LoadBinary(kStream);
    unsigned char bWorldSpace;
    NiBinaryStream *input = &kStream.Istr();
    input->Read(&bWorldSpace, 1);
    m_bWorldSpace = bWorldSpace != 0;
    if (m_bWorldSpace)
        m_kWorld.MakeIdentity();
    kStream.ReadMultipleLinkIDs();
}
