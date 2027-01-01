#pragma once
#include "havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactsolversetup.h"
#include "havok/physics/physics/dynamics/solver/mxjacobiansorter/hknpmxjacobiansorter.h"

template <int T> struct hknpMxContactJacobianBase;

namespace hknpContactSolverInternal {

class BuildContext {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpMxJacobianSorter m_sorter;  // 0x0
    unsigned int m_bodyIdHashCode;  // 0x820
    hknpMxContactJacobianBase<1> * m_mxJac;  // 0x828
    hknpMxContactJacobianBase<1> * m_mxJacOnPpu;  // 0x830
    int m_mxJacIdx;  // 0x838
    hknpMxContactSolverSetup::BuildConfig m_buildConfig;  // 0x840
};

}  // namespace hknpContactSolverInternal
