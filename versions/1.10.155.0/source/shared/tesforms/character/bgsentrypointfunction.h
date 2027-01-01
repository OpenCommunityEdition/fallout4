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
template <class T, int U> class DynamicMemoryManagementPol;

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
        const char * pFunctionName;  // 0x0
        BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE eFunctionType;  // 0x8
        void (*pFunction)(TESObjectREFR *, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE, unsigned char, void **, void *);  // 0x10
    };
    static void ExecuteFunction(BGSEntryPointFunction::ENTRY_POINT_FUNCTION aeFunction, TESObjectREFR * apPerkOwner, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void ** apFunctionArgument, void * apData);
    static unsigned int GetArgumentCount(BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType);
    static const char * GetFunctionName(BGSEntryPointFunction::ENTRY_POINT_FUNCTION);
    static BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE GetFunctionType(BGSEntryPointFunction::ENTRY_POINT_FUNCTION);
protected:
    static bool CheckFunctionArguments(BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeExpectedFunctionType, unsigned char acExpectedFunctionData, TESObjectREFR * apPerkOwner, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void ** apFunctionArgument, void * apData);
    static void SetValueFunction(TESObjectREFR * apPerkOwner, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void ** apFunctionArgument, void * apData);
    static void AddValueFunction(TESObjectREFR * apPerkOwner, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void ** apFunctionArgument, void * apData);
    static void MultiplyValueFunction(TESObjectREFR * apPerkOwner, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void ** apFunctionArgument, void * apData);
    static void AddRangeToValueFunction(TESObjectREFR * apPerkOwner, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void ** apFunctionArgument, void * apData);
    static void AddActorValueMultFunction(TESObjectREFR * apPerkOwner, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void ** apFunctionArgument, void * apData);
    static void SetToActorValueMultFunction(TESObjectREFR * apPerkOwner, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void ** apFunctionArgument, void * apData);
    static void MultiplyActorValueMultFunction(TESObjectREFR * apPerkOwner, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void ** apFunctionArgument, void * apData);
    static void MultiplyOnePlusActorValueMultFunction(TESObjectREFR * apPerkOwner, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void ** apFunctionArgument, void * apData);
    static void AbsoluteValueFunction(TESObjectREFR * apPerkOwner, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void ** apFunctionArgument, void * apData);
    static void NegativeAbsoluteValueFunction(TESObjectREFR * apPerkOwner, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void ** apFunctionArgument, void * apData);
    static void AddLeveledListToTargetFunction(TESObjectREFR * apPerkOwner, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void ** apFunctionArgument, void * apData);
    static void AddActivateChoiceFunction(TESObjectREFR * apPerkOwner, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void ** apFunctionArgument, void * apData);
    static void SelectSpellFunction(TESObjectREFR * apPerkOwner, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void ** apFunctionArgument, void * apData);
    static void SetBooleanGraphVariableFunction(TESObjectREFR * apPerkOwner, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void ** apFunctionArgument, void * apData);
    static void SetTextFunction(TESObjectREFR * apPerkOwner, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void ** apFunctionArgument, void * apData);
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
    virtual ~BGSEntryPointFunctionData();
    virtual BGSEntryPointFunctionData::ENTRY_POINT_FUNCTION_DATA GetType() const = 0;
    virtual void InitItem(TESForm * apOwner);
    virtual void ApplyOnAdd(TESForm *, BGSPerkEntry *);
    virtual BGSEntryPointFunctionData * CheckConvert(unsigned char aucFunction) const;
private:
    virtual bool LoadImpl(TESFile *) = 0;
public:
    bool Load(TESFile * apFile);
    unsigned short GetID() const;
    void SetParentPerk(BGSPerk * apParent);
    BGSPerk * GetParentPerk() const;
    static BGSEntryPointFunctionData * CreateFunctionDataOfType(BGSEntryPointFunctionData::ENTRY_POINT_FUNCTION_DATA aeFunctionDataType, BGSPerk * apParent, unsigned short ausID);
protected:
    BGSEntryPointFunctionData(BGSPerk * apParent, unsigned short aID);
    BGSEntryPointFunctionData();
    void SetID(unsigned short aID);
private:
    BGSPerk * pParent;  // 0x8
    unsigned short ID;  // 0x10
};

class BGSEntryPointFunctionDataOneValue : public BGSEntryPointFunctionData {
    BGSEntryPointFunctionDataOneValue();
public:
    BGSEntryPointFunctionDataOneValue(BGSPerk * apParent, unsigned short ausID);
    virtual BGSEntryPointFunctionData::ENTRY_POINT_FUNCTION_DATA GetType() const;
    float GetValue();
private:
    virtual bool LoadImpl(TESFile * apFile);
    float fValue;  // 0x18
};

class BGSEntryPointFunctionDataTwoValue : public BGSEntryPointFunctionData {
    BGSEntryPointFunctionDataTwoValue();
public:
    BGSEntryPointFunctionDataTwoValue(BGSPerk * apParent, unsigned short ausID);
    virtual BGSEntryPointFunctionData::ENTRY_POINT_FUNCTION_DATA GetType() const;
    virtual BGSEntryPointFunctionData * CheckConvert(unsigned char aucFunction) const;
    float GetValue1();
    float GetValue2();
private:
    virtual bool LoadImpl(TESFile * apFile);
    float fValue1;  // 0x18
    float fValue2;  // 0x1c
};

class BGSEntryPointFunctionDataAVAndValue : public BGSEntryPointFunctionData {
    BGSEntryPointFunctionDataAVAndValue();
public:
    BGSEntryPointFunctionDataAVAndValue(BGSPerk * apParent, unsigned short ausID);
    virtual BGSEntryPointFunctionData::ENTRY_POINT_FUNCTION_DATA GetType() const;
    const ActorValueInfo * QActorValue() const;
    float QValue();
    void SetActorValue(ActorValueInfo * apValue);
    void SetValue(float afValue);
    virtual void InitItem(TESForm * apOwner);
private:
    virtual bool LoadImpl(TESFile * apFile);
    ActorValueInfo * pActorValue;  // 0x18
    float fValue;  // 0x20
};

class BGSEntryPointFunctionDataLeveledList : public BGSEntryPointFunctionData {
    BGSEntryPointFunctionDataLeveledList();
public:
    BGSEntryPointFunctionDataLeveledList(BGSPerk * apParent, unsigned short ausID);
    virtual BGSEntryPointFunctionData::ENTRY_POINT_FUNCTION_DATA GetType() const;
    virtual void InitItem(TESForm * apOwner);
    TESLevItem * GetLeveledList();
private:
    virtual bool LoadImpl(TESFile * apFile);
    TESLevItem * pLeveledList;  // 0x18
};

class BGSEntryPointFunctionDataSpellItem : public BGSEntryPointFunctionData {
    BGSEntryPointFunctionDataSpellItem();
public:
    BGSEntryPointFunctionDataSpellItem(BGSPerk * apParent, unsigned short ausID);
    virtual BGSEntryPointFunctionData::ENTRY_POINT_FUNCTION_DATA GetType() const;
    virtual void InitItem(TESForm * apOwner);
    SpellItem * QSpell();
private:
    virtual bool LoadImpl(TESFile * apFile);
    SpellItem * pSpell;  // 0x18
};

class BGSEntryPointFunctionDataBooleanGraphVariable : public BGSEntryPointFunctionData {
    BGSEntryPointFunctionDataBooleanGraphVariable();
public:
    BGSEntryPointFunctionDataBooleanGraphVariable(BGSPerk * apParent, unsigned short ausID);
    virtual BGSEntryPointFunctionData::ENTRY_POINT_FUNCTION_DATA GetType() const;
    virtual void ApplyOnAdd(TESForm * apOwner, BGSPerkEntry * apPerkEntry);
    const BSStringT<char, -1, DynamicMemoryManagementPol> & QVariable() const;
private:
    virtual bool LoadImpl(TESFile * apFile);
    BSStringT<char, -1, DynamicMemoryManagementPol> cVariable;  // 0x18
};

class BGSEntryPointFunctionDataText : public BGSEntryPointFunctionData {
    BGSEntryPointFunctionDataText();
public:
    BGSEntryPointFunctionDataText(BGSPerk * apParent, unsigned short ausID);
    virtual BGSEntryPointFunctionData::ENTRY_POINT_FUNCTION_DATA GetType() const;
    const char * QText();
private:
    virtual bool LoadImpl(TESFile * apFile);
    BGSLocalizedString cText;  // 0x18
};

class BGSEntryPointFunctionDataActivateChoice : public BGSEntryPointFunctionData {
    BGSEntryPointFunctionDataActivateChoice();
public:
    BGSEntryPointFunctionDataActivateChoice(BGSPerk * apParent, unsigned short ausID);
    virtual ~BGSEntryPointFunctionDataActivateChoice();
    virtual BGSEntryPointFunctionData::ENTRY_POINT_FUNCTION_DATA GetType() const;
    virtual void InitItem(TESForm * apOwner);
    void InitializeData();
    void SetLabel(const char * apLabel);
    const char * GetLabel() const;
    bool GetRunImmediately() const;
    void SetRunImmediately(bool);
    bool GetReplaceDefault() const;
    void SetReplaceDefault(bool);
    SpellItem * QSpell() const;
    void SetSpell(SpellItem *);
private:
    virtual bool LoadImpl(TESFile * apFile);
    BGSLocalizedString ActivateChoiceLabel;  // 0x18
    SpellItem * pSpell;  // 0x20
    unsigned short usFlags;  // 0x28
};
