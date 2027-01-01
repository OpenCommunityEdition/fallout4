#include "bscore/bsassert.h"
#include "shared/los/bgslosgengridconstructor.h"
#include "shared/los/bgslosgengridconstructor.local.h"
#include "shared/los/bgslosutilities.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\LOS\\BGSLOSGenGridConstructor.cpp"

BGSLOSGenGridConstructor::~BGSLOSGenGridConstructor() {
    Clear();
}

unsigned int BGSLOSGenGridConstructor::Log2Ceil(unsigned int auiValue) const {
    for (unsigned int i = 0; i < 32; ++i) {
        if (auiValue < 1 << i)
            return i;
    }
    return 0;
}

BGSLOSGenRLEReader::BGSLOSGenRLEReader(unsigned char *apInput, unsigned int auiInputBits, bool abZero) : pInput(apInput),
                                       uiInputBits(auiInputBits), uiPosition(0), bZero(abZero) {}

bool BGSLOSGenRLEReader::Read(unsigned int &aruiRunLength) {
    if (uiPosition >= uiInputBits)
        return false;
    unsigned int uiValue = 0;
    do {
        if (BGSLOSUtilities::TestBit(pInput, uiPosition) == bZero)
            break;
        ++uiPosition;
        ++uiValue;
    } while (uiPosition < uiInputBits);
    aruiRunLength = uiValue;
    bZero = !bZero;
    return true;
}

bool BGSLOSGenRLEReader::QZero() const {
    return bZero;
}

BGSLOSGenBitWriter::BGSLOSGenBitWriter(unsigned char *apOutput, unsigned int auiOutputSize) : pOutput(apOutput), uiPosition(0),
                                       uiSize(auiOutputSize) {}

void BGSLOSGenBitWriter::AddBit(bool abValue) {
    BSASSERT(346, uiPosition >> 3 < uiSize, "Bitwriter is writing outside the buffer");
    unsigned int uiPosition2 = uiPosition;
    uiPosition = uiPosition2 + 1;
    BGSLOSUtilities::SetBit(pOutput, uiPosition2, abValue);
}

unsigned int BGSLOSGenBitWriter::QPosition() const {
    return uiPosition;
}
