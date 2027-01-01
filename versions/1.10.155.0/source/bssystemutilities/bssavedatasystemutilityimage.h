#pragma once

class BSSaveDataSystemUtilityImage;

class BSSaveDataSystemUtilityImage {
public:
    BSSaveDataSystemUtilityImage(const BSSaveDataSystemUtilityImage &);
    BSSaveDataSystemUtilityImage() : iSize(0), iWidth(0), iHeight(0), pBuffer(0) {}
    BSSaveDataSystemUtilityImage & operator=(const BSSaveDataSystemUtilityImage & arRhs) {
        iSize = arRhs.iSize;
        iWidth = arRhs.iWidth;
        iHeight = arRhs.iHeight;
        pBuffer = arRhs.pBuffer;
        return *this;
    }
    unsigned int iSize;  // 0x0
    unsigned int iWidth;  // 0x4
    unsigned int iHeight;  // 0x8
    char * pBuffer;  // 0x10
};
