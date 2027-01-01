#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bsscript/bsscriptbytecode.h"
#include "bsscript/bsscriptunlinkedtypes.h"
#include "bsscript/bsscriptunlinkedtypes.local.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsstorage.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

namespace BSScript { namespace UnlinkedTypes { namespace {

unsigned int CountInstructionInfo::QNumJumps() const {
    return uiNumJumps;
}

CountInstructionInfo::CountInstructionInfo(unsigned int auiLocalVarBitCount, unsigned int auiMemberVarBitCount) : uiNumInstructionBits(0),
                                           uiNumJumps(0), uiNumOutputArgs(0), uiLocalVarBitCount(auiLocalVarBitCount),
                                           uiMemberVarBitCount(auiMemberVarBitCount) {}

CountInstructionInfo::~CountInstructionInfo() {}

BSContainer::ForEachResult CountInstructionInfo::operator()(ByteCode::Opcode aeOpcode, unsigned int auiNumArguments) {
    uiNumInstructionBits += 6;
    uiNumOutputArgs = auiNumArguments;
    uiCurArg = 0;
    if (aeOpcode >= ByteCode::Jump) {
        if (aeOpcode > ByteCode::JumpF) {
            if (aeOpcode <= ByteCode::CallStatic)
                uiNumInstructionBits += 9;
        } else {
            ++uiNumJumps;
            uiNumOutputArgs = auiNumArguments - 1;
        }
    }
    return BSContainer::Continue;
}

BSContainer::ForEachResult CountInstructionInfo::operator()(const ByteCode::Argument &aArgument) {
    if (uiCurArg < uiNumOutputArgs)
        uiNumInstructionBits += aArgument.GetBitStreamSize(uiLocalVarBitCount, uiMemberVarBitCount);
    ++uiCurArg;
    return BSContainer::Continue;
}

WriteInstructionsFunctor::WriteInstructionsFunctor(const Internal::WritableStringTable &aStringTable, BSStorage &arOutput) :
                                                   StringTable(aStringTable), rOutput(arOutput), eOpcode(ByteCode::Noop), uiCurArgument(0),
                                                   uiNumArguments(0), bValid(true) {}

bool WriteInstructionsFunctor::QSuccess() const {
    return bValid;
}

WriteInstructionsFunctor::~WriteInstructionsFunctor() {}

BSContainer::ForEachResult BuildInstructionOffsetMapFunctor::operator()(const ByteCode::Argument &auiBitOffset) {
    return BSContainer::Stop;
}

UnpackInstructionsFunctor::UnpackInstructionsFunctor(InstructionStream &arOutputStream,
                                                     const BSTScrapHashMap<unsigned int, unsigned int> &aInstructionOffsetMap,
                                                     unsigned int auiNumInstructions) : rOutputStream(arOutputStream),
                                                     InstructionOffsetMap(aInstructionOffsetMap), uiNumInstructionsC(auiNumInstructions) {
    pScrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
    pCurrentBuilder = 0;
    uiNextInstruction = 0;
    eCurOpcode = ByteCode::Noop;
    uiCurArgument = 0;
    uiNumArguments = 0;
}

unsigned int UnpackInstructionsFunctor::QCurrentInstruction() const {
    return uiNextInstruction - 1;
}

CollectStringsFunctor::CollectStringsFunctor(Internal::WritableStringTable &arStringTable) : rStringTable(arStringTable) {}

CollectStringsFunctor::~CollectStringsFunctor() {}

BSContainer::ForEachResult CollectStringsFunctor::operator()(ByteCode::Opcode aeOpcode, unsigned int auiValue) {
    return BSContainer::Continue;
}

}}}  // namespace BSScript::UnlinkedTypes

namespace BSScript { namespace UnlinkedTypes {

InstructionStream::InstructionFunctor::~InstructionFunctor() {}

}}  // namespace BSScript::UnlinkedTypes

BSScript::UnlinkedTypes::InstructionStream::InstructionStream(unsigned int auiNumInstructions) : pScrapHeap(MemoryManager::Instance().GetThreadScrapHeap()), uiNumInstructions(auiNumInstructions), uiNumArguments(0), uiLocalVarBitCount(0), uiMemberVarBitCount(0), ScrapBuffer(static_cast<unsigned __int64>(auiNumInstructions) * 12, 8) {
    BSScript::ByteCode::PackedInstructionStream::InstructionInfo *data = static_cast<BSScript::ByteCode::PackedInstructionStream::InstructionInfo *>(ScrapBuffer.QPtr());
    pBaseIntruction = data;
    pCurrentInstruction = data;
    pCurrent = 0;
    pHead = 0;
    ppTail = &pHead;
}

BSScript::UnlinkedTypes::InstructionStream::InstructionStream(const BSTArray<BSScript::ByteCode::PackedInstructionStream::InstructionInfo> &akInstructions, const BSTArray<BSScript::ByteCode::Argument> &akArguments) : pScrapHeap(MemoryManager::Instance().GetThreadScrapHeap()), uiNumInstructions(akInstructions.QSize()), uiNumArguments(0), uiLocalVarBitCount(0), uiMemberVarBitCount(0), ScrapBuffer(static_cast<unsigned __int64>(akInstructions.QSize()) * 12, 8) {
    BSScript::ByteCode::PackedInstructionStream::InstructionInfo *buffer = static_cast<BSScript::ByteCode::PackedInstructionStream::InstructionInfo *>(ScrapBuffer.QPtr());
    pBaseIntruction = buffer;
    pCurrentInstruction = buffer;
    pHead = 0;
    pCurrent = 0;
    ppTail = &pHead;
    for (unsigned int uicurInst = 0; uicurInst < akInstructions.QSize(); ++uicurInst) {
        *pCurrentInstruction = (&akInstructions.GetFirst())[uicurInst];
        ++pCurrentInstruction;
    }
    for (unsigned int uicurArg = 0; uicurArg < akArguments.QSize(); ++uicurArg)
        AddArgument((&akArguments.GetFirst())[uicurArg]);
}

namespace BSScript { namespace UnlinkedTypes {

void Function::GetArgument(unsigned int auiIndex, BSFixedString &arsName, BSFixedString &arsType) const {
    arsName = ArgumentNamesA[auiIndex];
    arsType = ArgumentTypesA[auiIndex];
}

void Function::SetArgument(unsigned int auiIndex, const BSFixedString &arsName, const BSFixedString &arsType) {
    AutoMemContext memContext(MC_VM_TYPES, true, __FILE__, __LINE__);
    ArgumentNamesA[auiIndex] = arsName;
    ArgumentTypesA[auiIndex] = arsType;
}

void Function::GetLocal(unsigned int auiIndex, BSFixedString &arsName, BSFixedString &arsType) const {
    arsName = LocalNamesA[auiIndex];
    arsType = LocalTypesA[auiIndex];
}

void Function::SetLocal(unsigned int auiIndex, const BSFixedString &arsName, const BSFixedString &arsType) {
    AutoMemContext memContext(MC_VM_TYPES, true, __FILE__, __LINE__);
    LocalNamesA[auiIndex] = arsName;
    LocalTypesA[auiIndex] = arsType;
}

Object::~Object() {
    ClearClassInfo();
}

}}  // namespace BSScript::UnlinkedTypes
