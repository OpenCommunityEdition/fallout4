#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/bsbehaviorgraphextradata.h"
#include "bsmain/bsblastnode.h"
#include "bsmain/bsbonelodextradata.h"
#include "bsmain/bsbound.h"
#include "bsmain/bscombinedtrishape.h"
#include "bsmain/bsdamagestage.h"
#include "bsmain/bsdebrisnode.h"
#include "bsmain/bsdistantobjectinstancedatablock.h"
#include "bsmain/bsfurnituremarker.h"
#include "bsmain/bsinvmarker.h"
#include "bsmain/bslagbonecontroller.h"
#include "bsmain/bsmasterparticlesystem.h"
#include "bsmain/bsmultibound.h"
#include "bsmain/bsmultiboundaabb.h"
#include "bsmain/bsmultiboundcapsule.h"
#include "bsmain/bsmultiboundnode.h"
#include "bsmain/bsmultiboundobb.h"
#include "bsmain/bsmultiboundsphere.h"
#include "bsmain/bsnonuniformscaleextradata.h"
#include "bsmain/bsparentvelocitymodifier.h"
#include "bsmain/bsprocedurallightningcontroller.h"
#include "bsmain/bspsysarrayemitter.h"
#include "bsmain/bspsysmultitargetemitterctlr.h"
#include "bsmain/bspsysscalemodifier.h"
#include "bsmain/bspsysstripupdatemodifier.h"
#include "bsmain/bspsyssubtexmodifier.h"
#include "bsmain/bsreference.h"
#include "bsmain/bsstream.h"
#include "bsmain/bssubindextrishape.h"
#include "bsmain/bsvaluenode.h"
#include "bsmain/bswarray.h"
#include "bsmain/bswindmodifier.h"
#include "bsmain/bsxflags.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "BSStream.cpp"
namespace CreateNS_BSBehaviorGraphExtraData { NiObject *Create(); }
namespace CreateNS_BSBlastNode { NiObject *Create(); }
namespace CreateNS_BSBoneLODExtraData { NiObject *Create(); }
namespace CreateNS_BSBound { NiObject *Create(); }
namespace CreateNS_BSCombinedTriShape { NiObject *Create(); }
namespace CreateNS_BSDamageStage { NiObject *Create(); }
namespace CreateNS_BSDebrisNode { NiObject *Create(); }
namespace CreateNS_BSDistantObjectInstanceDataBlock { NiObject *Create(); }
namespace CreateNS_BSInvMarker { NiObject *Create(); }
namespace CreateNS_BSLagBoneController { NiObject *Create(); }
namespace CreateNS_BSMasterParticleSystem { NiObject *Create(); }
namespace CreateNS_BSMultiBound { NiObject *Create(); }
namespace CreateNS_BSMultiBoundAABB { NiObject *Create(); }
namespace CreateNS_BSMultiBoundCapsule { NiObject *Create(); }
namespace CreateNS_BSMultiBoundNode { NiObject *Create(); }
namespace CreateNS_BSMultiBoundOBB { NiObject *Create(); }
namespace CreateNS_BSMultiBoundSphere { NiObject *Create(); }
namespace CreateNS_BSNodeReferences { NiObject *Create(); }
namespace CreateNS_BSNonUniformScaleExtraData { NiObject *Create(); }
namespace CreateNS_BSPSysArrayEmitter { NiObject *Create(); }
namespace CreateNS_BSPSysMultiTargetEmitterCtlr { NiObject *Create(); }
namespace CreateNS_BSPSysScaleModifier { NiObject *Create(); }
namespace CreateNS_BSPSysStripUpdateModifier { NiObject *Create(); }
namespace CreateNS_BSPSysSubTexModifier { NiObject *Create(); }
namespace CreateNS_BSParentVelocityModifier { NiObject *Create(); }
namespace CreateNS_BSProceduralLightningController { NiObject *Create(); }
namespace CreateNS_BSReference { NiObject *Create(); }
namespace CreateNS_BSSubIndexTriShape { NiObject *Create(); }
namespace CreateNS_BSValueNode { NiObject *Create(); }
namespace CreateNS_BSWArray { NiObject *Create(); }
namespace CreateNS_BSWindModifier { NiObject *Create(); }
namespace CreateNS_BSXFlags { NiObject *Create(); }

bool BSStream::Load(char *apFileName, unsigned __int64 apStream) {
    return NiStream::Load(apFileName, apStream);
}

bool BSStream::Save(char *&apcBuffer, unsigned __int64 &auiBufferSize) {
    return NiStream::Save(apcBuffer, auiBufferSize);
}

bool BSStream::Load(NiBinaryStream *apFileName) {
    return NiStream::Load(apFileName);
}

bool BSStream::Save(NiBinaryStream *apFileName) {
    return NiStream::Save(apFileName);
}

void BSStream::InitLoaders() {
    AutoMemContext tempMemContext(MC_FILE_SYSTEM, true, BS_FILE, 75);
    RegisterLoader("BSReference", CreateNS_BSReference::Create);
    RegisterLoader("BSNodeReferences", CreateNS_BSNodeReferences::Create);
    RegisterLoader("BSBound", CreateNS_BSBound::Create);
    RegisterLoader("BSXFlags", CreateNS_BSXFlags::Create);
    RegisterLoader("BSWindModifier", CreateNS_BSWindModifier::Create);
    RegisterLoader("BSParentVelocityModifier", CreateNS_BSParentVelocityModifier::Create);
    RegisterLoader("BSFurnitureMarkerNode", BSFurnitureMarkerNode::CreateObject);
    RegisterLoader("BSInvMarker", CreateNS_BSInvMarker::Create);
    RegisterLoader("BSPSysArrayEmitter", CreateNS_BSPSysArrayEmitter::Create);
    RegisterLoader("BSWArray", CreateNS_BSWArray::Create);
    RegisterLoader("BSDamageStage", CreateNS_BSDamageStage::Create);
    RegisterLoader("BSBlastNode", CreateNS_BSBlastNode::Create);
    RegisterLoader("BSValueNode", CreateNS_BSValueNode::Create);
    RegisterLoader("BSPSysMultiTargetEmitterCtlr", CreateNS_BSPSysMultiTargetEmitterCtlr::Create);
    RegisterLoader("BSMasterParticleSystem", CreateNS_BSMasterParticleSystem::Create);
    RegisterLoader("BSMultiBound", CreateNS_BSMultiBound::Create);
    RegisterLoader("BSMultiBoundNode", CreateNS_BSMultiBoundNode::Create);
    RegisterLoader("BSMultiBoundAABB", CreateNS_BSMultiBoundAABB::Create);
    RegisterLoader("BSMultiBoundOBB", CreateNS_BSMultiBoundOBB::Create);
    RegisterLoader("BSMultiBoundCapsule", CreateNS_BSMultiBoundCapsule::Create);
    RegisterLoader("BSMultiBoundSphere", CreateNS_BSMultiBoundSphere::Create);
    RegisterLoader("BSDebrisNode", CreateNS_BSDebrisNode::Create);
    RegisterLoader("BSPSysStripUpdateModifier", CreateNS_BSPSysStripUpdateModifier::Create);
    RegisterLoader("BSPSysSubTexModifier", CreateNS_BSPSysSubTexModifier::Create);
    RegisterLoader("BSPSysScaleModifier", CreateNS_BSPSysScaleModifier::Create);
    RegisterLoader("BSBoneLODExtraData", CreateNS_BSBoneLODExtraData::Create);
    RegisterLoader("BSBehaviorGraphExtraData", CreateNS_BSBehaviorGraphExtraData::Create);
    RegisterLoader("BSProceduralLightningController", CreateNS_BSProceduralLightningController::Create);
    RegisterLoader("BSLagBoneController", CreateNS_BSLagBoneController::Create);
    RegisterLoader("BSNonUniformScaleExtraData", CreateNS_BSNonUniformScaleExtraData::Create);
    RegisterLoader("BSSubIndexTriShape", CreateNS_BSSubIndexTriShape::Create);
    RegisterLoader("BSCombinedTriShape", CreateNS_BSCombinedTriShape::Create);
    RegisterLoader("BSDistantObjectInstanceDataBlock", CreateNS_BSDistantObjectInstanceDataBlock::Create);
}

bool BSStream::Load(const char *apFileName) {
    return Load(apFileName, 0);
}

void BSStream::FreeAllObjects() {
    RemoveAllObjects();
    m_uiLinkIndex = 0;
    m_uiLinkBlockIndex = 0;
    FreeLoadData();
}
