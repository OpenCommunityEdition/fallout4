#pragma once
#include "bsmain/bspointerhandle.h"
#include "game/interface/uimessagedata.h"

class TESObjectDOOR;
class TESObjectREFR;
template <int T, int U> class BSUntypedPointerHandle;

namespace `anonymous-namespace' {

class NormalDoorFadeCallback : public IFadeDoneCallback {
public:
    NormalDoorFadeCallback(TESObjectDOOR *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &);
    virtual void OnFadeComplete();
protected:
    TESObjectDOOR * pDoor;  // 0x10
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDoorHandle;  // 0x18
};

class AutoDoorFadeCallback : public IFadeDoneCallback {
public:
    AutoDoorFadeCallback(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &);
    virtual void OnFadeComplete();
protected:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hAutoDoorHandle;  // 0x10
};

}  // namespace `anonymous-namespace'
