#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x1418e1740
// hkDeepCopier::freeDeepCopy   hkdeepcopier.cpp:200
namespace f4m_1418e1750 {
// hkMemoryRouter::getEasyAllocSize (not bound in the symbol map)
hk_size_t hkMemoryRouter_getEasyAllocSize(hkMemoryAllocator& b, const void* ptr);

// Havok 2014.1 hkTypeInfo.h
class hkTypeInfo
{
	public:
		void cleanupLoadedObject(void* ptr) const;
};

// Havok 2014.1 hkDeepCopier.h
namespace hkDeepCopier
{
	// One record per copied object that needs cleanup, stored at the end of the copy block before the record count.
	struct CleanupRecord
	{
		const hkTypeInfo* m_typeInfo;
		void* m_object;
	};

	hkResult freeDeepCopy(void* data);
}

// src: PC_PDB_2019 0x1418e1750
hkResult hkDeepCopier::freeDeepCopy(void* data)
{
	hk_size_t size = hkMemoryRouter_getEasyAllocSize(hkMemoryRouter::getInstance().heap(), data);
	int numRecords = *(int*)((char*)data + size - sizeof(int));
	if (numRecords)
	{
		CleanupRecord* records = (CleanupRecord*)((char*)data + size - (numRecords * int(sizeof(CleanupRecord)) + int(sizeof(int))));
		for (int i = 0; i < numRecords; ++i)
		{
			if (records[i].m_typeInfo)
			{
				records[i].m_typeInfo->cleanupLoadedObject(records[i].m_object);
			}
		}
	}
	hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), data);
	return HK_SUCCESS;
}
}   // namespace f4m_1418e1750
