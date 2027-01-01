#include "bscore/bstarray.h"
#include "bsdevices/xprefsettings.h"
#include "sdk/nvidia/include/flex.h"
#include "shared/nvflex/callbacks.h"
#include "shared/nvflex/collisiongeometrycache.h"
#include "shared/nvflex/debrisrenderer.h"
#include "shared/nvflex/simulation.h"
#include "shared/tesforms/world/tesobjectcell.h"

namespace NVFlex {

SettingT<INIPrefSettingCollection> iQuality("iQuality:NVFlex", 2);
SettingT<INIPrefSettingCollection> fKillRadius0("fKillRadius0:NVFlex", 2000.0f);
SettingT<INIPrefSettingCollection> fKillRadius1("fKillRadius1:NVFlex", 3000.0f);
SettingT<INIPrefSettingCollection> fKillRadius2("fKillRadius2:NVFlex", 4000.0f);
SettingT<INIPrefSettingCollection> iMaxParticles0("iMaxParticles0:NVFlex", 6000);
SettingT<INIPrefSettingCollection> iMaxParticles1("iMaxParticles1:NVFlex", 16000);
SettingT<INIPrefSettingCollection> iMaxParticles2("iMaxParticles2:NVFlex", 32768);
SettingT<INIPrefSettingCollection> iMaxNeighbors0("iMaxNeighbors0:NVFlex", 32);
SettingT<INIPrefSettingCollection> iMaxNeighbors1("iMaxNeighbors1:NVFlex", 48);
SettingT<INIPrefSettingCollection> iMaxNeighbors2("iMaxNeighbors2:NVFlex", 64);

void Simulation::beginAddDebris(TESObjectCELL *cell) {
    renderer->BeginUpdateDebris(cell);
}

void Simulation::endAddDebris(TESObjectCELL *cell) {
    renderer->EndUpdateDebris(cell);
}

int Simulation::numCollisionShapes() const {
    return collisionGeometry.shapeFlags.QSize();
}

void Simulation::finalize(float dt) {
    updateInstances(dt);
}

void Simulation::prepareCallbackParameters() {
    predictBoundsCallbackParameters.dt = maxTimeStep;
    predictBoundsCallbackParameters.pad = parameters.mRadius;
    predictBoundsCallbackParameters.numBodies = instances.QSize();
}

}  // namespace NVFlex
