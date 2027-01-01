#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>
#include <new>
#include "Setting.h"

// @f4 0x14253d010
// `anonymous namespace'::CheckVelocityAgainstPolygons   movementplannerarbiter.cpp:801
namespace f4m_14253d020 {
// src: PC_PDB_2019 0x14253d020

struct BSTObjectArenaScrapAlloc
{
	void* pUnknown00;
};

namespace VelocityObstacle
{
	// Layout not recovered; only the size (0xA0) matters here.
	class Polygon
	{
	public:
		Polygon(const Polygon& arOther);

		void* pUnknown00;
		void* pUnknown08;
		void* pUnknown10;
		void* pUnknown18;
		void* pUnknown20;
		void* pUnknown28;
		void* pUnknown30;
		void* pUnknown38;
		void* pUnknown40;
		void* pUnknown48;
		void* pUnknown50;
		void* pUnknown58;
		void* pUnknown60;
		void* pUnknown68;
		void* pUnknown70;
		void* pUnknown78;
		void* pUnknown80;
		void* pUnknown88;
		void* pUnknown90;
		void* pUnknown98;
	};

	class ObstaclePolygon : public Polygon
	{
	public:
		~ObstaclePolygon();
		bool CheckVelocity(const NiPoint3& arLocation, const NiPoint3& arVelocity, float& arfTOI, float& arfTOE) const;

		unsigned int uiUnknownA0;
	};
}

template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
public:
	struct Page
	{
		T Items[N];
		Page* pNext;
	};

	class const_iterator
	{
	public:
		const_iterator(char* apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}
		const T& operator*() const { return *reinterpret_cast<const T*>(pPos); }
		bool operator!=(const const_iterator& arOther) const { return pPos != arOther.pPos; }
		const_iterator& operator++()
		{
			pPos += sizeof(T);
			char* pEnd = reinterpret_cast<char*>(pPage) + sizeof(T) * N;
			if (pPos >= pEnd)
			{
				pPage = *reinterpret_cast<Page**>(pEnd);
				if (pPage)
					pPos = reinterpret_cast<char*>(pPage);
			}
			return *this;
		}

		char* pPos;
		Page* pPage;
	};

	char* Normalize(char* apPos) const
	{
		if (pCurr)
		{
			char* pEnd = reinterpret_cast<char*>(pCurr) + sizeof(T) * N;
			if (apPos >= pEnd)
			{
				Page* pNextPage = *reinterpret_cast<Page**>(pEnd);
				if (pNextPage)
					apPos = reinterpret_cast<char*>(pNextPage);
			}
		}
		return apPos;
	}

	const_iterator begin() const
	{
		return (pCurrHeadPos == pCurrAddPos) ? const_iterator(Normalize(pCurrAddPos), 0) : const_iterator(pHead ? pCurrHeadPos : 0, pHead);
	}

	const_iterator end() const
	{
		return const_iterator(Normalize(pCurrAddPos), 0);
	}

	Page* pHead;
	Page** ppTail;
	Page* pCurr;
	Page* pAvail;
	char* pCurrAddPos;
	char* pCurrHeadPos;
	unsigned int Size;
};

// Anonymous-namespace function in the original.
bool CheckVelocityAgainstPolygons_f(const BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>& arPolygons, const NiPoint3& arLocation, const NiPoint3& arVelocity, float afTimeToStop, float& arfInOutMinTOI)
{
	typedef BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32> Arena;
	bool bResult = true;
	float fMinTOI = FLT_MAX;
	Arena::const_iterator robstaclePolygonIteratorC = arPolygons.begin();
	Arena::const_iterator end = arPolygons.end();
	for (; robstaclePolygonIteratorC != end; ++robstaclePolygonIteratorC)
	{
		VelocityObstacle::ObstaclePolygon polygon = *robstaclePolygonIteratorC;
		float ftoi = FLT_MAX;
		float ftoe = FLT_MAX;
		if (!polygon.CheckVelocity(arLocation, arVelocity, ftoi, ftoe))
		{
			float fLimit = !(fMinTOI >= afTimeToStop) ? fMinTOI : afTimeToStop;
			if (!(ftoi >= fLimit))
			{
				bResult = false;
				fMinTOI = ftoi;
			}
		}
	}
	if (!bResult)
		arfInOutMinTOI = fMinTOI;
	return bResult;
}
}   // namespace f4m_14253d020

// @f4 0x142b3cc00
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementPlannerArbiter''   movementplannerarbiter.cpp:106
namespace f4m_142b3cc10 {
class BSFixedString {
public:
    const char* data;
    BSFixedString(const char* str);
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& outCrc, uint64_t value, uint32_t seed);
}

class MovementArbiter {
public:
    static void RegisterSaveType(uint8_t saveType, const BSFixedString& name);
};

struct NoOpPreviousValueFunctor {
    uint8_t dummy;
};

struct BSTScatterTable {
    uint8_t pad[0x318];
    void* entries;
};

struct BSTFactoryManager {
    uint64_t pad;
    BSTScatterTable table;
};

extern "C" {
extern uint32_t DAT_146594c70;
extern BSFixedString typeString;
extern void* DAT_146594c58;
extern const void* DAT_143033898;
extern const void* DAT_1430338d8;
void QClassArbiterType_2_destroy_typeString();
void destroy_autoRegisterMovementPlannerArbiter();
int atexit(void (*func)(void));
BSTFactoryManager& BSTSingletonImplicit_QInstance();
bool BSTScatterTableKernel_SetAt(BSTScatterTable* table, void* entries, uint32_t hash, const BSFixedString& key, void* const& value, NoOpPreviousValueFunctor& functor);
void BSTScatterTableBase_Rehash(BSTScatterTable* table);
}

static inline uint32_t HashFixedString(const BSFixedString& str) {
    uint32_t crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(str.data), 0);
    return crc;
}

static inline void InsertEntry(BSTScatterTable* table, const BSFixedString& key, void* const& value) {
    uint32_t hash = HashFixedString(key);
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, hash, key, value, functor)) {
        BSTScatterTableBase_Rehash(table);
    }
}

// Dynamic initializer for AutoRegisterMovementArbiterCreator<MovementPlannerArbiter>.
// src: PC_PDB_2019 0x142b3cc10
int InitMovementPlannerArbiterCreator_142b3cc10() {
    {
        if ((DAT_146594c70 & 1) == 0) {
            DAT_146594c70 |= 1;
            new (&typeString) BSFixedString("Planner Arbiter");
            atexit(QClassArbiterType_2_destroy_typeString);
        }
        DAT_146594c58 = const_cast<void*>(static_cast<const void*>(&DAT_143033898));
        void* creator = &DAT_146594c58;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance();
        InsertEntry(&mgr.table, typeString, creator);
        DAT_146594c58 = const_cast<void*>(static_cast<const void*>(&DAT_1430338d8));
        MovementArbiter::RegisterSaveType(2, typeString);
    }
    return atexit(destroy_autoRegisterMovementPlannerArbiter);
}
}   // namespace f4m_142b3cc10

// @f4 0x142b3cd20
// `dynamic initializer for 'bFacePathVectorSC''   movementplannerarbiter.cpp:46
namespace f4m_142b3cd30 {
// src: PC_PDB_2019 0x142b3cd30: bFacePathVectorSC. One definition, two functions: its dynamic initializer 0x142b3cd30 and its atexit
// destructor 0x142c03300.
SettingT<INISettingCollection> bFacePathVectorSC("bFacePathVector:Pathfinding", true);
}   // namespace f4m_142b3cd30

// @f4 0x142c032f0
// `dynamic atexit destructor for 'bFacePathVectorSC''
namespace f4m_142c03300 {
// src: PC_PDB_2019 0x142b3cd30: bFacePathVectorSC. One definition, two functions: its dynamic initializer 0x142b3cd30 and its atexit
// destructor 0x142c03300.
SettingT<INISettingCollection> bFacePathVectorSC("bFacePathVector:Pathfinding", true);
}   // namespace f4m_142c03300

// @f4 0x142c03330
// `dynamic atexit destructor for 'fMaxCollisionTimeSC''
namespace f4m_142c03340 {
// src: PC_PDB_2019 0x142b3cdb0: fMaxCollisionTimeSC. One definition, two functions: its dynamic initializer 0x142b3cdb0 and its atexit
// destructor 0x142c03340.
SettingT<INISettingCollection> fMaxCollisionTimeSC("fMaxCollisionTime:Pathfinding", 1.0f);
}   // namespace f4m_142c03340

// @f4 0x142c03370
// `dynamic atexit destructor for 'fMinCollisionTimeSC''
namespace f4m_142c03380 {
// src: PC_PDB_2019 0x142b3ce20: fMinCollisionTimeSC. One definition, two functions: its dynamic initializer 0x142b3ce20 and its atexit
// destructor 0x142c03380.
SettingT<INISettingCollection> fMinCollisionTimeSC("fMinCollisionTime:Pathfinding", 0.25f);
}   // namespace f4m_142c03380

// @f4 0x142c033b0
// `dynamic atexit destructor for 'fSlowDownMultiplierSC''
namespace f4m_142c033c0 {
// src: PC_PDB_2019 0x142b3ce90: fSlowDownMultiplierSC. One definition, two functions: its dynamic initializer 0x142b3ce90 and its atexit
// destructor 0x142c033c0.
SettingT<INISettingCollection> fSlowDownMultiplierSC("fSlowDownMultiplier:Pathfinding", 0.5f);
}   // namespace f4m_142c033c0
