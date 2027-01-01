#pragma once
#include "bscore/bsassert.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\formcomponents\\../TESForms/Objects/BGSMod_Property.h"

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

extern const char *TypeNameA[];

class InterpValue {
public:
    InterpValue(unsigned short);
    InterpValue(float);
    InterpValue() : usValue(0) {}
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
    Mod(unsigned int auiTarget) : uiTarget(auiTarget), eOp(OP_SET), eType(T_INT), sStep(0) { ClearData(); }
    void Init(TESForm *apOwner);
    void Init(unsigned int auiTarget, BGSMod::Property::TYPE aeType, BGSMod::Property::OP aeOp, int aiMin, int aiMax, float afStep) {
        uiTarget = auiTarget;
        eOp = aeOp;
        eType = aeType;
        Data.mm.Min.i = aiMin;
        Data.mm.Max.i = aiMax;
        sStep = static_cast<short>(afStep * 100.0f);
    }
    BGSMod::Property::OP QOp() const { return static_cast<BGSMod::Property::OP>(eOp); }
    BGSMod::Property::TYPE QType() const { return static_cast<BGSMod::Property::TYPE>(eType); }
    unsigned int QTarget() const { return uiTarget; }
    void SetTarget(unsigned int auiTarget) { uiTarget = auiTarget; }
    bool StepValue(bool afValue, bool afBaseValue, unsigned char acRank) const;
    int StepValue(int afValue, int afBaseValue, unsigned char acRank) const;
    float StepValue(float afValue, float afBaseValue, unsigned char acRank) const;
    float GetFloat(unsigned char acRank) const {
        BSASSERT(185, QType() == T_FLOAT, "Type missmatch %s instead of %s", TypeNameA[QType()], TypeNameA[T_FLOAT]);
        return Data.mm.Min.f + sStep * 0.01f * (acRank ? acRank - 1 : 0);
    }
    void Set(int);
    void Set(int, int, BGSMod::Property::OP);
    void Set(TESForm *apValue, BGSMod::Property::OP aeOP);
    void Set(const char *apValue, BGSMod::Property::OP aeOP);
    void Set(bool, bool, BGSMod::Property::OP);
    void Set(float, float, BGSMod::Property::OP);
    bool GetBool(unsigned char) const {
        BSASSERT(211, QType() == T_BOOL, "Type missmatch %s instead of %s", TypeNameA[QType()], TypeNameA[T_BOOL]);
        return Data.mm.Min.i != 0;
    }
    TESForm *GetForm(unsigned char acRank) const {
        BSASSERT(240, QType() == T_FORM, "Type missmatch %s instead of %s", TypeNameA[QType()], TypeNameA[T_FORM]);
        return Data.pform;
    }
    int GetInt(unsigned char acRank) const {
        BSASSERT(267, QType() == T_INT, "Type missmatch %s instead of %s", TypeNameA[QType()], TypeNameA[T_INT]);
        return Data.mm.Min.i - static_cast<int>(sStep * -0.01f * (acRank ? acRank - 1 : 0));
    }
    int GetEnum() const {
        BSASSERT(291, QType() == T_ENUM, "Type missmatch %s instead of %s", TypeNameA[QType()], TypeNameA[T_ENUM]);
        return Data.mm.Min.i;
    }
    unsigned int GetPairFormID() const {
        BSASSERT(311, QType() == T_PAIR, "Type missmatch %s instead of %s", TypeNameA[QType()], TypeNameA[T_PAIR]);
        return Data.fv.iFormID;
    }
    TESForm *GetPairForm() const;
    float GetPairValue(unsigned char acRank) const {
        BSASSERT(322, QType() == T_PAIR, "Type missmatch %s instead of %s", TypeNameA[QType()], TypeNameA[T_PAIR]);
        return Data.fv.fValue + sStep * 0.01f * (acRank ? acRank - 1 : 0);
    }
    void SetPair(TESForm *, float, BGSMod::Property::OP);
    void SetPair(unsigned int, float, BGSMod::Property::OP);
    bool Compare(const BGSMod::Property::Mod &arMod) const;
#ifdef BETAVERSION
    bool TestType(const char *apName) const;
#endif
    int QMinI() const { return Data.mm.Min.i; }
    int QMaxI() const { return Data.mm.Max.i; }
    float QMinF() const { return Data.mm.Min.f; }
    float QMaxF() const { return Data.mm.Max.f; }
    TESForm *QForm() const { return Data.pform; }
    float QStep() const { return sStep * 0.01f; }
    void SetStep(float afVal) { sStep = static_cast<int>(afVal * 100.0f); }
    unsigned int QPairFormID() const { return Data.fv.iFormID; }
    float QPairValue() const { return Data.fv.fValue; }
    unsigned int GetSaveSize() const { return 24; }
    void Save(BSStreamer::ScrapStreamer &arStream) const;
    void Load(BSStreamer::ScrapStreamer &arStream);
    bool GetIsValid() const {
        return eType != 0 || static_cast<unsigned int>(Data.mm.Min.i) < 0xFFFFFFFF || static_cast<unsigned int>(Data.mm.Max.i) < 0xFFFFFFFF;
    }
    void SetInvalid();
    void ClearData();
protected:
    BSFixedString &QDataAsBSFixedString() { return reinterpret_cast<BSFixedString &>(Data); }
public:
    const BSFixedString &QDataAsBSFixedString() const {
        BSASSERT(380, QType() == T_STRING, "Type missmatch %s instead of %s", TypeNameA[QType()], TypeNameA[T_STRING]);
        return reinterpret_cast<const BSFixedString &>(Data);
    }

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
