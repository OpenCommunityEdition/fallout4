#pragma once
#include "havok/source/physics/physics/extensions/actions/easeconstraints/hknpeaseconstraintsaction.h"

class hknpBSWorld;
class hknpWorld;
struct hknpConstraintIdDiscriminant;
template <class T, int U, class V> struct hkHandle;

class hknpSafeEaseConstraintsAction : public hknpEaseConstraintsAction {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpSafeEaseConstraintsAction(hknpBSWorld * apWorld, const hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> * apIds, int apNumConstraintIds);
    virtual ~hknpSafeEaseConstraintsAction();
    void onConstraintDestroyedSignal(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>);
protected:
    hknpBSWorld * pWorld;  // 0x50
};
