#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x140244030
// BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>::Hash   bstscattertable.h:1634
namespace f4m_140244040 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_140244040

// @f4 0x140244570
// BSTArray<TESObjectREFR *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140244580 {
struct DispatchView140244580 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView140244580* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve(void* self, uint32_t index)
{
    DispatchView140244580 view = { DAT_142c49db8, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, index, 8);
}
}   // namespace f4m_140244580

// @f4 0x1402445b0
// BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1402445c0 {
struct DispatchView1402445c0 { const void* dispatch; void* receiver; };
extern const char DAT_142c4a948[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView1402445c0* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve_2(void* self, uint32_t index)
{
    DispatchView1402445c0 view = { DAT_142c4a948, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x10, &view, index, 0x10);
}
}   // namespace f4m_1402445c0

// @f4 0x1402445f0
// BSTArray<BSTTuple<TESForm *,unsigned int>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140244600 {
struct DispatchView140244600 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView140244600* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve_3(void* self, uint32_t index)
{
    DispatchView140244600 view = { DAT_142c49db8, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, index, 0x10);
}
}   // namespace f4m_140244600

// @f4 0x1402446d0
// BSTArray<Workshop::WorkshopMenuNode *,BSTArrayHeapAllocator>::Insert   bstarray.inl:745
namespace f4m_1402446e0 {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_Insert(ItemArray* array, uint32_t index, void* const* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, index, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + index;
        if (element != nullptr) {
            *element = *value;
        }
    }
    return grown;
}
}   // namespace f4m_1402446e0

// @f4 0x140244740
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::Insert   bstarray.inl:763
namespace f4m_140244750 {
// Inserts one 4-byte element into a heap-allocated BSTArray at the given index.

// Opens a gap of one element at index, growing the block through the functor if needed.
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity,
                   uint32_t index, uint32_t itemSize);

// A heap-allocated array of 4-byte elements.
struct BSTArrayInt {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    int* Items() { return static_cast<int*>(heap.data); }
};

bool BSTArray_Insert_2(BSTArrayInt* array, uint32_t index, const int* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->heap);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, functor, array->heap.data, array->heap.capacity, index, sizeof(int));
    if (inserted) {
        new (&array->Items()[index]) int(*value);
    }
    return inserted;
}
}   // namespace f4m_140244750

// @f4 0x1402447b0
// BSTArray<Workshop::WorkshopMenuNode *,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_1402447c0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_1402447c0

// @f4 0x1402447f0
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_140244800 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized_2(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized_2(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 4);
}
}   // namespace f4m_140244800

// @f4 0x1402449f0
// PowerUtils::PowerGrid::IsPowered   workshop.cpp:2423
namespace f4m_140244a00 {
// addr: 0x140244a00
// src: reasoned

struct Item_140244a00
{
    uint8_t  unk00[0x14];
    uint32_t id;
};

template <class T>
struct Array_140244a00 : public BSTArrayHeapAllocator, public BSTArrayBase
{
    bool empty() const
    {
        return size == 0;
    }

    uint32_t find(T value) const
    {
        uint32_t index = static_cast<uint32_t>(-1);
        for (uint32_t i = 0; i < size && index == static_cast<uint32_t>(-1); ++i)
        {
            if (static_cast<const T*>(data)[i] == value)
            {
                index = i;
            }
        }
        return index;
    }
};

struct Object_140244a00
{
    bool PowerUtils_PowerGrid_IsPowered(const Item_140244a00* item) const;

    uint8_t unk00[0x50];
    Array_140244a00<uint32_t> ids;
};

bool Object_140244a00::PowerUtils_PowerGrid_IsPowered(const Item_140244a00* item) const
{
    uint32_t id = item->id;
    bool found = false;
    if (!ids.empty())
    {
        found = ids.find(id) < static_cast<uint32_t>(-1);
    }
    return found;
}
}   // namespace f4m_140244a00

// @f4 0x140244a40
// PowerUtils::PowerGrid::IsPowered   workshop.cpp:2407
namespace f4m_140244a50 {
// src: PC_PDB_2019 0x140244a50

namespace PowerUtils
{
    // The index value that means "not in the array".
    const unsigned int kInvalidIndex = 0xFFFFFFFF;

    // The engine's dynamic array: block pointer, capacity and element count.
    template <class T>
    class GridArray
    {
    public:
        unsigned int FindIndex(const T& aValue) const
        {
            unsigned int found = kInvalidIndex;
            for (unsigned int i = 0; i < m_uiSize; i++)
            {
                if (found != kInvalidIndex)
                    break;
                if (m_pData[i] == aValue)
                    found = i;
            }
            return found;
        }

        T* m_pData;             // 0x00
        uint32_t m_uiCapacity;  // 0x08
        uint32_t m_uiPad0C;     // 0x0C
        uint32_t m_uiSize;      // 0x10
    };

    struct GridSaveLoadData
    {
        uint32_t m_uiFormID;
        uint32_t m_uiFlags;
    };

    struct GridAdjacencyMap
    {
        uint64_t m_auiHashTable[6];  // 0x00
    };

    class PowerGrid
    {
    public:
        bool IsPowered(unsigned int aFormID);

    private:
        GridAdjacencyMap AdjacencyMap;                    // 0x00
        GridArray<GridSaveLoadData> LoadGameDataA;        // 0x30
        uint32_t LoadElement;                             // 0x48
        GridArray<unsigned int> CurrentlyPoweredA;        // 0x50
        float fCapacity;                                  // 0x68
        float fLoad;                                      // 0x6C
    };

    bool PowerGrid::IsPowered(unsigned int aFormID)
    {
        bool bPowered = false;
        if (CurrentlyPoweredA.m_uiSize != 0)
            bPowered = CurrentlyPoweredA.FindIndex(aFormID) < kInvalidIndex;
        return bPowered;
    }
}
}   // namespace f4m_140244a50

// @f4 0x140244cd0
// Workshop::FindWorkshopEditItem::IsValid   workshop.cpp:8698
namespace f4m_140244ce0 {
// addr: 0x140244ce0
// src: PC_PDB_2019 0x140244ce0 (Workshop::FindWorkshopEditItem::IsValid)
// src: reasoned from the call sequence

struct WorkshopRefCount_140244ce0 {
    virtual void Reserved();
    virtual void DeleteThis();
    volatile long value;
};

class TESObjectREFR_140244ce0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual bool Slot192(bool flag);    // 0x600
};

struct WorkshopReference_140244ce0 {
    unsigned char reserved00[0x20];
    WorkshopRefCount_140244ce0 count;
};

template <class T>
struct NiPointer_140244ce0 {
    T* m_pObject;
};

extern uint32_t Workshop_hCurrentWorkshop;

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t& handle, WorkshopReference_140244ce0*& out);
// Workshop::IsWorkshopItem
bool Workshop_IsWorkshopItem(const TESObjectREFR_140244ce0& refr);
// Workshop::IsInventoryItem
bool Workshop_IsInventoryItem(const TESObjectREFR_140244ce0& refr);
// Workshop::IsReferenceWithinBuildableArea
bool Workshop_IsReferenceWithinBuildableArea(const WorkshopReference_140244ce0* workshop, const TESObjectREFR_140244ce0& refr);
// Workshop::WorkshopCanScrapRef
bool Workshop_WorkshopCanScrapRef(const TESObjectREFR_140244ce0& refr, bool flag);
// Workshop::WorkshopCanCreateRef
bool Workshop_WorkshopCanCreateRef(const WorkshopReference_140244ce0* workshop, const TESObjectREFR_140244ce0& refr);
// Workshop::CanStoreRef
bool Workshop_CanStoreRef(TESObjectREFR_140244ce0& refr);
// TESObjectREFR::IsWorkshopNPC
bool TESObjectREFR_IsWorkshopNPC(const TESObjectREFR_140244ce0& refr);
// TESObjectREFR::HasUsedMarker
bool TESObjectREFR_HasUsedMarker(const TESObjectREFR_140244ce0& refr);

// Workshop::FindWorkshopEditItem::IsValid
bool Workshop_FindWorkshopEditItem_IsValid(const void* self, TESObjectREFR_140244ce0& arRefr)
{
    WorkshopReference_140244ce0* raw = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(Workshop_hCurrentWorkshop, raw);
    bool isItem = Workshop_IsWorkshopItem(arRefr);
    NiPointer_140244ce0<WorkshopReference_140244ce0> spworkshop;
    spworkshop.m_pObject = raw;
    bool result;
    if ((isItem || (TESObjectREFR_IsWorkshopNPC(arRefr) && !arRefr.Slot192(true))
        || ((Workshop_WorkshopCanScrapRef(arRefr, false) || Workshop_WorkshopCanCreateRef(spworkshop.m_pObject, arRefr) || Workshop_CanStoreRef(arRefr) || Workshop_IsInventoryItem(arRefr))
            && Workshop_IsReferenceWithinBuildableArea(spworkshop.m_pObject, arRefr)))
        && !TESObjectREFR_HasUsedMarker(arRefr))
        result = true;
    else
        result = false;
    if (spworkshop.m_pObject) {
        WorkshopRefCount_140244ce0* count = &spworkshop.m_pObject->count;
        if ((_InterlockedDecrement(&count->value) & 0x3ff) == 0)
            count->DeleteThis();
    }
    return result;
}
}   // namespace f4m_140244ce0

// @f4 0x140244db0
// PowerUtils::PowerGrid::LoadGame   workshop.cpp:3291
namespace f4m_140244dc0 {
// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 (class name)
class BGSLoadGameBuffer
{
public:
    virtual void Unk00();
    // Returns the version of the save being read.  src: reasoned name
    virtual uint8_t GetVersion();

    // src: PC_PDB_2019 0x140d06e20
    void LoadDataEndian(void* dest, uint32_t size, uint32_t elementSize);
    // src: PC_PDB_2019 0x140d06bc0
    bool LoadFormID(uint32_t& formID);
    // src: PC_PDB_2019 0x140d06dc0
    uint32_t LoadVariableSizedValue();
};

// src: PC_PDB_2019 (class name)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

namespace PowerUtils
{
    // The form IDs saved for one grid connection.  src: PC_PDB_2019 (class name)
    struct GridSaveLoadData
    {
        uint32_t unk00;
        uint32_t unk04;
        uint32_t unk08;
    };

    // src: PC_PDB_2019 (class name)
    class PowerGrid
    {
    public:
        void LoadGame(BGSLoadFormBuffer* buffer);

        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        BSTArray<GridSaveLoadData, BSTArrayHeapAllocator> saveData;  // 30
        uint64_t unk48;
        BSTArray<uint32_t, BSTArrayHeapAllocator> formIDs;           // 50
        uint32_t unk68;
        uint32_t unk6C;
    };

    // Reads the grid's connections and counters from a save.
    // src: PC_PDB_2019 0x140244dc0
    void PowerGrid::LoadGame(BGSLoadFormBuffer* buffer)
    {
        uint32_t count = 0;
        buffer->LoadDataEndian(&count, 4, 4);
        saveData.SetSize(count);
        for (uint32_t i = 0; i < count; ++i) {
            buffer->LoadFormID(static_cast<GridSaveLoadData*>(saveData.data)[i].unk00);
            buffer->LoadFormID(static_cast<GridSaveLoadData*>(saveData.data)[i].unk04);
            buffer->LoadFormID(static_cast<GridSaveLoadData*>(saveData.data)[i].unk08);
        }
        buffer->LoadDataEndian(&unk68, 4, 4);
        buffer->LoadDataEndian(&unk6C, 4, 4);
        if (buffer->GetVersion() >= 0x37) {
            uint32_t formIDCount = buffer->LoadVariableSizedValue();
            formIDs.SetSize(formIDCount);
            for (uint32_t i = 0; i < formIDCount; ++i) {
                buffer->LoadFormID(static_cast<uint32_t*>(formIDs.data)[i]);
            }
        }
    }
}
}   // namespace f4m_140244dc0

// @f4 0x140244ed0
// PowerUtils::PowerGrid::LoadGrid   workshop.cpp:3476
namespace f4m_140244ee0 {
// addr: 0x140244ee0
// src: reasoned (power grid load: element count chunk, array reset, resize)

class File_140244ee0 {
public:
    bool TESFile_GetChunkData(void* apData, uint32_t auiSize);
};

template <class T, class Allocator>
class Array_140244ee0 : public Allocator, public BSTArrayBase {
public:
    bool BSTArray_SetSize(uint32_t auiSize);
    void clear()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
};

struct SaveLoadData_140244ee0;

class Grid_140244ee0 {
public:
    void PowerUtils_PowerGrid_LoadGrid(File_140244ee0* apFile);

    uint8_t unk00[0x30];
    Array_140244ee0<SaveLoadData_140244ee0, BSTArrayHeapAllocator> saveLoadData;
    uint32_t loadElement;
};

void Grid_140244ee0::PowerUtils_PowerGrid_LoadGrid(File_140244ee0* apFile)
{
    uint32_t edgeCount = 0;
    apFile->TESFile_GetChunkData(&edgeCount, 4);
    saveLoadData.clear();
    if (edgeCount) {
        saveLoadData.BSTArray_SetSize(edgeCount);
    }
    loadElement = 0;
}
}   // namespace f4m_140244ee0

// @f4 0x140244f40
// PowerUtils::PowerGrid::LoadNode   workshop.cpp:3490
namespace f4m_140244f50 {
struct Entry_140244f50 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct EntryList_140244f50 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Entry_140244f50* entries;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t count;
};

void TESFile_GetChunkData(void* dest, void* src, uint32_t size);

void PowerUtils_PowerGrid_LoadNode(EntryList_140244f50* list, void* src)
{
    uint32_t index = list->count;
    Entry_140244f50* slot = list->entries + index;
    TESFile_GetChunkData(src, slot, 12);
    list->count++;
}
}   // namespace f4m_140244f50

// @f4 0x140244f80
// PowerUtils::PowerGrid::Merge   workshop.cpp:2284
namespace f4m_140244f90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(bool);
};

struct Object3
{
    uint8_t pad0[0x4];
    int m4;
    int m8;
    int mc;
    uint8_t pad10[0x10];
    void* m20;
};

struct Object4
{
    uint8_t pad0[0x10];
    void* m10;
};

struct StackObj20
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    Object2* m18;
};

extern void* DAT_142c66748[];
void* BSTScatterTableBase_ForEachImpl(void*, void*);
void* BSTScatterTableKernel_NoOpFunctor(void*, void*);

void PowerUtils_PowerGrid_Merge(void* apArg1, Object* apArg2)
{
    StackObj20 tmp;
    void* tmp2;
    void* result;
    void* result2;
    Object3* sub;
    Object4* cur;
    int count;

    tmp.m8 = apArg1;
    tmp.m0 = DAT_142c66748;
    tmp.m18 = (Object2*)&tmp;
    tmp2 = &tmp;
    result = BSTScatterTableBase_ForEachImpl(&apArg2->m8, &tmp2);

    if (tmp.m18 != 0)
    {
        result2 = tmp.m18->vf4(((void*)tmp.m18 != (void*)&tmp));
    }

    sub = (Object3*)&apArg2->m8;
    cur = (Object4*)sub->m20;

    if (cur != 0)
    {
        count = sub->m4;
        if (count != 0)
        {
            while (count != 0)
            {
                --count;
                if (cur->m10 != 0)
                {
                    void* result3 = BSTScatterTableKernel_NoOpFunctor(cur, (uint8_t*)cur + 8);
                    cur->m10 = 0;
                }
                cur = (Object4*)((uint8_t*)cur + 0x18);
            }
        }
    }
    else
    {
        sub->m4 = 0;
    }

    sub->m8 = sub->m4;
    sub->mc = sub->m4;
}
}   // namespace f4m_140244f90
