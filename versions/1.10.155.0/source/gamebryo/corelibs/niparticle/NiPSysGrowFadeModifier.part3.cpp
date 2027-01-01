#include "f4_common.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include <new>

// @f4 0x141c738b0
// NiPSysGrowFadeModifier::CreateClone   nipsysgrowfademodifier.cpp:95
namespace f4m_141c738c0 {
extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;void MemoryManager_UpdateInitState(MemoryManager*,int*);
extern __declspec(thread) unsigned int etMemContextS;
struct TagScope {unsigned old;TagScope(unsigned tag):old(etMemContextS){etMemContextS=tag;}~TagScope(){etMemContextS=old;}};
struct Clone;
struct UnknownBase_FUN_141c65180 {virtual void slot0();
int field8;
int fieldc;
int field10;
int field14;
int field18;
int field1c;
int field20;
int field24;
int field28;
int field2c;
UnknownBase_FUN_141c65180() throw();void NiPSysModifier_CopyMembers(UnknownBase_FUN_141c65180*,Clone*);};
struct NiPSysGrowFadeModifier: UnknownBase_FUN_141c65180 {virtual void slot0();float a;short b;float c;short d;float e;
 NiPSysGrowFadeModifier() throw():a(0),b(0),c(0),d(0),e(0){}
 UnknownBase_FUN_141c65180* NiPSysGrowFadeModifier_CreateClone(Clone*);
};
UnknownBase_FUN_141c65180* NiPSysGrowFadeModifier::NiPSysGrowFadeModifier_CreateClone(Clone* clone){
 TagScope scope(0x3e);
 if(DAT_1438cce00!=2)MemoryManager_UpdateInitState(&DAT_1438cc980,&DAT_1438cce00);
 void* memory=DAT_1438cc980.Allocate(sizeof(NiPSysGrowFadeModifier),0,false);
 NiPSysGrowFadeModifier* p=memory?new(memory)NiPSysGrowFadeModifier:0;
 NiPSysModifier_CopyMembers(p,clone);
 p->a=a;p->b=b;p->c=c;p->d=d;p->e=e;
 return p;
}
}   // namespace f4m_141c738c0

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
