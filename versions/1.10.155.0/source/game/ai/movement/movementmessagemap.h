#pragma once
#include "bscore/bsassert.h"
#include "bscore/bscoremessage.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstfreelist.h"
#include "bscore/bststatichashmap.h"
#include "bspathfinding/movementmessage.h"

class Actor;
class MovementMessage;

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\ai\\Movement/MovementMessageMap.h"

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
            BSASSERT(120, arMessage.GetMessageType() == DerivedType::GetClassType(), "Wrong message type");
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
        if (apHandler) {
            UnregisterMessageHandler<DerivedType>();
            FreeListElem *pfreeElem;
            if (MessageTypeWrappers.Allocate(pfreeElem)) {
                new (&pfreeElem->Elem()) MessageHandlerWrapper<DerivedType>(apHandler);
                return MessageTypeToMessageHandlerWrapperMap.SetAt(DerivedType::GetClassType(), pfreeElem);
            }

            BSWARNING(WARN_PATHFINDING,
                      "Could not allocate freelist memory for this movement message handler. Do we need to increase the size of the map "
                      "(currently %u)?",
                      iMaxHandlers);
        } else {
            BSWARNING(WARN_PATHFINDING, "Attempting to register a nullptr handler, you should use UnregisterMessageHandler() instead");
        }

        return false;
    }

    template <class DerivedType>
    bool UnregisterMessageHandler() {
        FreeListElem *pprevElem = nullptr;
        bool bret = MessageTypeToMessageHandlerWrapperMap.RemoveAt(DerivedType::GetClassType(), pprevElem);
        if (bret)
            MessageTypeWrappers.Deallocate(pprevElem);
        return bret;
    }

    BSContainer::ForEachResult ProcessMessage(Actor &arActor, const MovementMessage &arMessage) const {
        BSContainer::ForEachResult eret = BSContainer::Continue;
        FreeListElem *pprevElem;
        if (MessageTypeToMessageHandlerWrapperMap.GetAt(arMessage.GetMessageType(), pprevElem)) {
            if (pprevElem) {
                eret = (*GetHandlerWrapperFromFreeListElem(pprevElem))(arActor, arMessage);
            } else {
                BSASSERT(255, false, "nullptr Wrapper in the Movement Message Map");
            }
        }
        return eret;
    }

private:
    BSTStaticFreeList<RawMessageHandlerWrapperType, iMaxHandlers> MessageTypeWrappers;
    typename BSTStaticHashMapBase<unsigned int, FreeListElem *, iMaxHandlers, BSTScatterTableDefaultHashPolicy>::HashMapType
        MessageTypeToMessageHandlerWrapperMap;
};
