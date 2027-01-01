#pragma once
#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/tesform.h"

class TESFile;

class BGSAttractionRule : public TESForm {
public:
    struct ATTRACTION_RULE_DATA_OLD {
        ATTRACTION_RULE_DATA_OLD() : fRadius(0.0f), fMinDelay(0.0f), fMaxDelay(0.0f) {}
        float fRadius;
        float fMinDelay;
        float fMaxDelay;
    };
    struct ATTRACTION_RULE_DATA {
        ATTRACTION_RULE_DATA() : fRadius(0.0f), fMinDelay(0.0f), fMaxDelay(0.0f), bRequiresLOS(false), bCombatTarget(false) {}
        float fRadius;
        float fMinDelay;
        float fMaxDelay;
        bool bRequiresLOS;
        bool bCombatTarget;
    };
    BGSAttractionRule();
    virtual ~BGSAttractionRule();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile *apFile);
    float QRadius() const { return Data.fRadius; }
    float QMinDelay() const { return Data.fMinDelay; }
    float QMaxDelay() const { return Data.fMaxDelay; }
    bool QRequiresLOS() const { return Data.bRequiresLOS; }
    bool QCombatTarget() const { return Data.bCombatTarget; }
#ifndef BETAVERSION
    virtual bool SetFormEditorID(const char *apEditorID) {
        cFormEditorID = BSFixedString(apEditorID);
        return true;
    }
    virtual const char *GetFormEditorID() const { return cFormEditorID.QString(); }
#endif
    static const unsigned int uiTypeID = AORU_ID;
protected:
    BGSAttractionRule::ATTRACTION_RULE_DATA Data;
private:
#ifndef BETAVERSION
    BSFixedString cFormEditorID;
#endif
};
