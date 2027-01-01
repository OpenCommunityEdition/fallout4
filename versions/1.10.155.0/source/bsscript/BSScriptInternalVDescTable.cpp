#include "f4_common.h"
#include <stdint.h>
#include <stdlib.h>
#include <new>
#include "BSScrapArray.h"
#include <intrin.h>
#include <memory>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x142793f80
// BSScript::Internal::VDescTable::VDescTable   bsscriptinternalvdesctable.cpp:38
namespace f4m_142793f90 {
void** Internal_VDescTable_ctor(void** apThis)
{
	apThis[0] = 0;
	*reinterpret_cast<int*>(apThis + 1) = 0;
	return apThis;
}
}   // namespace f4m_142793f90

// @f4 0x142794090
// BSScript::Internal::VDescTable::~VDescTable   bsscriptinternalvdesctable.cpp:54
namespace f4m_1427940a0 {
void Internal_VDescTable_RemoveTable();

void Internal_VDescTable_dtor(void)
{
    Internal_VDescTable_RemoveTable();
    return;
}
}   // namespace f4m_1427940a0

// @f4 0x1427940a0
// BSScript::Internal::VDescTable::Adopt   bsscriptinternalvdesctable.cpp:69
namespace f4m_1427940b0 {
uint64_t Internal_VDescTable_RemoveTable();

uint32_t Internal_VDescTable_Adopt(uint64_t arg1, uint64_t arg2)
{
    Internal_VDescTable_RemoveTable();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value2;
    const uint16_t value4 = *reinterpret_cast<const uint16_t*>(arg2 + 0x8);
    *reinterpret_cast<uint16_t*>(arg1 + 0x8) = static_cast<uint16_t>(static_cast<uint32_t>(value4));
    const uint16_t value6 = *reinterpret_cast<const uint16_t*>(arg2 + 0xa);
    *reinterpret_cast<uint16_t*>(arg1 + 0xa) = static_cast<uint16_t>(static_cast<uint32_t>(value6));
    *reinterpret_cast<uint64_t*>(arg2) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = 0;
    return 0;
}
}   // namespace f4m_1427940b0

// @f4 0x1427940f0
// BSScript::Internal::VDescTable::RemoveTable   bsscriptinternalvdesctable.cpp:59
namespace f4m_142794100 {
extern "C" unsigned char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* fence);
extern "C" void MemoryManager_Deallocate(void* cbuffer, void* memory, bool zero);

class BSFixedString
{
public:
    ~BSFixedString();
    const char* pData;
};

namespace BSScript {

struct TypeInfo
{
    uint64_t rawType;
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

namespace Internal {

class VDescTable
{
public:
    void RemoveTable();

    BSTTuple<BSFixedString, TypeInfo>* pEntries;    // 0x00
    unsigned short usParamCount;                    // 0x08
    unsigned short usTotalEntries;                  // 0x0a
};

// src: PC_PDB_2019 0x142794100
void VDescTable::RemoveTable()
{
    if (pEntries)
    {
        char* block = (char*)pEntries - 8;
        int count = *(int*)block;
        BSTTuple<BSFixedString, TypeInfo>* slot = pEntries + count;
        while (--count >= 0)
        {
            --slot;
            slot->first.~BSFixedString();
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, block, false);
        pEntries = 0;
    }
}

}}
}   // namespace f4m_142794100

// @f4 0x142794380
// BSScript::Internal::StackIndexMap::~StackIndexMap   bsscriptinternalvdesctable.cpp:147
namespace f4m_142794390 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed
void* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

// Frees the held block into the current heap (MemoryManager_GetThreadScrapHeap) of the engine heap manager.
void Internal_StackIndexMap_dtor(void** holder)
{
    if (*holder) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), *holder);
    }
}
}   // namespace f4m_142794390

// @f4 0x1427943e0
// BSScript::Internal::StackIndexMap::GetIndex   bsscriptinternalvdesctable.cpp:163
namespace f4m_1427943f0 {
namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    const char* QString() const;
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    BSStringPool::Entry* pData;
};

namespace BSCRC32
{
    enum ForceCaseMode
    {
        FORCE_CASE_LOWER = 2
    };

    unsigned int GenerateCRC(unsigned int& aruiCRC, const char* __restrict apString, ForceCaseMode aeForceCase, unsigned int auiInitialValue);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 First;
    T2 Second;

    BSTTuple() : First(), Second() {}
};

namespace BSScript
{
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0
        };

        TypeInfo() { MakeNone(); }

        void MakeNone()
        {
            uData.pComplexType = 0;
            uData.eType = kNone;
        }

        union
        {
            void* pComplexType;
            RawType eType;
        } uData;
    };

}

// Stand-ins for the function-local `static const BSTTuple<BSFixedString, TypeInfo> kEmpty;` in VDescTable::GetName
// (DAT_14671e6e8), its init guard (0x14671e6f8) and its atexit destructor stub (0x142c074e0): the shared symbol map
// has no names for them.
extern BSTTuple<BSFixedString, BSScript::TypeInfo> DAT_14671e6e8;
extern unsigned int DAT_14671e6f8;
extern "C" void QEmpty_2_destroy_instance();

namespace BSScript
{

    namespace Internal
    {
        class VDescTable
        {
        public:
            const BSFixedString& GetName(unsigned int auiIndex) const
            {
                if (auiIndex < usTotalEntries)
                    return pEntries[auiIndex].First;
                else
                {
                    if (!(DAT_14671e6f8 & 1))
                    {
                        DAT_14671e6f8 |= 1;
                        ::new (static_cast<void*>(&DAT_14671e6e8)) BSTTuple<BSFixedString, TypeInfo>;
                        atexit(QEmpty_2_destroy_instance);
                    }
                    return DAT_14671e6e8.First;
                }
            }

            BSTTuple<BSFixedString, TypeInfo>* pEntries;
            unsigned short usParamCount;
            unsigned short usTotalEntries;
        };

        class StackIndexMap
        {
        public:
            struct Slot
            {
                unsigned int uiIndex;
            };

            static const unsigned int uiEmptySlot = 0x1ffff;

            bool GetIndex(const VDescTable& arDescTable, const BSFixedString& arKey, unsigned int& aruiIndex) const;

            Slot* pkSlots;
            unsigned int uiSize;
        };

        // Builds on an earlier contributor's best_1 (2026-12-04, r12/r13 swap): a bool result variable fixes the registers.
        // src: PC_PDB_2019 0x1427943f0
        bool StackIndexMap::GetIndex(const VDescTable& arDescTable, const BSFixedString& arKey, unsigned int& aruiIndex) const
        {
            bool bResult = false;
            aruiIndex = 0;
            if (pkSlots)
            {
                unsigned int uiStart;
                unsigned int uiMask = uiSize - 1;
                unsigned int uiCRC;
                const char* pKey = arKey.QString();
                BSCRC32::GenerateCRC(uiCRC, pKey, BSCRC32::FORCE_CASE_LOWER, 0);
                uiStart = uiCRC & uiMask;
                uiCRC = uiStart;
                unsigned int uiSlotIdx = uiStart;
                unsigned int uiEntryIdx = pkSlots[uiStart].uiIndex;
                if (uiEntryIdx != uiEmptySlot)
                {
                    bool bFound;
                    do
                    {
                        bFound = (arDescTable.GetName(uiEntryIdx) == arKey);
                        if (bFound)
                        {
                            aruiIndex = uiEntryIdx;
                            break;
                        }
                        uiSlotIdx = (uiSlotIdx + 1) & uiMask;
                        uiEntryIdx = pkSlots[uiSlotIdx].uiIndex;
                    } while (uiEntryIdx != uiEmptySlot && uiSlotIdx != uiStart);
                    bResult = bFound;
                }
            }
            return bResult;
        }
    }
}
}   // namespace f4m_1427943f0

// @f4 0x142794550
// BSTTuple<BSFixedString,BSScript::TypeInfo>::`vector deleting destructor'
namespace f4m_142794560 {
struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state) throw();  // one-time singleton setup
	void Deallocate(void* a_block, bool a_aligned) throw();

	static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;  // the MemoryManager singleton
extern int32_t DAT_1438cce00;        // its init state (2 = ready)

inline MemoryManager& MemoryManager::GetSingleton()
{
	if (DAT_1438cce00 != 2)
		DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
	return DAT_1438cc980;
}

// src: reasoned - vector deleting destructor of a 16-byte element type (count stored 8 bytes before the array).
struct PooledElement
{
	~PooledElement() { BSFixedString_dtor(); }

	void BSFixedString_dtor() throw();  // destructor body
	void* BSTTuple_vector_deleting_destructor(uint32_t a_flags);

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
};

void* PooledElement::BSTTuple_vector_deleting_destructor(uint32_t a_flags)
{
	if (a_flags & 2) {
		int32_t* header = reinterpret_cast<int32_t*>(this) - 2;
		int32_t count = *header;
		PooledElement* element = this + count;
		while (--count >= 0)
			(--element)->~PooledElement();
		if (a_flags & 1)
			MemoryManager::GetSingleton().Deallocate(header, false);
		return header;
	}
	this->~PooledElement();
	if (a_flags & 1)
		MemoryManager::GetSingleton().Deallocate(this, false);
	return this;
}
}   // namespace f4m_142794560

// @f4 0x142794640
// BSScript::Internal::StackIndexMap::Slot::`scalar deleting destructor'
namespace f4m_142794650 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* StackIndexMap_Slot_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_142794650

// @f4 0x1427946d0
// BSScript::Internal::`anonymous namespace'::HashToSlot   bsscriptinternalvdesctable.cpp:98
namespace f4m_1427946e0 {
void* BSFixedString_QString(void* name);
void BSCRC32_GenerateCRC(uint32_t* result, void* text, uint32_t mode, uint32_t seed);

// The hash of the name (BSCRC32_GenerateCRC, mode 2) masked to the table size.
uint32_t BSScript_Internal_HashToSlot(void* name, uint32_t mask)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, BSFixedString_QString(name), 2, 0);
    return hash & mask;
}
}   // namespace f4m_1427946e0

// @f4 0x142b492d0
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142b492e0 {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sBaseObjectNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142b492e0

// @f4 0x142b49300
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142b49310 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142b49310

// @f4 0x142b49330
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142b49340 {
class BSFixedString;

extern BSFixedString sSelfVarNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sSelfVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142b49340

// @f4 0x142b49360
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142b49370 {
class BSFixedString;

extern BSFixedString sStateVarNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sStateVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142b49370

// @f4 0x142b49390
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142b493a0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142b493a0

// @f4 0x142c07c20
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142c07c30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142c07c30

// @f4 0x142c07c30
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142c07c40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142c07c40

// @f4 0x142c07c40
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142c07c50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142c07c50

// @f4 0x142c07c50
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142c07c60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142c07c60

// @f4 0x142c07c60
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142c07c70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142c07c70
