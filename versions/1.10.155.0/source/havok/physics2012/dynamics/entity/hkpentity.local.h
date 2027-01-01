#pragma once

class hkpConstraintInstance;
class hkpEntity;

namespace {

class cmpLessConstraint {
public:
    cmpLessConstraint(const hkpEntity *);
    bool operator()(hkpConstraintInstance *, hkpConstraintInstance *);
    const hkpEntity *m_thisEntity;
};

}  // namespace `anonymous-namespace'
