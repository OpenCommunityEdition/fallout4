#pragma once
#include "bscore/bscoretypes.h"
#include "bssystem/bstsmartpointer.h"

class IMovementControllerRegisterInterface;
class MovementAgent;
class MovementArbiter;
class MovementControllerAI;
template <class T, class U> struct BSTTuple;
template <class T> class BSScrapArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

namespace `anonymous-namespace' {

template <class T>
struct RegisterWithController {
private:
    RegisterWithController(const `anonymous-namespace'::RegisterWithController<T> &);
public:
    RegisterWithController(IMovementControllerRegisterInterface &);
    BSContainer::ForEachResult operator()(T *);
private:
    const `anonymous-namespace'::RegisterWithController<T> & operator=(const `anonymous-namespace'::RegisterWithController<T> &);
    IMovementControllerRegisterInterface & rInterface;
};

struct AddAgentToArbiters {
    struct AddAgentToArbiter {
    private:
        AddAgentToArbiter(const `anonymous-namespace'::AddAgentToArbiters::AddAgentToArbiter &);
    public:
        AddAgentToArbiter(MovementAgent *);
        BSContainer::ForEachResult operator()(MovementArbiter *);
    private:
        const `anonymous-namespace'::AddAgentToArbiters::AddAgentToArbiter & operator=(const `anonymous-namespace'::AddAgentToArbiters::AddAgentToArbiter &);
        BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount> spAgent;  // 0x0
    };
private:
    AddAgentToArbiters(const `anonymous-namespace'::AddAgentToArbiters &);
public:
    AddAgentToArbiters(MovementControllerAI &, const BSScrapArray<BSTTuple<unsigned int, unsigned int> > &);
    BSContainer::ForEachResult operator()(MovementAgent *);
private:
    const `anonymous-namespace'::AddAgentToArbiters & operator=(const `anonymous-namespace'::AddAgentToArbiters &);
    MovementControllerAI & rMovementController;  // 0x0
    const BSScrapArray<BSTTuple<unsigned int, unsigned int> > & rArbitersA;  // 0x8
};

}  // namespace `anonymous-namespace'
