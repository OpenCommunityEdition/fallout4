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
#ifdef BETAVERSION
    TESQuest *QDebugQuest() const { return pDebugQuest; }
    void SetDebugQuest(TESQuest *apQuest, unsigned int auiCount) {
        pDebugQuest = apQuest;
        uiDebugCount = auiCount;
    }
    void DecDebugQuest() {
        if (--uiDebugCount == 0)
            pDebugQuest = 0;
    }
#endif
protected:
#ifdef BETAVERSION
    TESQuest * pDebugQuest;  // 0x68
    unsigned int uiDebugCount;  // 0x70
#endif
    const BGSRegisteredStoryEvent * pEvent;  // 0x60
};
