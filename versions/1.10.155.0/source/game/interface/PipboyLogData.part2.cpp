#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x140c1d8f0
// PipboyLogData::PopulateStatsVisitor::Visit   pipboylogdata.cpp:180
namespace f4m_140c1d900 {
// src: PC_PDB_2019 0x140c1d900
// PipboyLogData::PopulateStatsVisitor::Visit

extern int32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void* manager, int32_t* initState);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool alignedPool);

inline void* AllocateFromHeap(size_t size)
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

class BSFixedStringCS
{
public:
	BSFixedStringCS(const char* apText);
	~BSFixedStringCS();

	void* pData;
};

class PipboyValue
{
public:
	PipboyValue(PipboyValue* apParent);
	virtual ~PipboyValue();

	static void* operator new(size_t auiSize) { return AllocateFromHeap(auiSize); }
	static void operator delete(void* apMemory);

	uint32_t uiID;
	bool bIsDirty;
	PipboyValue* pParentValue;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
	PipboyPrimitiveValue(const T& aValue, PipboyValue* apParent) : PipboyValue(apParent), tValue(aValue) {}
	virtual ~PipboyPrimitiveValue();

	T tValue;
};

class PipboyObject : public PipboyValue
{
public:
	template <class T>
	PipboyPrimitiveValue<T>& CreateMember(const BSFixedString& arName, const T& aValue)
	{
		PipboyPrimitiveValue<T>* pValue = new PipboyPrimitiveValue<T>(aValue, this);
		AddMember(arName, pValue);
		return *pValue;
	}

	template <class T>
	T* GetMember(const BSFixedString& arName);

private:
	void AddMember(const BSFixedString& arName, PipboyValue* apValue);
};

template <>
PipboyPrimitiveValue<BSFixedStringCS>& PipboyObject::CreateMember<BSFixedStringCS>(const BSFixedString& arName, const BSFixedStringCS& aValue);

class PipboyArray : public PipboyValue
{
public:
	template <class T>
	T& CreateElement();

	PipboyValue** ppElements;
	uint32_t uiCapacity;
	uint32_t uiSize;
};

extern const BSFixedString PipboyLogData_StatArrayKeySC;
extern const BSFixedString PipboyLogData_StatNameKeySC;
extern const BSFixedString PipboyLogData_StatShowIfZeroKeySC;
extern const BSFixedString PipboyLogData_StatValueKeySC;

struct BSTScatterTableDefaultKVStorage {};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int InitialSize>
struct BSTScatterTableTraits {};

typedef BSTScatterTableEntry<BSFixedString, PipboyObject*, BSTScatterTableDefaultKVStorage> StatEntry;

typedef BSTScatterTableTraits<
	BSFixedString,
	PipboyObject*,
	BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<BSFixedString>,
	BSTScatterTableHeapAllocator<StatEntry>,
	8> StatTraits;

template <class Traits>
struct BSTScatterTableBase
{
	uint32_t uiPad00;
	uint32_t uiSize;
	uint32_t uiFreeCount;
	uint32_t uiLastFree;
	StatEntry* pSentinel;
	uint64_t ullPad18;
	StatEntry* pEntries;

private:
	void Rehash();

protected:
	void DoRehash() { Rehash(); }
};

template <class Traits>
struct BSTScatterTableKernel : BSTScatterTableBase<Traits>
{
	struct NoOpPreviousValueFunctor
	{
	};

	template <class PrevFunctor>
	bool SetAt(StatEntry* apEntries, unsigned int auiHash, const BSFixedString& arKey, PipboyObject* const& arValue, PrevFunctor& arPrev);

	void Insert(const BSFixedString& arKey, PipboyObject* const& arValue)
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
		InsertHashed(uiHash, arKey, arValue);
	}

	void InsertHashed(unsigned int auiHash, const BSFixedString& arKey, PipboyObject* const& arValue)
	{
		NoOpPreviousValueFunctor prev;
		while (!SetAt(this->pEntries, auiHash, arKey, arValue, prev))
			this->DoRehash();
	}
};

struct StatObjectMap
{
	uint64_t ulHeader;
	BSTScatterTableKernel<StatTraits> kTable;
};

namespace BSContainer {
enum ForEachResult
{
	kStop = 0,
	kContinue = 1
};
}

namespace MiscStatManager {
enum MISC_STAT_TYPE
{
	MST_GENERAL = 0
};

class IMiscStatVisitor
{
public:
	virtual BSContainer::ForEachResult Visit(const BSFixedString& arStatID, const BSFixedString& arDisplayName, MISC_STAT_TYPE aeType, int aiValue, bool aShowIfZero) = 0;
};
}

extern const MiscStatManager::MISC_STAT_TYPE PipboyLogData_VisibleStatTypes[5];

inline bool IsStatCategory(MiscStatManager::MISC_STAT_TYPE aeType)
{
	for (uint32_t i = 0; i < 5; ++i)
	{
		if (PipboyLogData_VisibleStatTypes[i] == aeType)
			return true;
	}
	return false;
}

inline uint32_t GetStatCategoryIndex(MiscStatManager::MISC_STAT_TYPE aeType)
{
	for (uint32_t i = 0; i < 5; ++i)
	{
		if (PipboyLogData_VisibleStatTypes[i] == aeType)
			return i;
	}
	return static_cast<uint32_t>(-1);
}

class PipboyLogData
{
public:
	class PopulateStatsVisitor : public MiscStatManager::IMiscStatVisitor
	{
	public:
		virtual BSContainer::ForEachResult Visit(const BSFixedString& arStatID, const BSFixedString& arDisplayName, MiscStatManager::MISC_STAT_TYPE aeType, int aiValue, bool aShowIfZero);

		PipboyLogData& rLogData;
	};

	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	void* unk88;
	void* unk90;
	void* unk98;
	PipboyArray* pStatCategories;
	StatObjectMap kStatObjects;
};

BSContainer::ForEachResult PipboyLogData::PopulateStatsVisitor::Visit(const BSFixedString& arStatID, const BSFixedString& arDisplayName, MiscStatManager::MISC_STAT_TYPE aeType, int aiValue, bool aShowIfZero)
{
	if (IsStatCategory(aeType))
	{
		PipboyObject* pCategory = static_cast<PipboyObject*>(rLogData.pStatCategories->ppElements[GetStatCategoryIndex(aeType)]);
		PipboyObject* pStatInfo = &pCategory->GetMember<PipboyArray>(PipboyLogData_StatArrayKeySC)->CreateElement<PipboyObject>();
		PipboyObject& statInfo = *pStatInfo;
		statInfo.CreateMember(PipboyLogData_StatNameKeySC, BSFixedStringCS(arDisplayName.QString()));
		statInfo.CreateMember(PipboyLogData_StatValueKeySC, aiValue);
		statInfo.CreateMember(PipboyLogData_StatShowIfZeroKeySC, aShowIfZero);
		rLogData.kStatObjects.kTable.Insert(arStatID, pStatInfo);
	}
	return BSContainer::kContinue;
}
}   // namespace f4m_140c1d900
