#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1409f99b0
// PipboyCommandResult::Serialize   pipboycommandresult.cpp:39
namespace f4m_1409f99c0 {
struct Object;
struct Localm38;

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned char uc;
};

struct Localm38
{
	char pad00[0x30];
};

extern char PipboyCommandResult_CommandIdKeySC[];
extern char PipboyCommandResult_CommandSuccessKeySC[];
unsigned __int64 BSFixedStringCS_QString(void*);
unsigned __int64 Json_Value_ctor(void*, unsigned int);
unsigned __int64 Json_Value_op_at(unsigned __int64, unsigned __int64);
void Json_Value_op_assign(unsigned __int64, unsigned __int64);
unsigned __int64 Json_Value_ctor_2(void*, unsigned int);

void PipboyCommandResult_Serialize(Object* apThis, unsigned __int64 auiArg1)
{
	Localm38 kLocalm38;
	unsigned __int64 r0 = BSFixedStringCS_QString(PipboyCommandResult_CommandIdKeySC);
	unsigned __int64 r1 = Json_Value_ctor(&kLocalm38, apThis->u8);
	unsigned __int64 r2 = Json_Value_op_at(auiArg1, r0);
	Json_Value_op_assign(r2, r1);
	unsigned __int64 r4 = BSFixedStringCS_QString(PipboyCommandResult_CommandSuccessKeySC);
	unsigned __int64 r5 = Json_Value_ctor_2(&kLocalm38, apThis->uc);
	unsigned __int64 r6 = Json_Value_op_at(auiArg1, r4);
	Json_Value_op_assign(r6, r5);
}
}   // namespace f4m_1409f99c0
