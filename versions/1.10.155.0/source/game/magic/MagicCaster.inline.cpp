// The inline functions and templates of headers that the original's compiler wrote out for MagicCaster.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) EffectItem;
class __declspec(dllexport) EffectSetting;
class __declspec(dllexport) BGSProjectile;
class __declspec(dllexport) BGSExplosion;
class __declspec(dllexport) MagicItem;
class __declspec(dllexport) MagicItemDataCollector;
class __declspec(dllexport) BGSCastMagicEvent;
class __declspec(dllexport) TESRace;

#include "game/magic/magicutilities.h"
#include "shared/events/bgsmiscevents.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/magicitem.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/objects/bgsexplosion.h"
#include "shared/tesforms/objects/bgsprojectile.h"

template unsigned int BGSStoryEventManager::AddEvent<BGSCastMagicEvent>(BGSCastMagicEvent const &);
