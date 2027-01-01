#include "bsscript/bsscriptbytecode.h"

namespace BSScript { namespace ByteCode {

PackedInstructionStream::PackedInstructionStream(void *apInstructionData, unsigned int auiNumInstructionBits,
                                                 unsigned int auiJumpTargetBitCount, unsigned int auiLocalVariableBitCount,
                                                 unsigned int auiMemberVariableBitCount) : uiNumInstructionBits(auiNumInstructionBits),
                                                 usJumpTargetBitCount(static_cast<unsigned short>(auiJumpTargetBitCount)),
                                                 ubLocalVariableBitCount(static_cast<unsigned char>(auiLocalVariableBitCount)),
                                                 ubMemberVariableBitCount(static_cast<unsigned char>(auiMemberVariableBitCount)),
                                                 pkInstructions(apInstructionData) {}

PackedInstructionStream::PackedInstructionStream() : uiNumInstructionBits(0), usJumpTargetBitCount(0), ubLocalVariableBitCount(0),
                                                 ubMemberVariableBitCount(0), pkInstructions(0) {}

PackedInstructionStream::~PackedInstructionStream() {
    RemoveInstructions();
}

void PackedInstructionStream::Adopt(PackedInstructionStream &arSource) {
    RemoveInstructions();
    uiNumInstructionBits = arSource.uiNumInstructionBits;
    usJumpTargetBitCount = arSource.usJumpTargetBitCount;
    ubLocalVariableBitCount = arSource.ubLocalVariableBitCount;
    ubMemberVariableBitCount = arSource.ubMemberVariableBitCount;
    pkInstructions = arSource.pkInstructions;
    arSource.uiNumInstructionBits = 0;
    arSource.usJumpTargetBitCount = 0;
    arSource.ubLocalVariableBitCount = 0;
    arSource.ubMemberVariableBitCount = 0;
    arSource.pkInstructions = 0;
}

unsigned int PackedInstructionStream::GetInstructionCount() const {
    return GetInstructionNumberForOffset(uiNumInstructionBits);
}

PackedInstructionStream::InstructionFunctor::~InstructionFunctor() {}

}}  // namespace BSScript::ByteCode
