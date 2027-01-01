#pragma once
#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/tesform.h"

class TESFile;

class BGSAttractionRule : public TESForm {
public:
    struct ATTRACTION_RULE_DATA_OLD {
        ATTRACTION_RULE_DATA_OLD();
        float fRadius;  // 0x0
        float fMinDelay;  // 0x4
        float fMaxDelay;  // 0x8
    };
    struct ATTRACTION_RULE_DATA {
        ATTRACTION_RULE_DATA();
        float fRadius;  // 0x0
        float fMinDelay;  // 0x4
        float fMaxDelay;  // 0x8
        bool bRequiresLOS;  // 0xc
        bool bCombatTarget;  // 0xd
    };
    BGSAttractionRule();
    virtual ~BGSAttractionRule();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile * apFile);
    float QRadius() const;
    float QMinDelay() const;
    float QMaxDelay() const;
    bool QRequiresLOS() const;
    bool QCombatTarget() const;
    virtual bool SetFormEditorID(const char *);
    virtual const char * GetFormEditorID() const;
    static const unsigned int uiTypeID;
protected:
    BGSAttractionRule::ATTRACTION_RULE_DATA Data;  // 0x20
private:
    BSFixedString cFormEditorID;  // 0x30
};
