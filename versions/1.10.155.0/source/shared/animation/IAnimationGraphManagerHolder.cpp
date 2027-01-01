#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/animation/ianimationgraphmanagerholder.local.h"

ResetVariableFunctor::ResetVariableFunctor(const IAnimationGraphManagerHolder &arHolder) : rHolder(arHolder), bSuccessful(true) {}

bool ResetVariableFunctor::QSuccess() {
    return bSuccessful;
}
