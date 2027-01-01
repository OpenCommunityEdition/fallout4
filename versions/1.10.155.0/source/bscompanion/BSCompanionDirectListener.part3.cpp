#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>
#include <memory>
#include <stdint.h>

// @f4 0x141b0cb70
// BSCompanionDirectListener::~BSCompanionDirectListener   bscompaniondirectlistener.cpp:36
namespace f4m_141b0cb80 {
uint64_t BSSocket_Disconnect(uint64_t);
uint64_t BSSocket_Close(uint64_t);
uint64_t BSFixedString_dtor(uint64_t);
uint64_t BSCompanionIListener_dtor(uint64_t);

extern unsigned char DAT_142e0a838[];

uint64_t BSCompanionDirectListener_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 8) - 0x8) = reinterpret_cast<uintptr_t>(DAT_142e0a838);
    BSSocket_Disconnect((arg1 + 8));
    BSSocket_Close(arg1 + 0x8);
    BSFixedString_dtor(arg1 + 0x18);
    return BSCompanionIListener_dtor(arg1);
}
}   // namespace f4m_141b0cb80

// @f4 0x141b0cbc0
// BSCompanionDirectListener::Accept   bscompaniondirectlistener.cpp:44
namespace f4m_141b0cbd0 {
struct Object;
struct Local10;
struct Local8;
struct Arg1;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
};

struct Local10
{
	unsigned __int64 u0;
};

struct Local8
{
	unsigned int u0;
};

struct Arg1
{
	unsigned char u0;
};

extern unsigned int BSSocketError_NONE;
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern unsigned int BSSocketError_INACTIVEDISABLED;
void BSListenSocket_Accept(void*, void*, void*);
void MemoryManager_UpdateInitState(void*, void*);
unsigned int BSCompanionDirectConnection_ctor(unsigned __int64, unsigned __int64);
void BSListenSocket_Renew(void*);

unsigned int BSCompanionDirectListener_Accept(Object* apThis, Arg1* apArg1)
{
	Local8 kLocal8;
	Local10 kLocal10;
	kLocal10.u0 = 0xffffffffffffffff;
	BSListenSocket_Accept(&apThis->k8, &kLocal8, &kLocal10);
	unsigned int v0 = kLocal8.u0;
	apArg1->u0 = 0;
	if (BSSocketError_NONE == v0)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r2 = (unsigned __int64)DAT_1438cc980.Allocate(0x108, 0, false);
	if (!r2)
	{
	return 0;
	}
	unsigned int r3 = BSCompanionDirectConnection_ctor(r2, kLocal10.u0);
	return (unsigned int)r3;
	}
	if (BSSocketError_INACTIVEDISABLED == v0)
	{
	BSListenSocket_Renew(&apThis->k8);
	apArg1->u0 = 1;
	}
	return 0;
}
}   // namespace f4m_141b0cbd0

// @f4 0x141b0cc90
// BSCompanionDirectListener::`scalar deleting destructor'
namespace f4m_141b0cca0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    unsigned char m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e0a838[];
extern unsigned char DAT_1438cc980[];
void* BSCompanionIListener_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* BSSocket_Disconnect(void*, int);
void* BSSocket_Close(void*);

void* BSCompanionDirectListener_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e0a838;
    BSSocket_Disconnect(&apArg1->m8, apArg2);
    BSSocket_Close(&apArg1->m8);
    BSFixedString_dtor(&apArg1->m18);
    BSCompanionIListener_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141b0cca0
