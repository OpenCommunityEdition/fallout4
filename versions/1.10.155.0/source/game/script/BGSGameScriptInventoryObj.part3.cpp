#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "BSFixedString.h"

// @f4 0x1412c6d10
// GameScript::IsInContainer   bgsgamescriptinventoryobj.cpp:212
namespace f4m_1412c6d20 {
struct Object;
class Type1_0;

struct Object
{
	Type1_0* p0;
	unsigned short u8;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual unsigned __int64 V51();
};



unsigned char GameScript_IsInContainer(Object* apThis)
{
	if (apThis->u8)
	{
	unsigned __int64 r0 = apThis->p0->V51();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	if (apThis->u8)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_1412c6d20
