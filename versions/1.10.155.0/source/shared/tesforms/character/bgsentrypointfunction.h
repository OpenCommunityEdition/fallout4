#pragma once
#include "bscore/bsstring.h"
#include "shared/misc/bgslocalizedstring.h"

class ActorValueInfo;
class BGSEntryPointFunctionData;
class BGSPerk;
class BGSPerkEntry;
class SpellItem;
class TESFile;
class TESForm;
class TESLevItem;
class TESObjectREFR;

class BGSEntryPointFunction {
public:
    enum ENTRY_POINT_FUNCTION {
        NONE,
        SET_VALUE,
        ADD_VALUE,
        MULTIPLY_VALUE,
        ADD_RANGE_TO_VALUE,
        ADD_ACTOR_VALUE_MULT,
        ABSOLUTE_VALUE,
        NEGATIVE_ABSOLUTE_VALUE,
        ADD_LEVELED_LIST_TO_TARGET,
        ADD_ACTIVATE_CHOICE,
        SELECT_SPELL,
        SET_BOOLEAN_GRAPH_VARIABLE,
        SET_TO_ACTOR_VALUE_MULT,
        MULTIPLY_ACTOR_VALUE_MULT,
        MULTIPLY_ONE_PLUS_ACTOR_VALUE_MULT,
        SET_TEXT,
        ENTRY_POINT_FUNCTION_COUNT,
    };
    enum ENTRY_POINT_FUNCTION_TYPE {
        VALUE_FUNCTION,
        LEVELED_LIST_FUNCTION,
        ACTIVATE_FUNCTION,
        SPECIAL_FUNCTION,
        SELECT_SPELL_FUNCTION,
        SET_BOOLEAN_GRAPH_VARIABLE_FUNCTION,
        SET_TEXT_FUNCTION,
        ENTRY_POINT_FUNCTION_TYPE_COUNT,
    };
    struct EntryPointFunction {
        const char *pFunctionName;
        BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE eFunctionType;
        void (*pFunction)(TESObjectREFR *, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE, unsigned char, void **, void *);
    };
    static void ExecuteFunction(BGSEntryPointFunction::ENTRY_POINT_FUNCTION aeFunction, TESObjectREFR *apPerkOwner,
                                BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount,
                                void **apFunctionArgument, void *apData);
    static unsigned int GetArgumentCount(BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType) {
        return EntryPointFunctionTypeArgumentCount[aeFunctionType];
    }
    static const char *GetFunctionName(BGSEntryPointFunction::ENTRY_POINT_FUNCTION);
    static BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE GetFunctionType(BGSEntryPointFunction::ENTRY_POINT_FUNCTION);
protected:
    static bool CheckFunctionArguments(BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeExpectedFunctionType,
                                       unsigned char acExpectedFunctionData, TESObjectREFR *apPerkOwner,
                                       BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount,
                                       void **apFunctionArgument, void *apData);
    static void SetValueFunction(TESObjectREFR *apPerkOwner, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType,
                                 unsigned char acArgumentCount, void **apFunctionArgument, void *apData);
    static void AddValueFunction(TESObjectREFR *apPerkOwner, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType,
                                 unsigned char acArgumentCount, void **apFunctionArgument, void *apData);
    static void MultiplyValueFunction(TESObjectREFR *apPerkOwner, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType,
                                      unsigned char acArgumentCount, void **apFunctionArgument, void *apData);
    static void AddRangeToValueFunction(TESObjectREFR *apPerkOwner, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType,
                                        unsigned char acArgumentCount, void **apFunctionArgument, void *apData);
    static void AddActorValueMultFunction(TESObjectREFR *apPerkOwner, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType,
                                          unsigned char acArgumentCount, void **apFunctionArgument, void *apData);
    static void SetToActorValueMultFunction(TESObjectREFR *apPerkOwner, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType,
                                            unsigned char acArgumentCount, void **apFunctionArgument, void *apData);
    static void MultiplyActorValueMultFunction(TESObjectREFR *apPerkOwner, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType,
                                               unsigned char acArgumentCount, void **apFunctionArgument, void *apData);
    static void MultiplyOnePlusActorValueMultFunction(TESObjectREFR *apPerkOwner,
                                                      BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType,
                                                      unsigned char acArgumentCount, void **apFunctionArgument, void *apData);
    static void AbsoluteValueFunction(TESObjectREFR *apPerkOwner, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType,
                                      unsigned char acArgumentCount, void **apFunctionArgument, void *apData);
    static void NegativeAbsoluteValueFunction(TESObjectREFR *apPerkOwner, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType,
                                              unsigned char acArgumentCount, void **apFunctionArgument, void *apData);
    static void AddLeveledListToTargetFunction(TESObjectREFR *apPerkOwner, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType,
                                               unsigned char acArgumentCount, void **apFunctionArgument, void *apData);
    static void AddActivateChoiceFunction(TESObjectREFR *apPerkOwner, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType,
                                          unsigned char acArgumentCount, void **apFunctionArgument, void *apData);
    static void SelectSpellFunction(TESObjectREFR *apPerkOwner, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType,
                                    unsigned char acArgumentCount, void **apFunctionArgument, void *apData);
    static void SetBooleanGraphVariableFunction(TESObjectREFR *apPerkOwner, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType,
                                                unsigned char acArgumentCount, void **apFunctionArgument, void *apData);
    static void SetTextFunction(TESObjectREFR *apPerkOwner, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType,
                                unsigned char acArgumentCount, void **apFunctionArgument, void *apData);
    static BGSEntryPointFunction::EntryPointFunction EntryPointFunctions[16];
    static unsigned int EntryPointFunctionTypeArgumentCount[7];
};

class BGSEntryPointFunctionData {
public:
    enum ENTRY_POINT_FUNCTION_DATA {
        NONE,
        ONE_VALUE,
        TWO_VALUE,
        LEVELED_LIST,
        ACTIVATE_CHOICE,
        SPELL,
        BOOLEAN_GRAPH_VARIABLE,
        TEXT,
        AV_AND_VALUE,
    };
    virtual ~BGSEntryPointFunctionData() {}
    virtual BGSEntryPointFunctionData::ENTRY_POINT_FUNCTION_DATA GetType() const = 0;
    virtual void InitItem(TESForm *apOwner) {}
    virtual void ApplyOnAdd(TESForm *, BGSPerkEntry *);
    virtual BGSEntryPointFunctionData *CheckConvert(unsigned char aucFunction) const { return 0; }
private:
    virtual bool LoadImpl(TESFile *) = 0;
public:
    bool Load(TESFile *apFile);
    unsigned short GetID() const;
    void SetParentPerk(BGSPerk *apParent);
    BGSPerk *GetParentPerk() const;
    static BGSEntryPointFunctionData *CreateFunctionDataOfType(BGSEntryPointFunctionData::ENTRY_POINT_FUNCTION_DATA aeFunctionDataType,
                                                               BGSPerk *apParent, unsigned short ausID);
protected:
    BGSEntryPointFunctionData(BGSPerk *apParent, unsigned short aID) : pParent(apParent), ID(aID) {}
    BGSEntryPointFunctionData();
    void SetID(unsigned short aID);
private:
    BGSPerk *pParent;
    unsigned short ID;
};

class BGSEntryPointFunctionDataOneValue : public BGSEntryPointFunctionData {
    BGSEntryPointFunctionDataOneValue();
public:
    BGSEntryPointFunctionDataOneValue(BGSPerk *apParent, unsigned short ausID)
        : BGSEntryPointFunctionData(apParent, ausID), fValue(0.0f) {}
    virtual BGSEntryPointFunctionData::ENTRY_POINT_FUNCTION_DATA GetType() const { return BGSEntryPointFunctionData::ONE_VALUE; }
    float GetValue() { return fValue; }
private:
    virtual bool LoadImpl(TESFile *apFile);
    float fValue;
};

class BGSEntryPointFunctionDataTwoValue : public BGSEntryPointFunctionData {
    BGSEntryPointFunctionDataTwoValue();
public:
    BGSEntryPointFunctionDataTwoValue(BGSPerk *apParent, unsigned short ausID)
        : BGSEntryPointFunctionData(apParent, ausID), fValue1(0.0f), fValue2(0.0f) {}
    virtual BGSEntryPointFunctionData::ENTRY_POINT_FUNCTION_DATA GetType() const { return BGSEntryPointFunctionData::TWO_VALUE; }
    virtual BGSEntryPointFunctionData *CheckConvert(unsigned char aucFunction) const;
    float GetValue1() { return fValue1; }
    float GetValue2() { return fValue2; }
private:
    virtual bool LoadImpl(TESFile *apFile);
    float fValue1;
    float fValue2;
};

class BGSEntryPointFunctionDataAVAndValue : public BGSEntryPointFunctionData {
    BGSEntryPointFunctionDataAVAndValue();
public:
    BGSEntryPointFunctionDataAVAndValue(BGSPerk *apParent, unsigned short ausID)
        : BGSEntryPointFunctionData(apParent, ausID), pActorValue(0), fValue(0.0f) {}
    virtual BGSEntryPointFunctionData::ENTRY_POINT_FUNCTION_DATA GetType() const { return BGSEntryPointFunctionData::AV_AND_VALUE; }
    const ActorValueInfo *QActorValue() const { return pActorValue; }
    float QValue() { return fValue; }
    void SetActorValue(ActorValueInfo *apValue) { pActorValue = apValue; }
    void SetValue(float afValue) { fValue = afValue; }
    virtual void InitItem(TESForm *apOwner);
private:
    virtual bool LoadImpl(TESFile *apFile);
    ActorValueInfo *pActorValue;
    float fValue;
};

class BGSEntryPointFunctionDataLeveledList : public BGSEntryPointFunctionData {
    BGSEntryPointFunctionDataLeveledList();
public:
    BGSEntryPointFunctionDataLeveledList(BGSPerk *apParent, unsigned short ausID)
        : BGSEntryPointFunctionData(apParent, ausID), pLeveledList(0) {}
    virtual BGSEntryPointFunctionData::ENTRY_POINT_FUNCTION_DATA GetType() const { return BGSEntryPointFunctionData::LEVELED_LIST; }
    virtual void InitItem(TESForm *apOwner);
    TESLevItem *GetLeveledList() { return pLeveledList; }
private:
    virtual bool LoadImpl(TESFile *apFile);
    TESLevItem *pLeveledList;
};

class BGSEntryPointFunctionDataSpellItem : public BGSEntryPointFunctionData {
    BGSEntryPointFunctionDataSpellItem();
public:
    BGSEntryPointFunctionDataSpellItem(BGSPerk *apParent, unsigned short ausID) : BGSEntryPointFunctionData(apParent, ausID), pSpell(0) {}
    virtual BGSEntryPointFunctionData::ENTRY_POINT_FUNCTION_DATA GetType() const { return BGSEntryPointFunctionData::SPELL; }
    virtual void InitItem(TESForm *apOwner);
    SpellItem *QSpell() { return pSpell; }
private:
    virtual bool LoadImpl(TESFile *apFile);
    SpellItem *pSpell;
};

class BGSEntryPointFunctionDataBooleanGraphVariable : public BGSEntryPointFunctionData {
    BGSEntryPointFunctionDataBooleanGraphVariable();
public:
    BGSEntryPointFunctionDataBooleanGraphVariable(BGSPerk *apParent, unsigned short ausID) : BGSEntryPointFunctionData(apParent, ausID) {}
    virtual BGSEntryPointFunctionData::ENTRY_POINT_FUNCTION_DATA GetType() const {
        return BGSEntryPointFunctionData::BOOLEAN_GRAPH_VARIABLE;
    }
    virtual void ApplyOnAdd(TESForm *apOwner, BGSPerkEntry *apPerkEntry);
    const BSString &QVariable() const { return cVariable; }
private:
    virtual bool LoadImpl(TESFile *apFile);
    BSString cVariable;
};

class BGSEntryPointFunctionDataText : public BGSEntryPointFunctionData {
    BGSEntryPointFunctionDataText();
public:
    BGSEntryPointFunctionDataText(BGSPerk *apParent, unsigned short ausID) : BGSEntryPointFunctionData(apParent, ausID) {}
    virtual BGSEntryPointFunctionData::ENTRY_POINT_FUNCTION_DATA GetType() const { return BGSEntryPointFunctionData::TEXT; }
    const char *QText() { return cText.QString(); }
private:
    virtual bool LoadImpl(TESFile *apFile);
    BGSLocalizedString cText;
};

class BGSEntryPointFunctionDataActivateChoice : public BGSEntryPointFunctionData {
    BGSEntryPointFunctionDataActivateChoice();
public:
    BGSEntryPointFunctionDataActivateChoice(BGSPerk *apParent, unsigned short ausID)
        : BGSEntryPointFunctionData(apParent, ausID), pSpell(0), usFlags(0) {
        ActivateChoiceLabel.SetString(0);
    }
    virtual ~BGSEntryPointFunctionDataActivateChoice() {}
    virtual BGSEntryPointFunctionData::ENTRY_POINT_FUNCTION_DATA GetType() const { return BGSEntryPointFunctionData::ACTIVATE_CHOICE; }
    virtual void InitItem(TESForm *apOwner);
    void InitializeData();
    void SetLabel(const char *apLabel);
    const char *GetLabel() const { return ActivateChoiceLabel.QString(); }
    bool GetRunImmediately() const { return usFlags & 1; }
    void SetRunImmediately(bool);
    bool GetReplaceDefault() const { return (usFlags >> 1) & 1; }
    void SetReplaceDefault(bool);
    SpellItem *QSpell() const { return pSpell; }
    void SetSpell(SpellItem *);
private:
    virtual bool LoadImpl(TESFile *apFile);
    BGSLocalizedString ActivateChoiceLabel;
    SpellItem *pSpell;
    unsigned short usFlags;
};
