#pragma once

class BSSaveDataSystemUtilityImage;

class BSSaveDataSystemUtilityImage {
public:
    BSSaveDataSystemUtilityImage(const BSSaveDataSystemUtilityImage &);
    BSSaveDataSystemUtilityImage();
    BSSaveDataSystemUtilityImage & operator=(const BSSaveDataSystemUtilityImage & arRhs);
    unsigned int iSize;  // 0x0
    unsigned int iWidth;  // 0x4
    unsigned int iHeight;  // 0x8
    char * pBuffer;  // 0x10
};
