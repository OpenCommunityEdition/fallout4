#pragma once
#include "bscore/bscoretypes.h"

class BSBitReader;
class BSBitWriter;
class BSFixedString;
class BSStorage;
namespace BSScript { namespace ByteCode { class Argument; class PackedInstructionStream; }}
namespace BSScript { namespace Internal { class ReadableStringTable; class WritableStringTable; }}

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
    BSScript::ByteCode::Opcode eOpcode;  // 0x0
    const char * sInstruction;  // 0x8
    const char * sArgs;  // 0x10
    unsigned char ucEarliestMajorVersion;  // 0x18
    unsigned char ucEarliestMinorVersion;  // 0x19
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
            int iVal;  // 0x0
            float fVal;  // 0x0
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
    BSScript::ByteCode::Argument::LiteralNumber & QLitNum();
    const BSScript::ByteCode::Argument::LiteralNumber & QLitNum() const;
    BSFixedString & QStr();
    const BSFixedString & QStr() const;
    void ConstructSVal(const BSFixedString & arString);
    void DestructSVal();
public:
    Argument(BSScript::ByteCode::Argument && arOther);
    Argument(const BSScript::ByteCode::Argument & arOther);
    Argument();
    ~Argument();
    BSScript::ByteCode::Argument & operator=(BSScript::ByteCode::Argument && arOther);
    BSScript::ByteCode::Argument & operator=(const BSScript::ByteCode::Argument & arOther);
    void Swap(BSScript::ByteCode::Argument & arOther);
    BSScript::ByteCode::Argument::Type QType() const;
    void GetVarName(BSFixedString & arsVar) const;
    void GetStringLiteral(BSFixedString & arsString) const;
    void GetTypeName(BSFixedString & arsTypeName) const;
    void GetIntLiteral(int & aiVal) const;
    void GetFloatLiteral(float & afVal) const;
    void GetBoolLiteral(bool & abVal) const;
    void GetLocalVarIndex(unsigned int & auiIndex) const;
    void GetMemberVarIndex(unsigned int & auiIndex) const;
    static BSScript::ByteCode::Argument CreateVariable(const BSFixedString & asVar);
    static BSScript::ByteCode::Argument CreateStringLiteral(const BSFixedString & asString);
    static BSScript::ByteCode::Argument CreateTypeName(const BSFixedString & asTypeName);
    static BSScript::ByteCode::Argument CreateIntLiteral(int aiValue);
    static BSScript::ByteCode::Argument CreateFloatLiteral(float afValue);
    static BSScript::ByteCode::Argument CreateBoolLiteral(bool abValue);
    static BSScript::ByteCode::Argument CreateLocalVariable(unsigned int auiIndex);
    static BSScript::ByteCode::Argument CreateMemberVariable(unsigned int auiIndex);
    static bool ReadBitStream(BSScript::ByteCode::Argument & arOutArgument, BSBitReader & arSource, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits);
    static void WriteBitStream(BSBitWriter & arDest, const BSScript::ByteCode::Argument & arArgument, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits);
    static void ReleaseBitStream(BSBitReader & arStream, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits);
    static void SkipBitStream(BSBitReader & arStream, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits);
    unsigned int GetBitStreamSize(unsigned int auiLocalVarBits, unsigned int auiMemberVarBits) const;
    bool operator==(const BSScript::ByteCode::Argument & arOther) const;
    bool operator!=(const BSScript::ByteCode::Argument &);
    bool WriteToStorage(const BSScript::Internal::WritableStringTable & akStringTable, BSStorage & arkOutput) const;
    bool ReadFromStorage(const BSScript::Internal::ReadableStringTable & akStringTable, const BSStorage & akInput);
    static const BSScript::ByteCode::Argument NoneArgument;
private:
    BSScript::ByteCode::Argument::Type kType;  // 0x0
    char cValBuffer[8];  // 0x4
};

class PackedInstructionStream {
public:
    struct InstructionInfo {
        InstructionInfo(BSScript::ByteCode::Opcode, unsigned short);
        InstructionInfo(const BSScript::ByteCode::PackedInstructionStream::InstructionInfo &);
        InstructionInfo();
        ~InstructionInfo();
        const BSScript::ByteCode::PackedInstructionStream::InstructionInfo & operator=(const BSScript::ByteCode::PackedInstructionStream::InstructionInfo & aRhs);
        void MakeNoop();
        BSScript::ByteCode::Opcode eOpcode;  // 0x0
        unsigned short uiNumArguments;  // 0x4
        unsigned int uiBitStart;  // 0x8
    };
    class InstructionFunctor {
    public:
        virtual ~InstructionFunctor();
        virtual BSContainer::ForEachResult operator()(BSScript::ByteCode::Opcode, unsigned int, unsigned int) = 0;
        virtual BSContainer::ForEachResult operator()(const BSScript::ByteCode::Argument &) = 0;
    private:
        InstructionFunctor(const BSScript::ByteCode::PackedInstructionStream::InstructionFunctor &);
    public:
        InstructionFunctor();
    private:
        BSScript::ByteCode::PackedInstructionStream::InstructionFunctor & operator=(const BSScript::ByteCode::PackedInstructionStream::InstructionFunctor &);
    };
    typedef void (*ArgumentScanFunc)(BSBitReader &, unsigned int, unsigned int);
private:
    PackedInstructionStream(const BSScript::ByteCode::PackedInstructionStream &);
    PackedInstructionStream(void * apInstructionData, unsigned int auiNumInstructionBits, unsigned int auiJumpTargetBitCount, unsigned int auiLocalVariableBitCount, unsigned int auiMemberVariableBitCount);
public:
    PackedInstructionStream();
    ~PackedInstructionStream();
    void Adopt(BSScript::ByteCode::PackedInstructionStream & arSource);
    void Clear();
    unsigned int GetInstructionCount() const;
    unsigned int GetOffsetForInstructionNumber(unsigned int auiInstructionNumber) const;
    unsigned int GetInstructionNumberForOffset(unsigned int auiInstructionOffset) const;
    unsigned int QInstructionDataBitCount() const;
    unsigned int QJumpTargetBitCount() const;
    unsigned int QLocalVariableBitCount() const;
    unsigned int QMemberVariableBitCount() const;
    const void * QInstructionData() const;
    void ForEachInstruction(BSScript::ByteCode::PackedInstructionStream::InstructionFunctor & apFunctor) const;
    unsigned int GetChecksum() const;
private:
    const BSScript::ByteCode::PackedInstructionStream & operator=(const BSScript::ByteCode::PackedInstructionStream &);
    bool ScanInstruction(BSBitReader & arStream, void (*apFunc)(BSBitReader &, unsigned int, unsigned int)) const;
    void RemoveInstructions();
    unsigned int uiNumInstructionBits;  // 0x0
    unsigned short usJumpTargetBitCount;  // 0x4
    unsigned char ubLocalVariableBitCount;  // 0x6
    unsigned char ubMemberVariableBitCount;  // 0x7
    void * pkInstructions;  // 0x8
};

}  // namespace ByteCode

}  // namespace BSScript
