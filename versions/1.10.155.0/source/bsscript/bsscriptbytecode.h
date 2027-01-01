#pragma once
#include <new>
#include <string.h>
#include "bscore/bscoretypes.h"
#include "bssystem/bsfixedstring.h"

class BSBitReader;
class BSBitWriter;
class BSStorage;

namespace BSScript {
namespace ByteCode {
class Argument;
class PackedInstructionStream;
}}

namespace BSScript {
namespace Internal {
class ReadableStringTable;
class WritableStringTable;
}}

namespace BSScript {

namespace ByteCode {

enum Opcode {
    Noop,
    IAdd,
    FAdd,
    ISubtract,
    FSubtract,
    IMultiply,
    FMultiply,
    IDivide,
    FDivide,
    IMod,
    Not,
    INegate,
    FNegate,
    Assign,
    Cast,
    CompareEQ,
    CompareLT,
    CompareLTE,
    CompareGT,
    CompareGTE,
    Jump,
    JumpT,
    JumpF,
    CallMethod,
    CallParent,
    CallStatic,
    Return,
    StrCat,
    PropGet,
    PropSet,
    ArrayCreate,
    ArrayLength,
    ArrayGetElement,
    ArraySetElement,
    ArrayFindElement,
    ArrayRFindElement,
    Is,
    StructCreate,
    StructGet,
    StructSet,
    ArrayFindStruct,
    ArrayRFindStruct,
    ArrayAddElements,
    ArrayInsertElement,
    ArrayRemoveLastElement,
    ArrayRemoveElements,
    ArrayClearElements,
    OPCODE_MAX,
    OPCODE_BITS = 6,
};

struct InstructionDefinition {
    Opcode eOpcode;
    const char *sInstruction;
    const char *sArgs;
    unsigned char ucEarliestMajorVersion;
    unsigned char ucEarliestMinorVersion;
};

enum FunctionFlags {
    FunctionFlagStatic = 1,
    FunctionFlagNative,
};

enum PropertyFlags {
    PropertyFlagReadable = 1,
    PropertyFlagWritable,
    PropertyFlagAuto = 4,
};

class Argument {
public:
    enum ReservedMemberVarIndices {
        SelfIndex,
        StateIndex,
        NUM_RESERVED_MEMBER_VARS,
    };
    union LiteralNumber {
        union {
            int iVal;
            float fVal;
        };
    };
    enum Type {
        None,
        Var,
        StringLit,
        IntLit,
        FloatLit,
        BoolLit,
        LocalVar,
        MemberVar,
        TypeName,
        TYPE_MAX,
        TYPE_BITS = 4,
    };
private:
    LiteralNumber &QLitNum() { return *reinterpret_cast<LiteralNumber *>(cValBuffer); }
    const LiteralNumber &QLitNum() const { return *reinterpret_cast<const LiteralNumber *>(cValBuffer); }
    BSFixedString &QStr() { return *reinterpret_cast<BSFixedString *>(cValBuffer); }
    const BSFixedString &QStr() const { return *reinterpret_cast<const BSFixedString *>(cValBuffer); }
    void ConstructSVal(const BSFixedString &arString) { new (cValBuffer) BSFixedString(arString); }
    void DestructSVal() { QStr().~BSFixedString(); }
public:
    Argument(Argument &&arOther) : kType(None) {
        memset(cValBuffer, 0, sizeof(cValBuffer));
        Swap(arOther);
    }

    Argument(const Argument &arOther) : kType(arOther.kType) {
        memset(cValBuffer, 0, sizeof(cValBuffer));
        switch (kType) {
        case Var:
        case StringLit:
        case TypeName:
            ConstructSVal(arOther.QStr());
            break;
        case None:
        case IntLit:
        case FloatLit:
        case BoolLit:
        case LocalVar:
        case MemberVar:
            QLitNum() = arOther.QLitNum();
            break;
        }
    }

    Argument() : kType(None) {
        memset(cValBuffer, 0, sizeof(cValBuffer));
        QLitNum().iVal = 0;
    }

    ~Argument() {
        switch (kType) {
        case Var:
        case StringLit:
        case TypeName:
            DestructSVal();
            break;
        }
    }

    Argument &operator=(Argument &&arOther) {
        Swap(arOther);
        return *this;
    }

    Argument &operator=(const Argument &arOther);
    void Swap(Argument &arOther);
    Type QType() const { return kType; }
    void GetVarName(BSFixedString &arsVar) const;
    void GetStringLiteral(BSFixedString &arsString) const;
    void GetTypeName(BSFixedString &arsTypeName) const;
    void GetIntLiteral(int &aiVal) const;
    void GetFloatLiteral(float &afVal) const;
    void GetBoolLiteral(bool &abVal) const;
    void GetLocalVarIndex(unsigned int &auiIndex) const;
    void GetMemberVarIndex(unsigned int &auiIndex) const;
    static Argument CreateVariable(const BSFixedString &asVar);
    static Argument CreateStringLiteral(const BSFixedString &asString);
    static Argument CreateTypeName(const BSFixedString &asTypeName);
    static Argument CreateIntLiteral(int aiValue);
    static Argument CreateFloatLiteral(float afValue);
    static Argument CreateBoolLiteral(bool abValue);
    static Argument CreateLocalVariable(unsigned int auiIndex);
    static Argument CreateMemberVariable(unsigned int auiIndex);
    static bool ReadBitStream(Argument &arOutArgument, BSBitReader &arSource, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits);
    static void WriteBitStream(BSBitWriter &arDest, const Argument &arArgument, unsigned int auiLocalVarBits,
                               unsigned int auiMemberVarBits);
    static void ReleaseBitStream(BSBitReader &arStream, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits);
    static void SkipBitStream(BSBitReader &arStream, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits);
    unsigned int GetBitStreamSize(unsigned int auiLocalVarBits, unsigned int auiMemberVarBits) const;
    bool operator==(const Argument &arOther) const;
    bool operator!=(const Argument &);
    bool WriteToStorage(const Internal::WritableStringTable &akStringTable, BSStorage &arkOutput) const;
    bool ReadFromStorage(const Internal::ReadableStringTable &akStringTable, const BSStorage &akInput);
    static const Argument NoneArgument;
private:
    Type kType;
    __declspec(align(4)) char cValBuffer[8];
};

class PackedInstructionStream {
public:
    struct InstructionInfo {
        InstructionInfo(Opcode, unsigned short);
        InstructionInfo(const InstructionInfo &);
        InstructionInfo();
        ~InstructionInfo();

        const InstructionInfo &operator=(const InstructionInfo &aRhs) {
            eOpcode = aRhs.eOpcode;
            uiNumArguments = aRhs.uiNumArguments;
            uiBitStart = aRhs.uiBitStart;
            return *this;
        }

        void MakeNoop();
        Opcode eOpcode;
        unsigned short uiNumArguments;
        unsigned int uiBitStart;
    };
    class InstructionFunctor {
    public:
        virtual ~InstructionFunctor();
        virtual BSContainer::ForEachResult operator()(Opcode, unsigned int, unsigned int) = 0;
        virtual BSContainer::ForEachResult operator()(const Argument &) = 0;
    private:
        InstructionFunctor(const InstructionFunctor &);
    public:
        InstructionFunctor() {}
    private:
        InstructionFunctor &operator=(const InstructionFunctor &);
    };
    typedef void (*ArgumentScanFunc)(BSBitReader &, unsigned int, unsigned int);
private:
    PackedInstructionStream(const PackedInstructionStream &);
    PackedInstructionStream(void *apInstructionData, unsigned int auiNumInstructionBits, unsigned int auiJumpTargetBitCount,
                            unsigned int auiLocalVariableBitCount, unsigned int auiMemberVariableBitCount);
public:
    PackedInstructionStream();
    ~PackedInstructionStream();
    void Adopt(PackedInstructionStream &arSource);
    void Clear();
    unsigned int GetInstructionCount() const;
    unsigned int GetOffsetForInstructionNumber(unsigned int auiInstructionNumber) const;
    unsigned int GetInstructionNumberForOffset(unsigned int auiInstructionOffset) const;
    unsigned int QInstructionDataBitCount() const { return uiNumInstructionBits; }
    unsigned int QJumpTargetBitCount() const { return usJumpTargetBitCount; }
    unsigned int QLocalVariableBitCount() const { return ubLocalVariableBitCount; }
    unsigned int QMemberVariableBitCount() const { return ubMemberVariableBitCount; }
    const void *QInstructionData() const { return pkInstructions; }
    void ForEachInstruction(InstructionFunctor &apFunctor) const;
    unsigned int GetChecksum() const;
private:
    const PackedInstructionStream &operator=(const PackedInstructionStream &);
    bool ScanInstruction(BSBitReader &arStream, void (*apFunc)(BSBitReader &, unsigned int, unsigned int)) const;
    void RemoveInstructions();
    unsigned int uiNumInstructionBits;
    unsigned short usJumpTargetBitCount;
    unsigned char ubLocalVariableBitCount;
    unsigned char ubMemberVariableBitCount;
    void *pkInstructions;
};

}  // namespace ByteCode

}  // namespace BSScript
