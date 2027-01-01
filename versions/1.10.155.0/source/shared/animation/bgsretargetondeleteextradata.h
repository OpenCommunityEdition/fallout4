#pragma once
#include "bsmain/bspointerhandle.h"
#include "gamebryo/corelibs/nimain/niextradata.h"

class BSFixedString;
class TESObjectREFR;
template <int T, int U> class BSUntypedPointerHandle;

class BGSRetargetOnDeleteExtraData : public NiExtraData {
public:
    BGSRetargetOnDeleteExtraData(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > & arhObjectToRetarget);
    virtual ~BGSRetargetOnDeleteExtraData();
    virtual bool IsStreamable() const;
    virtual bool IsCloneable() const;
    void SkipRetarget();
    static const BSFixedString RetargetExtraName;
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hObjectToRetarget;  // 0x18
    bool bShouldRetarget;  // 0x1c
};
