#pragma once
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptdelayfunctor.h"

class BSStorage;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class IVirtualMachine; class Variable; }

namespace GameScript {

namespace `anonymous-namespace' {

class SendPlayerToJailFunctor : public GameScript::DelayFunctor {
    SendPlayerToJailFunctor(const GameScript::`anonymous-namespace'::SendPlayerToJailFunctor &);
public:
    SendPlayerToJailFunctor(unsigned int, bool, bool, BSScript::IVirtualMachine *, unsigned int);
    SendPlayerToJailFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual GameScript::DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    GameScript::`anonymous-namespace'::SendPlayerToJailFunctor & operator=(const GameScript::`anonymous-namespace'::SendPlayerToJailFunctor &);
public:
    static const GameScript::DelayFunctor::FunctorType eFunctorTypeC;
private:
    static const unsigned char bRemoveItemsFlag;
    static const unsigned char bRealJailFlag;
    unsigned int uiFactionFormID;  // 0x10
    unsigned char bFlags;  // 0x14
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 0x18
};

}  // namespace `anonymous-namespace'

}  // namespace GameScript
