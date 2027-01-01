#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string>
#include <sstream>
#include <stdlib.h>

// @f4 0x14292d720
// BSGameStreamUtility::~BSGameStreamUtility   bsgamestreamutility.cpp:20
namespace f4m_14292d730 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_1430a2120[];
}

void BSGameStreamUtility_dtor(void* self)
{
    *(void**)self = DAT_1430a2120;
}
}   // namespace f4m_14292d730

// @f4 0x14292d740
// BSGameStreamUtility::IsChunkInstalled   bsgamestreamutility.cpp:60
namespace f4m_14292d750 {
class BSGameStreamUtility;

bool BSGameStreamUtility_IsChunkInstalled(const BSGameStreamUtility*)
{
    return true;
}
}   // namespace f4m_14292d750

// @f4 0x14292d750
// BSGameStreamUtility::doInitialize   bsgamestreamutility.cpp:27
namespace f4m_14292d760 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned char u8;
	unsigned char u9;
	unsigned char ua;
	char pad0b[0x1];
	unsigned int uc;
	unsigned int u10;
};



void BSGameStreamUtility_doInitialize(Object* apThis, unsigned char auiArg1, void*, void*, unsigned int auiArg4, unsigned int auiArg5, unsigned char auiArg6, unsigned char auiArg7)
{
	apThis->u9 = (unsigned char)auiArg1;
	apThis->uc = (unsigned int)auiArg4;
	apThis->u10 = (unsigned int)auiArg5;
	apThis->ua = (unsigned char)((unsigned char)auiArg6);
	apThis->u8 = (unsigned char)((unsigned char)auiArg7);
}
}   // namespace f4m_14292d760

// @f4 0x14292d780
// BSGameStreamUtility::doDestroy   bsgamestreamutility.cpp:52
namespace f4m_14292d790 {
class BSGameStreamUtility;

void BSGameStreamUtility_doDestroy(BSGameStreamUtility*)
{
}
}   // namespace f4m_14292d790

// @f4 0x14292d790
// BSGameStreamUtility::doGetInstallProgress   bsgamestreamutility.cpp:95
namespace f4m_14292d7a0 {
extern float DAT_142c48d60;

float BSGameStreamUtility_doGetInstallProgress()
{
    return DAT_142c48d60;
}
}   // namespace f4m_14292d7a0

// @f4 0x14292d7a0
// BSGameStreamUtility::doGetAllGameDataAvailable   bsgamestreamutility.cpp:120
namespace f4m_14292d7b0 {
struct Interface
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual float unknown020();
};

struct Object : Interface
{
    uint8_t unknown008[1];
    uint8_t flag009;
};

extern float DAT_142c48d60;

uint8_t BSGameStreamUtility_doGetAllGameDataAvailable(Object* object)
{
    if (object->flag009 != 0)
        return 1;
    return object->unknown020() >= DAT_142c48d60;
}
}   // namespace f4m_14292d7b0
