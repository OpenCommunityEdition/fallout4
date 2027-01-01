#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string>
#include <sstream>
#include <stdlib.h>

// @f4 0x14292cf60
// BSSysInfoSystemUtility::~BSSysInfoSystemUtility   bssysinfosystemutility.cpp:54
namespace f4m_14292cf70 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_1430a2100[];
}

void BSSysInfoSystemUtility_dtor(void* self)
{
    *(void**)self = DAT_1430a2100;
}
}   // namespace f4m_14292cf70

// @f4 0x14292cf80
// BSSysInfoSystemUtility::Initialize   bssysinfosystemutility.cpp:94
namespace f4m_14292cf90 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};


void BSSysInfoSystemUtility_Initialize(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s1();
    return;
}
}   // namespace f4m_14292cf90

// @f4 0x14292cf90
// BSSysInfoSystemUtility::Destroy   bssysinfosystemutility.cpp:102
namespace f4m_14292cfa0 {
class Object_14292cfa0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Notify();  // slot 2
    uint32_t state;  // 08
};

// Sets the state to 20 and calls slot 2.
void BSSysInfoSystemUtility_Destroy(Object_14292cfa0* object)
{
    object->state = 20;
    object->Notify();
}
}   // namespace f4m_14292cfa0

// @f4 0x14292cfb0
// BSSysInfoSystemUtility::GetLanguage   bssysinfosystemutility.cpp:62
namespace f4m_14292cfc0 {
// Returns the index of a name in the 21-entry lookup table, or 20 when not found.
extern const char* BSSysInfoSystemUtility_LanguageStringsA[21];

int BSSysInfoSystemUtility_GetLanguage(const char* name)
{
    int index = 20;
    const char* const* entry = BSSysInfoSystemUtility_LanguageStringsA;
    for (int i = 0; i < 21; ++i)
    {
        if (index != 20)
            break;
        if (_stricmp(entry[i], name) == 0)
            index = i;
    }
    return index;
}
}   // namespace f4m_14292cfc0

// @f4 0x14292d020
// BSSysInfoSystemUtility::GetEFIGSLanguage   bssysinfosystemutility.cpp:81
namespace f4m_14292d030 {
// Values up to 5 stay; 8 stays; everything else becomes 1.
int32_t BSSysInfoSystemUtility_GetEFIGSLanguage(int32_t value)
{
    if (value > 5 && value != 8) {
        value = 1;
    }
    return value;
}
}   // namespace f4m_14292d030

// @f4 0x14292d040
// BSSysInfoSystemUtility::BSSysInfoSystemUtility   bssysinfosystemutility.cpp:47
namespace f4m_14292d050 {
struct Object
{
	void** pVtable;
	unsigned int u8;
};
extern void* DAT_1430a2100[];

Object* BSSysInfoSystemUtility_ctor(Object* apThis)
{
	apThis->u8 = 0x14;
	apThis->pVtable = DAT_1430a2100;
	return apThis;
}
}   // namespace f4m_14292d050

// @f4 0x14292d060
// BSSysInfoSystemUtility::`scalar deleting destructor'
namespace f4m_14292d070 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSSysInfoSystemUtility, vtable slot 0 is its scalar deleting destructor)
class BSSysInfoSystemUtility
{
public:
	virtual ~BSSysInfoSystemUtility() {}

	void* BSSysInfoSystemUtility_scalar_deleting_destructor(unsigned int flags);
};

void* BSSysInfoSystemUtility::BSSysInfoSystemUtility_scalar_deleting_destructor(unsigned int flags)
{
	this->BSSysInfoSystemUtility::~BSSysInfoSystemUtility();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14292d070

// @f4 0x14292d0b0
// BSSysInfoSystemUtility::DoDestroy   bssysinfosystemutility.h:96
namespace f4m_14292d0c0 {
class BSSysInfoSystemUtility;

void BSSysInfoSystemUtility_DoDestroy(BSSysInfoSystemUtility*)
{
}
}   // namespace f4m_14292d0c0

// @f4 0x14292d0c0
// BSSysInfoSystemUtility::DoInitialize   bssysinfosystemutility.h:95
namespace f4m_14292d0d0 {
class BSSysInfoSystemUtility;

void BSSysInfoSystemUtility_DoInitialize(BSSysInfoSystemUtility*)
{
}
}   // namespace f4m_14292d0d0
