// The inline functions and templates of headers that the original's compiler wrote out for Projectile.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiPoint3A;
class __declspec(dllexport) BGSProjectile;
class __declspec(dllexport) TESObjectWEAP;
class __declspec(dllexport) MagicItemTraversalFunctor;
class __declspec(dllexport) BGSImpactData;
class __declspec(dllexport) BGSTriggerMineExplosionEvent;
class __declspec(dllexport) BGSDecalGroup;
class __declspec(dllexport) BSMagicShaderParticles;

#include "bscore/bstsingleton.h"
#include "bsdevices/xprefsettings.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "shared/events/bgscombatevents.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/magic/magicitemtraversalfunctor.h"
#include "shared/misc/bgsdecalmanager.h"
#include "shared/misc/bsclonepool.h"
#include "shared/misc/bsmagicshaderparticles.h"
#include "shared/tesforms/gameplay/bgsimpactdata.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"
#include "shared/tesforms/objects/bgsexplosion.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#include "shared/tesforms/objects/tesobjectweap.h"

template unsigned int BGSStoryEventManager::AddEvent<BGSTriggerMineExplosionEvent>(BGSTriggerMineExplosionEvent const &);
template bool BGSLoadGameBuffer::LoadFormID<BGSExplosion>(BGSExplosion *&);
template bool BGSLoadGameBuffer::LoadFormID<BGSMaterialType>(BGSMaterialType *&);
template BSClonePools * BSTSingletonSDMOpStaticBuffer<BSClonePools>::Create();
template void BSTSingletonSDMOpStaticBuffer<BSClonePools>::Destroy(BSClonePools *);
template void BSTSingletonSDM<BSClonePools, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSClonePools, BSTSingletonSDMOpStaticBuffer<BSClonePools>>>::InitSDM();
template void BSTSingletonSDM<BSClonePools, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSClonePools, BSTSingletonSDMOpStaticBuffer<BSClonePools>>>::KillSDM();
template void * BSTSingletonSDMOpStaticBuffer<BSClonePools>::QBuffer();
template unsigned __int64 hkPadSpu<unsigned __int64>::val() const;
