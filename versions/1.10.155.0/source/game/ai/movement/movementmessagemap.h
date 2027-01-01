#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstfreelist.h"
#include "bscore/bststatichashmap.h"

class Actor;
class MovementMessage;

// Which member function of an actor handles a class of movement messages, for up to iMaxHandlers classes. Never allocates.
template <int iMaxHandlers>
class ActorMovementMessageMap {
public:
    struct IMessageHandlerWrapper {
        virtual ~IMessageHandlerWrapper() {}
        virtual BSContainer::ForEachResult operator()(Actor &arActor, const MovementMessage &arMessage) = 0;
    };

    template <class DerivedType>
    struct MessageHandlerWrapper : public IMessageHandlerWrapper {
        typedef BSContainer::ForEachResult (Actor::*DerivedTypeHandlerPtr)(const DerivedType &);

    private:
        MessageHandlerWrapper(const MessageHandlerWrapper<DerivedType> &apHandler);

    public:
        MessageHandlerWrapper(DerivedTypeHandlerPtr apHandler) : pHandler(apHandler) {}
        virtual BSContainer::ForEachResult operator()(Actor &arActor, const MovementMessage &arMessage) {
            return (arActor.*pHandler)(static_cast<const DerivedType &>(arMessage));
        }

    private:
        const MessageHandlerWrapper<DerivedType> &operator=(const MessageHandlerWrapper<DerivedType> &);

        DerivedTypeHandlerPtr pHandler;
    };

    // The place for a wrapper of any message class.
    struct RawMessageHandlerWrapperType {
        RawMessageHandlerWrapperType() {}

        typename std::aligned_storage<sizeof(MessageHandlerWrapper<MovementMessage>),
                                      std::alignment_of<MessageHandlerWrapper<MovementMessage> >::value>::type Buffer;
    };
    typedef BSTFreeListElem<RawMessageHandlerWrapperType> FreeListElem;

    ActorMovementMessageMap() {}

private:
    ActorMovementMessageMap(const ActorMovementMessageMap<iMaxHandlers> &);
    const ActorMovementMessageMap<iMaxHandlers> &operator=(const ActorMovementMessageMap<iMaxHandlers> &);

    static IMessageHandlerWrapper *GetHandlerWrapperFromFreeListElem(FreeListElem *apFreeListElem) {
        return reinterpret_cast<IMessageHandlerWrapper *>(&apFreeListElem->Elem());
    }

public:
    ~ActorMovementMessageMap() {}

    // Replaces the handler that the class has. Returns false without a handler, or without a place for it.
    template <class DerivedType>
    bool RegisterMessageHandler(BSContainer::ForEachResult (Actor::*apHandler)(const DerivedType &)) {
        bool bresult = false;
        if (apHandler) {
            UnregisterMessageHandler<DerivedType>();
            FreeListElem *pfreeElem;
            if (MessageTypeWrappers.Allocate(pfreeElem)) {
                new (&pfreeElem->Elem()) MessageHandlerWrapper<DerivedType>(apHandler);
                bresult = MessageTypeToMessageHandlerWrapperMap.SetAt(DerivedType::GetClassType(), pfreeElem);
            }
        }
        return bresult;
    }

    template <class DerivedType>
    bool UnregisterMessageHandler() {
        bool bret = false;
        FreeListElem *pprevElem;
        if (MessageTypeToMessageHandlerWrapperMap.RemoveAt(DerivedType::GetClassType(), pprevElem)) {
            MessageTypeWrappers.Deallocate(pprevElem);
            bret = true;
        }
        return bret;
    }

    BSContainer::ForEachResult ProcessMessage(Actor &arActor, const MovementMessage &arMessage) const {
        BSContainer::ForEachResult eret = BSContainer::Continue;
        FreeListElem *pprevElem;
        if (MessageTypeToMessageHandlerWrapperMap.GetAt(arMessage.GetType(), pprevElem) && pprevElem)
            eret = (*GetHandlerWrapperFromFreeListElem(pprevElem))(arActor, arMessage);
        return eret;
    }

private:
    BSTStaticFreeList<RawMessageHandlerWrapperType, iMaxHandlers> MessageTypeWrappers;
    typename BSTStaticHashMapBase<unsigned int, FreeListElem *, iMaxHandlers, BSTScatterTableDefaultHashPolicy>::HashMapType
        MessageTypeToMessageHandlerWrapperMap;
};
