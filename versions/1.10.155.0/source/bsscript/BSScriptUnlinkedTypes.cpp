#include "bsscript/bsscriptbytecode.h"
#include "bsscript/bsscriptunlinkedtypes.local.h"
#include "bssystem/bsstorage.h"

namespace BSScript { namespace UnlinkedTypes { namespace {

unsigned int CountInstructionInfo::QNumJumps() const {
    return uiNumJumps;
}

CountInstructionInfo::CountInstructionInfo(unsigned int auiLocalVarBitCount, unsigned int auiMemberVarBitCount) : uiNumInstructionBits(0), uiNumJumps(0), uiNumOutputArgs(0), uiLocalVarBitCount(auiLocalVarBitCount), uiMemberVarBitCount(auiMemberVarBitCount) {}

CountInstructionInfo::~CountInstructionInfo() {}

WriteInstructionsFunctor::WriteInstructionsFunctor(const Internal::WritableStringTable &aStringTable, BSStorage &arOutput) : StringTable(aStringTable), rOutput(arOutput), eOpcode(ByteCode::Noop), uiCurArgument(0), uiNumArguments(0), bValid(true) {}

WriteInstructionsFunctor::~WriteInstructionsFunctor() {}

unsigned int UnpackInstructionsFunctor::QCurrentInstruction() const {
    return uiNextInstruction - 1;
}

CollectStringsFunctor::CollectStringsFunctor(Internal::WritableStringTable &arStringTable) : rStringTable(arStringTable) {}

CollectStringsFunctor::~CollectStringsFunctor() {}

}}}  // namespace BSScript::UnlinkedTypes
