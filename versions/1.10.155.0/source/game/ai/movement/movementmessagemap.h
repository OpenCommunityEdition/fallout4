#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstfreelist.h"

class Actor;
class MovementMessage;
template <class T> struct BSTFreeListElem;
template <int T> class ActorMovementMessageMap;

template <int T>
class ActorMovementMessageMap {
public:
    struct IMessageHandlerWrapper {
        // TODO ~IMessageHandlerWrapper: DEPENDENT ~IMessageHandlerWrapper()
        virtual BSContainer::ForEachResult operator()(Actor &, const MovementMessage &) = 0;
    };
    template <class U>
    struct MessageHandlerWrapper : public ActorMovementMessageMap<16>::IMessageHandlerWrapper {
        typedef BSContainer::ForEachResult (Actor::*DerivedTypeHandlerPtr)(const U &);
    private:
        MessageHandlerWrapper(const ActorMovementMessageMap<16>::MessageHandlerWrapper<U> & apHandler);
    public:
        MessageHandlerWrapper(BSContainer::ForEachResult (Actor::*apHandler)(const U &));
        virtual BSContainer::ForEachResult operator()(Actor & arActor, const MovementMessage & arMessage);
    private:
        const ActorMovementMessageMap<16>::MessageHandlerWrapper<U> & operator=(const ActorMovementMessageMap<16>::MessageHandlerWrapper<U> &);
        BSContainer::ForEachResult (Actor::*pHandler)(const U &);
    };
    struct RawMessageHandlerWrapperType {
        // TODO RawMessageHandlerWrapperType: DEPENDENT RawMessageHandlerWrapperType()
        // TODO Buffer: its type differs between instantiations, such as ?
    };
    typedef BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType> FreeListElem;
    typedef ActorMovementMessageMap<16>::MessageHandlerWrapper<MovementMessage> ?$MessageHandlerWrapper@VMovementMessage@@;
    // TODO ActorMovementMessageMap: DEPENDENT ActorMovementMessageMap()
    // TODO ActorMovementMessageMap: DEPENDENT ActorMovementMessageMap(const ActorMovementMessageMap<T> &)
private:
    const ActorMovementMessageMap<T> & operator=(const ActorMovementMessageMap<T> &);
    static ActorMovementMessageMap<16>::IMessageHandlerWrapper * GetHandlerWrapperFromFreeListElem(BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType> * apFreeListElem);
    // TODO ~ActorMovementMessageMap: DEPENDENT ~ActorMovementMessageMap()
public:
    BSContainer::ForEachResult ProcessMessage(Actor & arActor, const MovementMessage & arMessage) const;
    // TODO MessageTypeToMessageHandlerWrapperMap: its type differs between instantiations, such as ?
private:
    BSTStaticFreeList<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType, T> MessageTypeWrappers;
};
