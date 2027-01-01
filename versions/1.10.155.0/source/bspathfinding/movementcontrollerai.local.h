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

namespace {

template <class T>
struct RegisterWithController {
private:
    RegisterWithController(const RegisterWithController<T> &);
public:
    RegisterWithController(IMovementControllerRegisterInterface &);
    BSContainer::ForEachResult operator()(T *);
private:
    const RegisterWithController<T> & operator=(const RegisterWithController<T> &);
    IMovementControllerRegisterInterface & rInterface;
};

struct AddAgentToArbiters {
    struct AddAgentToArbiter {
    private:
        AddAgentToArbiter(const AddAgentToArbiters::AddAgentToArbiter &);
    public:
        AddAgentToArbiter(MovementAgent *);
        BSContainer::ForEachResult operator()(MovementArbiter *);
    private:
        const AddAgentToArbiters::AddAgentToArbiter & operator=(const AddAgentToArbiters::AddAgentToArbiter &);
        BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount> spAgent;  // 0x0
    };
private:
    AddAgentToArbiters(const AddAgentToArbiters &);
public:
    AddAgentToArbiters(MovementControllerAI &, const BSScrapArray<BSTTuple<unsigned int, unsigned int> > &);
    BSContainer::ForEachResult operator()(MovementAgent *);
private:
    const AddAgentToArbiters & operator=(const AddAgentToArbiters &);
    MovementControllerAI & rMovementController;  // 0x0
    const BSScrapArray<BSTTuple<unsigned int, unsigned int> > & rArbitersA;  // 0x8
};

}  // namespace
