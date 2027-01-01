// The inline functions and templates of headers that the original's compiler wrote out for MagicCaster.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) EffectSetting;
class __declspec(dllexport) BGSExplosion;
class __declspec(dllexport) MagicItem;
class __declspec(dllexport) MagicItemDataCollector;
class __declspec(dllexport) BGSCastMagicEvent;

#include "game/magic/magicutilities.h"
#include "shared/events/bgsmiscevents.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/magicitem.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/bgsexplosion.h"

template unsigned int BGSStoryEventManager::AddEvent<BGSCastMagicEvent>(BGSCastMagicEvent const &);
