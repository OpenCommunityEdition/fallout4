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

namespace `anonymous-namespace' {

class PlayBinkFunctor : public GameScript::DelayFunctor {
    PlayBinkFunctor(const GameScript::`anonymous-namespace'::PlayBinkFunctor &);
public:
    PlayBinkFunctor(const BSFixedString &, bool, bool, bool, bool, bool, BSScript::IVirtualMachine *, unsigned int);
    PlayBinkFunctor();
    virtual BSScript::Variable operator()();
    virtual bool WantsRequeue() const;
    virtual bool IsLatent() const;
protected:
    virtual GameScript::DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    GameScript::`anonymous-namespace'::PlayBinkFunctor & operator=(const GameScript::`anonymous-namespace'::PlayBinkFunctor &);
public:
    static const GameScript::DelayFunctor::FunctorType eFunctorTypeC;
private:
    nsPlayBinkMenu::InitData MenuInitData;  // 0x10
    bool Started;  // 0x20
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 0x28
};

class FadeThenMainMenuCallback : public IFadeDoneCallback {
public:
    FadeThenMainMenuCallback();
    virtual void OnFadeComplete();
};

}  // namespace `anonymous-namespace'

}  // namespace GameScript
