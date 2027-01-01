#include "bscore/bscoretypes.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/memorymanager.h"
#include "bsscript/bsscriptbytecode.h"
#include "bsscript/bsscriptunlinkedtypes.local.h"
#include "bssystem/bsstorage.h"

namespace BSScript { namespace UnlinkedTypes { namespace {

unsigned int CountInstructionInfo::QNumJumps() const {
    return uiNumJumps;
}

CountInstructionInfo::CountInstructionInfo(unsigned int auiLocalVarBitCount, unsigned int auiMemberVarBitCount) : uiNumInstructionBits(0),
                                           uiNumJumps(0), uiNumOutputArgs(0), uiLocalVarBitCount(auiLocalVarBitCount),
                                           uiMemberVarBitCount(auiMemberVarBitCount) {}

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

BSContainer::ForEachResult CollectStringsFunctor::operator()(ByteCode::Opcode aeOpcode, unsigned int auiValue) {
    return BSContainer::Continue;
}

}}}  // namespace BSScript::UnlinkedTypes
