#pragma once
#include "bsmain/bspointerhandle.h"
#include "game/interface/uimessagedata.h"

class TESObjectDOOR;
class TESObjectREFR;

namespace {

class NormalDoorFadeCallback : public IFadeDoneCallback {
public:
    NormalDoorFadeCallback(TESObjectDOOR *, BSPointerHandle<TESObjectREFR> &);
    virtual void OnFadeComplete();
protected:
    TESObjectDOOR *pDoor;
    BSPointerHandle<TESObjectREFR> hDoorHandle;
};

class AutoDoorFadeCallback : public IFadeDoneCallback {
public:
    AutoDoorFadeCallback(BSPointerHandle<TESObjectREFR> &);
    virtual void OnFadeComplete();
protected:
    BSPointerHandle<TESObjectREFR> hAutoDoorHandle;
};

}
