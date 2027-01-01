#include "f4_common.h"


// @f4 0x141c76ed0
// NiPSysPositionModifier::NiPSysPositionModifier   nipsyspositionmodifier.cpp:25
namespace f4m_141c76ee0 {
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
};

extern void* DAT_142e2bee8[];
void NiPSysModifier_ctor(Object*, const BSFixedString&, unsigned int);

Object* NiPSysPositionModifier_ctor(Object* apThis, const char* apArg1)
{
	NiPSysModifier_ctor(apThis, BSFixedString(apArg1), 0x1770);
	apThis->pVtable = DAT_142e2bee8;
	return apThis;
}
}   // namespace f4m_141c76ee0
