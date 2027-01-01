#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstscraphashmap.h"
#include "bsscript/bsscriptbytecode.h"
#include "bsscript/bsscriptunlinkedtypes.h"

class BSStorage;
class ScrapHeap;
template <class T, class U> class BSTScrapHashMap;
namespace BSScript { namespace ByteCode { class Argument; }}
namespace BSScript { namespace Internal { class WritableStringTable; }}
namespace BSScript { namespace UnlinkedTypes { class InstructionBuilder; class InstructionStream; }}

namespace BSScript {

namespace UnlinkedTypes {

namespace `anonymous-namespace' {

class CountInstructionInfo : public BSScript::UnlinkedTypes::InstructionStream::InstructionFunctor {
    CountInstructionInfo(const BSScript::UnlinkedTypes::`anonymous-namespace'::CountInstructionInfo &);
public:
    CountInstructionInfo(unsigned int, unsigned int);
    virtual ~CountInstructionInfo();
    virtual BSContainer::ForEachResult operator()(const BSScript::ByteCode::Argument &);
    virtual BSContainer::ForEachResult operator()(BSScript::ByteCode::Opcode, unsigned int);
    unsigned int GetNumJumpBits() const;
    unsigned int GetNumInstructionBits() const;
    unsigned int QNumJumps() const;
private:
    BSScript::UnlinkedTypes::`anonymous-namespace'::CountInstructionInfo & operator=(const BSScript::UnlinkedTypes::`anonymous-namespace'::CountInstructionInfo &);
    unsigned int uiNumInstructionBits;  // 0x8
    unsigned int uiNumJumps;  // 0xc
    unsigned int uiNumOutputArgs;  // 0x10
    unsigned int uiCurArg;  // 0x14
    const unsigned int uiLocalVarBitCount;  // 0x18
    const unsigned int uiMemberVarBitCount;  // 0x1c
};

class WriteInstructionsFunctor : public BSScript::UnlinkedTypes::InstructionStream::InstructionFunctor {
    WriteInstructionsFunctor(const BSScript::UnlinkedTypes::`anonymous-namespace'::WriteInstructionsFunctor &);
public:
    WriteInstructionsFunctor(const BSScript::Internal::WritableStringTable &, BSStorage &);
    virtual ~WriteInstructionsFunctor();
    virtual BSContainer::ForEachResult operator()(const BSScript::ByteCode::Argument &);
    virtual BSContainer::ForEachResult operator()(BSScript::ByteCode::Opcode, unsigned int);
    bool QSuccess() const;
private:
    BSScript::UnlinkedTypes::`anonymous-namespace'::WriteInstructionsFunctor & operator=(const BSScript::UnlinkedTypes::`anonymous-namespace'::WriteInstructionsFunctor &);
    const BSScript::Internal::WritableStringTable & StringTable;  // 0x8
    BSStorage & rOutput;  // 0x10
    BSScript::ByteCode::Opcode eOpcode;  // 0x18
    unsigned int uiCurArgument;  // 0x1c
    unsigned int uiNumArguments;  // 0x20
    bool bValid;  // 0x24
};

class BuildInstructionOffsetMapFunctor : public BSScript::ByteCode::PackedInstructionStream::InstructionFunctor {
    BuildInstructionOffsetMapFunctor(const BSScript::UnlinkedTypes::`anonymous-namespace'::BuildInstructionOffsetMapFunctor &);
public:
    BuildInstructionOffsetMapFunctor();
    virtual BSContainer::ForEachResult operator()(const BSScript::ByteCode::Argument &);
    virtual BSContainer::ForEachResult operator()(BSScript::ByteCode::Opcode, unsigned int, unsigned int);
    void SwapOutput(BSTScrapHashMap<unsigned int, unsigned int> &);
private:
    BSScript::UnlinkedTypes::`anonymous-namespace'::BuildInstructionOffsetMapFunctor & operator=(const BSScript::UnlinkedTypes::`anonymous-namespace'::BuildInstructionOffsetMapFunctor &);
    unsigned int uiCurrentInstruction;  // 0x8
    BSTScrapHashMap<unsigned int, unsigned int> InstructionMap;  // 0x10
};

class UnpackInstructionsFunctor : public BSScript::ByteCode::PackedInstructionStream::InstructionFunctor {
    UnpackInstructionsFunctor(const BSScript::UnlinkedTypes::`anonymous-namespace'::UnpackInstructionsFunctor &);
public:
    UnpackInstructionsFunctor(BSScript::UnlinkedTypes::InstructionStream &, const BSTScrapHashMap<unsigned int, unsigned int> &, unsigned int);
    virtual ~UnpackInstructionsFunctor();
    virtual BSContainer::ForEachResult operator()(const BSScript::ByteCode::Argument &);
    virtual BSContainer::ForEachResult operator()(BSScript::ByteCode::Opcode, unsigned int, unsigned int);
private:
    BSScript::UnlinkedTypes::`anonymous-namespace'::UnpackInstructionsFunctor & operator=(const BSScript::UnlinkedTypes::`anonymous-namespace'::UnpackInstructionsFunctor &);
    unsigned int QCurrentInstruction() const;
    BSScript::UnlinkedTypes::InstructionStream & rOutputStream;  // 0x8
    const BSTScrapHashMap<unsigned int, unsigned int> & InstructionOffsetMap;  // 0x10
    const unsigned int uiNumInstructionsC;  // 0x18
    ScrapHeap * pScrapHeap;  // 0x20
    BSScript::UnlinkedTypes::InstructionBuilder * pCurrentBuilder;  // 0x28
    unsigned int uiNextInstruction;  // 0x30
    BSScript::ByteCode::Opcode eCurOpcode;  // 0x34
    unsigned int uiCurArgument;  // 0x38
    unsigned int uiNumArguments;  // 0x3c
};

class CollectStringsFunctor : public BSScript::UnlinkedTypes::InstructionStream::InstructionFunctor {
    CollectStringsFunctor(const BSScript::UnlinkedTypes::`anonymous-namespace'::CollectStringsFunctor &);
public:
    CollectStringsFunctor(BSScript::Internal::WritableStringTable &);
    virtual ~CollectStringsFunctor();
    virtual BSContainer::ForEachResult operator()(const BSScript::ByteCode::Argument &);
    virtual BSContainer::ForEachResult operator()(BSScript::ByteCode::Opcode, unsigned int);
private:
    BSScript::UnlinkedTypes::`anonymous-namespace'::CollectStringsFunctor & operator=(const BSScript::UnlinkedTypes::`anonymous-namespace'::CollectStringsFunctor &);
    BSScript::Internal::WritableStringTable & rStringTable;  // 0x8
};

}  // namespace `anonymous-namespace'

}  // namespace UnlinkedTypes

}  // namespace BSScript
