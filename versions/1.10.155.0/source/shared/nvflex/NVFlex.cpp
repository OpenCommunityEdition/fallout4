#include "bscore/bscriticalsection.h"
#include "bscore/bstarray.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/setting.h"
#include "shared/nvflex/nvflex.local.h"
#include "shared/nvflex/simulation.h"

extern SettingT<INIPrefSettingCollection> bNVFlexEnable;
namespace NVFlex { extern bool disabled; }
extern const float default_collisionDistance;
extern const float default_maxSpeed;
extern const float default_radius;
extern const float default_sleepThreshold;
extern const float default_solidRestDistance;

SettingT<INIPrefSettingCollection> bNVFlexEnable("bNVFlexEnable:NVFlex", false);

namespace NVFlex {

float collisionDistance = default_collisionDistance;
float maxSpeed = default_maxSpeed;
float radius = default_radius;
float sleepThreshold = default_sleepThreshold;
float solidRestDistance = default_solidRestDistance;
BSTArray<NVFlex::Simulation *, BSTArrayHeapAllocator> sims;
BSTArray<NVFlex::SpawnDebrisEvent, BSTArrayHeapAllocator> debrisEvents;
BSTArray<NVFlex::SpawnExplosionEvent, BSTArrayHeapAllocator> explosionEvents;
BSTArray<NVFlex::SpawnCreatureEvent, BSTArrayHeapAllocator> creatureEvents;
BSCriticalSection critSec;
BSCriticalSection spawnCritSec;

bool IsEnabled() {
    return bNVFlexEnable.Bool() && !disabled;
}

void DebugDraw() {}

}  // namespace NVFlex
