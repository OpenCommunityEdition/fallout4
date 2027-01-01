#include "f4_common.h"
#include <type_traits>
#include <intrin.h>
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>
#include <cstdint>
#include <Windows.h>
#include "MemoryManager.h"
#include <emmintrin.h>
#include <new>

// @f4 0x140d24960
// `anonymous namespace'::ReferenceIsPersistent   deferreddeleter.cpp:291
namespace f4m_140d24970 {
struct Type_1458cf080;

struct Type_1458cf080
{
	char pad00[0x100d];
	unsigned char u100d;
};

extern Type_1458cf080* DAT_1458cf080;
unsigned char TESObjectREFR_GetRefPersists();

unsigned char ReferenceIsPersistent_f()
{
	unsigned char r0 = TESObjectREFR_GetRefPersists();
	if ((unsigned char)r0)
	{
	Type_1458cf080* v0 = DAT_1458cf080;
	if (v0)
	{
	if (!v0->u100d)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_140d24970

// @f4 0x140d24f70
// `anonymous namespace'::DDQueueCollection::ProcessEvent   deferreddeleter.cpp:696
namespace f4m_140d24f80 {
void DDQueueCollection_DeleteAll();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t DDQueueCollection_ProcessEvent(char* arg0, char* arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    if (value1 == 3) {
        DDQueueCollection_DeleteAll();
    }
    return 0;
}
}   // namespace f4m_140d24f80

// @f4 0x140d2fd90
// `anonymous namespace'::DDQueueCollection::IsDeletingDefferred   deferreddeleter.cpp:539
namespace f4m_140d2fda0 {
struct Object;
struct Type_145a73360;

struct Object
{
	char pad00[0x80];
	unsigned char u80;
};

struct Type_145a73360
{
	char pad00[0x360];
	unsigned int u360;
};

extern Type_145a73360* pSaveLoadGame;

unsigned char DDQueueCollection_IsDeletingDefferred(Object* apThis)
{
	if (apThis->u80)
	{
	Type_145a73360* v0 = pSaveLoadGame;
	unsigned int v1 = v0->u360 >> 1;
	if (!v0 || !((unsigned char)(v1) & 1))
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140d2fda0
