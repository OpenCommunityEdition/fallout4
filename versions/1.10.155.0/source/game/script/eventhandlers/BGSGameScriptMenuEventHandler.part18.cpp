#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "Setting.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"

// @f4 0x141339190
// <lambda_f544f7e4c96c849154f85d4f0c255258>::operator()   bgsgamescriptmenueventhandler.cpp:661
namespace f4m_1413391a0 {
const char* BSFixedString_QString(const void* name) throw();
void Internal_EventRegistrationObjectList_DumpEventInformationToLog(void* target, const char* a, const char* b, const char* c, void* d, void* e, void* f);

struct Named_1413391a0
{
    char pad[0x40];
    const char* name;
};

struct Owner_1413391a0
{
    void* f0;
    void* f8;
    void* f10;
    Named_1413391a0* source;
};

int lambda_f544f7e4_op_call(Owner_1413391a0* self, void* name, void** target)
{
    if (*target)
    {
        const char* c = BSFixedString_QString(name);
        const char* n = self->source->name;
        Internal_EventRegistrationObjectList_DumpEventInformationToLog(*target, n ? n : "", "menu open/close events for", c, self->f0, self->f8, self->f10);
    }
    return 1;
}
}   // namespace f4m_1413391a0

// @f4 0x141339330
// <lambda_3a36554dde02e3c535a6aa43f123ee97>::operator()   bgsgamescriptmenueventhandler.cpp:697
namespace f4m_141339340 {
char* BSFixedString_QString(char*);
void Internal_EventRegistrationObjectList_DumpEventInformationToLog(char*, char*, const char*, char*, char*, char*, char*);
extern char DAT_142c4bb83[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_3a36554d_op_call(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg2);
    if (value1 != 0) {
        char* result2 = BSFixedString_QString(arg1);
        char* value3 = *reinterpret_cast<char**>((arg0 + 0x10));
        char* value4 = *reinterpret_cast<char**>((arg0 + 0x18));
        char* value5 = *reinterpret_cast<char**>((value4 + 0x40));
        char* value6 = *reinterpret_cast<char**>((arg0 + 0x8));
        char* value7 = *reinterpret_cast<char**>(arg0);
        char* value8 = *reinterpret_cast<char**>(arg2);
        char* value9 = value5 != 0 ? value5 : DAT_142c4bb83;
        Internal_EventRegistrationObjectList_DumpEventInformationToLog(value8, value9, "tutorial event", result2, value7, value6, value3);
    }
    return 1;
}
}   // namespace f4m_141339340

// @f4 0x14133ae50
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTa   bstscattertable.h:1505
namespace f4m_14133ae60 {
// Source unit: Game/Script/EventHandlers/BGSGameScriptMenuEventHandler.cpp

extern const char DAT_142d90af8[];   // "tutorial event"

namespace BSScript
{
	class Object;
	class ErrorLogger;
}

namespace GameScript
{
	namespace Internal
	{
		class EventRegistrationObjectList;
	}
}

// src: PDB 1.10.155 - the interned string handle held in every scatter-table slot.
class BSFixedString
{
public:
	const char* pString;   // 00
};

// src: PDB 1.10.155 - the handler the recorded events belong to.
class EventHandlerPrefixSource
{
public:
	unsigned char gap00[0x40];   // 00
	const char* pString;         // 40
};

// src: PDB 1.10.155 - the functor MenuEventHandler::DumpEventInformationToLog passes in.
class DumpEventFunctor
{
public:
	BSScript::Object* aObject;                       // 00
	BSFixedString aScriptName;                       // 08
	BSScript::ErrorLogger* arLogger;                 // 10
	const EventHandlerPrefixSource* indentedPrefix;  // 18
};

// src: PDB 1.10.155 - BSTSmartPointer<EventRegistrationObjectList, BSTSmartPointerIntrusiveRefCount>.
class EventRegistrationListPointer
{
public:
	GameScript::Internal::EventRegistrationObjectList* pPtr;   // 00
};

// src: PDB 1.10.155 - one scatter-table slot: the key, the value and the chain link.
class BSTScatterTableEntry
{
public:
	BSFixedString Key;                    // 00
	EventRegistrationListPointer Value;   // 08
	BSTScatterTableEntry* pNext;          // 10
};

class BSTScatterTable
{
public:
	unsigned char gap00[4];            // 00
	unsigned int uiSize;               // 04  // src: PDB 1.10.155
	unsigned char gap08[0x18];         // 08
	BSTScatterTableEntry* pTable;      // 20  // src: PDB 1.10.155

	void BSTScatterTableBase_ForEachImpl_2(const DumpEventFunctor& aFunctor) const;
};

struct ScatterIterator
{
	BSTScatterTableEntry* entry;   // 00
	BSTScatterTableEntry* stop;    // 08

	ScatterIterator() : entry(nullptr), stop(nullptr) {}

	void seek()
	{
		while (keepSeeking(entry, stop))
			++entry;
	}

private:
	static bool keepSeeking(BSTScatterTableEntry* current, BSTScatterTableEntry* stop)
	{
		return current < stop && current->pNext == nullptr;
	}
};

static ScatterIterator tableBegin(const BSTScatterTable* table)
{
	BSTScatterTableEntry* entries = table->pTable;
	ScatterIterator it;
	if (entries != nullptr) {
		it.entry = entries;
		it.stop = entries + table->uiSize;
		it.seek();
	}
	return it;
}

static ScatterIterator tableEnd(const BSTScatterTable* table)
{
	BSTScatterTableEntry* entries = table->pTable;
	ScatterIterator it;
	if (entries != nullptr) {
		it.entry = entries + table->uiSize;
		it.stop = it.entry;
	}
	return it;
}

extern "C" const char* BSFixedString_QString(const BSFixedString* aString);   // BSFixedString::QString

// src: PDB 1.10.155 - GameScript::Internal::EventRegistrationObjectList::DumpEventInformationToLog
extern "C" void Internal_EventRegistrationObjectList_DumpEventInformationToLog(const GameScript::Internal::EventRegistrationObjectList* aList,
	const char* aPrefix,
	const char* aEventType,
	const char* aEventName,
	BSScript::Object* aObject,
	BSFixedString aScriptName,
	BSScript::ErrorLogger* aLogger);

// src: PC_PDB_2019 0x14133ae60 - BSTScatterTableBase::ForEachImpl<lambda_3a36554d>
void BSTScatterTable::BSTScatterTableBase_ForEachImpl_2(const DumpEventFunctor& aFunctor) const
{
	ScatterIterator current = tableBegin(this);
	ScatterIterator last = tableEnd(this);
	for (;;)
	{
		if (current.entry == last.entry)
			break;
		if (current.entry->Value.pPtr != nullptr)
		{
			const char* pEventName = BSFixedString_QString(&current.entry->Key);
			const char* pString = "";
			if (aFunctor.indentedPrefix->pString != nullptr)
				pString = aFunctor.indentedPrefix->pString;
			Internal_EventRegistrationObjectList_DumpEventInformationToLog(current.entry->Value.pPtr, pString, DAT_142d90af8, pEventName,
				aFunctor.aObject, aFunctor.aScriptName, aFunctor.arLogger);
		}
		do {
			++current.entry;
		} while (current.entry < current.stop && current.entry->pNext == nullptr);
	}
}
}   // namespace f4m_14133ae60

// @f4 0x14133af30
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTa   bstscattertable.h:1505
namespace f4m_14133af40 {
// Source unit: Game/Script/EventHandlers/BGSGameScriptMenuEventHandler.cpp

extern const char DAT_142d90af8[];   // "tutorial event"

namespace BSScript
{
	class Object;
	class ErrorLogger;
}

namespace GameScript
{
	namespace Internal
	{
		class EventRegistrationObjectList;
	}
}

// src: PDB 1.10.155 - the interned string handle held in every scatter-table slot.
class BSFixedString
{
public:
	const char* pString;   // 00
};

// src: PDB 1.10.155 - the handler the recorded events belong to.
class EventHandlerPrefixSource
{
public:
	uint64_t field00,field08,field10,field18,field20,field28,field30,field38;   // 00
	const char* pString;         // 40
};

// src: PDB 1.10.155 - the functor MenuEventHandler::DumpEventInformationToLog passes in.
class DumpEventFunctor
{
public:
	uint64_t aObject;                       // 00
	const BSFixedString* aScriptName;                       // 08
	BSScript::ErrorLogger* arLogger;                 // 10
	const EventHandlerPrefixSource* indentedPrefix;  // 18
};

// src: PDB 1.10.155 - BSTSmartPointer<EventRegistrationObjectList, BSTSmartPointerIntrusiveRefCount>.
class EventRegistrationListPointer
{
public:
	GameScript::Internal::EventRegistrationObjectList* pPtr;   // 00
};

// src: PDB 1.10.155 - one scatter-table slot: the key, the value and the chain link.
class BSTScatterTableEntry
{
public:
	BSFixedString Key;                    // 00
	EventRegistrationListPointer Value;   // 08
	BSTScatterTableEntry* pNext;          // 10
};

class BSTScatterTable
{
public:
	unsigned int field00;            // 00
	unsigned int uiSize;               // 04  // src: PDB 1.10.155
	uint64_t field08,field10,field18;         // 08
	BSTScatterTableEntry* pTable;      // 20  // src: PDB 1.10.155

	void BSTScatterTableBase_ForEachImpl_3(const DumpEventFunctor& aFunctor) const;
};

struct ScatterIterator
{
	BSTScatterTableEntry* entry;   // 00
	BSTScatterTableEntry* stop;    // 08

	ScatterIterator() : entry(nullptr), stop(nullptr) {}

	void seek()
	{
		while (keepSeeking(entry, stop))
			++entry;
	}

private:
	static bool keepSeeking(BSTScatterTableEntry* current, BSTScatterTableEntry* stop)
	{
		return current < stop && current->pNext == nullptr;
	}
};

static ScatterIterator tableBegin(const BSTScatterTable* table)
{
	BSTScatterTableEntry* entries = table->pTable;
	ScatterIterator it;
	if (entries != nullptr) {
		it.entry = entries;
		it.stop = entries + table->uiSize;
		it.seek();
	}
	return it;
}

static ScatterIterator tableEnd(const BSTScatterTable* table)
{
	BSTScatterTableEntry* entries = table->pTable;
	ScatterIterator it;
	if (entries != nullptr) {
		it.entry = entries + table->uiSize;
		it.stop = it.entry;
	}
	return it;
}

extern "C" const char* BSFixedString_QString(const BSFixedString* aString);   // BSFixedString::QString

// src: PDB 1.10.155 - GameScript::Internal::EventRegistrationObjectList::DumpEventInformationToLog
extern "C" void Internal_EventRegistrationObjectList_DumpEventInformationToLog(const GameScript::Internal::EventRegistrationObjectList* aList,
	const char* aPrefix,
	const char* aEventType,
	const char* aEventName,
	uint64_t aObject,
	const BSFixedString& aScriptName,
	BSScript::ErrorLogger* aLogger);

// src: PC_PDB_2019 0x14133af40 - BSTScatterTableBase::ForEachImpl<lambda_3a36554d>
void BSTScatterTable::BSTScatterTableBase_ForEachImpl_3(const DumpEventFunctor& aFunctor) const
{
	ScatterIterator current = tableBegin(this);
	ScatterIterator last = tableEnd(this);
	for (;;)
	{
		if (current.entry == last.entry)
			break;
		if (current.entry->Value.pPtr != nullptr)
		{
			const char* pEventName = BSFixedString_QString(&current.entry->Key);
			const char* pString = "";
			if (aFunctor.indentedPrefix->pString != nullptr)
				pString = aFunctor.indentedPrefix->pString;
			Internal_EventRegistrationObjectList_DumpEventInformationToLog(current.entry->Value.pPtr, pString, "menu open/close events for", pEventName,
				aFunctor.aObject, *aFunctor.aScriptName, aFunctor.arLogger);
		}
		do {
			++current.entry;
		} while (current.entry < current.stop && current.entry->pNext == nullptr);
	}
}
}   // namespace f4m_14133af40

// @f4 0x14133e9d0
// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_14133e9e0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void BSTArray_DestructItems();

class Shared_FUN_1426ebfa0
{
public:
    ~Shared_FUN_1426ebfa0() throw();
    int BSScript_Object_DecRef() throw();

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }
};

class SharedArray_14133e9e0
{
public:
    Shared_FUN_1426ebfa0** data;    // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    BSTArrayBase base;              // 0x10

    void BSTArray_Remove(uint32_t index, uint32_t count);
};

void SharedArray_14133e9e0::BSTArray_Remove(uint32_t index, uint32_t count)
{
    if (count == base.size)
    {
        if (data)
        {
            Shared_FUN_1426ebfa0** it = data;
            if (base.size)
            {
                uint64_t i = base.size;
                do
                {
                    Shared_FUN_1426ebfa0* shared = *it;
                    if (shared && shared->BSScript_Object_DecRef() == 0)
                        delete shared;
                    ++it;
                    --i;
                } while (i != 0);
            }
            base.size = 0;
        }
        return;
    }
    BSTArray_DestructItems();
    base.MoveItems(data, index, index + count, base.size - index - count, 8);
    base.size -= count;
}
}   // namespace f4m_14133e9e0

// @f4 0x14133f660
// std::_Func_impl<std::_Callable_obj<<lambda_756bd23804314ebe6f44aa82db90dd5f>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14133f670 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_756bd238_op_call(void*);

void std_Func_impl_Do_call_3(Object* apArg1)
{
    lambda_756bd238_op_call(&apArg1->m8);
}
}   // namespace f4m_14133f670

// @f4 0x142ad3c60
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142ad3c70 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ad3c70()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142ad3c70
