#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <atomic>
#include "BSTEventSource.h"
#include <windows.h>
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140c332e0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c332f0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c332f0

// @f4 0x140c33330
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c33340 {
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
}   // namespace f4m_140c33340

// @f4 0x140c33380
// PipboyPerksData::GetPerkRankInfo   pipboyperksdata.cpp:171
namespace f4m_140c33390 {
class BGSPerk;

class Actor
{
public:
    unsigned char Actor_GetPerkRank(const BGSPerk* apPerk);
};

class PlayerCharacter : public Actor
{
};

extern PlayerCharacter* pPlayer;

struct PerkData
{
    bool bTrait;
    signed char cLevel;
    unsigned char cNumRanks;
    bool bPlayable;
    bool bHidden;
};

class BGSPerk
{
public:
    uint8_t pad0[0x58];
    PerkData Data;
    uint8_t pad5d[0x80 - 0x5d];
    BGSPerk* pNextPerk;
};

struct PerkIter
{
    const BGSPerk* p;
    PerkIter(const BGSPerk* a) : p(a ? a->pNextPerk : 0) {}
};

class PipboyPerksData
{
public:
    static void GetPerkRankInfo(const BGSPerk* apPerk, const BGSPerk*& arLowestPerkInChain, unsigned int& aruiHighestEquippedRank, unsigned int& aruiRankCount);
};

// src: PC_PDB_2019 0x140c33390
void PipboyPerksData::GetPerkRankInfo(const BGSPerk* apPerk, const BGSPerk*& arLowestPerkInChain, unsigned int& aruiHighestEquippedRank, unsigned int& aruiRankCount)
{
    PerkIter it(apPerk);
    const BGSPerk* pPerk = it.p;
    while (pPerk)
    {
        if (pPerk->Data.cLevel <= apPerk->Data.cLevel)
        {
            arLowestPerkInChain = pPerk;
            aruiHighestEquippedRank = aruiRankCount;
            const BGSPerk* pStart = pPerk;
            do
            {
                ++aruiRankCount;
                if (pPlayer->Actor_GetPerkRank(pPerk))
                    aruiHighestEquippedRank = aruiRankCount;
                pPerk = pPerk->pNextPerk;
            } while (pPerk != pStart);
            return;
        }
        pPerk = pPerk->pNextPerk;
    }
    arLowestPerkInChain = apPerk;
    aruiHighestEquippedRank = pPlayer->Actor_GetPerkRank(apPerk);
    aruiRankCount = apPerk->Data.cNumRanks;
}
}   // namespace f4m_140c33390

// @f4 0x140c33440
// PipboyPerksData::PipboyPerksData   pipboyperksdata.cpp:52
namespace f4m_140c33450 {
void PipboyDataGroup_ctor(char*);
void BSTArrayBase_ctor(char*);
void BSTArrayHeapAllocator_ctor(char*);
extern char DAT_142d2bcf0[];
extern char DAT_142d2bd18[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* PipboyPerksData_ctor(char* arg0, void* arg1, char* arg2)
{
    PipboyDataGroup_ctor(arg0);
    *reinterpret_cast<char**>((arg0 + 0xA0)) = arg2;
    *reinterpret_cast<char**>(arg0) = DAT_142d2bcf0;
    *reinterpret_cast<char**>((arg0 + 0x98)) = DAT_142d2bd18;
    BSTArrayHeapAllocator_ctor((arg0 + 0xA8));
    BSTArrayBase_ctor((arg0 + 0xB8));
    BSTArrayHeapAllocator_ctor((arg0 + 0xC0));
    BSTArrayBase_ctor((arg0 + 0xD0));
    return arg0;
}
}   // namespace f4m_140c33450

// @f4 0x140c33610
// PipboyPerksData::DoClearData   pipboyperksdata.cpp:58
namespace f4m_140c33620 {
// src: modding community (BSTArray<T>: heap block, then the count; clearing frees the block)
struct PerksDataArray {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10

    void FreeAll()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }
};

void PipboyArray_Clear(void* value);  // releases the data's value tree

// src: RTTI (.?AVPipboyPerksData@@); fields from this function
struct PipboyPerksDataView {
    void* vtable;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* rootValue;           // A0
    PerksDataArray arrayA8;    // A8
    PerksDataArray arrayC0;    // C0
};

// src: RTTI (slot 2 of PipboyPerksData's vtable); the function's name is not known. Releases the data's value tree
// and frees its two arrays.
void PipboyPerksData_DoClearData(PipboyPerksDataView* data)
{
    PipboyArray_Clear(data->rootValue);
    data->arrayA8.FreeAll();
    data->arrayC0.FreeAll();
}
}   // namespace f4m_140c33620

// @f4 0x140c33680
// PipboyPerksData::DoClearSink   pipboyperksdata.cpp:68
namespace f4m_140c33690 {
// src: PC_PDB_2019 0x140c33690 (declaration types; members are read and written at byte offsets)

namespace PerkValueEvents {
    struct PerkValueChangedEvent;
}

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<Event>* sink);

    uint8_t unk00[0x58];
};

class PlayerCharacter140c33690 {
public:
    uint8_t unk000[0x1c8];
    BSTEventSource<PerkValueEvents::PerkValueChangedEvent> perkValueChangedSource;  // 1C8
};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

extern NiPointer<PlayerCharacter140c33690> pPlayer;  // the player

class PipboyDataGroup140c33690 {
public:
    virtual ~PipboyDataGroup140c33690();
    uint8_t unk008[0x98 - 0x8];
};

// src: RTTI
class PipboyPerksData : public PipboyDataGroup140c33690, public BSTEventSink<PerkValueEvents::PerkValueChangedEvent> {
public:
    virtual void DoClearSink();
};

void PipboyPerksData::DoClearSink()
{
    if (pPlayer) {
        pPlayer->perkValueChangedSource.UnregisterSink(this);
    }
}
}   // namespace f4m_140c33690

// @f4 0x140c336c0
// PipboyPerksData::ProcessEvent   pipboyperksdata.cpp:220
namespace f4m_140c336d0 {
extern unsigned char pPlayer[];
extern unsigned char hPlayer[];
int PipboyArray_GetSize(__int64);
void PipboyDataGroup_LockDataGroup(__int64);
void PipboyDataGroup_UnlockDataGroup(__int64);
void PipboyPerksData_UpdatePerkChainRank(__int64, __int64, int);
unsigned char Actor_GetPerkRank(__int64, __int64);

int PipboyPerksData_ProcessEvent(__int64 a0, __int64 a1)
{
    unsigned int v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1026;
    __int64 v1027;
    unsigned int v1028;
    __int64 v1029;
    unsigned int v1030;
    __int64 v1031;
    __int64 v1032;
    unsigned char v1037;
    unsigned int v1046;
    __int64 v1047;
    unsigned int v1052;
    __int64 v1063;
    __int64 v1064;
    __int64 v1065;
    unsigned int v1070;
    __int64 v1079;
    __int64 v1080;
    __int64 v1081;
    unsigned char v1086;
    
    __int64 v1097;
    __int64 v1098;
    __int64 v1099;
    unsigned int v1100;
    __int64 v1101;
    __int64 v1115;
    unsigned int v1132;
    v1009 = (unsigned int)((int)(*(int*)hPlayer));
    v1010 = (__int64)((__int64)(a1));
    v1011 = (__int64)((__int64)(a0));
    __int64 v1096;
    if ((int)*(int*)((char*)((__int64)(a1)) + 4) == (int)(v1009)) {
        v1012 = (__int64)((__int64)(a0) + (__int64)(-152));
        PipboyDataGroup_LockDataGroup((__int64)(v1012));
        v1026 = (__int64)(*(__int64*)((char*)(v1010) + 8));
        v1027 = (unsigned int)((unsigned int)0);
        v1028 = (unsigned int)((unsigned int)(v1027));
        auto t1 = v1026 != (__int64)0 ? *(__int64*)((char*)(v1026) + 128) : v1027;
        v1029 = (__int64)(t1);
        if (v1029 != (__int64)0) {
            v1030 = (unsigned int)(*(unsigned char*)((char*)(v1026) + 89));
            do {
                if ((signed char)*(unsigned char*)((char*)(v1029) + 89) <= (signed char)((unsigned char)(v1030))) goto L140c3378d;
                v1029 = (__int64)(*(__int64*)((char*)(v1029) + 128));
            } while (v1029 != (__int64)0);
        }
        v1031 = (__int64)((__int64)(*(__int64*)pPlayer));
        v1032 = (__int64)(v1026);
        v1037 = (unsigned char)Actor_GetPerkRank((__int64)(v1031), (__int64)(v1032));
        v1046 = (unsigned int)(v1037);
        L140c33758:;
        v1047 = (__int64)(*(__int64*)((char*)(v1011) + 8));
        v1052 = (int)PipboyArray_GetSize((__int64)(v1047));
        if (v1052 == (unsigned int)0) goto L140c337e9;
        do {
            v1063 = (__int64)(*(__int64*)((char*)(v1011) + 16));
            v1064 = (unsigned int)((unsigned int)(v1027));
            if ((__int64)*(__int64*)((char*)(v1063) + (v1064)*8) == v1026) goto L140c337cb;
            v1065 = (__int64)(*(__int64*)((char*)(v1011) + 8));
            v1027 = (unsigned int)((unsigned int)(v1027) + (unsigned int)1);
            v1070 = (int)PipboyArray_GetSize((__int64)(v1065));
        } while ((unsigned int)(v1027) < v1070);
        goto L140c337e9;
        L140c3378d:;
        v1026 = (__int64)(v1029);
        v1046 = (unsigned int)((unsigned int)(v1027));
        v1079 = (__int64)(v1029);
        do {
            v1080 = (__int64)((__int64)(*(__int64*)pPlayer));
            v1081 = (__int64)(v1029);
            v1028 = (unsigned int)(v1028 + (unsigned int)1);
            v1086 = (unsigned char)Actor_GetPerkRank((__int64)(v1080), (__int64)(v1081));
            v1029 = (__int64)(*(__int64*)((char*)(v1029) + 128));
            v1046 = (unsigned int)((v1086 != (unsigned char)0) ? v1028 : v1046);
        } while (v1029 != v1079);
        goto L140c33758;
        L140c337cb:;
        v1096 = (__int64)(*(__int64*)((char*)(v1011) + 8));
        v1097 = (unsigned int)((unsigned int)(v1027));
        v1098 = (__int64)(v1011 + (__int64)(-152));
        v1099 = (__int64)(*(__int64*)((char*)(v1096) + 24));
        v1100 = (unsigned int)(v1046);
        v1101 = (__int64)(*(__int64*)((char*)(v1099) + (v1097)*8));
        PipboyPerksData_UpdatePerkChainRank((__int64)(v1098), (__int64)(v1101), (int)((int)(v1100)));
        L140c337e9:;
        v1115 = (__int64)(v1011 + (__int64)(-152));
        PipboyDataGroup_UnlockDataGroup((__int64)(v1115));
    }
    v1132 = (unsigned int)((unsigned int)0);
    return (int)((int)(v1132));
}
}   // namespace f4m_140c336d0

// @f4 0x140c33810
// PipboyPerksData::UpdatePerkChainRank   pipboyperksdata.cpp:160
namespace f4m_140c33820 {
class BSFixedString
{
public:
    const char* data;
    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }
};

extern BSFixedString PipboyPerksData_PerkChainRankKeySC;

namespace BSCRC32
{
void GenerateCRC(unsigned int& arCRC, unsigned __int64 aData, unsigned int auiSeed);
}

class PipboyValue
{
public:
    virtual void vfn00();
    virtual void vfn08();
    virtual void vfn10();
    virtual void vfn18();
    virtual void vfn20();
    virtual void NotifyChanged();

    uint64_t unk08;
    uint64_t unk10;
    uint32_t uiValue;
    uint32_t unk1c;
};

struct PipboyMemberEntry
{
    BSFixedString key;
    PipboyValue* value;
    PipboyMemberEntry* next;
};

struct PipboyMemberMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint8_t unk08[8];
    PipboyMemberEntry* sentinel;
    uint8_t unk18[8];
    PipboyMemberEntry* entries;

    __forceinline PipboyMemberEntry* FindEntry(const BSFixedString& arKey) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(arKey.data), 0);
        if (entries)
        {
            PipboyMemberEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                PipboyMemberEntry* result = 0;
                do
                {
                    if (entry->key == arKey)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
                return result;
            }
        }
        return 0;
    }
};

class PipboyObject : public PipboyValue
{
public:
    PipboyMemberMap MemberMap;
};

class PipboyPerksData
{
private:
    void UpdatePerkChainRank(PipboyObject& arPerkChain, unsigned int auiNewRank);
};

// src: PC_PDB_2019 0x140c33820
void PipboyPerksData::UpdatePerkChainRank(PipboyObject& arPerkChain, unsigned int auiNewRank)
{
    PipboyValue* found = 0;
    PipboyMemberEntry* entry = arPerkChain.MemberMap.FindEntry(PipboyPerksData_PerkChainRankKeySC);
    if (entry)
    {
        found = entry->value;
    }

    if (found->uiValue != auiNewRank)
    {
        found->uiValue = auiNewRank;
        found->NotifyChanged();
    }
}
}   // namespace f4m_140c33820

// @f4 0x140c338c0
// PipboyPerksData::GetPerkChainName   pipboyperksdata.cpp:209
namespace f4m_140c338d0 {
class Inner_140c338d0
{
public:
    virtual void Pad0();
    virtual void Pad1();
    virtual void Pad2();
    virtual void Pad3();
    virtual void Pad4();
    virtual void Pad5();
    virtual void Pad6();
    virtual void Pad7();
    virtual char* GetFlag();
};

class Outer_140c338d0
{
public:
    virtual void Pad0();
    virtual void Pad1();
    virtual void Pad2();
    virtual void Pad3();
    virtual void Pad4();
    virtual void Pad5();
    virtual void Pad6();
    virtual void Pad7();
    virtual void Pad8();
    virtual void Pad9();
    virtual void Pad10();
    virtual void Pad11();
    virtual void Pad12();
    virtual void Pad13();
    virtual void Pad14();
    virtual void Pad15();
    virtual void Pad16();
    virtual void Pad17();
    virtual void Pad18();
    virtual void Pad19();
    virtual void Pad20();
    virtual void Pad21();
    virtual void Pad22();
    virtual void Pad23();
    virtual void Pad24();
    virtual void Pad25();
    virtual void Pad26();
    virtual void Pad27();
    virtual void Pad28();
    virtual void Pad29();
    virtual void Pad30();
    virtual void Pad31();
    virtual void Pad32();
    virtual void Pad33();
    virtual void Pad34();
    virtual void Pad35();
    virtual void Pad36();
    virtual void Pad37();
    virtual void Pad38();
    virtual void Pad39();
    virtual void Pad40();
    virtual void Pad41();
    virtual void Pad42();
    virtual void Pad43();
    virtual void Pad44();
    virtual void Pad45();
    virtual void Pad46();
    virtual void Pad47();
    virtual void Pad48();
    virtual void Pad49();
    virtual void Pad50();
    virtual void Pad51();
    virtual void Pad52();
    virtual void Pad53();
    virtual void Pad54();
    virtual void Pad55();
    virtual void Pad56();
    virtual void Pad57();
    virtual char* Fallback();
    char* PipboyPerksData_GetPerkChainName();

    char pad[0x18];
    Inner_140c338d0 inner;   // 0x20
};

char* Outer_140c338d0::PipboyPerksData_GetPerkChainName()
{
    char* flag = inner.GetFlag();
    if (flag && *flag)
        return flag;
    return Fallback();
}
}   // namespace f4m_140c338d0

// @f4 0x140c33d80
// <lambda_d3590da7d68529284ea75b0f44f2fbf2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c33d90 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_d3590da7_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140c33d90

// @f4 0x140c33e00
// <lambda_02b8c4f7b51b13d04f25352ea6065354>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c33e10 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_02b8c4f7_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c33e10

// @f4 0x140c33e90
// <lambda_7ba65c74de1e77798b9aca5220d28a70>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c33ea0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_7ba65c74_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c33ea0

// @f4 0x140c33eb0
// <lambda_7ba65c74de1e77798b9aca5220d28a70>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c33ec0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_7ba65c74(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c33ec0

// @f4 0x140c33f00
// <lambda_5a2a39a1a9f4e4f6bec054f61f3b22af>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c33f10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5a2a39a1_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c33f10

// @f4 0x140c33f50
// <lambda_5a2a39a1a9f4e4f6bec054f61f3b22af>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c33f60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5a2a39a1(ManagedObject* const& object)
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
}   // namespace f4m_140c33f60

// @f4 0x140c33fb0
// BSTBTreePolicy<BGSPerk const *,BGSPerk const *,BSTScrapSet<BGSPerk const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearEachImpl<BSTBTreePolicy<BGSPerk const *,BGSPerk const *,BSTScrapSet<BGSPerk con   bstbtree.h:359
namespace f4m_140c33fc0 {
extern void BSTBTreePolicy_ClearNode(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_140c33fc0

// @f4 0x140c34010
// BSTBTreePolicy<BGSPerk const *,BGSPerk const *,BSTScrapSet<BGSPerk const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearNode<BSTBTreePolicy<BGSPerk const *,BGSPerk const *,BSTScrapSet<BGSPerk const *   bstbtree.h:1145
namespace f4m_140c34020 {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void BSTBTreePolicy_ClearNode(TreeOwner* owner, TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                BSTBTreePolicy_ClearNode(owner, child, context, release);
                ++child;
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode(owner, child, context, release);
        }
        if (release) {
            BSTObjectArenaScrapAlloc_Deallocate(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *slot = 0;
}
}   // namespace f4m_140c34020

// @f4 0x140c340f0
// TESDataHandler::ForEachFormOfType<<lambda_81c2fc9af28dc6a57c63b5cd0f1ac136> >   tesdatahandler.h:413
namespace f4m_140c34100 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int lambda_81c2fc9a_op_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && lambda_81c2fc9a_op_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140c34100

// @f4 0x140c34160
// BSTBTreePolicy<BGSPerk const *,BGSPerk const *,BSTScrapSet<BGSPerk const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<BGSPerk const *,BGSPerk const *,BSTScrapSet<BGSPerk const   bstbtree.h:531
namespace f4m_140c34170 {
class BGSPerk;
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet {
  struct Entry {
    Key key;
    Entry() {}
    Entry(const Entry &other) : key(other.key) {}
  };
};
template <class Key, class Value, class Entry, class Allocator,
          unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<BGSPerk const *, BGSPerk const *,
                       BSTScrapSet<BGSPerk const *>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    BGSPerkScrapTree;

template <>
class BSTBTreePolicy<BGSPerk const *, BGSPerk const *,
                     BSTScrapSet<BGSPerk const *>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> {
  typedef BGSPerk const *Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
    void BSTBTreePolicy_ShiftRight(unsigned, unsigned);
    void BSTBTreePolicy_MoveToNode(unsigned, Node *, unsigned, unsigned);
  };
  struct EntryAccum {
    Entry entry;
    Node *right;
    void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *BSTBTreePolicy_NewNode();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PDB, BSTBTreePolicy::InsertEntry for the BGSPerk const * scrap set.
template <>
bool BGSPerkScrapTree::InsertEntry(
    Node *node, unsigned &split, EntryAccum &result, const Key &key,
    const Key &value, PreviousValueInvokedDetect<NoOpFunctor> &existing,
    bool unique) {
  const unsigned size = node->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    const unsigned mid = (lo + hi) >> 1;
    if (key <= node->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && node->keys[hi].key == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  EntryAccum incoming;
  incoming.right = 0;
  Node *child = node->children[hi];
  if (child) {
    bool ok = InsertEntry(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.entry.key = key;
    split = 1;
  }
  if (size < Capacity) {
    node->BSTBTreePolicy_ShiftRight(hi, size);
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  Node *right = BSTBTreePolicy_NewNode();
  if (hi < Half) {
    result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry(node, Half - 1);
    const unsigned moveCount = Half - 1 - hi;
    if (moveCount) {
      size_t bytes = moveCount * sizeof(Entry);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = moveCount * sizeof(Node *);
      memmove_s(node->children + 2 + hi, bytes, node->children + 1 + hi, bytes);
    }
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, Half * sizeof(Entry), node->keys + Half,
             Half * sizeof(Entry));
    memcpy_s(right->children + 1, Half * sizeof(Node *),
             node->children + Half + 1, Half * sizeof(Node *));
  } else {
    unsigned dest = 0;
    const unsigned shift = hi - Half;
    if (shift) {
      result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry(node, Half);
      const unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode(0, node, Half + 1, prefix);
      new (right->keys + prefix) Entry(incoming.entry);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.entry.key = incoming.entry.key;
      result.right = incoming.right;
    }
    if (dest < Half)
      right->BSTBTreePolicy_MoveToNode(dest, node, Half + dest, Half - dest);
  }
  node->size = Half;
  right->size = Half;
  right->children[0] = result.right;
  result.right = right;
  return true;
}
}   // namespace f4m_140c34170

// @f4 0x140c34440
// BSTBTreePolicy<BGSPerk const *,BGSPerk const *,BSTScrapSet<BGSPerk const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<BGSPerk const *,BGSPerk const *,BSTScrapSet<BGSPerk const   bstbtree.h:461
namespace f4m_140c34450 {
// Stand-ins (Q5 flagged until include/ has these).
struct Node140c34450 {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node140c34450* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls140c34450 {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node140c34450* f18;   // +0x18
};

struct A140c34450 {
    void* f0;
    void* f8;
};

struct S140c34450 {
    uint64_t f0;
    int f8;
};

extern bool BSTBTreePolicy_InsertEntry(Cls140c34450*, Node140c34450*, int*, A140c34450*, void*, void*, S140c34450*, bool);
extern void* BSTObjectArenaScrapAlloc_Allocate(Cls140c34450*, int);

bool BSTBTreePolicy_InsertEntry_2(Cls140c34450* self, Node140c34450** pp, void* p3, void* p4, uint64_t p5, bool p6)
{
    Node140c34450* cur = *pp;
    A140c34450 a;
    a.f8 = 0;
    int status = 0;
    S140c34450 s;
    s.f0 = p5;
    s.f8 = 1;
    bool ok = BSTBTreePolicy_InsertEntry(self, cur, &status, &a, p3, p4, &s, p6);
    if (status != 0) {
        Node140c34450* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node140c34450*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
            self->fc += 6;
        }
        n->f68 = 1;
        n->f30 = cur;
        n->f00 = a.f0;
        n->f38 = a.f8;
        *pp = n;
    }
    self->f8 += s.f8;
    return ok;
}
}   // namespace f4m_140c34450

// @f4 0x140c34520
// BSTBTreePolicy<BGSPerk const *,BGSPerk const *,BSTScrapSet<BGSPerk const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntryAtRoot<BSTBTreePolicy<BGSPerk const *,BGSPerk const *,BSTScrapSet<BGSPerk   bstbtree.h:507
namespace f4m_140c34530 {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_2(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_2(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_140c34530

// @f4 0x140c345c0
// BSTBTreePolicy<BGSPerk const *,BGSPerk const *,BSTScrapSet<BGSPerk const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::Search<BSTBTreePolicy<BGSPerk const *,BGSPerk const *,BSTScrapSet<BGSPerk const *>::   bstbtree.h:966
namespace f4m_140c345d0 {
// addr: 0x140063c60
// src: reasoned from disassembly
class TESObjectREFR;

struct NoOpSearchFunctor_140063c60
{
};

// Node of the b-tree: up to 6 keys and 7 child pointers, the key count at the end.
struct BTreeSearchNode_140063c60
{
    TESObjectREFR * m_keys[6];
    BTreeSearchNode_140063c60 * m_children[7];
    unsigned int m_uiCount;
};

// Descends the tree from apNode following the key arKey refers to, binary
// searching each level; true if a key compares equal, false at a null child.
bool BSTBTreePolicy_Search(BTreeSearchNode_140063c60 const * apNode, TESObjectREFR * const & arKey, NoOpSearchFunctor_140063c60 & arFunctor)
{
    BTreeSearchNode_140063c60 const * pNode = apNode;
    bool bResult = false;
    for (;;)
    {
        unsigned int uiCount = pNode->m_uiCount;
        unsigned int uiLow = 0;
        unsigned int uiHigh = uiCount;
        if (uiCount)
        {
            TESObjectREFR * pKey = arKey;
            while (uiLow < uiHigh)
            {
                unsigned int uiMid = (uiLow + uiHigh) >> 1;
                if (pKey <= pNode->m_keys[uiMid])
                    uiHigh = uiMid;
                else
                    uiLow = uiMid + 1;
            }
            if (uiHigh < uiCount && pNode->m_keys[uiHigh] == pKey)
            {
                bResult = true;
                break;
            }
        }
        pNode = pNode->m_children[uiHigh];
        if (!pNode)
            break;
    }
    return bResult;
}
}   // namespace f4m_140c345d0

// @f4 0x140c34640
// BSTBTreePolicy<BGSPerk const *,BGSPerk const *,BSTScrapSet<BGSPerk const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtImpl<BSTBTreePolicy<BGSPerk const *,BGSPerk const *,BSTScrapSet<BGSPerk const *   bstbtree.h:251
namespace f4m_140c34650 {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl(Arg* a, Arg* b, Arg* c, Arg* d)
{
    BSTBTreePolicy_InsertEntryAtRoot(a, b, c, d, false);
}
}   // namespace f4m_140c34650

// @f4 0x140c34660
// BSTBTree<BGSPerk const *,BGSPerk const *,BSTScrapSet<BGSPerk const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTree<BGSPerk const *,BGSPerk const *,BSTScrapSet<BGSPerk const *>::Entry,BSTObjectAren   bstbtree.h:1212
namespace f4m_140c34670 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_140c34670

// @f4 0x140c346b0
// BSTBTreePolicy<BGSPerk const *,BGSPerk const *,BSTScrapSet<BGSPerk const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTreePolicy<BGSPerk const *,BGSPerk const *,BSTScrapSet<BGSPerk const *>::Entry,B   bstbtree.h:212
namespace f4m_140c346c0 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_140c346c0

// @f4 0x140c34700
// BSTHashMapBase<BSTHashMapTraits<BGSPerk const *,BGSPerk const *,BSTBTreePolicy<BGSPerk const *,BGSPerk const *,BSTScrapSet<BGSPerk const *>::Entry,BSTObjectArenaScrapAlloc,128,0> > >::BSTHashMapBase<B   bsthashmap.h:151
namespace f4m_140c34710 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_140c34710

// @f4 0x140c34750
// BSTScrapSet<BGSPerk const *>::BSTScrapSet<BGSPerk const *>   bstscrapset.h:48
namespace f4m_140c34760 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_140c34760

// @f4 0x140c347f0
// BSTBTreePolicy<BGSPerk const *,BGSPerk const *,BSTScrapSet<BGSPerk const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::~BSTBTreePolicy<BGSPerk const *,BGSPerk const *,BSTScrapSet<BGSPerk const *>::Entry,   bstbtree.h:237
namespace f4m_140c34800 {
struct Node_140c34800 {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node_140c34800* next;
    };
    uint32_t count;
};

struct Tree_140c34800;
extern "C" void BSTBTreePolicy_ClearNode(Tree_140c34800* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree_140c34800* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Tree_140c34800* self);

struct Tree_140c34800 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_140c34800* root;
    Node_140c34800* freeList;

    void BSTBTreePolicy_dtor();
};

void Tree_140c34800::BSTBTreePolicy_dtor() {
    Node_140c34800* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node_140c34800* cur = freeList; cur != nullptr; ) {
        Node_140c34800* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_140c34800

// @f4 0x140c34970
// BSTScrapSet<BGSPerk const *>::Entry::`scalar deleting destructor'
namespace f4m_140c34980 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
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
}   // namespace f4m_140c34980

// @f4 0x140c349c0
// PipboyPerksData::`scalar deleting destructor'
namespace f4m_140c349d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class PipboyPerksData;

void PipboyPerksData_dtor(PipboyPerksData* object);  // PipboyPerksData's destructor

// src: RTTI (slot 0 of PipboyPerksData's vtable, .?AVPipboyPerksData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyPerksData* object, unsigned int flags)
{
    PipboyPerksData_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c349d0

// @f4 0x140c34a20
// BSTArray<BGSPerk const *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140c34a30 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140c34a30

// @f4 0x140c34a90
// BSTArray<BGSPerk const *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140c34aa0 {
struct BGSPerk;  // BGSPerk

// BSTArray<BGSPerk*, BSTArrayHeapAllocator>
struct BGSPerkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSPerkPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSPerk*));
}
}   // namespace f4m_140c34aa0

// @f4 0x140c34ad0
// BSTBTreePolicy<BGSPerk const *,BGSPerk const *,BSTScrapSet<BGSPerk const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::EntryAccum::AdoptNodeEntry   bstbtree.h:151
namespace f4m_140c34ae0 {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SourceTable
{
    uint64_t unknown000[6];
    uint64_t unknown030[2];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(Output* output, SourceTable* table, uint32_t index)
{
    memcpy_s(output, 8, &table->unknown000[index], 8);
    output->unknown008 = table->unknown030[index + 1];
}
}   // namespace f4m_140c34ae0

// @f4 0x140c34b20
// BSTBTreePolicy<BGSPerk const *,BGSPerk const *,BSTScrapSet<BGSPerk const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearImpl   bstbtree.h:401
namespace f4m_140c34b30 {
struct TreeNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    TreeNode* next;
};

// A visitor that does nothing with the nodes it is shown.
struct IgnoreNodes {
    IgnoreNodes() {}
};

struct Tree {
    void BSTBTreePolicy_ClearNode(TreeNode** root, const IgnoreNodes& visitor, bool releaseNodes);
    void BSTObjectArenaScrapAlloc_Deallocate(TreeNode* node);
    void BSTBTreePolicy_ClearImpl(bool releaseNodes);

    uint64_t unk00;
    uint32_t count;
    TreeNode* root;
    TreeNode* spareNodes;
};

// Empties the tree. When asked to release the nodes, the chain of spare nodes is released as well.
void Tree::BSTBTreePolicy_ClearImpl(bool releaseNodes)
{
    BSTBTreePolicy_ClearNode(&root, IgnoreNodes(), releaseNodes);
    if (releaseNodes) {
        TreeNode* node = spareNodes;
        while (node) {
            TreeNode* current = node;
            node = node->next;
            BSTObjectArenaScrapAlloc_Deallocate(current);
        }
    }
    count = 0;
}
}   // namespace f4m_140c34b30

// @f4 0x140c34b80
// BSTBTreePolicy<BGSPerk const *,BGSPerk const *,BSTScrapSet<BGSPerk const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::DeleteNode   bstbtree.h:1122
namespace f4m_140c34b90 {
void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace f4m_140c34b90

// @f4 0x140c34bd0
// BSTBTreePolicy<BGSPerk const *,BGSPerk const *,BSTScrapSet<BGSPerk const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::MoveToNode   bstbtree.h:952
namespace f4m_140c34be0 {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void BSTBTreePolicy_MoveToNode(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}
}   // namespace f4m_140c34be0

// @f4 0x140c34c50
// BSTBTreePolicy<BGSPerk const *,BGSPerk const *,BSTScrapSet<BGSPerk const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::NewNode   bstbtree.h:1100
namespace f4m_140c34c60 {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace f4m_140c34c60

// @f4 0x140c34cb0
// BSTBTreePolicy<BGSPerk const *,BGSPerk const *,BSTScrapSet<BGSPerk const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::QContainsKeyImpl   bstbtree.h:347
namespace f4m_140c34cc0 {
struct BTreeNode
{
    uint64_t keys[6];
    BTreeNode* children[7];
    uint32_t count;
};

struct BTreeSet
{
    uint64_t unk00;
    uint64_t unk08;
    BTreeNode* root;
};
bool BSTBTreePolicy_QContainsKeyImpl(BTreeSet* set, const uint64_t& key)
{
    if (set->root)
    {
        bool found = false;
        BTreeNode* node = set->root;
        do
        {
            uint32_t count = node->count;
            uint32_t lo = 0;
            uint32_t hi = count;
            while (lo < hi)
            {
                uint32_t mid = (lo + hi) >> 1;
                if (key <= node->keys[mid])
                    hi = mid;
                else
                    lo = mid + 1;
            }
            if (hi < count && node->keys[hi] == key)
            {
                found = true;
                break;
            }
            node = node->children[hi];
        } while (node);
        return found;
    }
    return false;
}
}   // namespace f4m_140c34cc0

// @f4 0x140c34da0
// BSTBTreePolicy<BGSPerk const *,BGSPerk const *,BSTScrapSet<BGSPerk const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtImpl   bstbtree.h:259
namespace f4m_140c34db0 {
struct BTreeNode {
    uint64_t keys[6];
    BTreeNode* children[7];
    uint32_t count;
};

struct BTree {
    void* field_0;
    uint32_t size;
    uint32_t nodeCount;
    BTreeNode* root;
    BTreeNode* freeList;
};

struct BTreeSplit {
    uint64_t key;
    BTreeNode* right;
};

struct BTreeInsertState {
    bool* owner;
    uint32_t added;
};

BTreeNode* BSTObjectArenaScrapAlloc_Allocate(BTree* tree, uint32_t size);
bool BSTBTreePolicy_InsertEntry(BTree* tree, BTreeNode* node, int* split, BTreeSplit* result, const uint64_t* key, void* value,
                   BTreeInsertState* state, bool replace);

bool BSTBTreePolicy_SetAtImpl_2(BTree* tree, const uint64_t* key, void* value)
{
    if (!tree->root) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 0;
        tree->root = node;
        node->children[0] = 0;
    }
    BTreeNode* root = tree->root;
    bool seen;
    BTreeSplit result;
    result.right = 0;
    int split = 0;
    BTreeInsertState state = { &seen, 1 };
    bool added = BSTBTreePolicy_InsertEntry(tree, root, &split, &result, key, value, &state, false);
    if (split) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 1;
        node->children[0] = root;
        node->keys[0] = result.key;
        node->children[1] = result.right;
        tree->root = node;
    }
    tree->size += state.added;
    return added;
}
}   // namespace f4m_140c34db0

// @f4 0x140c34f10
// BSTBTreePolicy<BGSPerk const *,BGSPerk const *,BSTScrapSet<BGSPerk const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ShiftRight   bstbtree.h:883
namespace f4m_140c34f20 {
// Shifts the slots above index up by one in both 64-bit arrays.
void BSTBTreePolicy_ShiftRight(uint64_t* items, uint32_t index, uint32_t last)
{
    uint32_t count = last - index;
    if (count == 0)
        return;

    memmove_s(items + index + 1, count * sizeof(uint64_t), items + index, count * sizeof(uint64_t));
    memmove_s(items + index + 8, count * sizeof(uint64_t), items + index + 7, count * sizeof(uint64_t));
}
}   // namespace f4m_140c34f20

// @f4 0x142a91d30
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a91d40 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a91d40

// @f4 0x142a91d60
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a91d70 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a91d70

// @f4 0x142a91d70
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a91d80 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a91d80()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a91d80

// @f4 0x142a91dc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a91dd0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a91dd0

// @f4 0x142a91dd0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a91de0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a91de0

// @f4 0x142a91de0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a91df0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a91df0

// @f4 0x142a91df0
// `dynamic initializer for 'PipboyPerksData::PerkChainClipKeySC''   pipboyperksdata.cpp:40
namespace f4m_142a91e00 {
class BSFixedString;

extern BSFixedString PipboyPerksData_PerkChainClipKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_PerkChainClipKeySC();

// src: The initializer's string literal supplies the name.
void InitializeClipFixedString()
{
    BSFixedString_ctor(&PipboyPerksData_PerkChainClipKeySC, "Clip");
    atexit_f(destroy_PerkChainClipKeySC);
}
}   // namespace f4m_142a91e00

// @f4 0x142a91e20
// `dynamic initializer for 'PipboyPerksData::PerkChainListVisibilityKeySC''   pipboyperksdata.cpp:43
namespace f4m_142a91e30 {
class BSFixedString;

extern BSFixedString PipboyPerksData_PerkChainListVisibilityKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_PerkChainListVisibilityKeySC();

// src: The initializer's string literal supplies the name.
void InitializeListVisibleFixedString()
{
    BSFixedString_ctor(&PipboyPerksData_PerkChainListVisibilityKeySC, "ListVisible");
    atexit_f(destroy_PerkChainListVisibilityKeySC);
}
}   // namespace f4m_142a91e30

// @f4 0x142a91e50
// `dynamic initializer for 'PipboyPerksData::PerkChainMaxRankKeySC''   pipboyperksdata.cpp:39
namespace f4m_142a91e60 {
class BSFixedString;

extern BSFixedString PipboyPerksData_PerkChainMaxRankKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_PerkChainMaxRankKeySC();

// src: The initializer's string literal supplies the name.
void InitializeMaxRankFixedString()
{
    BSFixedString_ctor(&PipboyPerksData_PerkChainMaxRankKeySC, "MaxRank");
    atexit_f(destroy_PerkChainMaxRankKeySC);
}
}   // namespace f4m_142a91e60

// @f4 0x142a91e80
// `dynamic initializer for 'PipboyPerksData::PerkChainNameKeySC''   pipboyperksdata.cpp:37
namespace f4m_142a91e90 {
class BSFixedString;

extern BSFixedString PipboyPerksData_PerkChainNameKeySC;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_PerkChainNameKeySC();
extern int atexit_f(void (*cleanup)());

void init_PerkChainNameKeySC()
{
    BSFixedString_ctor(&PipboyPerksData_PerkChainNameKeySC, "Name");
    atexit_f(destroy_PerkChainNameKeySC);
}
}   // namespace f4m_142a91e90

// @f4 0x142a91eb0
// `dynamic initializer for 'PipboyPerksData::PerkChainPerksKeySC''   pipboyperksdata.cpp:42
namespace f4m_142a91ec0 {
class BSFixedString;

extern BSFixedString PipboyPerksData_PerkChainPerksKeySC;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_PerkChainPerksKeySC();
extern int atexit_f(void (*cleanup)());

void init_PerkChainPerksKeySC()
{
    BSFixedString_ctor(&PipboyPerksData_PerkChainPerksKeySC, "Perks");
    atexit_f(destroy_PerkChainPerksKeySC);
}
}   // namespace f4m_142a91ec0

// @f4 0x142a91ee0
// `dynamic initializer for 'PipboyPerksData::PerkChainRankKeySC''   pipboyperksdata.cpp:38
namespace f4m_142a91ef0 {
class BSFixedString;

extern BSFixedString PipboyPerksData_PerkChainRankKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_PerkChainRankKeySC();

// src: The initializer's string literal supplies the name.
void InitializeRankFixedString()
{
    BSFixedString_ctor(&PipboyPerksData_PerkChainRankKeySC, "Rank");
    atexit_f(destroy_PerkChainRankKeySC);
}
}   // namespace f4m_142a91ef0

// @f4 0x142a91f10
// `dynamic initializer for 'PipboyPerksData::PerkChainSWFFileKeySC''   pipboyperksdata.cpp:41
namespace f4m_142a91f20 {
class BSFixedString;

extern BSFixedString PipboyPerksData_PerkChainSWFFileKeySC;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_PerkChainSWFFileKeySC();
extern int atexit_f(void (*cleanup)());

void init_PerkChainSWFFileKeySC()
{
    BSFixedString_ctor(&PipboyPerksData_PerkChainSWFFileKeySC, "SWFFile");
    atexit_f(destroy_PerkChainSWFFileKeySC);
}
}   // namespace f4m_142a91f20

// @f4 0x142a91f40
// `dynamic initializer for 'PipboyPerksData::PerkDescriptionKeySC''   pipboyperksdata.cpp:44
namespace f4m_142a91f50 {
class BSFixedString;

extern BSFixedString PipboyPerksData_PerkDescriptionKeySC;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_PerkDescriptionKeySC();
extern int atexit_f(void (*cleanup)());

void init_PerkDescriptionKeySC()
{
    BSFixedString_ctor(&PipboyPerksData_PerkDescriptionKeySC, "Description");
    atexit_f(destroy_PerkDescriptionKeySC);
}
}   // namespace f4m_142a91f50

// @f4 0x142a91f70
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a91f80 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a91f80

// @f4 0x142a91f90
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a91fa0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a91fa0

// @f4 0x142a91fb0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a91fc0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a91fc0

// @f4 0x142a91fc0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a91fd0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a91fd0

// @f4 0x142a91fe0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a91ff0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a91ff0

// @f4 0x142a92000
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a92010 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a92010

// @f4 0x142a92020
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a92030 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a92030

// @f4 0x142a92040
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a92050 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a698a4;
extern float DAT_145a698a8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a698a4 = fBS2HkScaleSC_f;
	DAT_145a698a8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a92050

// @f4 0x142a92070
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a92080 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a69894;
extern float DAT_145a69898;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a69894 = fHk2BSScaleSC;
	DAT_145a69898 = fHk2BSScaleSC;
}
}   // namespace f4m_142a92080

// @f4 0x142bd3b10
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd3b20 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bd3b20

// @f4 0x142bd3b70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd3b80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd3b80

// @f4 0x142bd3b80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd3b90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd3b90

// @f4 0x142bd3b90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd3ba0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd3ba0

// @f4 0x142bd3ba0
// `dynamic atexit destructor for 'PipboyPerksData::PerkChainClipKeySC''
namespace f4m_142bd3bb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPerksData_PerkChainClipKeySC;
void BSFixedString_dtor(void *object);

void destroy_PerkChainClipKeySC() { BSFixedString_dtor(&PipboyPerksData_PerkChainClipKeySC); }
}   // namespace f4m_142bd3bb0

// @f4 0x142bd3bb0
// `dynamic atexit destructor for 'PipboyPerksData::PerkChainListVisibilityKeySC''
namespace f4m_142bd3bc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPerksData_PerkChainListVisibilityKeySC;
void BSFixedString_dtor(void *object);

void destroy_PerkChainListVisibilityKeySC() { BSFixedString_dtor(&PipboyPerksData_PerkChainListVisibilityKeySC); }
}   // namespace f4m_142bd3bc0

// @f4 0x142bd3bc0
// `dynamic atexit destructor for 'PipboyPerksData::PerkChainMaxRankKeySC''
namespace f4m_142bd3bd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPerksData_PerkChainMaxRankKeySC;
void BSFixedString_dtor(void *object);

void destroy_PerkChainMaxRankKeySC() { BSFixedString_dtor(&PipboyPerksData_PerkChainMaxRankKeySC); }
}   // namespace f4m_142bd3bd0

// @f4 0x142bd3bd0
// `dynamic atexit destructor for 'PipboyPerksData::PerkChainNameKeySC''
namespace f4m_142bd3be0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPerksData_PerkChainNameKeySC;
void BSFixedString_dtor(void *object);

void destroy_PerkChainNameKeySC() { BSFixedString_dtor(&PipboyPerksData_PerkChainNameKeySC); }
}   // namespace f4m_142bd3be0

// @f4 0x142bd3be0
// `dynamic atexit destructor for 'PipboyPerksData::PerkChainPerksKeySC''
namespace f4m_142bd3bf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPerksData_PerkChainPerksKeySC;
void BSFixedString_dtor(void *object);

void destroy_PerkChainPerksKeySC() { BSFixedString_dtor(&PipboyPerksData_PerkChainPerksKeySC); }
}   // namespace f4m_142bd3bf0

// @f4 0x142bd3bf0
// `dynamic atexit destructor for 'PipboyPerksData::PerkChainRankKeySC''
namespace f4m_142bd3c00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPerksData_PerkChainRankKeySC;
void BSFixedString_dtor(void *object);

void destroy_PerkChainRankKeySC() { BSFixedString_dtor(&PipboyPerksData_PerkChainRankKeySC); }
}   // namespace f4m_142bd3c00

// @f4 0x142bd3c00
// `dynamic atexit destructor for 'PipboyPerksData::PerkChainSWFFileKeySC''
namespace f4m_142bd3c10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPerksData_PerkChainSWFFileKeySC;
void BSFixedString_dtor(void *object);

void destroy_PerkChainSWFFileKeySC() { BSFixedString_dtor(&PipboyPerksData_PerkChainSWFFileKeySC); }
}   // namespace f4m_142bd3c10

// @f4 0x142bd3c10
// `dynamic atexit destructor for 'PipboyPerksData::PerkDescriptionKeySC''
namespace f4m_142bd3c20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPerksData_PerkDescriptionKeySC;
void BSFixedString_dtor(void *object);

void destroy_PerkDescriptionKeySC() { BSFixedString_dtor(&PipboyPerksData_PerkDescriptionKeySC); }
}   // namespace f4m_142bd3c20
