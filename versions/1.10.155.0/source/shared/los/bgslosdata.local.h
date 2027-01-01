#pragma once

class BitReader {
public:
    BitReader(unsigned char * apInput);
    unsigned int ReadGolombCode(unsigned int auiFactor);
    bool ReadBit();
    unsigned int QPosition() const;
protected:
    unsigned int LoadValue(unsigned int auiByte) const;
    unsigned int CountTrailingZeros(unsigned int auiValue) const;
    unsigned char * pInput;  // 0x0
    unsigned int uiPosition;  // 0x8
};
