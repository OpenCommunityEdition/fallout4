#pragma once
#include "bssystem/bstsmartpointer.h"

class BSStorage;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class Variable; }
namespace GameScript { class DelayFunctor; class DelayFunctorFactory; template <class T, int U> class ConcreteDelayFunctorFactory; }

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
    virtual GameScript::DelayFunctor::FunctorType GetType() const = 0;
    virtual bool SaveImpl(BSStorage &) const = 0;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &) = 0;
private:
    DelayFunctor(const GameScript::DelayFunctor & auiStackID);
public:
    DelayFunctor(unsigned int auiStackID);
    unsigned int QStackID() const;
    bool Save(BSStorage & arStorage) const;
    static bool LoadAndCreate(const BSStorage & aStorage, unsigned int aScriptSaveVersion, BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> & arspNewFunctor, bool & arDataValid);
private:
    bool Load(const BSStorage & aStorage, unsigned int aScriptSaveVersion, bool & arDataValid);
    GameScript::DelayFunctor & operator=(const GameScript::DelayFunctor &);
    unsigned int uiStackID;  // 0xc
};

class DelayFunctorFactory {
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual GameScript::DelayFunctor::FunctorType GetFunctorType() const = 0;
    DelayFunctorFactory();
    static GameScript::DelayFunctorFactory * GetFactory(GameScript::DelayFunctor::FunctorType aeType);
protected:
    static void RegisterFactory(GameScript::DelayFunctor::FunctorType aeType, GameScript::DelayFunctorFactory * apFactory);
    static void UnregisterFactory(GameScript::DelayFunctor::FunctorType aeType);
};

template <class T, int U>
class ConcreteDelayFunctorFactory : public GameScript::DelayFunctorFactory {
    ConcreteDelayFunctorFactory(const GameScript::ConcreteDelayFunctorFactory<T, U> &);
public:
    ConcreteDelayFunctorFactory();
    virtual ~ConcreteDelayFunctorFactory();
    virtual void Create(BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> & apNewObj) const;
    virtual GameScript::DelayFunctor::FunctorType GetFunctorType() const;
private:
    GameScript::ConcreteDelayFunctorFactory<T, U> & operator=(const GameScript::ConcreteDelayFunctorFactory<T, U> &);
};

}  // namespace GameScript
