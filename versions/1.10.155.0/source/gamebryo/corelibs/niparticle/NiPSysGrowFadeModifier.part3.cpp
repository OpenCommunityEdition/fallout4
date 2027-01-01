#include "f4_common.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include <new>

// @f4 0x141c73cf0
// NiPSysGrowFadeModifier::NiPSysGrowFadeModifier   nipsysgrowfademodifier.cpp:31
namespace f4m_141c73d00 {
struct Object;

class BSFixedString
{
public:
	BSFixedString(const char*);
	~BSFixedString();

	void* data;
};

struct Object
{
	void** pVtable;
	char pad08[0x28];
	float f30;
	unsigned short u34;
	char pad36[0x2];
	float f38;
	unsigned short u3c;
	char pad3e[0x2];
	float f40;
};

extern void* DAT_142e2b078[];
void NiPSysModifier_ctor(Object*, const BSFixedString&, unsigned int);

Object* NiPSysGrowFadeModifier_ctor(Object* apThis, const char* apArg1, float afArg2, unsigned short auiArg3, float afArg4, unsigned short auiArg5, float afArg6)
{
	NiPSysModifier_ctor(apThis, BSFixedString(apArg1), 0xbb8);
	apThis->u34 = (unsigned short)((unsigned short)auiArg3);
	apThis->f30 = afArg2;
	apThis->f38 = afArg4;
	apThis->pVtable = DAT_142e2b078;
	apThis->f40 = afArg6;
	apThis->u3c = (unsigned short)((unsigned short)auiArg5);
	return apThis;
}
}   // namespace f4m_141c73d00
