#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <emmintrin.h>
#include "havok_base.h"
#include <stddef.h>
#include <stdint.h>
#include <windows.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141dcdee0
// hknpSafeEaseConstraintsAction::hknpSafeEaseConstraintsAction   hknpsafeeaseconstraintsaction.cpp:25
namespace f4m_141dcdef0 {
struct Arg1;
struct Object;

struct Member558_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x558];
	Member558_Arg1 k558;
};

struct Object
{
	void** pVtable;
	char pad08[0x48];
	Arg1* p50;
};

extern char DAT_142e44798[];
extern void* DAT_142e44748[];
void hknpEaseConstraintsAction_ctor();
void hknpSafeEaseConstraintsAction_onConstraintDestroyedSignal();
void hkSignal2_subscribe(void*, Object*, void*, void*);

Object* hknpSafeEaseConstraintsAction_ctor(Object* apThis, Arg1* apArg1)
{
	hknpEaseConstraintsAction_ctor();
	apThis->p50 = apArg1;
	apThis->pVtable = DAT_142e44748;
	hkSignal2_subscribe(&apArg1->k558, apThis, hknpSafeEaseConstraintsAction_onConstraintDestroyedSignal, DAT_142e44798);
	return apThis;
}
}   // namespace f4m_141dcdef0

// @f4 0x141dcdf80
// hknpSafeEaseConstraintsAction::onConstraintDestroyedSignal   hknpsafeeaseconstraintsaction.cpp:40
namespace f4m_141dcdf90 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    void* m30;
    int m38;
    uint8_t pad3c[0x14];
    void* m50;
};

struct Object2
{
    int m0;
};

void* hknpActionManager_removeAction(void*, void*, Object*);
void* hknpEaseConstraintsAction_restoreConstraints(Object*, void*, float, int);
void* hknpBSWorld_getActionManager(void*);

void hknpSafeEaseConstraintsAction_onConstraintDestroyedSignal(Object* apArg1, void* apArg2, int apArg3)
{
    __int64 tmp;
    __int64 value;
    void* value2;
    int cur;
    Object2* cur2;
    __int64 cur3;
    void* result;
    void* result2;
    void* result3;
    value = (__int64)apArg1->m38;
    cur = 0;
    cur3 = cur;
    if (value > 0)
    {
        value2 = apArg1->m30;
        cur2 = (Object2*)value2;
        do
        {
            if (cur2->m0 == apArg3)
            {
                goto L_3a;
            }
            cur = cur + 1;
            cur2 = (Object2*)((uint8_t*)cur2 + 0x4);
            cur3 = cur3 + 1;
        } while (cur3 < value);
        return;
        L_3a: ;
        if (cur != -1)
        {
            result = hknpEaseConstraintsAction_restoreConstraints(apArg1, apArg1->m50, 0.0f, cur);
            result2 = hknpBSWorld_getActionManager(apArg1->m50);
            result3 = hknpActionManager_removeAction(result2, &tmp, apArg1);
        }
    }
}
}   // namespace f4m_141dcdf90
