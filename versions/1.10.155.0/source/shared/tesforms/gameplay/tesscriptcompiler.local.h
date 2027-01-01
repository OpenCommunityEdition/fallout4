#pragma once
#include "bscore/bscoretypes.h"
#include "bspathfinding/movementlargedelta.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/objects/tesobjectdef.h"


namespace `anonymous-namespace' {

struct FindObjectTypeHelper : public IFormFactory::IFactoryVisitor {
    FindObjectTypeHelper(const char *);
    virtual BSContainer::ForEachResult VisitFactory(const IFormFactory &);
    const char * pTextToMatch;  // 0x8
    OBJECT_TYPE eType;  // 0x10
};

struct FindMovementIdleEnumHelper : public MovementLargeDelta::IEnumVisitor {
private:
    FindMovementIdleEnumHelper(const `anonymous-namespace'::FindMovementIdleEnumHelper &);
public:
    FindMovementIdleEnumHelper(const char *);
    virtual BSContainer::ForEachResult operator()(const MovementLargeDelta::DesiredState &);
    virtual BSContainer::ForEachResult operator()(const MovementLargeDelta::CurrentState &);
private:
    `anonymous-namespace'::FindMovementIdleEnumHelper & operator=(const `anonymous-namespace'::FindMovementIdleEnumHelper &);
public:
    MovementLargeDelta::CurrentState MatchedFromState;  // 0x8
    MovementLargeDelta::DesiredState MatchedToState;  // 0x10
    const char * pTextToMatch;  // 0x18
    bool bMatched;  // 0x20
};

}  // namespace `anonymous-namespace'
