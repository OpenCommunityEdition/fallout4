#include "f4_common.h"


// @f4 0x140723650
// TESFollowPackageData::Compare   packagedatafollow.cpp:76
namespace f4m_140723660 {
// src: PC_PDB_2019 0x140723660

extern unsigned char DAT_1437432d8[];
extern unsigned char DAT_143743128[];
extern "C" bool PackageLocation_Compare(void* apA, void* apB);

class PackageLocation;

class TESPackageData
{
public:
	virtual ~TESPackageData();
};

class TESFollowPackageData : public TESPackageData
{
public:
	virtual bool Compare(TESPackageData* apCompare);

	PackageLocation* pStartLocation;	// 0x08
	float fTriggerRadius;				// 0x10
};

bool TESFollowPackageData::Compare(TESPackageData* apCompare)
{
	TESFollowPackageData* pCompare = (TESFollowPackageData*)__RTDynamicCast(apCompare, 0, DAT_143743128, DAT_1437432d8, 0);
	if (!pCompare)
		return true;
	if (fTriggerRadius != pCompare->fTriggerRadius)
		return true;
	if (pStartLocation)
	{
		if (PackageLocation_Compare(pStartLocation, pCompare->pStartLocation))
			return true;
	}
	else
	{
		if (pCompare->pStartLocation != 0)
			return true;
	}
	return false;
}
}   // namespace f4m_140723660
