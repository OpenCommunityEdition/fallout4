#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1409f9990
// PipboyCommandResult::PipboyCommandResult   pipboycommandresult.cpp:32
namespace f4m_1409f99a0 {
struct Object;

struct Object
{
	void** pVtable;
	unsigned int u8;
	unsigned char uc;
	unsigned char ud;
};

extern void* DAT_142d12208[];

Object* PipboyCommandResult_ctor(Object* apThis, unsigned int auiArg1, unsigned char auiArg2, unsigned char auiArg3)
{
	apThis->u8 = (unsigned int)auiArg1;
	apThis->uc = (unsigned char)auiArg2;
	apThis->pVtable = DAT_142d12208;
	apThis->ud = (unsigned char)auiArg3;
	return apThis;
}
}   // namespace f4m_1409f99a0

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

// @f4 0x142a764b0
// `dynamic initializer for 'PipboyCommandResult::CommandIdKeySC''   pipboycommandresult.cpp:24
namespace f4m_142a764c0 {
extern unsigned char PipboyCommandResult_CommandIdKeySC[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void destroy_CommandIdKeySC();

void init_CommandIdKeySC()
{
    BSFixedStringCS_ctor(PipboyCommandResult_CommandIdKeySC, "id");
    atexit_f(destroy_CommandIdKeySC);
}
}   // namespace f4m_142a764c0

// @f4 0x142a764e0
// `dynamic initializer for 'PipboyCommandResult::CommandSuccessKeySC''   pipboycommandresult.cpp:25
namespace f4m_142a764f0 {
class BSFixedString;

extern BSFixedString PipboyCommandResult_CommandSuccessKeySC;
extern void BSFixedStringCS_ctor(BSFixedString* value, const char* text);
extern void destroy_CommandSuccessKeySC();
extern int atexit_f(void (*cleanup)());

void init_CommandSuccessKeySC()
{
    BSFixedStringCS_ctor(&PipboyCommandResult_CommandSuccessKeySC, "success");
    atexit_f(destroy_CommandSuccessKeySC);
}
}   // namespace f4m_142a764f0

// @f4 0x142bc74d0
// `dynamic atexit destructor for 'PipboyCommandResult::CommandIdKeySC''
namespace f4m_142bc74e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyCommandResult_CommandIdKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_CommandIdKeySC() { BSFixedStringCS_dtor(&PipboyCommandResult_CommandIdKeySC); }
}   // namespace f4m_142bc74e0

// @f4 0x142bc74e0
// `dynamic atexit destructor for 'PipboyCommandResult::CommandSuccessKeySC''
namespace f4m_142bc74f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyCommandResult_CommandSuccessKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_CommandSuccessKeySC() { BSFixedStringCS_dtor(&PipboyCommandResult_CommandSuccessKeySC); }
}   // namespace f4m_142bc74f0
