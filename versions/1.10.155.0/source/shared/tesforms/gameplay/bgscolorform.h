#pragma once
#include "shared/ai/tescondition.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"

class TESFile;

class BGSColorForm : public TESForm, public TESFullName {
public:
    BGSColorForm();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void InitItemImpl();
    virtual bool Load(TESFile *apFile);
    unsigned int QColor() const { return (uiFlags & 0x2) ? 0 : uiColor; }
    void SetColor(unsigned int);
    float QRemappingIndex() const {
        if ((uiFlags & 2) != 0)
            return fRemappingIndex;
        return FLT_MAX;
    }
    void SetRemappingIndex(float);
    bool QPlayable() const { return uiFlags & 1; }
    void SetPlayable(bool);
    bool QIsRemappingIndex() const { return (uiFlags & 2) > 0; }
    bool QUsesExtendedLUT() const;
    void SetUsesExtendLUT(bool);
    const TESCondition &QConditions() const { return Conditions; }
protected:
    union {
        unsigned int uiColor;
        float fRemappingIndex;
    };
    TESCondition Conditions;
    unsigned int uiFlags;
};
