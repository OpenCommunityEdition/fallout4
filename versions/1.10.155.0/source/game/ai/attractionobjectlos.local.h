#pragma once
#include "bsmain/bspointerhandle.h"
#include "game/ai/aitimer.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"

class Actor;
class TESObjectREFR;
template <int T, int U> class BSUntypedPointerHandle;

namespace AttractionObjectLOSUtils {

class CacheEntry : public NiRefObject {
public:
    CacheEntry(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahOwner, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hOwner;  // 0x10
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x14
    AITimeStamp fExpiration;  // 0x18
    bool bVisible;  // 0x1c
    bool bQueued;  // 0x1d
};

}  // namespace AttractionObjectLOSUtils
