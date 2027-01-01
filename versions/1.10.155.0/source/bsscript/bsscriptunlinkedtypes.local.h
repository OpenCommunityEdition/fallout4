#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstscraphashmap.h"
#include "bsscript/bsscriptbytecode.h"
#include "bsscript/bsscriptunlinkedtypes.h"

class BSStorage;
class ScrapHeap;
template <class T, class U> class BSTScrapHashMap;

namespace BSScript {
namespace ByteCode {
class Argument;
}}

namespace BSScript {
namespace Internal {
class WritableStringTable;
}}

namespace BSScript {
namespace UnlinkedTypes {
class InstructionBuilder;
class InstructionStream;
}}

namespace BSScript {

namespace UnlinkedTypes {

namespace {

class CountInstructionInfo : public InstructionStream::InstructionFunctor {
    CountInstructionInfo(const CountInstructionInfo &);
public:
    CountInstructionInfo(unsigned int, unsigned int);
    virtual ~CountInstructionInfo();
    virtual BSContainer::ForEachResult operator()(const ByteCode::Argument &);
    virtual BSContainer::ForEachResult operator()(ByteCode::Opcode, unsigned int);
    unsigned int GetNumJumpBits() const;
    unsigned int GetNumInstructionBits() const;
    unsigned int QNumJumps() const;
private:
    CountInstructionInfo &operator=(const CountInstructionInfo &);
    unsigned int uiNumInstructionBits;
    unsigned int uiNumJumps;
    unsigned int uiNumOutputArgs;
    unsigned int uiCurArg;
    const unsigned int uiLocalVarBitCount;
    const unsigned int uiMemberVarBitCount;
};

class WriteInstructionsFunctor : public InstructionStream::InstructionFunctor {
    WriteInstructionsFunctor(const WriteInstructionsFunctor &);
public:
    WriteInstructionsFunctor(const Internal::WritableStringTable &, BSStorage &);
    virtual ~WriteInstructionsFunctor();
    virtual BSContainer::ForEachResult operator()(const ByteCode::Argument &);
    virtual BSContainer::ForEachResult operator()(ByteCode::Opcode, unsigned int);
    bool QSuccess() const;
private:
    WriteInstructionsFunctor &operator=(const WriteInstructionsFunctor &);
    const Internal::WritableStringTable &StringTable;
    BSStorage &rOutput;
    ByteCode::Opcode eOpcode;
    unsigned int uiCurArgument;
    unsigned int uiNumArguments;
    bool bValid;
};

class BuildInstructionOffsetMapFunctor : public ByteCode::PackedInstructionStream::InstructionFunctor {
    BuildInstructionOffsetMapFunctor(const BuildInstructionOffsetMapFunctor &);
public:
    BuildInstructionOffsetMapFunctor();
    virtual BSContainer::ForEachResult operator()(const ByteCode::Argument &);
    virtual BSContainer::ForEachResult operator()(ByteCode::Opcode, unsigned int, unsigned int);
    void SwapOutput(BSTScrapHashMap<unsigned int, unsigned int> &);
private:
    BuildInstructionOffsetMapFunctor &operator=(const BuildInstructionOffsetMapFunctor &);
    unsigned int uiCurrentInstruction;
    BSTScrapHashMap<unsigned int, unsigned int> InstructionMap;
};

class UnpackInstructionsFunctor : public ByteCode::PackedInstructionStream::InstructionFunctor {
    UnpackInstructionsFunctor(const UnpackInstructionsFunctor &);
public:
    UnpackInstructionsFunctor(InstructionStream &, const BSTScrapHashMap<unsigned int, unsigned int> &, unsigned int);
    virtual ~UnpackInstructionsFunctor();
    virtual BSContainer::ForEachResult operator()(const ByteCode::Argument &);
    virtual BSContainer::ForEachResult operator()(ByteCode::Opcode, unsigned int, unsigned int);
private:
    UnpackInstructionsFunctor &operator=(const UnpackInstructionsFunctor &);
    unsigned int QCurrentInstruction() const;
    InstructionStream &rOutputStream;
    const BSTScrapHashMap<unsigned int, unsigned int> &InstructionOffsetMap;
    const unsigned int uiNumInstructionsC;
    ScrapHeap *pScrapHeap;
    InstructionBuilder *pCurrentBuilder;
    unsigned int uiNextInstruction;
    ByteCode::Opcode eCurOpcode;
    unsigned int uiCurArgument;
    unsigned int uiNumArguments;
};

class CollectStringsFunctor : public InstructionStream::InstructionFunctor {
    CollectStringsFunctor(const CollectStringsFunctor &);
public:
    CollectStringsFunctor(Internal::WritableStringTable &);
    virtual ~CollectStringsFunctor();
    virtual BSContainer::ForEachResult operator()(const ByteCode::Argument &);
    virtual BSContainer::ForEachResult operator()(ByteCode::Opcode, unsigned int);
private:
    CollectStringsFunctor &operator=(const CollectStringsFunctor &);
    Internal::WritableStringTable &rStringTable;
};

}  // namespace

}  // namespace UnlinkedTypes

}  // namespace BSScript
