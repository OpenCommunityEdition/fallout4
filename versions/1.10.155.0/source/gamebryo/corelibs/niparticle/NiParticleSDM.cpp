#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/bspsyshavokupdatemodifier.h"
#include "gamebryo/corelibs/niparticle/bspsysinheritvelocitymodifier.h"
#include "gamebryo/corelibs/niparticle/bspsysrecycleboundmodifier.h"
#include "gamebryo/corelibs/niparticle/bsstripparticlesystem.h"
#include "gamebryo/corelibs/niparticle/bsstrippsysdata.h"
#include "gamebryo/corelibs/niparticle/nimeshparticlesystem.h"
#include "gamebryo/corelibs/niparticle/nimeshpsysdata.h"
#include "gamebryo/corelibs/niparticle/niparticlesdm.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"
#include "gamebryo/corelibs/niparticle/nipsysagedeathmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysairfieldairfrictionctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysairfieldinheritvelocityctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysairfieldmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysairfieldspreadctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysbombmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysboundupdatemodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysboxemitter.h"
#include "gamebryo/corelibs/niparticle/nipsyscollidermanager.h"
#include "gamebryo/corelibs/niparticle/nipsyscolormodifier.h"
#include "gamebryo/corelibs/niparticle/nipsyscylinderemitter.h"
#include "gamebryo/corelibs/niparticle/nipsysdata.h"
#include "gamebryo/corelibs/niparticle/nipsysdragfieldmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysdragmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysemitterctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysemitterctlrdata.h"
#include "gamebryo/corelibs/niparticle/nipsysemitterdeclinationctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysemitterdeclinationvarctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysemitterinitialradiusctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysemitterlifespanctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysemitterplanaranglectlr.h"
#include "gamebryo/corelibs/niparticle/nipsysemitterplanaranglevarctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysemitterspeedctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysfieldattenuationctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysfieldmagnitudectlr.h"
#include "gamebryo/corelibs/niparticle/nipsysfieldmaxdistancectlr.h"
#include "gamebryo/corelibs/niparticle/nipsysgravityfieldmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysgravitymodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysgravitystrengthctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysgrowfademodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysinitialrotanglectlr.h"
#include "gamebryo/corelibs/niparticle/nipsysinitialrotanglevarctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysinitialrotspeedctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysinitialrotspeedvarctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmeshemitter.h"
#include "gamebryo/corelibs/niparticle/nipsysmeshupdatemodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifieractivectlr.h"
#include "gamebryo/corelibs/niparticle/nipsysplanarcollider.h"
#include "gamebryo/corelibs/niparticle/nipsyspositionmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysradialfieldmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysresetonloopctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysrotationmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysspawnmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsyssphereemitter.h"
#include "gamebryo/corelibs/niparticle/nipsyssphericalcollider.h"
#include "gamebryo/corelibs/niparticle/nipsysturbulencefieldmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysupdatectlr.h"
#include "gamebryo/corelibs/niparticle/nipsysvortexfieldmodifier.h"
#include "gamebryo/corelibs/nisystem/nistaticdatamanager.h"

extern int siCounter;
namespace CreateNS_BSPSysHavokUpdateModifier { NiObject *Create(); }
namespace CreateNS_BSPSysInheritVelocityModifier { NiObject *Create(); }
namespace CreateNS_BSPSysRecycleBoundModifier { NiObject *Create(); }
namespace CreateNS_BSStripPSysData { NiObject *Create(); }
namespace CreateNS_BSStripParticleSystem { NiObject *Create(); }
namespace CreateNS_NiMeshPSysData { NiObject *Create(); }
namespace CreateNS_NiMeshParticleSystem { NiObject *Create(); }
namespace CreateNS_NiPSysAgeDeathModifier { NiObject *Create(); }
namespace CreateNS_NiPSysAirFieldAirFrictionCtlr { NiObject *Create(); }
namespace CreateNS_NiPSysAirFieldInheritVelocityCtlr { NiObject *Create(); }
namespace CreateNS_NiPSysAirFieldModifier { NiObject *Create(); }
namespace CreateNS_NiPSysAirFieldSpreadCtlr { NiObject *Create(); }
namespace CreateNS_NiPSysBombModifier { NiObject *Create(); }
namespace CreateNS_NiPSysBoundUpdateModifier { NiObject *Create(); }
namespace CreateNS_NiPSysBoxEmitter { NiObject *Create(); }
namespace CreateNS_NiPSysColliderManager { NiObject *Create(); }
namespace CreateNS_NiPSysColorModifier { NiObject *Create(); }
namespace CreateNS_NiPSysCylinderEmitter { NiObject *Create(); }
namespace CreateNS_NiPSysData { NiObject *Create(); }
namespace CreateNS_NiPSysDragFieldModifier { NiObject *Create(); }
namespace CreateNS_NiPSysDragModifier { NiObject *Create(); }
namespace CreateNS_NiPSysEmitterCtlr { NiObject *Create(); }
namespace CreateNS_NiPSysEmitterCtlrData { NiObject *Create(); }
namespace CreateNS_NiPSysEmitterDeclinationCtlr { NiObject *Create(); }
namespace CreateNS_NiPSysEmitterDeclinationVarCtlr { NiObject *Create(); }
namespace CreateNS_NiPSysEmitterInitialRadiusCtlr { NiObject *Create(); }
namespace CreateNS_NiPSysEmitterLifeSpanCtlr { NiObject *Create(); }
namespace CreateNS_NiPSysEmitterPlanarAngleCtlr { NiObject *Create(); }
namespace CreateNS_NiPSysEmitterPlanarAngleVarCtlr { NiObject *Create(); }
namespace CreateNS_NiPSysEmitterSpeedCtlr { NiObject *Create(); }
namespace CreateNS_NiPSysFieldAttenuationCtlr { NiObject *Create(); }
namespace CreateNS_NiPSysFieldMagnitudeCtlr { NiObject *Create(); }
namespace CreateNS_NiPSysFieldMaxDistanceCtlr { NiObject *Create(); }
namespace CreateNS_NiPSysGravityFieldModifier { NiObject *Create(); }
namespace CreateNS_NiPSysGravityModifier { NiObject *Create(); }
namespace CreateNS_NiPSysGravityStrengthCtlr { NiObject *Create(); }
namespace CreateNS_NiPSysGrowFadeModifier { NiObject *Create(); }
namespace CreateNS_NiPSysInitialRotAngleCtlr { NiObject *Create(); }
namespace CreateNS_NiPSysInitialRotAngleVarCtlr { NiObject *Create(); }
namespace CreateNS_NiPSysInitialRotSpeedCtlr { NiObject *Create(); }
namespace CreateNS_NiPSysInitialRotSpeedVarCtlr { NiObject *Create(); }
namespace CreateNS_NiPSysMeshEmitter { NiObject *Create(); }
namespace CreateNS_NiPSysMeshUpdateModifier { NiObject *Create(); }
namespace CreateNS_NiPSysModifierActiveCtlr { NiObject *Create(); }
namespace CreateNS_NiPSysPlanarCollider { NiObject *Create(); }
namespace CreateNS_NiPSysPositionModifier { NiObject *Create(); }
namespace CreateNS_NiPSysRadialFieldModifier { NiObject *Create(); }
namespace CreateNS_NiPSysResetOnLoopCtlr { NiObject *Create(); }
namespace CreateNS_NiPSysRotationModifier { NiObject *Create(); }
namespace CreateNS_NiPSysSpawnModifier { NiObject *Create(); }
namespace CreateNS_NiPSysSphereEmitter { NiObject *Create(); }
namespace CreateNS_NiPSysSphericalCollider { NiObject *Create(); }
namespace CreateNS_NiPSysTurbulenceFieldModifier { NiObject *Create(); }
namespace CreateNS_NiPSysUpdateCtlr { NiObject *Create(); }
namespace CreateNS_NiPSysVortexFieldModifier { NiObject *Create(); }
namespace CreateNS_NiParticleSystem { NiObject *Create(); }

NiParticleSDM::NiParticleSDM() {
    if (!siCounter++)
        NiStaticDataManager::AddLibrary(Init, Shutdown);
}

void NiParticleSDM::Init() {
    if (ms_bInitialized)
        return;
    ms_bInitialized = true;
    NiStream::RegisterLoader("NiMeshParticleSystem", CreateNS_NiMeshParticleSystem::Create);
    NiStream::RegisterLoader("NiMeshPSysData", CreateNS_NiMeshPSysData::Create);
    NiStream::RegisterLoader("NiParticleSystem", CreateNS_NiParticleSystem::Create);
    NiStream::RegisterLoader("NiPSysAirFieldAirFrictionCtlr", CreateNS_NiPSysAirFieldAirFrictionCtlr::Create);
    NiStream::RegisterLoader("NiPSysAirFieldInheritVelocityCtlr", CreateNS_NiPSysAirFieldInheritVelocityCtlr::Create);
    NiStream::RegisterLoader("NiPSysAirFieldModifier", CreateNS_NiPSysAirFieldModifier::Create);
    NiStream::RegisterLoader("NiPSysAirFieldSpreadCtlr", CreateNS_NiPSysAirFieldSpreadCtlr::Create);
    NiStream::RegisterLoader("NiPSysAgeDeathModifier", CreateNS_NiPSysAgeDeathModifier::Create);
    NiStream::RegisterLoader("NiPSysBombModifier", CreateNS_NiPSysBombModifier::Create);
    NiStream::RegisterLoader("NiPSysBoundUpdateModifier", CreateNS_NiPSysBoundUpdateModifier::Create);
    NiStream::RegisterLoader("NiPSysBoxEmitter", CreateNS_NiPSysBoxEmitter::Create);
    NiStream::RegisterLoader("NiPSysColliderManager", CreateNS_NiPSysColliderManager::Create);
    NiStream::RegisterLoader("NiPSysColorModifier", CreateNS_NiPSysColorModifier::Create);
    NiStream::RegisterLoader("NiPSysCylinderEmitter", CreateNS_NiPSysCylinderEmitter::Create);
    NiStream::RegisterLoader("NiPSysData", CreateNS_NiPSysData::Create);
    NiStream::RegisterLoader("NiPSysDragFieldModifier", CreateNS_NiPSysDragFieldModifier::Create);
    NiStream::RegisterLoader("NiPSysDragModifier", CreateNS_NiPSysDragModifier::Create);
    NiStream::RegisterLoader("NiPSysEmitterCtlr", CreateNS_NiPSysEmitterCtlr::Create);
    NiStream::RegisterLoader("NiPSysEmitterCtlrData", CreateNS_NiPSysEmitterCtlrData::Create);
    NiStream::RegisterLoader("NiPSysEmitterDeclinationCtlr", CreateNS_NiPSysEmitterDeclinationCtlr::Create);
    NiStream::RegisterLoader("NiPSysEmitterDeclinationVarCtlr", CreateNS_NiPSysEmitterDeclinationVarCtlr::Create);
    NiStream::RegisterLoader("NiPSysEmitterInitialRadiusCtlr", CreateNS_NiPSysEmitterInitialRadiusCtlr::Create);
    NiStream::RegisterLoader("NiPSysEmitterLifeSpanCtlr", CreateNS_NiPSysEmitterLifeSpanCtlr::Create);
    NiStream::RegisterLoader("NiPSysEmitterPlanarAngleCtlr", CreateNS_NiPSysEmitterPlanarAngleCtlr::Create);
    NiStream::RegisterLoader("NiPSysEmitterPlanarAngleVarCtlr", CreateNS_NiPSysEmitterPlanarAngleVarCtlr::Create);
    NiStream::RegisterLoader("NiPSysEmitterSpeedCtlr", CreateNS_NiPSysEmitterSpeedCtlr::Create);
    NiStream::RegisterLoader("NiPSysFieldAttenuationCtlr", CreateNS_NiPSysFieldAttenuationCtlr::Create);
    NiStream::RegisterLoader("NiPSysFieldMagnitudeCtlr", CreateNS_NiPSysFieldMagnitudeCtlr::Create);
    NiStream::RegisterLoader("NiPSysFieldMaxDistanceCtlr", CreateNS_NiPSysFieldMaxDistanceCtlr::Create);
    NiStream::RegisterLoader("NiPSysGravityModifier", CreateNS_NiPSysGravityModifier::Create);
    NiStream::RegisterLoader("NiPSysGravityFieldModifier", CreateNS_NiPSysGravityFieldModifier::Create);
    NiStream::RegisterLoader("NiPSysGravityStrengthCtlr", CreateNS_NiPSysGravityStrengthCtlr::Create);
    NiStream::RegisterLoader("NiPSysGrowFadeModifier", CreateNS_NiPSysGrowFadeModifier::Create);
    NiStream::RegisterLoader("NiPSysInitialRotAngleCtlr", CreateNS_NiPSysInitialRotAngleCtlr::Create);
    NiStream::RegisterLoader("NiPSysInitialRotAngleVarCtlr", CreateNS_NiPSysInitialRotAngleVarCtlr::Create);
    NiStream::RegisterLoader("NiPSysInitialRotSpeedCtlr", CreateNS_NiPSysInitialRotSpeedCtlr::Create);
    NiStream::RegisterLoader("NiPSysInitialRotSpeedVarCtlr", CreateNS_NiPSysInitialRotSpeedVarCtlr::Create);
    NiStream::RegisterLoader("NiPSysMeshEmitter", CreateNS_NiPSysMeshEmitter::Create);
    NiStream::RegisterLoader("NiPSysMeshUpdateModifier", CreateNS_NiPSysMeshUpdateModifier::Create);
    NiStream::RegisterLoader("NiPSysModifierActiveCtlr", CreateNS_NiPSysModifierActiveCtlr::Create);
    NiStream::RegisterLoader("NiPSysPlanarCollider", CreateNS_NiPSysPlanarCollider::Create);
    NiStream::RegisterLoader("NiPSysPositionModifier", CreateNS_NiPSysPositionModifier::Create);
    NiStream::RegisterLoader("NiPSysRadialFieldModifier", CreateNS_NiPSysRadialFieldModifier::Create);
    NiStream::RegisterLoader("NiPSysResetOnLoopCtlr", CreateNS_NiPSysResetOnLoopCtlr::Create);
    NiStream::RegisterLoader("NiPSysRotationModifier", CreateNS_NiPSysRotationModifier::Create);
    NiStream::RegisterLoader("NiPSysSpawnModifier", CreateNS_NiPSysSpawnModifier::Create);
    NiStream::RegisterLoader("NiPSysSphereEmitter", CreateNS_NiPSysSphereEmitter::Create);
    NiStream::RegisterLoader("NiPSysSphericalCollider", CreateNS_NiPSysSphericalCollider::Create);
    NiStream::RegisterLoader("NiPSysTurbulenceFieldModifier", CreateNS_NiPSysTurbulenceFieldModifier::Create);
    NiStream::RegisterLoader("NiPSysUpdateCtlr", CreateNS_NiPSysUpdateCtlr::Create);
    NiStream::RegisterLoader("NiPSysVortexFieldModifier", CreateNS_NiPSysVortexFieldModifier::Create);
    NiStream::RegisterLoader("BSStripParticleSystem", CreateNS_BSStripParticleSystem::Create);
    NiStream::RegisterLoader("BSStripPSysData", CreateNS_BSStripPSysData::Create);
    NiStream::RegisterLoader("BSPSysHavokUpdateModifier", CreateNS_BSPSysHavokUpdateModifier::Create);
    NiStream::RegisterLoader("BSPSysRecycleBoundModifier", CreateNS_BSPSysRecycleBoundModifier::Create);
    NiStream::RegisterLoader("BSPSysInheritVelocityModifier", CreateNS_BSPSysInheritVelocityModifier::Create);
}

void NiParticleSDM::Shutdown() {
    if (!ms_bInitialized)
        return;
    ms_bInitialized = false;
    NiStream::UnregisterLoader("NiMeshParticleSystem");
    NiStream::UnregisterLoader("NiMeshPSysData");
    NiStream::UnregisterLoader("NiParticleSystem");
    NiStream::UnregisterLoader("NiPSysAirFieldAirFrictionCtlr");
    NiStream::UnregisterLoader("NiPSysAirFieldInheritVelocityCtlr");
    NiStream::UnregisterLoader("NiPSysAirFieldModifier");
    NiStream::UnregisterLoader("NiPSysAirFieldSpreadCtlr");
    NiStream::UnregisterLoader("NiPSysAgeDeathModifier");
    NiStream::UnregisterLoader("NiPSysBombModifier");
    NiStream::UnregisterLoader("NiPSysBoundUpdateModifier");
    NiStream::UnregisterLoader("NiPSysBoxEmitter");
    NiStream::UnregisterLoader("NiPSysColliderManager");
    NiStream::UnregisterLoader("NiPSysColorModifier");
    NiStream::UnregisterLoader("NiPSysCylinderEmitter");
    NiStream::UnregisterLoader("NiPSysData");
    NiStream::UnregisterLoader("NiPSysDragFieldModifier");
    NiStream::UnregisterLoader("NiPSysDragModifier");
    NiStream::UnregisterLoader("NiPSysEmitterCtlr");
    NiStream::UnregisterLoader("NiPSysEmitterCtlrData");
    NiStream::UnregisterLoader("NiPSysEmitterDeclinationCtlr");
    NiStream::UnregisterLoader("NiPSysEmitterDeclinationVarCtlr");
    NiStream::UnregisterLoader("NiPSysEmitterInitialRadiusCtlr");
    NiStream::UnregisterLoader("NiPSysEmitterLifeSpanCtlr");
    NiStream::UnregisterLoader("NiPSysEmitterPlanarAngleCtlr");
    NiStream::UnregisterLoader("NiPSysEmitterPlanarAngleVarCtlr");
    NiStream::UnregisterLoader("NiPSysEmitterSpeedCtlr");
    NiStream::UnregisterLoader("NiPSysFieldAttenuationCtlr");
    NiStream::UnregisterLoader("NiPSysFieldMagnitudeCtlr");
    NiStream::UnregisterLoader("NiPSysFieldMaxDistanceCtlr");
    NiStream::UnregisterLoader("NiPSysGravityModifier");
    NiStream::UnregisterLoader("NiPSysGravityFieldModifier");
    NiStream::UnregisterLoader("NiPSysGravityStrengthCtlr");
    NiStream::UnregisterLoader("NiPSysGrowFadeModifier");
    NiStream::UnregisterLoader("NiPSysInitialRotAngleCtlr");
    NiStream::UnregisterLoader("NiPSysInitialRotAngleVarCtlr");
    NiStream::UnregisterLoader("NiPSysInitialRotSpeedCtlr");
    NiStream::UnregisterLoader("NiPSysInitialRotSpeedVarCtlr");
    NiStream::UnregisterLoader("NiPSysMeshEmitter");
    NiStream::UnregisterLoader("NiPSysMeshUpdateModifier");
    NiStream::UnregisterLoader("NiPSysModifierActiveCtlr");
    NiStream::UnregisterLoader("NiPSysPlanarCollider");
    NiStream::UnregisterLoader("NiPSysPositionModifier");
    NiStream::UnregisterLoader("NiPSysRadialFieldModifier");
    NiStream::UnregisterLoader("NiPSysResetOnLoopCtlr");
    NiStream::UnregisterLoader("NiPSysRotationModifier");
    NiStream::UnregisterLoader("NiPSysSpawnModifier");
    NiStream::UnregisterLoader("NiPSysSphereEmitter");
    NiStream::UnregisterLoader("NiPSysSphericalCollider");
    NiStream::UnregisterLoader("NiPSysTurbulenceFieldModifier");
    NiStream::UnregisterLoader("NiPSysUpdateCtlr");
    NiStream::UnregisterLoader("NiPSysVortexFieldModifier");
    NiStream::UnregisterLoader("BSPSysHavokUpdateModifier");
    NiStream::UnregisterLoader("BSPSysRecycleBoundModifier");
    NiStream::UnregisterLoader("BSPSysInheritVelocityModifier");
}
