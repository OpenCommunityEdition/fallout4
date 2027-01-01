#pragma once
#include "bscore/bscoretypes.h"
#include "bspathfinding/movementlargedelta.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/objects/tesobjectdef.h"


namespace {

struct FindObjectTypeHelper : public IFormFactory::IFactoryVisitor {
    FindObjectTypeHelper(const char *);
    virtual BSContainer::ForEachResult VisitFactory(const IFormFactory &);
    const char *pTextToMatch;
    OBJECT_TYPE eType;
};

struct FindMovementIdleEnumHelper : public MovementLargeDelta::IEnumVisitor {
private:
    FindMovementIdleEnumHelper(const FindMovementIdleEnumHelper &);
public:
    FindMovementIdleEnumHelper(const char *);
    virtual BSContainer::ForEachResult operator()(const MovementLargeDelta::DesiredState &);
    virtual BSContainer::ForEachResult operator()(const MovementLargeDelta::CurrentState &);
private:
    FindMovementIdleEnumHelper &operator=(const FindMovementIdleEnumHelper &);
public:
    MovementLargeDelta::CurrentState MatchedFromState;
    MovementLargeDelta::DesiredState MatchedToState;
    const char *pTextToMatch;
    bool bMatched;
};

}
