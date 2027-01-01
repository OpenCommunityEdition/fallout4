#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <utility>
#include "MemoryManager.h"
#include "BaseFormComponent.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include <io.h>
#include <intrin.h>

// @f4 0x140cea680
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140cea690 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cea690

// @f4 0x140cea6d0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140cea6e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140cea6e0

// @f4 0x140cea720
// CellInitialData::Initialize   bgssaveloadinitialdata.cpp:74
namespace f4m_140cea730 {
struct Src_140cea730
{
    uint16_t id;
    int8_t a;
    int8_t b;
    int32_t c;
};

struct Dst_140cea730
{
    int32_t result;
    int32_t a;
    int32_t b;
    int32_t c;
};

struct Mgr_140cea730 { char pad[0x30]; char table[1]; };
extern Mgr_140cea730* pSaveLoadGame;

int BGSSaveLoadFormIDMap_GetFormID(void* table, uint32_t id);

void CellInitialData_Initialize(Dst_140cea730* dst, const Src_140cea730* src)
{
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    dst->result = BGSSaveLoadFormIDMap_GetFormID(pSaveLoadGame->table, src->id);
}
}   // namespace f4m_140cea730

// @f4 0x140cea760
// CellInitialData::Initialize   bgssaveloadinitialdata.cpp:82
namespace f4m_140cea770 {
uint32_t BGSSaveLoadFormIDMap_GetFormID(char*, uint16_t);
extern char* pSaveLoadGame;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void CellInitialData_Initialize_2(char* arg0, char* arg1)
{
    int16_t value1 = *reinterpret_cast<int16_t*>((arg1 + 0x2));
    *reinterpret_cast<uint32_t*>((arg0 + 0x4)) = value1;
    int16_t value2 = *reinterpret_cast<int16_t*>((arg1 + 0x4));
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) = value2;
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg1 + 0x6));
    *reinterpret_cast<uint32_t*>((arg0 + 0xC)) = value3;
    char* value4 = pSaveLoadGame;
    uint16_t value5 = *reinterpret_cast<uint16_t*>(arg1);
    uint32_t result6 = BGSSaveLoadFormIDMap_GetFormID((value4 + 0x30), value5);
    *reinterpret_cast<uint32_t*>(arg0) = result6;
}
}   // namespace f4m_140cea770

// @f4 0x140cea7c0
// ReferenceInitialData::Initialize   bgssaveloadinitialdata.cpp:99
namespace f4m_140cea7d0 {
uint32_t BGSNumericIDIndex_GetNumericID(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ReferenceInitialData_Initialize(char* arg0, char* arg1)
{
    uint32_t result1 = BGSNumericIDIndex_GetNumericID(arg1);
    *reinterpret_cast<uint32_t*>(arg0) = result1;
    *reinterpret_cast<char**>((arg0 + 0x4)) = 0;
    *reinterpret_cast<char**>((arg0 + 0xC)) = 0;
    char* value2 = *reinterpret_cast<char**>((arg1 + 0x3));
    *reinterpret_cast<char**>((arg0 + 0x14)) = value2;
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg1 + 0xB));
    *reinterpret_cast<uint32_t*>((arg0 + 0x1C)) = value3;
    char* value4 = *reinterpret_cast<char**>((arg1 + 0xF));
    *reinterpret_cast<char**>((arg0 + 0x20)) = value4;
    uint32_t value5 = *reinterpret_cast<uint32_t*>((arg1 + 0x17));
    *reinterpret_cast<uint32_t*>((arg0 + 0x28)) = value5;
    *reinterpret_cast<uint8_t*>((arg0 + 0x2C)) = 0;
}
}   // namespace f4m_140cea7d0

// @f4 0x140cea820
// ReferenceInitialData::Initialize   bgssaveloadinitialdata.cpp:111
namespace f4m_140cea830 {
uint32_t BGSNumericIDIndex_GetNumericID(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ReferenceInitialData_Initialize_2(char* arg0, char* arg1)
{
    uint32_t result1 = BGSNumericIDIndex_GetNumericID(arg1);
    *reinterpret_cast<uint32_t*>(arg0) = result1;
    uint32_t result2 = BGSNumericIDIndex_GetNumericID((arg1 + 0x1C));
    *reinterpret_cast<uint32_t*>((arg0 + 0x4)) = result2;
    *reinterpret_cast<char**>((arg0 + 0x8)) = 0;
    *reinterpret_cast<uint32_t*>((arg0 + 0x10)) = 0;
    char* value3 = *reinterpret_cast<char**>((arg1 + 0x3));
    *reinterpret_cast<char**>((arg0 + 0x14)) = value3;
    uint32_t value4 = *reinterpret_cast<uint32_t*>((arg1 + 0xB));
    *reinterpret_cast<uint32_t*>((arg0 + 0x1C)) = value4;
    char* value5 = *reinterpret_cast<char**>((arg1 + 0xF));
    *reinterpret_cast<char**>((arg0 + 0x20)) = value5;
    uint32_t value6 = *reinterpret_cast<uint32_t*>((arg1 + 0x17));
    *reinterpret_cast<uint32_t*>((arg0 + 0x28)) = value6;
    uint8_t value7 = *reinterpret_cast<uint8_t*>((arg1 + 0x1B));
    *reinterpret_cast<uint8_t*>((arg0 + 0x2C)) = value7;
}
}   // namespace f4m_140cea830

// @f4 0x140cea890
// ReferenceInitialData::Initialize   bgssaveloadinitialdata.cpp:124
namespace f4m_140cea8a0 {
uint32_t BGSNumericIDIndex_GetNumericID(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ReferenceInitialData_Initialize_3(char* arg0, char* arg1)
{
    uint32_t result1 = BGSNumericIDIndex_GetNumericID(arg1);
    *reinterpret_cast<uint32_t*>((arg0 + 0x4)) = 0;
    *reinterpret_cast<uint32_t*>(arg0) = result1;
    uint32_t result2 = BGSNumericIDIndex_GetNumericID((arg1 + 0x1B));
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) = result2;
    int16_t value3 = *reinterpret_cast<int16_t*>((arg1 + 0x1E));
    *reinterpret_cast<uint32_t*>((arg0 + 0xC)) = value3;
    int16_t value4 = *reinterpret_cast<int16_t*>((arg1 + 0x20));
    *reinterpret_cast<uint32_t*>((arg0 + 0x10)) = value4;
    char* value5 = *reinterpret_cast<char**>((arg1 + 0x3));
    *reinterpret_cast<char**>((arg0 + 0x14)) = value5;
    uint32_t value6 = *reinterpret_cast<uint32_t*>((arg1 + 0xB));
    *reinterpret_cast<uint32_t*>((arg0 + 0x1C)) = value6;
    char* value7 = *reinterpret_cast<char**>((arg1 + 0xF));
    *reinterpret_cast<char**>((arg0 + 0x20)) = value7;
    uint32_t value8 = *reinterpret_cast<uint32_t*>((arg1 + 0x17));
    *reinterpret_cast<uint32_t*>((arg0 + 0x28)) = value8;
    *reinterpret_cast<uint8_t*>((arg0 + 0x2C)) = 0;
}
}   // namespace f4m_140cea8a0

// @f4 0x140cea900
// ReferenceInitialData::GetLocationCellAndWorld   bgssaveloadinitialdata.cpp:136
namespace f4m_140cea910 {
// src: PC_PDB_2019 0x140cea910

class TESBoundObject;
class TESObjectCELL;
class TESObjectLAND;
class TESObjectREFR;
class TESWorldSpace;
class NavMeshArray;
class LOADED_CELL_DATA;
class BGSLightingTemplate;
class ExtraDataList;
struct EXTERIOR_DATA;
struct INTERIOR_DATA;

namespace BGSWaterCollisionManager {
    class AutoWater;
    class BGSWaterUpdateI;
}

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase {
};

class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BSFixedString fullName;
};

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
    void* m_allocData;
    uint64_t m_allocState;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef Allocator allocator_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    uint32_t m_size;
    uint32_t m_capacity;
    uint32_t m_freeCount;
    uint32_t m_freeIdx;
    typename Traits::entry_type* m_sentinel;
    typename Traits::allocator_type m_allocator;
    typename Traits::entry_type* m_entries;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
};

template <class K, class HashPolicy>
class BSTSet : public BSTScatterTableBase<
    BSTScatterTableTraits<
        K,
        void*,
        BSTScatterTableDefaultKVStorage,
        HashPolicy,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, void*, BSTScatterTableDefaultKVStorage> >,
        8
    >
> {
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    bool IsInteriorCell() const { return (sCellFlags & 1) != 0; }

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    union {
        void* pCellData;
        EXTERIOR_DATA* pCellDataExterior;
        INTERIOR_DATA* pCellDataInterior;
    };
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA;
    BSTSmartPointer<BGSWaterCollisionManager::AutoWater, BSTSmartPointerIntrusiveRefCount> spAutoWater;
    BSTSet<
        BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI, BSTSmartPointerIntrusiveRefCount>,
        BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI, BSTSmartPointerIntrusiveRefCount> >
    > WaterSet;
    BSSpinLock kSpinLock;
    union {
        TESWorldSpace* pWorldSpace;
        uint32_t iTempDataOffset;
    };
    LOADED_CELL_DATA* pLoadedData;
    BGSLightingTemplate* pLightingTemplate;
    uint64_t hVisibilityData;
    uint32_t RootVisibilityCellID;
    uint16_t usVisCalcDate;
    uint16_t usPreCombineDate;
};

class TESWorldSpace {
public:
    TESObjectCELL* GetCellFromKey(uint32_t auiKey) const;
};

// TESForm::GetFormByNumericID (absent from shared TESForm.h)
extern TESForm* TESForm_GetFormByNumericID(uint32_t auiFormID);
bool GetLocationCellOrWorld(TESForm* apForm, TESObjectCELL*& arpCell, TESWorldSpace*& arpWorld);

struct ReferenceInitialData {
    bool GetLocationCellAndWorld(TESObjectCELL*& arpCell, TESWorldSpace*& arpWorld);

    uint32_t iLocationID;
    uint32_t iBoundID;
    uint32_t iOriginalLocationID;
    int32_t iOriginalCellX;
    int32_t iOriginalCellY;
    NiPoint3 Location;
    NiPoint3 Angle;
    uint8_t cCreatedReferenceFlags;
};

static inline int32_t FastFloor(float afVal) {
    float fInt = static_cast<float>(static_cast<int32_t>(afVal));
    return static_cast<int32_t>((afVal - fInt >= 0.0f) ? fInt : (fInt - 1.0f));
}

bool ReferenceInitialData::GetLocationCellAndWorld(TESObjectCELL*& arpCell, TESWorldSpace*& arpWorld) {
    TESForm* pForm = TESForm_GetFormByNumericID(iLocationID);
    bool bFound = GetLocationCellOrWorld(pForm, arpCell, arpWorld);
    if (arpWorld) {
        int32_t iX = FastFloor(Location.x) >> 12;
        int32_t iY = FastFloor(Location.y) >> 12;
        uint32_t uiKey = static_cast<uint16_t>(iY) | (static_cast<int16_t>(iX) << 16);
        arpCell = arpWorld->GetCellFromKey(uiKey);
    }
    if (arpCell && (static_cast<uint8_t>(arpCell->iFormFlags >> 13) & 1)) {
        arpWorld = arpCell->IsInteriorCell() ? 0 : arpCell->pWorldSpace;
    }
    return bFound;
}
}   // namespace f4m_140cea910

// @f4 0x140cea9f0
// ReferenceInitialData::GetOriginalLocationCellAndWorld   bgssaveloadinitialdata.cpp:152
namespace f4m_140ceaa00 {
char* TESForm_GetFormByNumericID(uint32_t);
bool GetLocationCellOrWorld_f(char*, char*, char*);
char* TESWorldSpace_GetCellFromKey(char*, uint32_t, uint16_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool ReferenceInitialData_GetOriginalLocationCellAndWorld(char* arg0, char* arg1, char* arg2)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x8));
    char* result2 = TESForm_GetFormByNumericID(value1);
    bool result3 = GetLocationCellOrWorld_f(result2, arg1, arg2);
    char* value4 = *reinterpret_cast<char**>(arg2);
    if (value4 != 0) {
        int16_t value5 = *reinterpret_cast<int16_t*>((arg0 + 0xC));
        uint16_t value6 = *reinterpret_cast<uint16_t*>((arg0 + 0x10));
        uint32_t value7 = value5 << 0x10;
        uint32_t value8 = value7 | value6;
        char* result9 = TESWorldSpace_GetCellFromKey(value4, value8, value6);
        *reinterpret_cast<char**>(arg1) = result9;
    }
    return result3;
}
}   // namespace f4m_140ceaa00

// @f4 0x140ceaa70
// BGSSaveLoadInitialData::GetInitialDataType   bgssaveloadinitialdata.cpp:167
namespace f4m_140ceaa80 {
// A form type id.  src: modding community (Buffout 4 PDB)
enum ENUM_FORM_ID {
};

// Which parts of a form changed.  src: modding community (Buffout 4 PDB)
struct BGSChangeFlags {
    uint32_t flags;
};

// The game's form records.  src: modding community (Buffout 4 PDB)
class TESForm {
public:
    uint8_t pad00[0x14];
    uint32_t formID;  // src: modding community
    uint8_t pad18[2];
    uint8_t formType;  // src: modding community
};

// src: modding community (Buffout 4 PDB)
class BGSSaveLoadInitialData {
public:
    static uint32_t GetInitialDataType(TESForm* form, BGSChangeFlags flags);

    // BGSSaveLoadInitialData::GetInitialDataType(uint,ENUM_FORM_ID,BGSChangeFlags)  // src: modding community (Buffout 4
    // PDB)
    static uint32_t BGSSaveLoadInitialData_GetInitialDataType(uint32_t formID, ENUM_FORM_ID formType, BGSChangeFlags flags);
};

// The kind of initial data a changed form saves.  src: modding community (Buffout 4 PDB)
uint32_t BGSSaveLoadInitialData::GetInitialDataType(TESForm* form, BGSChangeFlags flags)
{
    ENUM_FORM_ID formType = static_cast<ENUM_FORM_ID>(form->formType);
    return BGSSaveLoadInitialData_GetInitialDataType(form->formID, formType, flags);
}
}   // namespace f4m_140ceaa80

// @f4 0x140ceaa90
// BGSSaveLoadInitialData::GetInitialDataType   bgssaveloadinitialdata.cpp:177
namespace f4m_140ceaaa0 {
// src: PC_PDB_2019 0x140ceaaa0
// Picks which initial-data payload type a form/change-flags pair needs.

enum ENUM_FORM_ID {
	FORM_CELL = 0x3f
};

enum INITIAL_DATA_TYPE {
	INITIAL_DATA_NONE = 0,
	INITIAL_DATA_EXTERIOR_CELL_CHAR = 1,
	INITIAL_DATA_EXTERIOR_CELL_SHORT = 2,
	INITIAL_DATA_INTERIOR_CELL = 3,
	INITIAL_DATA_REFERENCE_LOCATION = 4,
	INITIAL_DATA_CREATED_REFERENCE = 5,
	INITIAL_DATA_MOVED_REFERENCE = 6
};

class BGSChangeFlags {
public:
	unsigned int iFlags;

	bool CheckFlags(unsigned int auiMask) const
	{
		return (iFlags & auiMask) != 0;
	}

	bool TestBit(unsigned int auiBit) const
	{
		return ((iFlags >> auiBit) & 1) != 0;
	}
};

class TESObjectREFR {
public:
	static bool IsReferenceFormType(ENUM_FORM_ID aeFormType);
};

class TESDataHandler {
public:
	bool IsFormIDCreated(unsigned int aiFormID);
};

extern TESDataHandler* g_1458cf080;

class BGSSaveLoadInitialData {
public:
	static INITIAL_DATA_TYPE GetInitialDataType(
		unsigned int aiFormID,
		ENUM_FORM_ID aeFormType,
		BGSChangeFlags aiChangeFlags);
};

INITIAL_DATA_TYPE BGSSaveLoadInitialData::GetInitialDataType(
	unsigned int aiFormID,
	ENUM_FORM_ID aeFormType,
	BGSChangeFlags aiChangeFlags)
{
	if (TESObjectREFR::IsReferenceFormType(aeFormType)) {
		if (g_1458cf080->IsFormIDCreated(aiFormID)) {
			return INITIAL_DATA_CREATED_REFERENCE;
		} else if (aiChangeFlags.CheckFlags(0x2000008)) {
			return INITIAL_DATA_MOVED_REFERENCE;
		} else if (aiChangeFlags.CheckFlags(6)) {
			return INITIAL_DATA_REFERENCE_LOCATION;
		}
	} else if (aeFormType == FORM_CELL && aiChangeFlags.TestBit(30)) {
		if (aiChangeFlags.TestBit(29)) {
			return INITIAL_DATA_EXTERIOR_CELL_CHAR;
		} else if (aiChangeFlags.TestBit(28)) {
			return INITIAL_DATA_EXTERIOR_CELL_SHORT;
		} else {
			return INITIAL_DATA_INTERIOR_CELL;
		}
	}
	return INITIAL_DATA_NONE;
}
}   // namespace f4m_140ceaaa0

// @f4 0x140ceab60
// BGSSaveLoadInitialData::GetInitialDataTypeDataSize   bgssaveloadinitialdata.cpp:208
namespace f4m_140ceab70 {
extern "C" {
    extern uint8_t BGSSaveLoadInitialData_iInitialDataTypeData[];
}

uint8_t BGSSaveLoadInitialData_GetInitialDataTypeDataSize(int32_t index) {
    int64_t offset = static_cast<int64_t>(index);
    offset = offset + (offset * 2);
    return BGSSaveLoadInitialData_iInitialDataTypeData[offset];
}
}   // namespace f4m_140ceab70

// @f4 0x140ceab80
// BGSSaveLoadInitialData::LoadInitialDataStruct   bgssaveloadinitialdata.cpp:224
namespace f4m_140ceab90 {
// src: PC_PDB_2019 0x140ceab90
// Reads (and optionally decompresses) an initial-data blob from a save file, then dispatches it.

enum INITIAL_DATA_TYPE {
	INITIAL_DATA_NONE = 0
};

struct InitialDataTypeData {
	unsigned char ucDataSize;
	unsigned char unk01;
	unsigned char unk02;
};

class BGSSaveLoadFile {
public:
	unsigned __int64 Read(void* apBuffer, unsigned __int64 auiSize);
};

class ScrapHeap {
public:
	void* Allocate(unsigned __int64 aSize, unsigned __int64 aAlignment);
	void Deallocate(void* apMem);
};

class BGSSaveLoadInitialData;

class MemoryManager {
public:
	ScrapHeap* GetThreadScrapHeap();

protected:
	static void UpdateInitState(char* apInstanceBuffer, unsigned* apuiInitFence);
	friend class BGSSaveLoadInitialData;
};

namespace BGSSaveLoadUtilities {
bool DecompressBuffer(
	void* apInputBuffer,
	unsigned int auiInputBufferSize,
	void* apOutputBuffer,
	unsigned int auiOutputBufferSize,
	bool abPartial);
}

class BGSSaveLoadInitialData {
public:
	static unsigned int LoadInitialDataStruct(
		BGSSaveLoadFile* apFile,
		unsigned int auiCompressedSize,
		INITIAL_DATA_TYPE aeType,
		void* apInitialDataBuffer);
	static unsigned int LoadInitialDataStruct(
		char* apBuffer,
		INITIAL_DATA_TYPE aeType,
		void* apInitialDataBuffer);
};

extern MemoryManager g_1438cc980;
extern unsigned g_1438cce00;
extern InitialDataTypeData g_143789ac0[];

unsigned int BGSSaveLoadInitialData::LoadInitialDataStruct(
	BGSSaveLoadFile* apFile,
	unsigned int auiCompressedSize,
	INITIAL_DATA_TYPE aeType,
	void* apInitialDataBuffer)
{
	char pbuffer[0x80];
	struct CompressedBuffer {
		char stack[0x1000];
		char* pData;
	} compressedBuffer;

	if (aeType == INITIAL_DATA_NONE) {
		return 0;
	}

	unsigned int uiDataSize = g_143789ac0[aeType].ucDataSize;
	unsigned int uiResult = uiDataSize;

	if (auiCompressedSize != 0) {
		if (auiCompressedSize > 0x1000) {
			if (g_1438cce00 != 2) {
				MemoryManager::UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
			}
			compressedBuffer.pData = static_cast<char*>(
				g_1438cc980.GetThreadScrapHeap()->Allocate(auiCompressedSize, 8));
		} else {
			compressedBuffer.pData = compressedBuffer.stack;
		}

		apFile->Read(compressedBuffer.pData, auiCompressedSize);
		BGSSaveLoadUtilities::DecompressBuffer(
			compressedBuffer.pData,
			auiCompressedSize,
			pbuffer,
			uiDataSize,
			true);
		uiResult = auiCompressedSize;

		if (compressedBuffer.pData != compressedBuffer.stack) {
			if (g_1438cce00 != 2) {
				MemoryManager::UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
			}
			g_1438cc980.GetThreadScrapHeap()->Deallocate(compressedBuffer.pData);
		}
	} else {
		apFile->Read(pbuffer, uiDataSize);
	}

	LoadInitialDataStruct(pbuffer, aeType, apInitialDataBuffer);
	return uiResult;
}
}   // namespace f4m_140ceab90

// @f4 0x140ceacf0
// BGSSaveLoadInitialData::LoadInitialDataStruct   bgssaveloadinitialdata.cpp:255
namespace f4m_140cead00 {
extern uint8_t BGSSaveLoadInitialData_iInitialDataTypeData[];
void BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BGSSaveLoadInitialData_LoadInitialDataStruct(uint64_t, uint32_t, uint64_t);

uint64_t BGSSaveLoadInitialData_LoadInitialDataStruct_2(uint64_t argument1,int argument2,uint64_t argument3)

{
  uint64_t value1;
  uint8_t value2 [128];
  
  if (argument2 == 0) {
    return 0;
  }
  BGSLoadGameBuffer_LoadDataEndian((uint64_t)(argument1),(uint64_t)(value2),(uint64_t)(*(uint8_t *)((int64_t)argument2 * 3 + reinterpret_cast<uintptr_t>(BGSSaveLoadInitialData_iInitialDataTypeData))),(uint64_t)(1));
  value1 = BGSSaveLoadInitialData_LoadInitialDataStruct((uint64_t)(value2),(uint32_t)(argument2),(uint64_t)(argument3));
  return value1;
}
}   // namespace f4m_140cead00

// @f4 0x140cead70
// BGSSaveLoadInitialData::LoadInitialDataStruct   bgssaveloadinitialdata.cpp:271
namespace f4m_140cead80 {
extern uint8_t BGSSaveLoadInitialData_iInitialDataTypeData[];
void BGSUnloadedFormBuffer_CopyData(uint64_t, uint64_t, uint64_t);
uint64_t BGSSaveLoadInitialData_LoadInitialDataStruct(uint64_t, uint32_t, uint64_t);

uint64_t BGSSaveLoadInitialData_LoadInitialDataStruct_3(uint64_t argument1,int argument2,uint64_t argument3)

{
  uint64_t value1;
  uint8_t value2 [128];
  
  if (argument2 == 0) {
    return 0;
  }
  BGSUnloadedFormBuffer_CopyData((uint64_t)(argument1),(uint64_t)(value2),(uint64_t)(*(uint8_t *)((int64_t)argument2 * 3 + reinterpret_cast<uintptr_t>(BGSSaveLoadInitialData_iInitialDataTypeData))));
  value1 = BGSSaveLoadInitialData_LoadInitialDataStruct((uint64_t)(value2),(uint32_t)(argument2),(uint64_t)(argument3));
  return value1;
}
}   // namespace f4m_140cead80

// @f4 0x140ceade0
// BGSSaveLoadInitialData::LoadInitialDataStruct   bgssaveloadinitialdata.cpp:289
namespace f4m_140ceadf0 {
struct RecordFormat {
  unsigned char size;
  unsigned char hasTransform;
  unsigned char hasIndex;
};
extern RecordFormat BGSSaveLoadInitialData_iInitialDataTypeData[];

struct ReferenceTable {
  unsigned BGSSaveLoadFormIDMap_GetFormID(unsigned index);
};
struct ReferenceManager {
  char state[0x30];
  ReferenceTable table;
};
extern ReferenceManager *pSaveLoadGame;

#pragma pack(push, 1)
struct PackedReference {
  unsigned char bytes[3];
  PackedReference() {
    bytes[0] = 0;
    bytes[1] = 0;
    bytes[2] = 0;
  }
};
struct RecordPoint {
  float x, y, z;
  RecordPoint &operator=(const RecordPoint &p) {
    memcpy(this, &p, sizeof(*this));
    return *this;
  }
};
struct ShortRecord {
  unsigned short index;
  signed char x, y;
  int value;
};
struct WideRecord {
  unsigned short index;
  short x, y;
  int value;
};
struct TransformRecord {
  PackedReference reference;
  RecordPoint position, rotation;
};
struct AttachedRecord {
  TransformRecord transform;
  unsigned char flags;
  PackedReference parent;
};
struct GridRecord {
  TransformRecord transform;
  PackedReference grid;
  short x, y;
};
#pragma pack(pop)
extern unsigned BGSNumericIDIndex_GetNumericID(const PackedReference *);
struct DecodedCell {
  unsigned reference;
  int gridX, gridY, value;
};
struct DecodedRecord {
  unsigned reference, parent, grid;
  int x, y;
  RecordPoint position, rotation;
  unsigned char flags;
};

unsigned BGSSaveLoadInitialData_LoadInitialDataStruct(const void *data, int type, void *destination) {

  const unsigned size = BGSSaveLoadInitialData_iInitialDataTypeData[type].size;
  switch (type) {
  case 1: {
    DecodedCell *out = static_cast<DecodedCell *>(destination);
    ShortRecord r;
    memcpy(&r, data, size);
    out->gridX = r.x;
    out->gridY = r.y;
    out->value = r.value;
    ReferenceTable &refs = pSaveLoadGame->table;
    out->reference = refs.BGSSaveLoadFormIDMap_GetFormID(r.index);
    break;
  }
  case 2: {
    DecodedCell *out = static_cast<DecodedCell *>(destination);
    WideRecord r;
    memcpy(&r, data, size);
    out->gridX = r.x;
    out->gridY = r.y;
    out->value = r.value;
    ReferenceTable &refs = pSaveLoadGame->table;
    out->reference = refs.BGSSaveLoadFormIDMap_GetFormID(r.index);
    break;
  }
  case 3: {
    DecodedCell *out = static_cast<DecodedCell *>(destination);
    int value;
    memcpy(&value, data, size);
    out->gridX = 0;
    out->value = value;
    out->gridY = 0;
    out->reference = 0;
    break;
  }
  case 4: {
    DecodedRecord *out = static_cast<DecodedRecord *>(destination);
    TransformRecord r;
    memcpy(&r, data, size);
    out->reference = BGSNumericIDIndex_GetNumericID(&r.reference);
    out->parent = 0;
    out->grid = 0;
    out->x = 0;
    out->y = 0;
    out->position = r.position;
    out->rotation = r.rotation;
    out->flags = 0;
    break;
  }
  case 5: {
    DecodedRecord *out = static_cast<DecodedRecord *>(destination);
    AttachedRecord r;
    memcpy(&r, data, size);
    out->reference = BGSNumericIDIndex_GetNumericID(&r.transform.reference);
    out->parent = BGSNumericIDIndex_GetNumericID(&r.parent);
    out->grid = 0;
    out->x = 0;
    out->y = 0;
    out->position = r.transform.position;
    out->rotation = r.transform.rotation;
    out->flags = r.flags;
    break;
  }
  case 6: {
    DecodedRecord *out = static_cast<DecodedRecord *>(destination);
    GridRecord r;
    memcpy(&r, data, size);
    out->reference = BGSNumericIDIndex_GetNumericID(&r.transform.reference);
    out->parent = 0;
    out->grid = BGSNumericIDIndex_GetNumericID(&r.grid);
    out->x = r.x;
    out->y = r.y;
    out->position = r.transform.position;
    out->rotation = r.transform.rotation;
    out->flags = 0;
    break;
  }
  }
  return BGSSaveLoadInitialData_iInitialDataTypeData[type].size;
}
}   // namespace f4m_140ceadf0

// @f4 0x140ceb020
// BGSSaveLoadInitialData::SaveInitialData   bgssaveloadinitialdata.cpp:371
namespace f4m_140ceb030 {
class TESObjectREFR;
class NiAVObject;
class BGSChangeFlags {
public:
  int iFlags;
  bool GetFlag(unsigned bit) const {
    return (static_cast<unsigned>(iFlags) >> bit) & 1;
  }
};
enum INITIAL_DATA_TYPE {
  NoData,
  ExteriorChar,
  ExteriorShort,
  Interior,
  Location,
  Created,
  Moved
};
enum ENUM_FORM_ID {};
class TESForm {
public:
  virtual void FormMethod0();
  virtual void FormMethod1();
  virtual void FormMethod2();
  virtual void FormMethod3();
  virtual void FormMethod4();
  virtual void FormMethod5();
  virtual void FormMethod6();
  virtual void FormMethod7();
  virtual void FormMethod8();
  virtual void FormMethod9();
  virtual void FormMethod10();
  virtual void FormMethod11();
  virtual void FormMethod12();
  virtual void FormMethod13();
  virtual void FormMethod14();
  virtual void FormMethod15();
  virtual void FormMethod16();
  virtual void FormMethod17();
  virtual void FormMethod18();
  virtual void FormMethod19();
  virtual void FormMethod20();
  virtual void FormMethod21();
  virtual void FormMethod22();
  virtual void FormMethod23();
  virtual void FormMethod24();
  virtual void FormMethod25();
  virtual void FormMethod26();
  virtual void FormMethod27();
  virtual void FormMethod28();
  virtual void FormMethod29();
  virtual void FormMethod30();
  virtual void FormMethod31();
  virtual void FormMethod32();
  virtual void FormMethod33();
  virtual void FormMethod34();
  virtual void FormMethod35();
  virtual void FormMethod36();
  virtual void FormMethod37();
  virtual void FormMethod38();
  virtual void FormMethod39();
  virtual void FormMethod40();
  virtual void FormMethod41();
  virtual void FormMethod42();
  virtual void FormMethod43();
  virtual void FormMethod44();
  virtual void FormMethod45();
  virtual void FormMethod46();
  virtual void FormMethod47();
  virtual void FormMethod48();
  virtual void FormMethod49();
  virtual void FormMethod50();
  virtual TESObjectREFR *AsReference();
  virtual void FormMethod52();
  virtual void FormMethod53();
  virtual void FormMethod54();
  virtual void FormMethod55();
  virtual void FormMethod56();
  virtual void FormMethod57();
  virtual const char *GetFormEditorID() const;
  virtual void FormMethod59();
  virtual void FormMethod60();
  virtual void FormMethod61();
  virtual void FormMethod62();
  virtual void FormMethod63();
  virtual void FormMethod64();
  virtual void FormMethod65();
  virtual void FormMethod66();
  virtual void FormMethod67();
  virtual void FormMethod68();
  virtual void FormMethod69();
  virtual void FormMethod70();
  virtual void FormMethod71();
  virtual void FormMethod72();
  virtual void FormMethod73();
  void *pSourceFiles;
  unsigned uiFormFlags;
  unsigned uiFormID;
  unsigned short usInGameFormFlags;
  unsigned char cFormType;
  bool GetFormFlag(unsigned bit) const { return (uiFormFlags >> bit) & 1; }
  ENUM_FORM_ID GetFormType() const { return (ENUM_FORM_ID)cFormType; }
  unsigned GetFormID() const { return uiFormID; }
  static TESForm *GetFormByNumericID(unsigned aiSearchID);
  void SetInGameFormFlags(unsigned short ausFlags, bool abBool);
};

class TESObjectCELL : public TESForm {
public:
  char cellData[0x20];
  unsigned char cCellFlags;
  char cellState[0x87];
  TESForm *pWorldSpace;
  TESForm *GetWorldSpace() const { return cCellFlags & 1 ? 0 : pWorldSpace; }
};
class ExtraDataList;
struct LoadedRefData {
  char state[0x20];
  unsigned char flags;
  bool HasHavok() const { return flags & 1; }
};
class TESObjectREFR : public TESForm {
public:
  virtual void RefMethod74();
  virtual void RefMethod75();
  virtual void RefMethod76();
  virtual bool GetEditorLocation(NiPoint3 &, NiPoint3 &, TESForm *&, void *);
  virtual void RefMethod78();
  virtual void RefMethod79();
  virtual void Update3DPosition(bool abWarp);
  virtual void RefMethod81();
  virtual void RefMethod82();
  virtual void RefMethod83();
  virtual void RefMethod84();
  virtual void RefMethod85();
  virtual void RefMethod86();
  virtual void RefMethod87();
  virtual void RefMethod88();
  virtual void RefMethod89();
  virtual void RefMethod90();
  virtual void RefMethod91();
  virtual void RefMethod92();
  virtual void RefMethod93();
  virtual void RefMethod94();
  virtual void RefMethod95();
  virtual void RefMethod96();
  virtual void RefMethod97();
  virtual void RefMethod98();
  virtual void RefMethod99();
  virtual void RefMethod100();
  virtual void RefMethod101();
  virtual void RefMethod102();
  virtual void RefMethod103();
  virtual void RefMethod104();
  virtual void RefMethod105();
  virtual void RefMethod106();
  virtual void RefMethod107();
  virtual void RefMethod108();
  virtual void RefMethod109();
  virtual void RefMethod110();
  virtual void RefMethod111();
  virtual void RefMethod112();
  virtual void RefMethod113();
  virtual void RefMethod114();
  virtual void RefMethod115();
  virtual void RefMethod116();
  virtual void RefMethod117();
  virtual void RefMethod118();
  virtual void RefMethod119();
  virtual void RefMethod120();
  virtual void RefMethod121();
  virtual void RefMethod122();
  virtual void RefMethod123();
  virtual void RefMethod124();
  virtual void RefMethod125();
  virtual void RefMethod126();
  virtual void RefMethod127();
  virtual void RefMethod128();
  virtual void RefMethod129();
  virtual void RefMethod130();
  virtual void RefMethod131();
  virtual void RefMethod132();
  virtual void RefMethod133();
  virtual void RefMethod134();
  virtual void RefMethod135();
  virtual void Set3D(NiAVObject *apObject, bool abQueue3DTasks);
  virtual void RefMethod137();
  virtual void RefMethod138();
  virtual void RefMethod139();
  virtual NiAVObject *Get3D() const;

  char referenceData[0xa0];
  NiPoint3 Angle;
  unsigned angleAlignment;
  NiPoint3 Location;
  unsigned locAlignment;
  TESForm *pBaseObject;
  void *renderState;
  LoadedRefData *pLoadedData;
  void *refState;
  ExtraDataList *pExtraList;
};
class BGSSaveGameBuffer {
public:
  void *vtable;
  unsigned char *pBuffer;
  unsigned uiBufferSize, uiPosition;
  void SaveDataEndian(const void *, unsigned, unsigned, unsigned);
  void EnsureCapacity(unsigned end) {
    if (end > uiBufferSize)
      ExpandBuffer(end);
  }

protected:
  void ExpandBuffer(unsigned);

public:
  template <class T> void SaveSimpleData(T value) {
    unsigned end = uiPosition + sizeof(T);
    EnsureCapacity(end);
    *reinterpret_cast<T *>(pBuffer + uiPosition) = value;
    uiPosition = end;
  }
  void SaveData(const unsigned char *data, unsigned count,
                unsigned metadata = 0) {
    if (count == 1)
      SaveSimpleData(*data);
    else
      SaveDataEndian(data, count, 1, metadata);
  }
  unsigned StartVariableSizedValue();
  void SaveVariableSizedValue(unsigned, unsigned);
};
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
  char fileData[8];
  unsigned char ucVersion;
};
class BGSSaveLoadFormIDMap {
public:
  unsigned AddFormID(unsigned);
  unsigned AddForm(const TESForm *form) { return AddFormID(form->GetFormID()); }
};
class BGSSaveLoadGame {
public:
  char saveState[0x30];
  BGSSaveLoadFormIDMap WorldspaceFormIDMap;
};
extern BGSSaveLoadGame *pSaveLoadGame;
class BGSLoadGameSubBuffer {
public:
  void *pData;
  void SaveGame(BGSSaveGameBuffer *);
};
#pragma pack(push, 1)
class BGSNumericIDIndex {
public:
  unsigned char cData1, cData2, cData3;
  BGSNumericIDIndex() : cData1(0), cData2(0), cData3(0) {}
  void SetNumericID(unsigned);
};
template <class T> struct ExteriorCellData {
  unsigned short world;
  T x, y;
  unsigned detach;
};
struct RefLocationData {
  BGSNumericIDIndex location;
  NiPoint3 pos, angle;
};
struct CreatedRefData : RefLocationData {
  unsigned char flags;
  BGSNumericIDIndex base;
};
struct MovedRefData : RefLocationData {
  BGSNumericIDIndex original;
  short x, y;
};
#pragma pack(pop)
extern int TESObjectCELL_GetDataX(TESObjectCELL const *);
extern int TESObjectCELL_GetDataY(TESObjectCELL const *);
extern unsigned TESObjectCELL_GetDetachTime(TESObjectCELL *);
extern TESForm *GetSaveLocationFormForRef_f(TESObjectREFR *);
extern TESForm *TESObjectREFR_GetOriginalObjectReference(TESObjectREFR const *);
extern bool TESObjectREFR_GetRefPersists(TESObjectREFR const *);
extern bool TESObjectREFR_GetPermanentlyPersistent(TESObjectREFR const *);
extern int WorldToCellCoord(float);
extern bool TESObjectREFR_CanBeMoved(TESObjectREFR *);
extern void SaveGameWarning(const char *, ...);
extern const char DAT_142d37840[];
extern BGSLoadGameSubBuffer const &ExtraDataList_GetSavedHavokData(ExtraDataList const *);
extern void TESObjectREFR_SaveHavokData(TESObjectREFR *, BGSSaveFormBuffer *);
class BGSSaveLoadInitialData {
public:
  static INITIAL_DATA_TYPE GetInitialDataType(unsigned, ENUM_FORM_ID,
                                              BGSChangeFlags);
  static INITIAL_DATA_TYPE SaveInitialData(BGSSaveFormBuffer *, TESForm *,
                                           BGSChangeFlags);
};
// src: PC_PDB_2019 0x140ceb030
INITIAL_DATA_TYPE
BGSSaveLoadInitialData::SaveInitialData(BGSSaveFormBuffer *apSaveGameBuffer,
                                        TESForm *apForm,
                                        BGSChangeFlags aiChangeFlags) {
  INITIAL_DATA_TYPE eType = GetInitialDataType(
      apForm->GetFormID(), apForm->GetFormType(), aiChangeFlags);

  switch (eType) {
  case ExteriorChar: {
    TESObjectCELL *cell = static_cast<TESObjectCELL *>(apForm);
    ExteriorCellData<signed char> exteriorCellDataChar;
    exteriorCellDataChar.world =
        (unsigned short)pSaveLoadGame->WorldspaceFormIDMap.AddForm(
            cell->GetWorldSpace());
    exteriorCellDataChar.x = (signed char)TESObjectCELL_GetDataX(cell);
    exteriorCellDataChar.y = (signed char)TESObjectCELL_GetDataY(cell);
    exteriorCellDataChar.detach = TESObjectCELL_GetDetachTime(cell);
    apSaveGameBuffer->SaveData(
        reinterpret_cast<const unsigned char *>(&exteriorCellDataChar),
        sizeof(exteriorCellDataChar));
    break;
  }
  case ExteriorShort: {
    TESObjectCELL *cell = static_cast<TESObjectCELL *>(apForm);
    ExteriorCellData<short> exteriorCellDataShort;
    exteriorCellDataShort.world =
        (unsigned short)pSaveLoadGame->WorldspaceFormIDMap.AddForm(
            cell->GetWorldSpace());
    exteriorCellDataShort.x = (short)TESObjectCELL_GetDataX(cell);
    exteriorCellDataShort.y = (short)TESObjectCELL_GetDataY(cell);
    exteriorCellDataShort.detach = TESObjectCELL_GetDetachTime(cell);
    apSaveGameBuffer->SaveData(
        reinterpret_cast<const unsigned char *>(&exteriorCellDataShort),
        sizeof(exteriorCellDataShort));
    break;
  }
  case Interior: {
    TESObjectCELL *cell = static_cast<TESObjectCELL *>(apForm);
    unsigned interiorCellData = TESObjectCELL_GetDetachTime(cell);
    apSaveGameBuffer->SaveData(
        reinterpret_cast<const unsigned char *>(&interiorCellData),
        sizeof(interiorCellData));
    break;
  }
  case Location: {
    TESObjectREFR *ref = static_cast<TESObjectREFR *>(apForm);
    TESForm *location = GetSaveLocationFormForRef_f(ref);
    RefLocationData refLocationData;
    refLocationData.location.SetNumericID(location->uiFormID);
    refLocationData.pos = ref->Location;
    refLocationData.angle = ref->Angle;
    apSaveGameBuffer->SaveData(
        reinterpret_cast<const unsigned char *>(&refLocationData),
        sizeof(refLocationData));
    break;
  }
  case Created: {
    TESObjectREFR *ref = static_cast<TESObjectREFR *>(apForm);
    TESForm *location = GetSaveLocationFormForRef_f(ref);
    CreatedRefData createdRefData;
    createdRefData.location.SetNumericID(location->uiFormID);
    createdRefData.pos = ref->Location;
    createdRefData.angle = ref->Angle;
    createdRefData.base.SetNumericID(TESObjectREFR_GetOriginalObjectReference(ref)->uiFormID);
    createdRefData.flags = 1;
    if (TESObjectREFR_GetRefPersists(ref)) {
      createdRefData.flags |= 2;
      if (TESObjectREFR_GetPermanentlyPersistent(ref))
        createdRefData.flags |= 8;
    }
    apSaveGameBuffer->SaveData(
        reinterpret_cast<const unsigned char *>(&createdRefData),
        sizeof(createdRefData));
    break;
  }
  case Moved: {
    TESObjectREFR *ref = static_cast<TESObjectREFR *>(apForm);
    TESForm *location = GetSaveLocationFormForRef_f(ref);
    MovedRefData movedRefData;
    movedRefData.location.SetNumericID(location->uiFormID);
    movedRefData.pos = ref->Location;
    movedRefData.angle = ref->Angle;
    NiPoint3 editorLoc, editorAngle;
    TESForm *peditorLocationForm = 0;
    if (ref->GetEditorLocation(editorLoc, editorAngle, peditorLocationForm,
                               0)) {
      movedRefData.original.SetNumericID(peditorLocationForm->uiFormID);
      movedRefData.x = (short)WorldToCellCoord(editorLoc.x);
      movedRefData.y = (short)WorldToCellCoord(editorLoc.y);
    } else {
      movedRefData.x = 0;
      movedRefData.y = 0;
      TESForm *baseObject = ref->pBaseObject;
      unsigned refID = ref->GetFormID();
      unsigned baseID = baseObject->GetFormID();
      SaveGameWarning(DAT_142d37840, ref->GetFormEditorID(), refID,
                      baseObject->GetFormEditorID(), baseID,
                      TESObjectREFR_CanBeMoved(ref) ? "true" : "false");
    }
    apSaveGameBuffer->SaveData(
        reinterpret_cast<const unsigned char *>(&movedRefData),
        sizeof(movedRefData));
    break;
  }
  }
  TESObjectREFR *ref = apForm->AsReference();
  if (ref && aiChangeFlags.GetFlag(2)) {
    BGSLoadGameSubBuffer savedHavokData = ExtraDataList_GetSavedHavokData(ref->pExtraList);
    if ((ref->Get3D() &&
         (ref->pLoadedData ? ref->pLoadedData->HasHavok() : false)) ||
        !savedHavokData.pData) {
      unsigned char ucversion = apSaveGameBuffer->ucVersion;
      apSaveGameBuffer->SaveData(&ucversion, 1);
      unsigned pos = apSaveGameBuffer->StartVariableSizedValue();
      unsigned start = apSaveGameBuffer->uiPosition;
      TESObjectREFR_SaveHavokData(ref, apSaveGameBuffer);
      apSaveGameBuffer->SaveVariableSizedValue(
          apSaveGameBuffer->uiPosition - start, pos);
    } else
      savedHavokData.SaveGame(apSaveGameBuffer);
  }
  return eType;
}
}   // namespace f4m_140ceb030

// @f4 0x140cebf70
// `anonymous namespace'::GetSaveLocationFormForRef   bgssaveloadinitialdata.cpp:41
namespace f4m_140cebf80 {
// src: reasoned (field offset only)
class TESForm {
public:
    bool GetFlag13() const { return (formFlags >> 13) & 1; }  // src: reasoned

    char pad[0x10];
    uint32_t formFlags;
};

class TESWorldSpace : public TESForm {
};

class TESObjectCELL : public TESForm {
};

// src: PC_PDB_2019 0x140cebf80
class TESObjectREFR {
public:
    TESWorldSpace* GetWorldspace();

    char pad[0xb8];
    TESObjectCELL* pParentCell;
};

namespace {

// src: PC_PDB_2019 0x140cebf80
TESForm* GetSaveLocationFormForRef(TESObjectREFR* apRef)
{
    if (apRef) {
        TESWorldSpace* worldSpace = apRef->GetWorldspace();
        TESObjectCELL* cell = apRef->pParentCell;
        if (worldSpace) {
            if (!cell)
                return worldSpace;
            if (!cell->GetFlag13())
                return worldSpace;
        }
        return cell;
    }
    return NULL;
}

}
}   // namespace f4m_140cebf80

// @f4 0x140cebfe0
// <lambda_1ca5882afdd2041b430a81bfa1275ee5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140cebff0 {
struct Resource;
struct ResourceCache;

struct ResourceManager
{
    ResourceCache* Cache()
    {
        return reinterpret_cast<ResourceCache*>(reinterpret_cast<char*>(this) + 0x200);
    }
};

struct RequestPriority
{
    uint32_t value;
};

extern ResourceManager* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(ResourceCache* cache, Resource* resource, uint32_t priority);

bool lambda_1ca5882a_op_call(const RequestPriority& priority, Resource* const& reference)
{
    Resource* resource = reference;
    if (resource)
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->Cache(), resource, priority.value);
    return false;
}
}   // namespace f4m_140cebff0

// @f4 0x140cec060
// <lambda_23f735470241ba96c95a4a49c2f2e05f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140cec070 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_23f73547_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cec070

// @f4 0x140cec130
// <lambda_f7ef9679054f644842bb3a5f810d8eaa>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140cec140 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_f7ef9679_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140cec140

// @f4 0x140cec150
// <lambda_f7ef9679054f644842bb3a5f810d8eaa>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140cec160 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_f7ef9679(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140cec160

// @f4 0x140cec1a0
// <lambda_73d13b160c8da2af030ee476f48a0bab>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140cec1b0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140cec1b0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140cec1b0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140cec1b0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140cec1b0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_73d13b16_op_call(void* context, Entry140cec1b0** item)
{
    EntryManager140cec1b0* manager = DAT_1438ccfd0;
    Entry140cec1b0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140cec1b0

// @f4 0x140cec1f0
// <lambda_73d13b160c8da2af030ee476f48a0bab>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140cec200 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_73d13b16(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140cec200

// @f4 0x142a9cd20
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a9cd30 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a9cd30

// @f4 0x142a9cd40
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a9cd50 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a9cd50

// @f4 0x142a9cd60
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a9cd70 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a9cd70

// @f4 0x142a9cd70
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a9cd80 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a9cd80

// @f4 0x142a9cd90
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a9cda0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a9cda0

// @f4 0x142a9cdb0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a9cdc0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a9cdc0

// @f4 0x142a9cdd0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a9cde0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a9cde0

// @f4 0x142a9cdf0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a9ce00 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a734b4;
extern float DAT_145a734b8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a734b4 = fBS2HkScaleSC_f;
	DAT_145a734b8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a9ce00

// @f4 0x142a9ce20
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a9ce30 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a734a4;
extern float DAT_145a734a8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a734a4 = fHk2BSScaleSC;
	DAT_145a734a8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a9ce30

// @f4 0x142bd8310
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd8320 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bd8320() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bd8320
