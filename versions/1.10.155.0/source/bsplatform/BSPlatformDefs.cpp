#include "f4_common.h"
#include "NiPoint3.h"
#include <new>
#include "BSTArray.h"
#include <cstdint>
#include <float.h>
#include <stdint.h>

// @f4 0x14256bd00
// BSPlatform::Steam::QCcPackAppId   bsplatformdefs.cpp:35
namespace f4m_14256bd10 {
// Returns the fixed value 0x9205e; what the value means is not known yet.
int BSPlatform_Steam_QCcPackAppId()
{
    return 0x9205e;
}
}   // namespace f4m_14256bd10

// @f4 0x14256bd10
// BSPlatform::Xbox::QProductIdW   bsplatformdefs.cpp:43
namespace f4m_14256bd20 {
extern void* DAT_1438ad8e8;

void* BSPlatform_Xbox_QProductIdW()
{
    return DAT_1438ad8e8;
}
}   // namespace f4m_14256bd20

// @f4 0x14256bd20
// BSPlatform::PS4::QCreationClubStoreCategory   bsplatformdefs.cpp:51
namespace f4m_14256bd30 {
// src: reasoned name

extern unsigned char DAT_143036a78[];

void* BSPlatform_PS4_QCreationClubStoreCategory()
{
    return DAT_143036a78;
}
}   // namespace f4m_14256bd30
