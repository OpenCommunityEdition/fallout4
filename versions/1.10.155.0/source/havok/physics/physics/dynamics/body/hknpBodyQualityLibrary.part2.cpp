#include "f4_common.h"


// @f4 0x14176f4b0
// hknpBodyQualityLibrary::hknpBodyQualityLibrary   hknpbodyqualitylibrary.cpp:27
namespace f4m_14176f4c0 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    unsigned char m_padding08_10[0x08];
};

class hknpBodyQuality
{
public:
    hknpBodyQuality();

    unsigned char m_padding00_10[0x10];
};

class hknpBodyQualityLibrary : public hkReferencedObject
{
public:
    hknpBodyQualityLibrary(hkFinishLoadedObjectFlag flag);

    volatile unsigned __int64 m_qualityModifiedSignal;
    unsigned char m_padding18_20[0x08];
    hknpBodyQuality m_qualities[32];
};

// src: PC_PDB_2019 0x14176f4c0
hknpBodyQualityLibrary::hknpBodyQualityLibrary(hkFinishLoadedObjectFlag flag)
    : m_qualityModifiedSignal(0)
{
}
}   // namespace f4m_14176f4c0
