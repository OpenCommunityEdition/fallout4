#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x1402f8e00
// BGSPackIn::BGSPackIn   bgspackin.cpp:28
namespace f4m_1402f8e10 {
struct Object
{
	void** pVtable;
	char pad08[0x12];
	unsigned char uiValue;
};
extern void* DAT_142c72268[];
void TESForm_ctor(Object* apThis);

Object* BGSPackIn_ctor(Object* apThis)
{
	TESForm_ctor(apThis);
	apThis->pVtable = DAT_142c72268;
	apThis->uiValue = 0x8b;
	return apThis;
}
}   // namespace f4m_1402f8e10

// @f4 0x1402f94b0
// ConcreteFormFactory<BGSPackIn,139>::Create   tesform.h:210
namespace f4m_1402f94c0 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142c72268[];
void MemoryManager_UpdateInitState(void*, void*);
void TESForm_ctor(Result1*);

Result1* ConcreteFormFactory_Create()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x20, 0, false));
	if (r1)
	{
	TESForm_ctor(r1);
	r1->u1a = 0x8b;
	r1->pVtable = DAT_142c72268;
	return r1;
	}
	return r1;
}
}   // namespace f4m_1402f94c0

// @f4 0x1429c21e0
// `anonymous namespace'::`dynamic initializer for 'sPackInFactory''   bgspackin.cpp:19
namespace f4m_1429c21f0 {
extern void* sPackInFactory_f;
extern void* DAT_142c72518[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sPackInFactory();
int atexit_f(void (*apFunc)());

void init_sPackInFactory()
{
	IFormFactory_RegisterFormFactory(0x8b, &sPackInFactory_f);
	sPackInFactory_f = DAT_142c72518;
	atexit_f(destroy_sPackInFactory);
}
}   // namespace f4m_1429c21f0
