#pragma once

class BSFixedString;
class TESForm;
namespace BGSMod { namespace Property { class Mod; }}
namespace BSStreamer { class ScrapStreamer; }

namespace BGSMod {

namespace Property {

enum OP {
    OP_SET,
    OP_MUL,
    OP_AND = 1,
    OP_REM = 1,
    OP_ADD,
    OP_OR = 2,
    OP_COUNT,
};

enum TYPE {
    T_INT,
    T_FLOAT,
    T_BOOL,
    T_STRING,
    T_FORM,
    T_ENUM,
    T_PAIR,
    T_COUNT,
};

class InterpValue {
public:
    InterpValue(unsigned short);
    InterpValue(float);
    InterpValue();
    float QFloat() const;
    void Set(unsigned short);
    void Set(float);
    unsigned short QInt() const;
private:
    unsigned short usValue;  // 0x0
};

class Mod {
public:
    union FLOATINT {
        union {
            int i;  // 0x0
            float f;  // 0x0
        };
    };
    struct MinMax {
        BGSMod::Property::Mod::FLOATINT Min;  // 0x0
        BGSMod::Property::Mod::FLOATINT Max;  // 0x4
    };
    struct FormValuePair {
        unsigned int iFormID;  // 0x0
        float fValue;  // 0x4
    };
    union DATATYPE {
        union {
            char fakeBSFixedString[8];  // 0x0
            TESForm * pform;  // 0x0
            BGSMod::Property::Mod::MinMax mm;  // 0x0
            BGSMod::Property::Mod::FormValuePair fv;  // 0x0
        };
    };
    Mod(unsigned int auiTarget);
    void Init(TESForm * apOwner);
    void Init(unsigned int auiTarget, BGSMod::Property::TYPE aeType, BGSMod::Property::OP aeOp, int aiMin, int aiMax, float afStep);
    BGSMod::Property::OP QOp() const;
    BGSMod::Property::TYPE QType() const;
    unsigned int QTarget() const;
    void SetTarget(unsigned int);
    bool StepValue(bool afValue, bool afBaseValue, unsigned char acRank) const;
    int StepValue(int afValue, int afBaseValue, unsigned char acRank) const;
    float StepValue(float afValue, float afBaseValue, unsigned char acRank) const;
    float GetFloat(unsigned char acRank) const;
    void Set(int);
    void Set(int, int, BGSMod::Property::OP);
    void Set(TESForm * apValue, BGSMod::Property::OP aeOP);
    void Set(const char * apValue, BGSMod::Property::OP aeOP);
    void Set(bool, bool, BGSMod::Property::OP);
    void Set(float, float, BGSMod::Property::OP);
    bool GetBool(unsigned char) const;
    TESForm * GetForm(unsigned char acRank) const;
    int GetInt(unsigned char acRank) const;
    int GetEnum() const;
    unsigned int GetPairFormID() const;
    TESForm * GetPairForm() const;
    float GetPairValue(unsigned char acRank) const;
    void SetPair(TESForm *, float, BGSMod::Property::OP);
    void SetPair(unsigned int, float, BGSMod::Property::OP);
    bool Compare(const BGSMod::Property::Mod & arMod) const;
    int QMinI() const;
    int QMaxI() const;
    float QMinF() const;
    float QMaxF() const;
    TESForm * QForm() const;
    float QStep() const;
    void SetStep(float afVal);
    unsigned int QPairFormID() const;
    float QPairValue() const;
    unsigned int GetSaveSize() const;
    void Save(BSStreamer::ScrapStreamer & arStream) const;
    void Load(BSStreamer::ScrapStreamer & arStream);
    bool GetIsValid() const;
    void SetInvalid();
    void ClearData();
protected:
    BSFixedString & QDataAsBSFixedString();
public:
    const BSFixedString & QDataAsBSFixedString() const;
private:
    BGSMod::Property::Mod::DATATYPE Data;  // 0x0
    unsigned int uiTarget : 11;  // 0x8
    unsigned int eOp : 2;  // 0x8
    unsigned int eType : 3;  // 0x8
    short sStep;  // 0xc
};

}  // namespace Property

}  // namespace BGSMod
