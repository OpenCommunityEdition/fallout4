#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x142799ff0
// BSScript::LinkerProcessor::LoadAndLinkClass   bsscriptlinkerprocessor.cpp:186
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14279a000 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14279a000
extern unsigned char DAT_1438be1b0[];
extern BSFixedString sEmptyStateNameC;

void BSCRC32_GenerateCRC(unsigned int& aOut, unsigned __int64 aKey, unsigned int aSeed);  // BSCRC32::GenerateCRC
void BSFixedString_ctor(BSFixedString* aThis, const BSFixedString* aSrc);                // BSFixedString::BSFixedString
void BSFixedString_dtor(BSFixedString* aThis);                                          // BSFixedString::~BSFixedString
void BSFixedString_op_assign(BSFixedString* aThis, const BSFixedString* aSrc);                // BSFixedString::operator=
const char* BSFixedString_QString(const BSFixedString* aThis);                              // BSFixedString::QString
void ScrapHeap_Deallocate(ScrapHeap* aHeap, void* aMem);                                   // ScrapHeap::Deallocate

struct Entry
{
	BSFixedString key;
	void* value;
	Entry* next;
};

struct NoOp {};

struct Base8
{
	void* prefix;
};

namespace BSScript
{
	class ObjectTypeInfo
	{
	public:
		virtual void* Dtor(unsigned int aFlags) = 0;
		long uiRefCount;
		char pad0C[0x34];
		unsigned int uiFlags;
	};
}

struct ObjectPtr;
struct Table
{
	unsigned int pad00;
	unsigned int capacity;
	unsigned int freeCount;
	unsigned int lastFree;
	Entry* terminator;
	ScrapHeap* scrapHeap;
	Entry* entries;

	static unsigned int CalcHash(const BSFixedString& aKey)
	{
		unsigned int hash;
		BSCRC32_GenerateCRC(hash, (unsigned __int64)aKey.pData, 0);
		return hash;
	}

	template <class P> __forceinline bool Get(const BSFixedString& aKey, P& aValue) const
	{
		unsigned int uiPad; if (&uiPad == 0) return false;
		unsigned int hash;
		BSCRC32_GenerateCRC(hash, (unsigned __int64)aKey.pData, 0);
		Entry* result = 0;
		if (entries)
		{
			Entry* e = &entries[hash & (capacity - 1)];
			if (e && e->next)
			{
				do
				{
					if (e->key.pData == aKey.pData)
					{
						result = e;
						break;
					}
					e = e->next;
				} while (e && e != terminator);
			}
		}
		bool found = result != 0;
		if (found)
			aValue.Assign(*(BSScript::ObjectTypeInfo**)&result->value);
		return found;
	}
};

struct Map
{
	void* prefix;
	Table table;
};

struct ScrapEntry
{
	BSFixedString key;
	unsigned char value;
	ScrapEntry* next;
};

void BSTScatterTableKernel_NoOpFunctor(BSFixedString* aKey, unsigned char* aValue);

struct ScrapTable
{
	unsigned int pad00;
	unsigned int capacity;
	unsigned int freeCount;
	unsigned int lastFree;
	ScrapEntry* terminator;
	ScrapHeap* scrapHeap;
	ScrapEntry* entries;

	__forceinline void Clear()
	{
		if (entries)
		{
			unsigned int n = capacity;
			if (n)
			{
				ScrapEntry* e = entries;
				do
				{
					--n;
					if (e->next)
					{
						BSTScatterTableKernel_NoOpFunctor(&e->key, &e->value);
						e->next = 0;
						BSFixedString_dtor(&e->key);
					}
					++e;
				} while (n);
			}
			ScrapHeap_Deallocate(scrapHeap, entries);
			entries = 0;
		}
		capacity = 0;
		*(unsigned __int64*)&freeCount = 0;
	}
};

struct ScrapMap
{
	void* prefix;
	ScrapTable table;
};

struct ObjectPtr
{
	BSScript::ObjectTypeInfo* p;

	ObjectPtr() : p(0) {}
	~ObjectPtr()
	{
		BSScript::ObjectTypeInfo* q = p;
		if (q && _InterlockedDecrement(&q->uiRefCount) == 0)
			q->Dtor(1);
	}
	void Assign(BSScript::ObjectTypeInfo* const& aNew)
	{
		if (aNew != p)
		{
			BSScript::ObjectTypeInfo* old = p;
			BSScript::ObjectTypeInfo* q = aNew;
			if (q)
				_InterlockedIncrement(&q->uiRefCount);
			p = q;
			if (old && _InterlockedDecrement(&old->uiRefCount) == 0)
				old->Dtor(1);
		}
	}
	void Set(BSScript::ObjectTypeInfo* aNew)
	{
		if (aNew != p)
		{
			BSScript::ObjectTypeInfo* old = p;
			if (aNew)
				_InterlockedIncrement(&aNew->uiRefCount);
			p = aNew;
			if (old && _InterlockedDecrement(&old->uiRefCount) == 0)
				old->Dtor(1);
		}
	}
};

BSScript::ObjectTypeInfo* BSScript_ObjectTypeInfo_ctor(void* aThis, const BSFixedString* aName);  // ObjectTypeInfo::ObjectTypeInfo
char BSTScatterTableKernel_SetAt(Table* aThis, Entry* aEntries, unsigned int aHash, const BSFixedString* aKey, const ObjectPtr* aValue, NoOp* aPrev);  // SetAt
void BSTScatterTableBase_Rehash(Table* aThis);                                                   // Rehash
void BSScript_ObjectTypeInfo_Clear(BSScript::ObjectTypeInfo* aThis, bool aFlag);                    // ObjectTypeInfo::Clear

struct BSScrapArray_FS : public BSScrapArrayAllocator, public BSTArrayBase
{
	__forceinline void Add(const BSFixedString& aItem)
	{
		unsigned int idx = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), capacity, 8);
		if (idx != 0xFFFFFFFF)
		{
			BSFixedString* pSlot = (BSFixedString*)data + idx;
			if (pSlot)
				BSFixedString_ctor(pSlot, &aItem);
		}
	}
};

namespace BSScript
{
	class ErrorLogger;

	namespace UnlinkedTypes
	{
		struct Object
		{
			char pad00[0x90];
			ScrapMap Variables;
			BSFixedString sName;
			BSFixedString sParentName;
			BSFixedString sAutoStateName;
			unsigned char bConst;
			char padD9[3];
			unsigned int uiUserFlags;
			char padE0[0x30];
			ScrapMap Properties;
			char pad140[0x60];
			ScrapMap EmptyState;
			ScrapMap States;
			char pad200[0x38];
			BSFixedString sDocString;
		};
	}

	namespace Internal
	{
		struct LinkedType
		{
			BSFixedString sName;
			char pad08[8];
			ScrapMap Variables;
			BSFixedString sAutoStateName;
			char pad48[0x120];
			ScrapMap Properties;
			ScrapMap States;
			char pad1C8[0x20];
			BSFixedString sDocString;
			char pad1F0[0x30];
			unsigned int uiUserFlags;
			bool bValid;
			unsigned char bConst;
			char pad226[0xA];
		};
	}

	class ILoader
	{
	public:
		virtual void Slot0() = 0;
		virtual void Slot1() = 0;
		virtual void Slot2() = 0;
		virtual bool Load(const char* aName, UnlinkedTypes::Object& aOut) = 0;
	};

	class LinkerProcessor
	{
	public:
		void* vtbl;
		void* pVM;
		ErrorLogger& rErrorHandler;
		ILoader* pLoader;
		void* pTypeLinkedCallback;
		bool bForceReload;
		char pad29[7];
		BSScrapArray_FS LoadedParentsA;
		BSScrapArray_FS ObjectsToTypecheckA;
		BSScrapArray_FS ProcessQueueA;
		Map& rClassMap;
		Map& rStructMap;

	protected:
		void LoadAndLinkClass(BSFixedString const& asName, bool abForceReload);
	};
}

struct LinkerFunctor
{
	BSScript::LinkerProcessor* p;
	BSScript::UnlinkedTypes::Object* o;
	BSScript::Internal::LinkedType* l;
};
struct CopyKV
{
	ScrapMap* dest;
};

void Internal_LinkedType_ctor(BSScript::Internal::LinkedType* aThis);                                   // LinkedType::LinkedType
void Internal_LinkedType_dtor(BSScript::Internal::LinkedType* aThis);                                   // LinkedType::~LinkedType
void UnlinkedTypes_Object_ctor(BSScript::UnlinkedTypes::Object* aThis);                                  // Object::Object
void UnlinkedTypes_Object_dtor(BSScript::UnlinkedTypes::Object* aThis);                                  // Object::~Object
bool BSScript_LinkerProcessor_LinkParent(BSScript::LinkerProcessor* aThis, BSScript::Internal::LinkedType* aOut, const BSFixedString* aParent);   // LinkParent
bool BSScript_LinkerProcessor_ConvertObjectVariables(BSScript::LinkerProcessor* aThis, BSScript::UnlinkedTypes::Object* aObj, BSScript::Internal::LinkedType* aOut);   // ConvertObjectVariables
bool BSScript_LinkerProcessor_ConvertProperties(BSScript::LinkerProcessor* aThis, BSScript::UnlinkedTypes::Object* aObj, BSScript::Internal::LinkedType* aOut);   // ConvertProperties
bool BSScript_LinkerProcessor_ConvertStaticFunctions(BSScript::LinkerProcessor* aThis, BSScript::UnlinkedTypes::Object* aObj, BSScript::Internal::LinkedType* aOut);   // ConvertStaticFunctions
bool BSScript_LinkerProcessor_ConvertState(BSScript::LinkerProcessor* aThis, BSScript::UnlinkedTypes::Object* aObj, const BSFixedString* aState, BSScript::Internal::LinkedType* aOut);   // ConvertState
void BSScript_LinkerProcessor_ConvertPropertyGroupData(BSScript::LinkerProcessor* aThis, BSScript::UnlinkedTypes::Object* aObj, BSScript::Internal::LinkedType* aOut);   // ConvertPropertyGroupData
void BSScript_LinkerProcessor_ConvertChildStructs(BSScript::LinkerProcessor* aThis, BSScript::UnlinkedTypes::Object* aObj, const ObjectPtr* aInfo, bool aForce);   // ConvertChildStructs
bool BSScript_ObjectTypeInfo_CopyFromLinkedData(BSScript::ObjectTypeInfo* aThis, BSScript::Internal::LinkedType* aLinked, BSScript::ErrorLogger* aLogger);   // CopyFromLinkedData
void BSTScatterTableBase_ForEachImpl(ScrapTable* aThis, CopyKV* aFunctor);                                     // ForEachImpl<CopyKV>
void BSTScatterTableBase_ReserveImpl(ScrapTable* aThis, unsigned int aCount);                                  // ReserveImpl (IFunction map)
void BSTScatterTableBase_ReserveImpl_2(ScrapTable* aThis, unsigned int aCount);                                  // ReserveImpl (state map)
void BSTScatterTableBase_ForEachImpl_2(ScrapTable* aThis, LinkerFunctor* aFunctor);                              // ForEachImpl (states)

void BSScript::LinkerProcessor::LoadAndLinkClass(BSFixedString const& asName, bool abForceReload)
{
	ObjectPtr pobjTypeInfo;
	bool bFound = rClassMap.table.Get(asName, pobjTypeInfo);
	if (!bFound || !pobjTypeInfo.p)
	{
		void* pMem = MemoryManager::Instance().Allocate(0x58, 0, false);
		ObjectTypeInfo* pNew = pMem ? BSScript_ObjectTypeInfo_ctor(pMem, &asName) : 0;
		pobjTypeInfo.Set(pNew);

		Table* pTable = &rClassMap.table;
		unsigned int hash = Table::CalcHash(asName);
		NoOp prev;
		while (!BSTScatterTableKernel_SetAt(pTable, pTable->entries, hash, &asName, &pobjTypeInfo, &prev))
			BSTScatterTableBase_Rehash(pTable);
	}

	unsigned int uiState = pobjTypeInfo.p->uiFlags & 3;
	if (uiState == 0 || (abForceReload && uiState != 1))
	{
		BSScript_ObjectTypeInfo_Clear(pobjTypeInfo.p, true);

		Internal::LinkedType linkData;
		Internal_LinkedType_ctor(&linkData);
		linkData.bValid = false;
		BSFixedString_op_assign(&linkData.sName, &asName);
		linkData.uiUserFlags = 0;
		pobjTypeInfo.p->uiFlags = (pobjTypeInfo.p->uiFlags & ~2u) | 1;

		UnlinkedTypes::Object unlinkedClass;
		UnlinkedTypes_Object_ctor(&unlinkedClass);
		const char* pszName = BSFixedString_QString(&asName);
		if (pLoader->Load(pszName, unlinkedClass))
		{
			linkData.bValid = true;
			BSScript_LinkerProcessor_ConvertChildStructs(this, &unlinkedClass, &pobjTypeInfo, abForceReload);
			if (!BSScript_LinkerProcessor_LinkParent(this, &linkData, &unlinkedClass.sParentName)) linkData.bValid = false;
			linkData.uiUserFlags = unlinkedClass.uiUserFlags;
			linkData.bConst = unlinkedClass.bConst;
			BSFixedString_op_assign(&linkData.sAutoStateName, &unlinkedClass.sAutoStateName);
			BSFixedString_op_assign(&linkData.sDocString, &unlinkedClass.sDocString);

			linkData.Variables.table.Clear();
			CopyKV copy = { &linkData.Variables };
			BSTScatterTableBase_ForEachImpl(&unlinkedClass.Variables.table, &copy);

			if (!BSScript_LinkerProcessor_ConvertObjectVariables(this, &unlinkedClass, &linkData)) linkData.bValid = false;
			BSTScatterTableBase_ReserveImpl(&linkData.Properties.table, (unlinkedClass.Properties.table.capacity - unlinkedClass.Properties.table.freeCount) * 2 - unlinkedClass.EmptyState.table.freeCount + unlinkedClass.EmptyState.table.capacity);
			if (!BSScript_LinkerProcessor_ConvertProperties(this, &unlinkedClass, &linkData)) linkData.bValid = false;
			if (!BSScript_LinkerProcessor_ConvertStaticFunctions(this, &unlinkedClass, &linkData)) linkData.bValid = false;
			if (!BSScript_LinkerProcessor_ConvertState(this, &unlinkedClass, &sEmptyStateNameC, &linkData)) linkData.bValid = false;
			BSTScatterTableBase_ReserveImpl_2(&linkData.States.table, unlinkedClass.States.table.capacity - unlinkedClass.States.table.freeCount);
			LinkerFunctor functor = { this, &unlinkedClass, &linkData };
			BSTScatterTableBase_ForEachImpl_2(&unlinkedClass.States.table, &functor);
			BSScript_LinkerProcessor_ConvertPropertyGroupData(this, &unlinkedClass, &linkData);
		}
		else
		{
			linkData.bValid = false;
		}

		BSScript_ObjectTypeInfo_CopyFromLinkedData(pobjTypeInfo.p, &linkData, &rErrorHandler);
		if ((pobjTypeInfo.p->uiFlags & 3) == 3)
		{
			ObjectsToTypecheckA.Add(unlinkedClass.sName);
		}
		UnlinkedTypes_Object_dtor(&unlinkedClass);
		Internal_LinkedType_dtor(&linkData);
	}
}
}   // namespace f4m_14279a000
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
