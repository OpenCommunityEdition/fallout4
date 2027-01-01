#pragma once
#include "bssystem/bstsmartpointer.h"

class BSStorage;
namespace BSScript { class Variable; }
namespace GameScript { class DelayFunctor; class DelayFunctorFactory; }

namespace GameScript {

class DelayFunctor : public BSIntrusiveRefCounted {
public:
    enum FunctorType {
        FUNCTOR_MOVE_TO,
        FUNCTOR_MOVE_TO_OWN_EDITOR_LOC,
        FUNCTOR_DAMAGE_OBJECT,
        FUNCTOR_ENABLE,
        FUNCTOR_DISABLE,
        FUNCTOR_DELETE,
        FUNCTOR_SET_POSITION,
        FUNCTOR_SET_ANGLE,
        FUNCTOR_SET_MOTION_TYPE,
        FUNCTOR_NON_LATENT_DELETE,
        FUNCTOR_MOVE_TO_PACK_LOC,
        FUNCTOR_SET_SCALE,
        FUNCTOR_DROP_OBJECT,
        FUNCTOR_ATTACH_ASH_PILE,
        UNUSED_FUNCTOR_ADD_REMOVE_CONSTRAINT,
        FUNCTOR_ADD_REMOVE_RAGDOLL,
        FUNCTOR_APPLY_HAVOK_IMPULSE,
        FUNCTOR_RESET_REFR,
        FUNCTOR_SEND_PLAYER_TO_JAIL,
        FUNCTOR_ADD_ITEM,
        FUNCTOR_RESURRECT,
        FUNCTOR_CAST,
        FUNCTOR_SCROLL_CAST,
        FUNCTOR_REMOVE_ITEM,
        FUNCTOR_WAIT_FOR_3D,
        FUNCTOR_PLAY_BINK,
        FUNCTOR_MOVE_TO_NEAREST_NAVMESH,
        FUNCTOR_CLEAR_DESTRUCTION,
        FUNCTOR_WAIT_FOR_RESOURCE_RECALC,
        FUNCTOR_REMOVE_COMPONENT,
        FUNCTOR_DROP_REF,
        FUNCTOR_COUNT,
    };
    virtual ~DelayFunctor();
    virtual BSScript::Variable operator()() = 0;
    virtual bool IsLatent() const = 0;
    virtual bool WantsRequeue() const;
protected:
    virtual FunctorType GetType() const = 0;
    virtual bool SaveImpl(BSStorage &) const = 0;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &) = 0;
private:
    DelayFunctor(const DelayFunctor &auiStackID);
public:
    DelayFunctor(unsigned int auiStackID) : uiStackID(auiStackID) {}
    unsigned int QStackID() const { return uiStackID; }
    bool Save(BSStorage &arStorage) const;
    static bool LoadAndCreate(const BSStorage &aStorage, unsigned int aScriptSaveVersion, BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount> &arspNewFunctor, bool &arDataValid);
private:
    bool Load(const BSStorage &aStorage, unsigned int aScriptSaveVersion, bool &arDataValid);
    DelayFunctor &operator=(const DelayFunctor &);
    unsigned int uiStackID;
};

class DelayFunctorFactory {
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual DelayFunctor::FunctorType GetFunctorType() const = 0;
    DelayFunctorFactory() {  }
    static DelayFunctorFactory *GetFactory(DelayFunctor::FunctorType aeType);
protected:
    static void RegisterFactory(DelayFunctor::FunctorType aeType, DelayFunctorFactory *apFactory);
    static void UnregisterFactory(DelayFunctor::FunctorType aeType);
};

// Makes the functors of one type when they are loaded from a save game.
template <class T, int iFunctorType>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory {
public:
    ConcreteDelayFunctorFactory() {
        RegisterFactory(static_cast<DelayFunctor::FunctorType>(iFunctorType), this);
    }

    virtual ~ConcreteDelayFunctorFactory() {
        UnregisterFactory(static_cast<DelayFunctor::FunctorType>(iFunctorType));
    }

    virtual void Create(BSTSmartPointer<DelayFunctor> &apNewObj) const {
        apNewObj = new T;
    }

    virtual DelayFunctor::FunctorType GetFunctorType() const {
        return static_cast<DelayFunctor::FunctorType>(iFunctorType);
    }

private:
    ConcreteDelayFunctorFactory(const ConcreteDelayFunctorFactory<T, iFunctorType> &);
    ConcreteDelayFunctorFactory<T, iFunctorType> &operator=(const ConcreteDelayFunctorFactory<T, iFunctorType> &);
};

}  // namespace GameScript
