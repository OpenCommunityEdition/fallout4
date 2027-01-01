#pragma once
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptdelayfunctor.h"

class BSStorage;

namespace BSScript {
class IVirtualMachine;
class Variable;
}

namespace GameScript {

namespace {

class SendPlayerToJailFunctor : public DelayFunctor {
    SendPlayerToJailFunctor(const SendPlayerToJailFunctor &);
public:
    SendPlayerToJailFunctor(unsigned int, bool, bool, BSScript::IVirtualMachine *, unsigned int);
    SendPlayerToJailFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    SendPlayerToJailFunctor &operator=(const SendPlayerToJailFunctor &);
public:
    static const DelayFunctor::FunctorType eFunctorTypeC;
private:
    static const unsigned char bRemoveItemsFlag;
    static const unsigned char bRealJailFlag;
    unsigned int uiFactionFormID;
    unsigned char bFlags;
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
};

}  // namespace

}  // namespace GameScript
