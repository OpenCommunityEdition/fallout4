#pragma once
#include "havok/physics2012/dynamics/constraint/hkpconstraintlistener.h"

class hkpConstraintInstance;

namespace {

class bhkConstraintDisabler : public hkpConstraintListener {
    virtual void constraintAddedCallback(hkpConstraintInstance *);
};

}  // namespace `anonymous-namespace'
