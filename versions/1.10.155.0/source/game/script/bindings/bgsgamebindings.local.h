#pragma once
#include "bssystem/bstsmartpointer.h"
#include "game/interface/menus/playbinkmenu.h"
#include "game/interface/uimessagedata.h"
#include "game/script/bgsgamescriptdelayfunctor.h"

class BSFixedString;
class BSStorage;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class IVirtualMachine; class Variable; }

namespace GameScript {

namespace {

class PlayBinkFunctor : public DelayFunctor {
    PlayBinkFunctor(const PlayBinkFunctor &);
public:
    PlayBinkFunctor(const BSFixedString &, bool, bool, bool, bool, bool, BSScript::IVirtualMachine *, unsigned int);
    PlayBinkFunctor();
    virtual BSScript::Variable operator()();
    virtual bool WantsRequeue() const;
    virtual bool IsLatent() const;
protected:
    virtual DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    PlayBinkFunctor &operator=(const PlayBinkFunctor &);
public:
    static const DelayFunctor::FunctorType eFunctorTypeC;
private:
    nsPlayBinkMenu::InitData MenuInitData;
    bool Started;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
};

class FadeThenMainMenuCallback : public IFadeDoneCallback {
public:
    FadeThenMainMenuCallback();
    virtual void OnFadeComplete();
};

}  // namespace

}  // namespace GameScript
