#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string>
#include <sstream>
#include <stdlib.h>

// @f4 0x14292d4b0
// BSSystemUtilitiesStrings::QInstance   bssystemutilitiesstrings.cpp:33
namespace f4m_14292d4c0 {
// src: PC_PDB_2019 0x14292d4c0
// Original source file: BSSystemUtilities/BSSystemUtilitiesStrings.cpp
class BSSystemUtilitiesStrings
{
public:
    BSSystemUtilitiesStrings() throw()
    {
        for (int i = 0; i < 16; ++i)
            pcStrings[i] = 0;
    }

    static BSSystemUtilitiesStrings& QInstance();

    virtual void Initialize();

    const char* pcStrings[16];
};

extern unsigned int DAT_146734568;
extern BSSystemUtilitiesStrings ststringsUtility_f;

extern "C" void QInstance_2_destroy_ststringsUtility();
extern "C" void __cdecl atexit_f(void (__cdecl*)());

BSSystemUtilitiesStrings& BSSystemUtilitiesStrings::QInstance()
{
    if ((DAT_146734568 & 1) == 0)
    {
        DAT_146734568 |= 1;
        ststringsUtility_f.BSSystemUtilitiesStrings::BSSystemUtilitiesStrings();
        atexit_f(QInstance_2_destroy_ststringsUtility);
    }
    return ststringsUtility_f;
}
}   // namespace f4m_14292d4c0

// @f4 0x14292d530
// BSSystemUtilitiesStrings::Initialize   bssystemutilitiesstrings.cpp:42
namespace f4m_14292d540 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
};


void BSSystemUtilitiesStrings_Initialize(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s2();
    return;
}
}   // namespace f4m_14292d540

// @f4 0x14292d540
// BSSystemUtilitiesStrings::Destroy   bssystemutilitiesstrings.cpp:51
namespace f4m_14292d550 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void*, int*);
void MemoryManager_Deallocate(void*, void*, bool);

struct SlotArray_14292d550
{
    uint64_t unk00;
    void* slots[16];
};

void BSSystemUtilitiesStrings_Destroy(SlotArray_14292d550* array)
{
    for (uint32_t i = 0; i < 16; ++i)
    {
        void* item = array->slots[i];
        if (item != nullptr)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, item, false);
            array->slots[i] = nullptr;
        }
    }
}
}   // namespace f4m_14292d550

// @f4 0x14292d5c0
// BSSystemUtilitiesStrings::SetString   bssystemutilitiesstrings.cpp:69
namespace f4m_14292d5d0 {
extern uint8_t DAT_1438cc980[]; // memory manager
extern int DAT_1438cce00;       // its initialization state
void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

struct StringTable14292d5d0 {
    void* header;
    char* strings[1];

    void SetString(int index, const char* text);
};

// src: reasoned name (frees the slot's old copy and stores a heap copy of the new string)
void StringTable14292d5d0::SetString(int index, const char* text)
{
    char*& slot = strings[index];
    char* old = slot;
    if (old) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, old, false);
        slot = 0;
    }
    if (text) {
        size_t size = strlen(text) + 1;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        slot = static_cast<char*>(MemoryManager_Allocate(DAT_1438cc980, size, 0, false));
        memset(slot, 0, size);
        strcpy_s(slot, size, text);
    }
}
}   // namespace f4m_14292d5d0

// @f4 0x14292d6a0
// BSSystemUtilitiesStrings::BSSystemUtilitiesStrings   bssystemutilitiesstrings.cpp:16
namespace f4m_14292d6b0 {
extern unsigned char DAT_1430a21e0[];

uint64_t BSSystemUtilitiesStrings_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_1430a21e0);
    __stosq(reinterpret_cast<unsigned __int64*>(arg1 + 0x8), static_cast<unsigned __int64>(static_cast<uint64_t>(0)), static_cast<uint64_t>(16));
    return arg1;
}
}   // namespace f4m_14292d6b0

// @f4 0x14292d6d0
// BSSystemUtilitiesStrings::`scalar deleting destructor'
namespace f4m_14292d6e0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSSystemUtilitiesStrings, vtable slot 0 is its scalar deleting destructor)
class BSSystemUtilitiesStrings
{
public:
	virtual ~BSSystemUtilitiesStrings() {}

	void* BSSystemUtilitiesStrings_scalar_deleting_destructor(unsigned int flags);
};

void* BSSystemUtilitiesStrings::BSSystemUtilitiesStrings_scalar_deleting_destructor(unsigned int flags)
{
	this->BSSystemUtilitiesStrings::~BSSystemUtilitiesStrings();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14292d6e0

// @f4 0x142c0be30
// `BSSystemUtilitiesStrings::QInstance'::`2'::`dynamic atexit destructor for 'ststringsUtility''
namespace f4m_142c0be40 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_1430a21e0;
extern void* ststringsUtility_f;

void QInstance_2_destroy_ststringsUtility()
{
    ststringsUtility_f = &DAT_1430a21e0;
}
}   // namespace f4m_142c0be40
