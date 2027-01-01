#pragma once
#include "shared/formcomponents/tesform.h"
#include "shared/radiant_story/bgsstorymanagertreevisitor.h"

class BGSStoryManagerTreeForm;
class TESCondition;

class BGSStoryManagerTreeForm : public TESForm {
public:
    virtual unsigned int QChildCount() const;
    virtual BGSStoryManagerTreeForm * GetChild(unsigned int) const;
    virtual TESCondition * QConditions() = 0;
    virtual BGSStoryManagerTreeVisitor::VisitControl AcceptVisitor(BGSStoryManagerTreeVisitor &) = 0;
    BGSStoryManagerTreeForm();
    bool GetHasBeenVisited(unsigned int aiVisitorID);
    void SetHasBeenVisited(unsigned int aiVisitorID);
    void RevertLastVisitation(unsigned int aiVisitorID);
protected:
    unsigned int iLastVisitorID;  // 0x20
};
