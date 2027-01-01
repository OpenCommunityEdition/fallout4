#pragma once
#include "shared/formcomponents/tesform.h"
#include "shared/radiant_story/bgsstorymanagertreevisitor.h"

class BGSStoryManagerTreeForm;
class TESCondition;

class BGSStoryManagerTreeForm : public TESForm {
public:
    virtual unsigned int QChildCount() const { return 0; }
    virtual BGSStoryManagerTreeForm *GetChild(unsigned int) const { return 0; }
    virtual TESCondition * QConditions() = 0;
    virtual BGSStoryManagerTreeVisitor::VisitControl AcceptVisitor(BGSStoryManagerTreeVisitor &) = 0;
    BGSStoryManagerTreeForm() : iLastVisitorID(0) {}
    bool GetHasBeenVisited(unsigned int aiVisitorID) { return iLastVisitorID == aiVisitorID; }
    void SetHasBeenVisited(unsigned int aiVisitorID) { iLastVisitorID = aiVisitorID; }
    void RevertLastVisitation(unsigned int aiVisitorID) { iLastVisitorID = aiVisitorID - 1; }
protected:
    unsigned int iLastVisitorID;  // 0x20
};
