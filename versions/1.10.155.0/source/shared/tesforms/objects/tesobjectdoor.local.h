#pragma once
#include "bsmain/bspointerhandle.h"
#include "game/interface/uimessagedata.h"

class TESObjectDOOR;
class TESObjectREFR;
template <int T, int U> class BSUntypedPointerHandle;

namespace {

class NormalDoorFadeCallback : public IFadeDoneCallback {
public:
    NormalDoorFadeCallback(TESObjectDOOR *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &);
    virtual void OnFadeComplete();
protected:
    TESObjectDOOR *pDoor;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDoorHandle;
};

class AutoDoorFadeCallback : public IFadeDoneCallback {
public:
    AutoDoorFadeCallback(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &);
    virtual void OnFadeComplete();
protected:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hAutoDoorHandle;
};

}
