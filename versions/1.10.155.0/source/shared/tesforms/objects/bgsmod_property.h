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
    unsigned short usValue;
};

class Mod {
public:
    union FLOATINT {
        union {
            int i;
            float f;
        };
    };
    struct MinMax {
        BGSMod::Property::Mod::FLOATINT Min;
        BGSMod::Property::Mod::FLOATINT Max;
    };
    struct FormValuePair {
        unsigned int iFormID;
        float fValue;
    };
    union DATATYPE {
        union {
            char fakeBSFixedString[8];
            TESForm *pform;
            BGSMod::Property::Mod::MinMax mm;
            BGSMod::Property::Mod::FormValuePair fv;
        };
    };
    Mod(unsigned int auiTarget);
    void Init(TESForm *apOwner);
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
    void Set(TESForm *apValue, BGSMod::Property::OP aeOP);
    void Set(const char *apValue, BGSMod::Property::OP aeOP);
    void Set(bool, bool, BGSMod::Property::OP);
    void Set(float, float, BGSMod::Property::OP);
    bool GetBool(unsigned char) const { return Data.mm.Min.i != 0; }
    TESForm *GetForm(unsigned char acRank) const { return Data.pform; }
    int GetInt(unsigned char acRank) const;
    int GetEnum() const { return Data.mm.Min.i; }
    unsigned int GetPairFormID() const;
    TESForm *GetPairForm() const;
    float GetPairValue(unsigned char acRank) const;
    void SetPair(TESForm *, float, BGSMod::Property::OP);
    void SetPair(unsigned int, float, BGSMod::Property::OP);
    bool Compare(const BGSMod::Property::Mod &arMod) const;
    int QMinI() const { return Data.mm.Min.i; }
    int QMaxI() const { return Data.mm.Max.i; }
    float QMinF() const { return Data.mm.Min.i; }
    float QMaxF() const;
    TESForm *QForm() const { return Data.pform; }
    float QStep() const;
    void SetStep(float afVal);
    unsigned int QPairFormID() const { return Data.mm.Min.i; }
    float QPairValue() const { return Data.mm.Max.i; }
    unsigned int GetSaveSize() const { return 24; }
    void Save(BSStreamer::ScrapStreamer &arStream) const;
    void Load(BSStreamer::ScrapStreamer &arStream);
    bool GetIsValid() const;
    void SetInvalid();
    void ClearData();
protected:
    BSFixedString &QDataAsBSFixedString();
public:
    const BSFixedString &QDataAsBSFixedString() const;

    template <class T>
    void Apply(T &arData, const T &arBaseData, unsigned char acRank) const {
        arData = static_cast<T>(StepValue(arData, arBaseData, acRank));
    }
private:
    BGSMod::Property::Mod::DATATYPE Data;
    unsigned int uiTarget : 11;
    unsigned int eOp : 2;
    unsigned int eType : 3;
    short sStep;
};

}  // namespace Property

}  // namespace BGSMod
