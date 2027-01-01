#pragma once
#include "shared/radiant_story/bgsstorymanagerbranchnode.h"

class BGSRegisteredStoryEvent;
class TESFile;

class BGSStoryManagerEventNode : public BGSStoryManagerBranchNode {
public:
    BGSStoryManagerEventNode();
    virtual ~BGSStoryManagerEventNode() { BGSStoryManagerNodeBase::ClearData(); }
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    virtual const char * GetFormEditorID() const;
    const BGSRegisteredStoryEvent *QEvent() const { return pEvent; }
    void SetEvent(const BGSRegisteredStoryEvent *apEvent) { pEvent = apEvent; }
protected:
    const BGSRegisteredStoryEvent * pEvent;  // 0x60
};
