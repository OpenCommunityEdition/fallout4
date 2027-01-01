#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactsolversetup.h"
#include "havok/physics/physics/dynamics/solver/mxjacobiansorter/hknpmxjacobiansorter.h"

template <int SIZE> struct hknpMxContactJacobianBase;

namespace hknpContactSolverInternal {

class BuildContext {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BuildContext);
    hknpMxJacobianSorter m_sorter;
    unsigned int m_bodyIdHashCode;
    hknpMxContactJacobianBase<1> *m_mxJac;
    hknpMxContactJacobianBase<1> *m_mxJacOnPpu;
    int m_mxJacIdx;
    hknpMxContactSolverSetup::BuildConfig m_buildConfig;
};

}  // namespace hknpContactSolverInternal
