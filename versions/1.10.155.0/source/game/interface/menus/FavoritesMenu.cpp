#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <intrin.h>
#include "TESForm.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "BSTEventSource.h"
#include <new>
#include "BSFixedString.h"
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x14126f210
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14126f220 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14126f220

// @f4 0x14126f260
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14126f270 {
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
}   // namespace f4m_14126f270

// @f4 0x14126f2b0
// FavoritesManager::FavoritesManager   favoritesmenu.cpp:61
namespace f4m_14126f2c0 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);
void BSTArrayBase_ctor(BSTArrayBase* apBase);
bool BSTArrayBase_InitialReserve(BSTArrayBase* apBase, const BSTArrayBase::IAllocatorFunctor& arFunctor, uint32_t auiCount, uint32_t auiItemSize);

struct BSTArrayHeapAllocatorPart : BSTArrayHeapAllocator {
    BSTArrayHeapAllocatorPart() { BSTArrayHeapAllocator_ctor(this); }
};

struct BSTArrayBasePart : BSTArrayBase {
    BSTArrayBasePart() { BSTArrayBase_ctor(this); }
};

template <class T>
struct BSTArray : BSTArrayHeapAllocatorPart, BSTArrayBasePart {
};

template <uint32_t BufferSize>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiAllocSize;
    union {
        void* pHeap;
        char cBuffer[BufferSize];
    } Data;
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

    BSTSmallArray(uint32_t auiCount)
    {
        this->uiAllocSize = 0x80000000;
        BSTArrayBase_ctor(this);
        size = 0;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        if (BSTArrayBase_InitialReserve(this, functor, auiCount, sizeof(T)))
            size = auiCount;
    }

    T* data() { return (this->uiAllocSize & 0x80000000) ? (T*)this->Data.cBuffer : (T*)this->Data.pHeap; }
    T* begin() { return !size ? 0 : data(); }
    T* end() { return size ? data() + size : 0; }
};

struct EventSourceLock : BSSpinLock {
    EventSourceLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

template <class Event>
class BSTEventSink {
public:
    virtual int ProcessEvent(const Event& arEvent, void* apSource);
};

template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* apSink);

    __forceinline BSTEventSource() : bNotifying(false) {}

    EventSourceLock Lock;                    // 00
    BSTArray<BSTEventSink<Event>*> Sinks;    // 08
    BSTArray<BSTEventSink<Event>*> PendingRegisters;     // 20
    BSTArray<BSTEventSink<Event>*> PendingUnregisters;   // 38
    bool bNotifying;                         // 50
};

class BSInputEventReceiver {
public:
    BSInputEventReceiver() : uiCurrInputTimeCount(0xffffffff) {}
    virtual void PerformInputProcessing(const void* apQueueHead);

    uint32_t uiCurrInputTimeCount;
};

class BSInputEventUser {
public:
    BSInputEventUser() : bInputEventHandlingEnabled(true) {}
    virtual bool ShouldHandleEvent(const void* apEvent);

    bool bInputEventHandlingEnabled;
};

class BSInputEventSingleUser : public BSInputEventReceiver, public BSInputEventUser {
public:
    virtual void PerformInputProcessing(const void* apQueueHead);
};

class FavoritesManager;
extern FavoritesManager* DAT_145a5fc90;

struct BSTSingletonSDMOpStaticBuffer;

template <class T, class Op>
class BSTSingletonSDM {
public:
    BSTSingletonSDM() { DAT_145a5fc90 = static_cast<T*>(this); }

    uint32_t uiPad;
};

extern char DAT_143806390;
extern char DAT_143806394;

struct ScatterTableHeader {
    ScatterTableHeader(const void* apEmptyChain)
    {
        uiCapacity = 0;
        uiSize = 0;
        uiFree = 0;
        pEntries = 0;
        pSentinel = apEmptyChain;
    }

    uint32_t uiPad00[3];
    uint32_t uiCapacity;
    uint32_t uiSize;
    uint32_t uiFree;
    const void* pSentinel;
    uint64_t uiPad20;
    uint64_t pEntries;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

class QueuedFile;
class TESBoundObject;
class QuickContainerStateEvent;

template <class T>
class BSTValueEventSink {
public:
    BSTValueEventSink();

    char cData[0xd8];
};

namespace BGSInventoryListEvent { struct Event; }
namespace InventoryInterface { struct FavoriteChangedEvent; }
namespace FavoriteMgr_Events { struct ComponentFavoriteEvent; }

class BGSInventoryInterface {
public:
    char pad00[0x60];
    BSTEventSource<InventoryInterface::FavoriteChangedEvent> FavoriteChangedSource;   // 60
};

extern BGSInventoryInterface* DAT_1458d4980;

class FavoritesManager : public BSTSingletonSDM<FavoritesManager, BSTSingletonSDMOpStaticBuffer>,
                         public BSInputEventSingleUser,
                         public BSTEventSink<BGSInventoryListEvent::Event>,
                         public BSTEventSink<InventoryInterface::FavoriteChangedEvent>,
                         public BSTEventSource<FavoriteMgr_Events::ComponentFavoriteEvent> {
public:
    FavoritesManager();

    virtual int ProcessEvent(const BGSInventoryListEvent::Event& arEvent, void* apSource);
    virtual int ProcessEvent(const InventoryInterface::FavoriteChangedEvent& arEvent, void* apSource);

    TESBoundObject* StoredFavTypes[12];                     // 090
    NiPointer<QueuedFile> spBufferedFavGeometryA[12];       // 0f0
    ScatterTableHeader FavoriteModsA;                       // 150
    ScatterTableHeader FavoritedComponents;                 // 180
    BSTSmallArray<int, 12> WeaponLoadedAmmo;                // 1b0
    BSTValueEventSink<QuickContainerStateEvent> QuickContainerMode;   // 1f0
    bool AllowStimpakUse;                                   // 2c8
};

// src: PC_PDB_2019 0x14126f2c0
FavoritesManager::FavoritesManager()
    : FavoriteModsA(&DAT_143806390), FavoritedComponents(&DAT_143806394), WeaponLoadedAmmo(12), AllowStimpakUse(true)
{
    memset(StoredFavTypes, 0, sizeof(StoredFavTypes));
    memset(spBufferedFavGeometryA, 0, sizeof(spBufferedFavGeometryA));
    DAT_1458d4980->FavoriteChangedSource.RegisterSink(this);

    for (int& ammo : WeaponLoadedAmmo)
        ammo = -1;

}
}   // namespace f4m_14126f2c0

// @f4 0x14126f500
// FavoritesManager::~FavoritesManager   favoritesmenu.cpp:70
namespace f4m_14126f510 {
extern char DAT_142d874e8;
extern char DAT_142d874f8;
extern char DAT_142d87548;
extern char DAT_142d87560;
extern char DAT_142d2a1e8;
extern char DAT_142c87ab0;
extern char DAT_142c5fba8;
extern void* DAT_145a5fc90;

struct EventSource_14126f510 {
    uint64_t unk00;             
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    uint64_t unk20;             
    uint64_t unk28;             
    uint64_t unk30;             
    uint64_t unk38;             
    uint64_t unk40;             
    uint64_t unk48;             
    uint64_t unk50;             
    uint64_t unk58;             
    void* sink;                 
};

extern EventSource_14126f510* DAT_1458d4980;
extern void* pPlayer;

struct RefObject_14126f510 {
    virtual void Release(int flags) = 0; 
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint64_t unk28;                      
    long refCount;                       
};

struct Buffer_14126f510 {
    uint32_t flags;                      
    void* storage;                       
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint64_t unk28;                      
    uint64_t unk30;                      
    uint32_t count;                      
};

struct Manager_14126f510 {
    void* typeInfo;                          
    void* unk08;                             
    void* inputVtable;                       
    void* unk18;                             
    void* inventoryVtable;                   
    void* favoriteVtable;                    
    void* unk30;                             
    uint64_t unk38;                          
    uint64_t unk40;                          
    uint64_t unk48;                          
    uint64_t unk50;                          
    uint64_t unk58;                          
    uint64_t unk60;                          
    uint64_t unk68;                          
    uint64_t unk70;                          
    uint64_t unk78;                          
    uint64_t unk80;                          
    uint64_t unk88;                          
    uint64_t unk90;                          
    uint64_t unk98;                          
    uint64_t unka0;                          
    uint64_t unka8;                          
    uint64_t unkb0;                          
    uint64_t unkb8;                          
    uint64_t unkc0;                          
    uint64_t unkc8;                          
    uint64_t unkd0;                          
    uint64_t unkd8;                          
    uint64_t unke0;                          
    uint64_t unke8;                          
    RefObject_14126f510* handlers[12];       
    uint64_t unk150;                         
    uint64_t unk158;                         
    uint64_t unk160;                         
    uint64_t unk168;                         
    uint64_t unk170;                         
    uint64_t unk178;                         
    uint64_t unk180;                         
    uint64_t unk188;                         
    uint64_t unk190;                         
    uint64_t unk198;                         
    uint64_t unk1a0;                         
    uint64_t unk1a8;                         
    Buffer_14126f510 buffer;                 
    uint64_t unk1f0;                         
};

void BSTEventSource_UnregisterSink(void* source, void* sink);
void TESObjectREFR_UnregisterInventoryEventSink(void* source, void* sink);
void BSTValueEventSink_dtor(void* object);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* buffer);
void BSTArrayBase_dtor(void* object);
void BSTScatterTableBase_dtor(void* object);
void BSTScatterTableBase_dtor_2(void* object);
void BSTEventSource_dtor(void* object);

// FavoritesManager_dtor: FavoritesManager::~FavoritesManager  // src: PC_PDB_2019 0x14126f510
void FavoritesManager_dtor(Manager_14126f510* manager)
{
    manager->typeInfo = &DAT_142d874e8;
    manager->inputVtable = &DAT_142d874f8;
    manager->inventoryVtable = &DAT_142d87548;
    manager->favoriteVtable = &DAT_142d87560;

    EventSource_14126f510* source = DAT_1458d4980;
    if (source)
        BSTEventSource_UnregisterSink(&source->sink, &manager->favoriteVtable);

    void* context = pPlayer;
    if (context)
        TESObjectREFR_UnregisterInventoryEventSink(context, &manager->inventoryVtable);

    BSTValueEventSink_dtor(&manager->unk1f0);

    Buffer_14126f510* buffer = &manager->buffer;
    void* data = (buffer->flags & 0x80000000u) ? static_cast<void*>(&buffer->storage) : buffer->storage;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(buffer);
        buffer->count = 0;
    }
    BSTArrayBase_dtor(&buffer->count);

    BSTScatterTableBase_dtor(&manager->unk188);
    BSTScatterTableBase_dtor_2(&manager->unk158);

    RefObject_14126f510** entry = manager->handlers + 12;
    for (int index = 11; index >= 0; --index) {
        RefObject_14126f510* ref = *--entry;
        if (ref) {
            long remaining = _InterlockedDecrement(&ref->refCount);
            if (remaining == 0)
                ref->Release(1);
        }
    }

    BSTEventSource_dtor(&manager->unk38);

    manager->favoriteVtable = &DAT_142d2a1e8;
    manager->inventoryVtable = &DAT_142c87ab0;
    manager->inputVtable = &DAT_142c5fba8;
    DAT_145a5fc90 = 0;
}
}   // namespace f4m_14126f510

// @f4 0x14126f650
// FavoritesManager::RegisterPlayer   favoritesmenu.cpp:78
namespace f4m_14126f660 {
struct FUN_14126f660_Manager;
struct FUN_14126f660_Part
{
    uint8_t data[8];
};
extern FUN_14126f660_Manager* pPlayer;
void TESObjectREFR_RegisterInventoryEventSink(FUN_14126f660_Manager* manager, FUN_14126f660_Part* part);

struct FUN_14126f660_Object
{
    uint8_t            unk00[0x20];
    FUN_14126f660_Part part; // 0x20
};

// Reasoned: hands the object's part (0x20), or none, to the manager.
void FavoritesManager_RegisterPlayer(FUN_14126f660_Object* object)
{
    TESObjectREFR_RegisterInventoryEventSink(pPlayer, object ? &object->part : NULL);
}
}   // namespace f4m_14126f660

// @f4 0x14126f680
// FavoritesManager::UnregisterPlayer   favoritesmenu.cpp:84
namespace f4m_14126f690 {
// src: PC_PDB_2019 0x14126f690 (declaration types; members are read and written at byte offsets)

namespace BGSInventoryListEvent {
    struct Event;
}

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class TESObjectREFR {
public:
    void UnregisterInventoryEventSink(BSTEventSink<BGSInventoryListEvent::Event>* sink);
};

class PlayerCharacter : public TESObjectREFR {
};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

extern NiPointer<PlayerCharacter> pPlayer;  // the player

class FavoritesManagerBase14126f690 {
public:
    virtual ~FavoritesManagerBase14126f690();
    uint8_t unk08[0x18];
};

class FavoritesManager : public FavoritesManagerBase14126f690, public BSTEventSink<BGSInventoryListEvent::Event> {
public:
    void UnregisterPlayer();
};

void FavoritesManager::UnregisterPlayer()
{
    if (pPlayer) {
        pPlayer->UnregisterInventoryEventSink(this);
    }
}
}   // namespace f4m_14126f690

// @f4 0x14126fa70
// FavoritesManager::ProcessEvent   favoritesmenu.cpp:384
namespace f4m_14126fa80 {
class TESObjectREFR;
class TESBoundObject;
class PipboyObject;

template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle
{
public:
    bool operator==(const BSUntypedPointerHandle& r) const { return uiHandle == r.uiHandle; }
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle(const BSPointerHandle& r) { this->uiHandle = r.uiHandle; }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace InventoryInterface
{
    class Handle
    {
    public:
        Handle(ObjectRefHandle ahOwner, TESBoundObject* apObject) throw();
        ~Handle();
        uint32_t uiId;
    };
}

enum BSEventNotifyControl { kContinue = 0, kStop = 1 };

namespace BGSInventoryListEvent
{
    enum Type { kAdd = 0, kChange = 1, kRemove = 2 };
    struct Event
    {
        uint16_t ChangeType;
        ObjectRefHandle hOwner;
        TESBoundObject* pObjAffected;
        uint32_t uiCount;
        uint32_t uiStackId;
    };
}

template <class T> class BSTEventSource;
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* apSource) = 0;
};

class BSInputEventSingleUser
{
public:
    virtual ~BSInputEventSingleUser();
    char pad08[0x18];
};

class UI
{
public:
    bool QFlag1() const { return (uiFlags >> 1) & 1; }
    char pad000[0x360];
    uint32_t uiFlags;
};

extern ObjectRefHandle hPlayer;   // the player's handle
extern UI* pSaveLoadGame;

class FavoritesManager : public BSInputEventSingleUser, public BSTEventSink<BGSInventoryListEvent::Event>
{
public:
    virtual BSEventNotifyControl ProcessEvent(const BGSInventoryListEvent::Event& arEvent, BSTEventSource<BGSInventoryListEvent::Event>*);
    void SetQuickkeyItem(const InventoryInterface::Handle& arItem, uint32_t auiStackId, int aiQuickkey) throw();
    uint32_t GetQuickkeyIndex(const TESBoundObject* apObject) const
    {
        uint32_t uiIndex = 12;
        for (uint32_t i = 0; apObject && uiIndex == 12 && i < 12; ++i)
            if (StoredFavTypes[i] == apObject) uiIndex = i;
        return uiIndex;
    }
private:
    const PipboyObject* GetQuickkeyInvEntry(int aiQuickkey);

    char pad28[0x68];
    TESBoundObject* StoredFavTypes[12];
};

// src: PC_PDB_2019 0x14126fa80
// When the player loses the last of an object that is bound to a quick key and the slot has no inventory entry left,
// re-bind the slot to the object's handle so the favourite is kept.
BSEventNotifyControl FavoritesManager::ProcessEvent(const BGSInventoryListEvent::Event& arEvent, BSTEventSource<BGSInventoryListEvent::Event>*)
{
    if (arEvent.hOwner == hPlayer)
    {
        if (!(pSaveLoadGame && pSaveLoadGame->QFlag1()))
        {
            if (arEvent.ChangeType == BGSInventoryListEvent::kRemove)
            {
                uint32_t uiQuickkey = GetQuickkeyIndex(arEvent.pObjAffected);
                if (uiQuickkey != 12 && !GetQuickkeyInvEntry(uiQuickkey))
                    SetQuickkeyItem(InventoryInterface::Handle(hPlayer, arEvent.pObjAffected), arEvent.uiStackId, uiQuickkey);
            }
        }
    }
    return kContinue;
}
}   // namespace f4m_14126fa80

// @f4 0x14126fb60
// FavoritesManager::ProcessEvent   favoritesmenu.cpp:407
namespace f4m_14126fb70 {
struct Entry
{
    void* form;
};

struct Player
{
    uint8_t pad[0x360];
    uint32_t flags;
    bool IsFlagged() const { return (flags >> 1) & 1; }
};

extern Player* pSaveLoadGame;

char BGSInventoryItem_GetQuickkeyIndex(Entry* entry, int arg);

class FavoritesManager
{
public:
    virtual void Slot0();
    virtual int SetFavorite(Entry** item);
    uint8_t pad[0x60];
    void* favorites[12];    // 0x68
    void Set(int64_t index, void* form) { if ((uint32_t)index <= 11) favorites[index] = form; }
    void Clear(void* form) { for (int i = 0; i < 12; ++i) if (favorites[i] == form) favorites[i] = 0; }
};

int FavoritesManager::SetFavorite(Entry** item)
{
    if (!pSaveLoadGame || !pSaveLoadGame->IsFlagged())
    {
        char slot = BGSInventoryItem_GetQuickkeyIndex(*item, -1);
        if ((uint8_t)slot <= 11)
        {
            Entry* entry = *item;
            void* form = entry->form;
            int64_t index = slot;
            Clear(form);
            Set(index, form);
        }
    }
    return 0;
}
}   // namespace f4m_14126fb70

// @f4 0x14126fbf0
// FavoritesManager::CanFavorite   favoritesmenu.cpp:298
namespace f4m_14126fc00 {
class BGSKeyword;
class TBO_InstanceData;
BGSKeyword* PowerArmor_GetBatteryKeyword() throw();    // PowerArmor::GetBatteryKeyword

enum ENUM_FORM_ID
{
    ENUM_FORM_ID_NONE = 0
};

class TESBoundObject
{
public:
    virtual ~TESBoundObject();
    ENUM_FORM_ID GetFormType() const { return (ENUM_FORM_ID)formType; }

    char pad08[0x1a - 0x08];
    uint8_t formType;               // 0x1a
    char pad1b[0x68 - 0x1b];
};

class TESFullName
{
public:
    virtual ~TESFullName();
    void* fullName;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    void* keywords;
    uint32_t numKeywords;
};

class MagicItem : public TESBoundObject, public TESFullName, public BGSKeywordForm
{
};

class AlchemyItem : public MagicItem
{
};

class FavoritesManager
{
public:
    bool CanFavorite(const TESBoundObject* apObj);
};

// src: PC_PDB_2019 0x14126fc00
bool FavoritesManager::CanFavorite(const TESBoundObject* apObj)
{
    ENUM_FORM_ID eFormType = apObj ? apObj->GetFormType() : ENUM_FORM_ID_NONE;
    bool result = false;
    switch (eFormType)
    {
    case 0x1a:
    case 0x1d:
    case 0x21:
    case 0x22:
    case 0x2b:
    case 0x33:
        result = true;
        break;
    case 0x30:
        result = !static_cast<const AlchemyItem*>(apObj)->HasKeyword(PowerArmor_GetBatteryKeyword(), 0);
        break;
    }
    return result;
}
}   // namespace f4m_14126fc00

// @f4 0x14126feb0
// FavoritesManager::ClearCurrentAmmoCount   favoritesmenu.cpp:226
namespace f4m_14126fec0 {
// The allocator of a BSTSmallArray: inline storage while bit 31 of the capacity is set.  src: modding community (BSTSmallArrayHeapAllocator)
template <uint32_t N>
struct BSTSmallArrayHeapAllocator {
    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    uint32_t capacity;
    uint32_t unk04;
    union {
        void* heap;
        char local[N];
    };
};

struct SlotOwner {
    void FavoritesManager_ClearCurrentAmmoCount();

    uint8_t unk00[0x1b0];
    BSTSmallArrayHeapAllocator<48> slots;
};

uint32_t GetCurrentWeaponQuickkey_f(SlotOwner* owner);

// Clears the owner's current slot (one of twelve).
void SlotOwner::FavoritesManager_ClearCurrentAmmoCount() {
    uint32_t index = GetCurrentWeaponQuickkey_f(this);
    if (index <= 11) {
        static_cast<uint32_t*>(slots.GetData())[index] = 0xffffffff;
    }
}
}   // namespace f4m_14126fec0

// @f4 0x14126ff10
// FavoritesManager::SetQuickkeyItem   favoritesmenu.cpp:238
namespace f4m_14126ff20 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct IDArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventTarget;

struct EventSender {
    void FavoritesManager_SetQuickkeyItem(EventTarget* target, uint32_t id, uint32_t flags);
    void FavoritesManager_SetQuickkeyItem_2(EventTarget* target, IDArray* ids, uint32_t flags);
};

// Sends the event for a single ID.
void EventSender::FavoritesManager_SetQuickkeyItem(EventTarget* target, uint32_t id, uint32_t flags) {
    IDArray ids;
    BSTArrayHeapAllocator_ctor(&ids.allocator);
    BSTArrayBase_ctor(&ids.base);
    uint32_t index = ids.base.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&ids.allocator), ids.allocator.capacity, sizeof(uint32_t));
    if (index != 0xffffffff) {
        uint32_t* slot = static_cast<uint32_t*>(ids.allocator.data) + index;
        if (slot) {
            *slot = id;
        }
    }
    FavoritesManager_SetQuickkeyItem_2(target, &ids, flags);
    if (ids.allocator.data) {
        ids.allocator.Deallocate();
        ids.base.size = 0;
    }
    BSTArrayBase_dtor(&ids.base);
    BSTArrayHeapAllocator_dtor(&ids.allocator);
}
}   // namespace f4m_14126ff20

// @f4 0x14126fff0
// FavoritesManager::SetQuickkeyItem   favoritesmenu.cpp:249
namespace f4m_141270000 {
template <class T, class Allocator> class BSTArray;
namespace InventoryInterface { class Handle; }
class FavoritesManager;
class PipboyObject;

class ExtraDataList {
public:
    char GetQuickkeyIndex() const;
};

class BGSInventoryItem {
public:
    struct Stack {
        void* vtable;
        unsigned refCount;
        Stack* next;
        ExtraDataList* extra;
    };
    void* object;
    Stack* stacks;
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned& handle) const;
    void SetQuickkeyIndex(const unsigned& handle, unsigned stack, char index);
};

extern BGSInventoryInterface* DAT_1458d4980;
extern unsigned __int64 PipboyInventoryData_HandleIDKeySC;
struct Owner_140b8ad80;
void* ScatterTableFindValue_140b8ad80(Owner_140b8ad80*, const unsigned __int64&);

typedef BSTArray<unsigned, BSTArrayHeapAllocator> UIStacks;
struct SetQuickkeyCapture {
    const InventoryInterface::Handle& handle;
    FavoritesManager* manager;
    int& quickkey;
};
void BSTArray_ForEach(const UIStacks*, const SetQuickkeyCapture&);

struct LoadedAmmoArray {
    unsigned capacityFlags;
    union {
        int local[12];
        int* heap;
    } storage;

    int* data() { return (capacityFlags & 0x80000000U) ? storage.local : storage.heap; }
};

class FavoritesManager {
public:
    void SetQuickkeyItem(const InventoryInterface::Handle&, const UIStacks&, int);

private:
    const PipboyObject* GetQuickkeyInvEntry(int index);
};

// src: PC_PDB_2019 0x141270000
void FavoritesManager::SetQuickkeyItem(const InventoryInterface::Handle& arHandleID,
                                       const UIStacks& arUIStacksA, int aQuickkeyIdx)
{
    const PipboyObject* entry = GetQuickkeyInvEntry(aQuickkeyIdx);
    bool cleared = false;
    if (entry) {
        void* member = ScatterTableFindValue_140b8ad80(
            reinterpret_cast<Owner_140b8ad80*>(const_cast<PipboyObject*>(entry)), PipboyInventoryData_HandleIDKeySC);
        unsigned handleID = *reinterpret_cast<unsigned*>(static_cast<char*>(member) + 0x18);
        const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(handleID);
        unsigned short stackIndex = 0;
        if (item) {
            for (BGSInventoryItem::Stack* stack = item->stacks; !cleared && stack; stack = stack->next, ++stackIndex) {
                if (stack->extra->GetQuickkeyIndex() == aQuickkeyIdx) {
                    DAT_1458d4980->SetQuickkeyIndex(handleID, stackIndex, -2);
                    cleared = true;
                }
            }
        }
    }
    SetQuickkeyCapture capture = { arHandleID, this, aQuickkeyIdx };
    BSTArray_ForEach(&arUIStacksA, capture);
    if (static_cast<unsigned>(aQuickkeyIdx) <= 11) {
        LoadedAmmoArray& weaponLoadedAmmo = *reinterpret_cast<LoadedAmmoArray*>(reinterpret_cast<char*>(this) + 0x1b0);
        weaponLoadedAmmo.data()[static_cast<unsigned>(aQuickkeyIdx)] = -1;
    }
}
}   // namespace f4m_141270000

// @f4 0x1412702d0
// FavoritesManager::ToggleModFavorite   favoritesmenu.cpp:453
namespace f4m_1412702e0 {
// FavoritesManager::ToggleModFavorite (0x1412702e0): adds a mod recipe to the favorites, or removes it if it is
// already there, and plays the matching Pip-Boy sound.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

namespace UIUtils
{
    void PlayMenuSound(const char* apSoundName);
}

class BGSConstructibleObject;

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

struct BSTSetKeyValuePolicy
{
};

// A set entry: the key is also the value.
template <class Key, class Value, class Policy>
struct BSTScatterTableEntry
{
    Key kKey;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Policy, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Policy> entry_type;
    typedef HashPolicy hash_policy;
};

template <class Traits>
class BSTScatterTableKernel;

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

    // True if the key is in the table.
    __forceinline bool QContainsKey(const key_type& kKey) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(kKey);
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound ? true : false;
    }

    // Removes the key if it is there.
    __forceinline void Remove(const key_type& kKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(kKey);
        if (!pEntries)
            return;
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (!pEntry->pNext)
            return;
        entry_type* pPrev = 0;
        do
        {
            if (pEntry->kKey == kKey)
                goto found;
            pPrev = pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry != pSentinel);
        return;
    found:
        entry_type* pNext = pEntry->pNext;
        if (pNext == pSentinel)
        {
            if (pPrev)
                pPrev->pNext = pSentinel;
            pEntry->pNext = 0;
        }
        else
        {
            pEntry->pNext = 0;
            memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
            pNext->pNext = 0;
        }
        ++uiFree;
    }

private:
    void Rehash();

    friend class BSTScatterTableKernel<Traits>;

public:
    unsigned int uiPad00;
    unsigned int uiCapacity;    // 04
    unsigned int uiFree;        // 08
    unsigned int uiGood;        // 0c
    entry_type* pSentinel;      // 10
    unsigned __int64 uiAllocatorPad;    // 18
    entry_type* pEntries;       // 20
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const value_type&) const {}
    };

    // Takes a free entry for a displaced chain, or null when the table is full.
    entry_type* GetNewEntry();

    // Stores the key; false when the table must grow first.
    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const value_type& arValue, F& arFunctor)
    {
        if (!apEntries)
            return false;
        entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
        if (!pBucket->pNext)
        {
            pBucket->kKey = arValue;
            pBucket->pNext = this->pSentinel;
            --this->uiFree;
            return true;
        }
        entry_type* pEntry = pBucket;
        do
        {
            if (pEntry->kKey == arKey)
                return true;
            pEntry = pEntry->pNext;
        } while (pEntry != this->pSentinel);

        entry_type* pFree = GetNewEntry();
        if (!pFree)
            return false;
        entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
        if (pBucket == pHome)
        {
            pFree->kKey = arValue;
            pFree->pNext = pBucket->pNext;
            pBucket->pNext = pFree;
        }
        else
        {
            entry_type* pPrev = pHome;
            while (pPrev->pNext != pBucket)
                pPrev = pPrev->pNext;
            memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
            pPrev->pNext = pFree;
            pBucket->pNext = this->pSentinel;
            pBucket->kKey = arValue;
        }
        return true;
    }

    // Adds the key, growing the table until it fits.
    __forceinline void Insert(const key_type& arKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(arKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, arKey, arKey, kFunctor))
            this->Rehash();
    }
};

template <class Key, template <class> class HashPolicy>
class BSTSet : public HashPolicy<Key>, public BSTSetKeyValuePolicy,
               public BSTScatterTableKernel<BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, HashPolicy<Key>,
                                                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> >,
                                                                  8> >
{
};

class FavoritesManager
{
public:
    void ToggleModFavorite(const BGSConstructibleObject* apRecipe);

    char cPad000[0x150];
    BSTSet<const BGSConstructibleObject*, BSTScatterTableDefaultHashPolicy> FavoriteModsA;   // 150
};

// src: PC_PDB_2019 0x1412702e0
void FavoritesManager::ToggleModFavorite(const BGSConstructibleObject* apRecipe)
{
    if (!FavoriteModsA.QContainsKey(apRecipe))
    {
        FavoriteModsA.Insert(apRecipe);
        UIUtils::PlayMenuSound("UIPipBoyFavoriteOn");
    }
    else
    {
        FavoriteModsA.Remove(apRecipe);
        UIUtils::PlayMenuSound("UIPipBoyFavoriteOff");
    }
}
}   // namespace f4m_1412702e0

// @f4 0x1412704a0
// FavoritesManager::ToggleComponentFavorite   favoritesmenu.cpp:481
namespace f4m_1412704b0 {
extern unsigned char imp_memcpy_s[];
unsigned char BSTScatterTableKernel_SetAt(__int64, __int64, int, __int64, __int64, __int64);
void BSTEventSource_Notify(__int64, __int64);
void BSTScatterTableBase_Rehash(__int64);
void BSCRC32_GenerateCRC(__int64, __int64, int);

void FavoritesManager_ToggleComponentFavorite(__int64 a0, __int64 a1)
{
    struct { __int64 q[2]; } lframe;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    unsigned int v1009;
    __int64 v1010;
    unsigned char v1011;
    __int64 v1025;
    unsigned int v1026;
    __int64 v1027;
    int v_lh0;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    unsigned int v1033;
    __int64 v1034;
    int v_lh2;
    unsigned int v1048;
    int v_lh3;
    __int64 v1049;
    __int64 v1050;
    __int64 v1051;
    __int64 v1052;
    unsigned int v1053;
    __int64 v1054;
    unsigned char v1059;
    __int64 v1068;
    __int64 v1082;
    __int64 v1083;
    __int64 v1084;
    __int64 v1085;
    unsigned int v1086;
    __int64 v1087;
    unsigned char v1092;
    __int64 v1101;
    __int64 v1102;
    __int64 v1121;
    unsigned int v1122;
    __int64 v1123;
    __int64 v1137;
    unsigned int v1138;
    __int64 v1139;
    __int64 v1140;
    __int64 v1141;
    __int64 v1142;
    __int64 v1143;
    __int64 v1144;
    __int64 v1145;
    __int64 v1146;
    unsigned int v1147;
    __int64 v1148;
    unsigned int v1149;
    __int64 t5;
    __int64 t6;
    __int64 t36;
    __int64 t37;
    v1006 = (__int64)((__int64)(a0));
    v1007 = (__int64)((__int64)(a0) + (__int64)392);
    v1008 = (__int64)((__int64)&v_lh0);
    v1009 = (unsigned int)((unsigned int)0);
    v1010 = (__int64)((__int64)(a1));
    v1011 = (unsigned char)((unsigned char)0);
    BSCRC32_GenerateCRC((__int64)(v1008), (__int64)((__int64)(a1)), (int)((int)(v1009)));
    v1025 = (__int64)(*(__int64*)((char*)(v1007) + 32));
    if (v1025 != (__int64)0) {
        v1026 = (unsigned int)(*(int*)((char*)(v1007) + 4));
        v1027 = (unsigned int)(v_lh0);
        v1028 = (unsigned int)(v1026 - (unsigned int)1);
        v1029 = (__int64)(v1028 & v1027);
        t5 = (__int64)(v1029 << (int)1);
        v1030 = (__int64)(v1029 + t5);
        t6 = (__int64)(v1030 << (int)3);
        v1031 = (__int64)(v1025 + t6);
        if (v1031 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1031) + 16) != (__int64)0) {
                L141270505:;
                if ((__int64)*(__int64*)((char*)(v1031)) == v1010) goto L1412705ce;
                v1031 = (__int64)(*(__int64*)((char*)(v1031) + 16));
                if (v1031 != (__int64)0) {
                    if (v1031 != (__int64)*(__int64*)((char*)(v1007) + 16)) goto L141270505;
                }
            }
        }
    }
    v1032 = (__int64)((__int64)&v_lh3);
    v1033 = (unsigned int)((unsigned int)0);
    v1034 = (__int64)(v1010);
    v_lh2 = (int)((int)1);
    BSCRC32_GenerateCRC((__int64)(v1032), (__int64)(v1034), (int)((int)(v1033)));
    v1048 = (unsigned int)(v_lh3);
    v1049 = (__int64)(*(__int64*)((char*)(v1007) + 32));
    v1050 = (__int64)((__int64)&v_lh0);
    v1051 = (__int64)((__int64)&a1);
    v1052 = (__int64)((__int64)&v_lh2);
    v1053 = (unsigned int)(v1048);
    v1054 = (__int64)(v1007);
    v1059 = (unsigned char)BSTScatterTableKernel_SetAt((__int64)(v1054), (__int64)(v1049), (int)((int)(v1053)), (__int64)(v1051), (__int64)(v1052), (__int64)(v1050));
    if (v1059 == (unsigned char)0) {
        do {
            v1068 = (__int64)(v1007);
            BSTScatterTableBase_Rehash((__int64)(v1068));
            v1082 = (__int64)(*(__int64*)((char*)(v1007) + 32));
            v1083 = (__int64)((__int64)&v_lh0);
            v1084 = (__int64)((__int64)&v_lh2);
            v1085 = (__int64)((__int64)&a1);
            v1086 = (unsigned int)(v1048);
            v1087 = (__int64)(v1007);
            v1092 = (unsigned char)BSTScatterTableKernel_SetAt((__int64)(v1087), (__int64)(v1082), (int)((int)(v1086)), (__int64)(v1085), (__int64)(v1084), (__int64)(v1083));
        } while (v1092 == (unsigned char)0);
    }
    v1011 = (unsigned char)((unsigned char)1);
    L1412705ab:;
    v1101 = (__int64)(v1006 + (__int64)56);
    v1102 = (__int64)((__int64)&lframe);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1010);
    *(unsigned char*)((char*)((__int64)&lframe) + 8) = (unsigned char)(v1011);
    BSTEventSource_Notify((__int64)(v1101), (__int64)(v1102));
    return;
    L1412705ce:;
    v1121 = (__int64)((__int64)&a1);
    v1122 = (unsigned int)((unsigned int)0);
    v1123 = (__int64)(v1010);
    BSCRC32_GenerateCRC((__int64)(v1121), (__int64)(v1123), (int)((int)(v1122)));
    v1137 = (__int64)(*(__int64*)((char*)(v1007) + 32));
    if (v1137 == (__int64)0) goto L1412705ab;
    v1138 = (unsigned int)(*(int*)((char*)(v1007) + 4));
    v1139 = (unsigned int)((int)(a1));
    v1140 = (unsigned int)(v1138 - (unsigned int)1);
    v1141 = (__int64)(v1140 & v1139);
    t36 = (__int64)(v1141 << (int)1);
    v1142 = (__int64)(v1141 + t36);
    t37 = (__int64)(v1142 << (int)3);
    v1143 = (__int64)(v1137 + t37);
    if ((__int64)*(__int64*)((char*)(v1137) + (v1142)*8 + 16) == (__int64)0) goto L1412705ab;
    v1144 = (unsigned int)((unsigned int)0);
    L141270605:;
    if ((__int64)*(__int64*)((char*)(v1143)) != v1010) {
        v1144 = (__int64)(v1143);
        v1143 = (__int64)(*(__int64*)((char*)(v1143) + 16));
        if (v1143 != (__int64)*(__int64*)((char*)(v1007) + 16)) goto L141270605;
        goto L1412705ab;
    }
    v1145 = (__int64)(*(__int64*)((char*)(v1143) + 16));
    v1146 = (__int64)(*(__int64*)((char*)(v1007) + 16));
    if (v1145 == v1146) {
        if (v1144 != (__int64)0) {
            *(__int64*)((char*)(v1144) + 16) = (__int64)(v1146);
        }
        *(__int64*)((char*)(v1143) + 16) = (__int64)((__int64)0);
        *(int*)((char*)(v1007) + 8) += (int)1;
        goto L1412705ab;
    }
    v1147 = (unsigned int)((int)24);
    v1148 = (__int64)(v1145);
    *(__int64*)((char*)(v1143) + 16) = (__int64)((__int64)0);
    v1149 = (unsigned int)(v1147);
    ((void (*)(__int64, int, __int64, int))((__int64)(*(__int64*)imp_memcpy_s)))((__int64)(v1143), (int)((int)(v1149)), (__int64)(v1148), (int)((int)(v1147)));
    *(__int64*)((char*)(v1145) + 16) = (__int64)((__int64)0);
    *(int*)((char*)(v1007) + 8) += (int)1;
    goto L1412705ab;
}
}   // namespace f4m_1412704b0

// @f4 0x141270660
// FavoritesManager::IsModFavorite   favoritesmenu.cpp:475
namespace f4m_141270670 {
void BSCRC32_GenerateCRC(uint32_t& crc, const void* key, uint32_t seed);

struct SetEntry {
    const void* key;
    SetEntry* next;
};

struct PointerSet {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    SetEntry* sentinel;
    void* allocator;
    SetEntry* entries;

    SetEntry* GetEntry(uint32_t hash) const { return entries ? &entries[hash & (capacity - 1)] : 0; }
};

struct Owner {
    uint8_t unk000[0x158];
    PointerSet set;  // +0x158

    bool FavoritesManager_IsModFavorite(const void* key);
};

bool Owner::FavoritesManager_IsModFavorite(const void* key) {
    uint32_t crc;
    BSCRC32_GenerateCRC(crc, key, 0);
    SetEntry* found = 0;
    SetEntry* entry = set.GetEntry(crc);
    if (entry && entry->next) {
        do {
            if (entry->key == key) {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != set.sentinel);
    }
    return found ? true : false;
}
}   // namespace f4m_141270670

// @f4 0x141270700
// FavoritesManager::IsComponentFavorite   favoritesmenu.cpp:500
namespace f4m_141270710 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct TESBoundObject {
    uint8_t pad0[104];
};

struct FavoriteComponentEntry {
    TESBoundObject const* key;
    uint8_t pad8[8];
    FavoriteComponentEntry* next;
};

struct FavoriteComponentTable {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    FavoriteComponentEntry* sentinel;
    uint8_t pad18[0x8];
    FavoriteComponentEntry* entries;

    __forceinline FavoriteComponentEntry* find(TESBoundObject const* key) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, (uint64_t)key, 0);
        FavoriteComponentEntry* result = 0;
        if (entries) {
            FavoriteComponentEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }
};

struct FavoritesManager {
    uint8_t pad0[0x188];
    FavoriteComponentTable FavoritedComponents;

    bool IsComponentFavorite(TESBoundObject const* apComponent) const;
};

// src: PC_PDB_2019 0x141270710
bool FavoritesManager::IsComponentFavorite(TESBoundObject const* apComponent) const
{
    return FavoritedComponents.find(apComponent) ? true : false;
}
}   // namespace f4m_141270710

// @f4 0x1412707a0
// FavoritesManager::DoesItemProvideComponentForFavoritedItem   favoritesmenu.cpp:512
namespace f4m_1412707b0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}
class TESBoundObject : public TESForm {};
struct ComponentTuple {
    TESForm *first;
    unsigned int second;
};
typedef BSTArray<ComponentTuple, BSTArrayHeapAllocator> ComponentArray;
struct ComponentIterator {
    ComponentTuple *p;
    ComponentIterator(ComponentTuple *a) : p(a) {}
    ComponentTuple *operator->() const { return p; }
    ComponentIterator &operator++() {
        ++p;
        return *this;
    }
    bool operator!=(const ComponentIterator &other) const { return p != other.p; }
};
static inline ComponentIterator begin(const ComponentArray &ar) {
    return ar.size == 0 ? nullptr : static_cast<ComponentTuple *>(ar.data);
}
static inline ComponentIterator end(const ComponentArray &ar) {
    return ar.size == 0 ? nullptr : static_cast<ComponentTuple *>(ar.data) + ar.size;
}
class TESObjectMISC : public TESBoundObject {
  public:
    char miscData[0x158 - sizeof(TESBoundObject)];
    ComponentArray *pComponentDataA;
};
struct ComponentEntry {
    const TESBoundObject *key;
    unsigned int value;
    ComponentEntry *next;
};

class ComponentTable {
  public:
    static unsigned int Hash(const TESBoundObject *apKey) {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(apKey), 0);
        return hash;
    }
    __forceinline const ComponentEntry *Find(const TESBoundObject *key) const {
        unsigned int hash = Hash(key);
        ComponentEntry *match = nullptr;
        if (entries) {
            ComponentEntry *entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        match = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return match;
    }
    __forceinline bool GetAt(const TESBoundObject *key, unsigned &result) const {
        const ComponentEntry *item = Find(key);
        bool hit = item != nullptr;
        if (hit)
            result = item->value;
        else
            result = 0;
        return hit;
    }

    unsigned int traits, capacity, freeCount, lastFree;
    ComponentEntry *sentinel;
    void *allocator;
    ComponentEntry *entries;
};

class FavoritesManager {
  public:
    bool DoesItemProvideComponentForFavoritedItem(const TESBoundObject *apItem) const;

    char favoritesState[0x180];
    struct {
        void *policy;
        ComponentTable table;
    } FavoritedComponents;
};

// src: PC_PDB_2019 0x1412707b0
bool FavoritesManager::DoesItemProvideComponentForFavoritedItem(const TESBoundObject *apItem) const {
    const unsigned char kMiscItem = 0x23;
    bool bProvides = false;
    if (apItem) {
        unsigned count;
        bProvides = FavoritedComponents.table.GetAt(apItem, count);
        if (!bProvides && apItem->cFormType == kMiscItem) {
            const ComponentArray *pComponents = static_cast<const TESObjectMISC *>(apItem)->pComponentDataA;
            if (pComponents) {
                ComponentIterator it = begin(*pComponents);
                ComponentIterator last = end(*pComponents);
                for (; it != last; ++it) {
                    if (FavoritedComponents.table.GetAt(static_cast<const TESBoundObject *>(it->first),
                                                        count)) {
                        bProvides = true;
                        break;
                    }
                }
            }
        }
    }
    return bProvides;
}
}   // namespace f4m_1412707b0

// @f4 0x141270950
// FavoritesManager::SaveGame   favoritesmenu.cpp:536
namespace f4m_141270960 {
// src: PC_PDB_2019
class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019
class BGSConstructibleObject : public TESForm
{
};

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveVariableSizedValue(uint32_t auiValue);

    template <class T>
    void Write(T aValue)
    {
        const uint32_t uiSize = iBufferPosition + sizeof(T);
        if (uiSize > iBufferSize)
            ExpandBuffer(uiSize);
        *(T*)(Buffer + iBufferPosition) = aValue;
        iBufferPosition = uiSize;
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* Buffer;               // 08 BGSSaveLoadBuffer
    uint32_t iBufferSize;       // 10
    uint32_t iBufferPosition;   // 14
};

// src: symbol map (BSTScatterTableEntry<const BGSConstructibleObject*, BSTSetKeyValuePolicy>)
struct ConstructibleObjectSetEntry
{
    const BGSConstructibleObject* key;      // 00
    ConstructibleObjectSetEntry* next;      // 08
};

// src: PC_PDB_2019 (BSTSet<const BGSConstructibleObject*, BSTScatterTableDefaultHashPolicy>; layout from the code)
struct ConstructibleObjectSet
{
    // BSTScatterTable iterator: skips the free entries.  src: reasoned name
    struct iterator
    {
        explicit iterator(const ConstructibleObjectSet& arSet) : m_entry(0), m_end(0)
        {
            if (arSet.m_entries) {
                m_entry = arSet.m_entries;
                m_end = arSet.m_entries + arSet.m_capacity;
                while (arSet.m_entries && m_entry < m_end && !m_entry->next)
                    ++m_entry;
            }
        }
        iterator(ConstructibleObjectSetEntry* apEntry, ConstructibleObjectSetEntry* apEnd) : m_entry(apEntry), m_end(apEnd)
        {
            while (m_entry < m_end && !m_entry->next)
                ++m_entry;
        }
        iterator& operator++()
        {
            do
                ++m_entry;
            while (m_entry < m_end && !m_entry->next);
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return m_entry != arOther.m_entry; }
        const BGSConstructibleObject* operator*() const { return m_entry->key; }

        ConstructibleObjectSetEntry* m_entry;
        ConstructibleObjectSetEntry* m_end;
    };

    iterator begin() const
    {
        return iterator(*this);
    }

    iterator end() const
    {
        ConstructibleObjectSetEntry* end;
        if (m_entries)
            end = m_entries + m_capacity;
        else
            end = 0;
        return iterator(end, end);
    }

    uint32_t size() const { return m_capacity - m_freeCount; }

    uint8_t pad00[0x04];
    uint32_t m_capacity;                        // 04
    uint32_t m_freeCount;                       // 08
    uint32_t m_freeIndex;                       // 0c
    ConstructibleObjectSetEntry* m_sentinel;    // 10
    uint8_t pad18[0x20 - 0x18];
    ConstructibleObjectSetEntry* m_entries;     // 20
};

// src: PC_PDB_2019 (BSTSet<const BGSConstructibleObject*, BSTScatterTableDefaultHashPolicy>)
struct ConstructibleObjectSetMap
{
    uint32_t size() const { return m_table.size(); }

    uint8_t pad00[0x08];
    ConstructibleObjectSet m_table;             // 08
};

// The lambda FavoritesManager::SaveGame passes to ForEach: captures the buffer by reference.  src: reasoned name
struct SaveFavoritedComponentFunctor
{
    BGSSaveGameBuffer*& rpSaveGameBuffer;
};

// src: PC_PDB_2019 (BSTScatterTableBase of the BSTHashMap<const TESBoundObject*, uint32_t>; layout from the code)
struct FavoritedComponentTable
{
    void BSTScatterTableBase_ForEachImpl(const SaveFavoritedComponentFunctor& arFunctor);    // ForEachImpl<lambda>

    uint32_t size() const { return m_capacity - m_freeCount; }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint8_t pad0c[0x28 - 0x0c];
};

// src: PC_PDB_2019 (BSTHashMap<const TESBoundObject*, uint32_t, BSTDefaultScatterTable>)
struct FavoritedComponentMap
{
    uint32_t size() const { return m_table.size(); }
    uint8_t pad00[0x08];
    FavoritedComponentTable m_table;    // 08
};

// src: PC_PDB_2019 (BSTSmallArray<int, 12>; layout from the code)
struct LoadedAmmoArray
{
    int32_t operator[](uint32_t auiIndex) const
    {
        const int32_t* pData = (uiCapacity & 0x80000000) ? Local : pHeap;
        return pData[auiIndex];
    }

    uint32_t uiCapacity;        // 00 (top bit: local storage)
    uint32_t pad04;
    union {
        int32_t* pHeap;         // 08
        int32_t Local[12];      // 08
    };
    uint32_t uiSize;            // 38
    uint32_t pad3c;
};

// src: PC_PDB_2019
class FavoritesManager
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    uint8_t pad000[0x150];
    ConstructibleObjectSetMap FavoriteModsA;        // 150
    FavoritedComponentMap FavoritedComponents;      // 180
    LoadedAmmoArray WeaponLoadedAmmo;               // 1b0
};

// src: PC_PDB_2019 0x141270960
void FavoritesManager::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveVariableSizedValue(&FavoriteModsA ? FavoriteModsA.size() : 0);
    for (ConstructibleObjectSet::iterator it = FavoriteModsA.m_table.begin(), itEnd = FavoriteModsA.m_table.end(); it != itEnd; ++it)
        apSaveGameBuffer->SaveFormID(*it, 0);
    apSaveGameBuffer->SaveVariableSizedValue(FavoritedComponents.size());
    SaveFavoritedComponentFunctor functor = { apSaveGameBuffer };
    FavoritedComponents.m_table.BSTScatterTableBase_ForEachImpl(functor);
    const LoadedAmmoArray* pAmmo = &WeaponLoadedAmmo;
    const uint32_t uiCount = pAmmo ? WeaponLoadedAmmo.uiSize : 0;
    apSaveGameBuffer->SaveVariableSizedValue(uiCount);
    for (uint32_t i = 0; i < uiCount; ++i)
        apSaveGameBuffer->Write(WeaponLoadedAmmo[i]);
}
}   // namespace f4m_141270960

// @f4 0x141270ae0
// FavoritesManager::LoadGame   favoritesmenu.cpp:550
namespace f4m_141270af0 {
class BGSLoadGameBuffer {
public:
  virtual ~BGSLoadGameBuffer();
  virtual unsigned char GetVersion();
  unsigned LoadVariableSizedValue();
  bool LoadFormID(unsigned &);
  void LoadDataEndian(void *, unsigned, unsigned);
};

// The lookup takes only the numeric ID and returns the form for a runtime cast.
extern TESForm *TESForm_GetFormByNumericID(unsigned aiSearchID);
class BGSConstructibleObject : public TESForm {};
class TESBoundObject : public TESForm {};
class BGSComponent : public TESBoundObject {};
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}
// Both rehash calls receive the embedded scatter table as their only argument.
extern void BSTScatterTableBase_Rehash_2(void *);
extern void BSTScatterTableBase_Rehash(void *);

struct ModEntry {
  typedef unsigned Mask;
  const BGSConstructibleObject *key;
  ModEntry *next;
  ModEntry(const BGSConstructibleObject *k, const unsigned &, ModEntry *n)
      : key(k), next(n) {}
  void update(const unsigned &) {}
  static void rehash(void *p) { BSTScatterTableBase_Rehash_2(p); }
};

struct ComponentEntry {
  // Q14: The component lookup widens the mask separately from the hash.
  typedef const size_t &Mask;
  const TESBoundObject *key;
  unsigned count;
  ComponentEntry *next;
  ComponentEntry(const TESBoundObject *k, const unsigned &v, ComponentEntry *n)
      : key(k), count(v), next(n) {}
  void update(const unsigned &value) { count = value; }
  static void rehash(void *p) { BSTScatterTableBase_Rehash(p); }
};

template <class E, class K> struct FavoriteTable {
  unsigned policy, capacity, freeCount, freeIndex;
  E *sentinel;
  void *allocator;
  E *entries;

  static unsigned hash(K key) {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(key), 0);
    return crc;
  }

  __forceinline E *freeSlot(E *cells, unsigned mask) {
    unsigned remaining = freeCount;
    E *slot = 0;
    if (!remaining)
      return 0;
    do {
      const unsigned previous = --freeIndex;
      freeIndex = previous & mask;
      E *entry = cells + freeIndex;
      if (!entry->next)
        slot = entry;
    } while (!slot);
    freeCount = remaining - 1;
    return slot;
  }

  __forceinline bool insert(E *cells, size_t h, K key, const unsigned &value) {
    if (!cells)
      return false;
    typename E::Mask mask = capacity - 1;
    E *home = cells + (h & mask);
    if (!home->next) {
      new (home) E(key, value, sentinel);
      --freeCount;
      return true;
    }
    E *cur = home;
    do {
      if (cur->key == key) {
        cur->update(value);
        return true;
      }
      cur = cur->next;
    } while (cur != sentinel);
    E *slot = freeSlot(cells, capacity - 1);
    if (!slot)
      return false;
    E *prev = cells + (size_t(hash(home->key)) & (capacity - 1));
    if (home == prev) {
      new (slot) E(key, value, home->next);
      home->next = slot;
    } else {
      while (prev->next != home)
        prev = prev->next;
      memcpy_s(slot, sizeof(E), home, sizeof(E));
      prev->next = slot;
      new (home) E(key, value, sentinel);
    }
    return true;
  }

  __forceinline void add(K key, const unsigned &value) {
    unsigned h = hash(key);
    while (!insert(entries, h, key, value))
      E::rehash(this);
  }
};

// The resize call takes the small array with twelve inline integers.
class IntArraySmall48 {
public:
  struct Storage {
    unsigned capacity;
    union {
      int *heap;
      int local[12];
    };
  };
  union {
    BSTSmallArrayHeapAllocator<48> allocator;
    Storage buffer;
  };
  BSTArrayBase elements;
  bool SetSize(unsigned aiNewSize);
  int *data() {
    return (buffer.capacity & 0x80000000u) ? buffer.local : buffer.heap;
  }
};

template <class T> static inline T *loadForm(BGSLoadGameBuffer *buffer) {
  unsigned id = 0;
  buffer->LoadFormID(id);
  return dynamic_cast<T *>(TESForm_GetFormByNumericID(id));
}

class QueuedFile;
namespace BGSInventoryListEvent { struct Event; }
namespace InventoryInterface { struct FavoriteChangedEvent; }
namespace FavoriteMgr_Events { struct ComponentFavoriteEvent; }

class BSInputEventSingleUser {
public:
  virtual ~BSInputEventSingleUser();
  unsigned char inputState[0x18];
};

class FavoritesManager :
    public BSInputEventSingleUser,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public BSTEventSink<InventoryInterface::FavoriteChangedEvent>,
    public BSTSingletonSDM<FavoritesManager, BSTSingletonSDMOpStaticBuffer>,
    public BSTEventSource<FavoriteMgr_Events::ComponentFavoriteEvent> {
public:
  TESBoundObject *StoredFavTypes[12];
  QueuedFile *spBufferedFavGeometryA[12];
  struct {
    void *policy;
    FavoriteTable<ModEntry, const BGSConstructibleObject *> table;
  } FavoriteModsA;
  struct {
    void *policy;
    FavoriteTable<ComponentEntry, const TESBoundObject *> table;
  } FavoritedComponents;
  IntArraySmall48 WeaponLoadedAmmo;
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
};

// src: PC_PDB_2019 0x141270af0
void FavoritesManager::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  unsigned mods = apLoadGameBuffer->LoadVariableSizedValue();
  for (unsigned i = 0; i < mods; ++i) {
    BGSConstructibleObject *mod =
        loadForm<BGSConstructibleObject>(apLoadGameBuffer);
    FavoriteModsA.table.add(mod, 0);
  }
  unsigned components = apLoadGameBuffer->LoadVariableSizedValue();
  for (unsigned i = 0; i < components; ++i) {
    unsigned compUseCount;
    BGSComponent *component = loadForm<BGSComponent>(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&compUseCount, sizeof(compUseCount),
                                     sizeof(compUseCount));
    FavoritedComponents.table.add(component, compUseCount);
  }
  if (apLoadGameBuffer->GetVersion() >= 62) {
    unsigned count = apLoadGameBuffer->LoadVariableSizedValue();
    WeaponLoadedAmmo.SetSize(count);
    for (unsigned i = 0; i < count; ++i)
      apLoadGameBuffer->LoadDataEndian(WeaponLoadedAmmo.data() + i, 4, 4);
  }
}
}   // namespace f4m_141270af0

// @f4 0x141271470
// FavoritesManager::GetQuickkeyIndexFromString   favoritesmenu.cpp:328
namespace f4m_141271480 {
struct StringHandle {
    const char* data;
};

struct NameKey {
    const char* pooled;
};

extern unsigned int DAT_145adb708;
extern StringHandle DAT_145adb700;
extern unsigned int DAT_145adb718;
extern StringHandle DAT_145adb710;

void BSFixedString_ctor(StringHandle* handle, const char* text);
void QQuickkey1_2_destroy_Quickkey1Str();
void QQuickkey2_2_destroy_Quickkey2Str();
int atexit_f(void (*function)());
NameKey* UserEvents_QQuickkey3();
NameKey* UserEvents_QQuickkey4();
NameKey* UserEvents_QQuickkey5();
NameKey* UserEvents_QQuickkey6();
NameKey* UserEvents_QQuickkey7();
NameKey* UserEvents_QQuickkey8();
NameKey* UserEvents_QQuickkey9();
NameKey* UserEvents_QQuickkey10();
NameKey* UserEvents_QQuickkey11();
NameKey* UserEvents_QQuickkey12();

int FavoritesManager_GetQuickkeyIndexFromString(void* unused, NameKey* key)
{
    int result = 12;
    if ((DAT_145adb708 & 1) == 0) {
        DAT_145adb708 |= 1;
        BSFixedString_ctor(&DAT_145adb700, "Quickkey1");
        atexit_f(QQuickkey1_2_destroy_Quickkey1Str);
    }
    if (key->pooled == DAT_145adb700.data) {
        result = 0;
    } else {
        if ((DAT_145adb718 & 1) == 0) {
            DAT_145adb718 |= 1;
            BSFixedString_ctor(&DAT_145adb710, "Quickkey2");
            atexit_f(QQuickkey2_2_destroy_Quickkey2Str);
        }
        if (key->pooled == DAT_145adb710.data) {
            result = 1;
        } else if (key->pooled == UserEvents_QQuickkey3()->pooled) {
            result = 2;
        } else if (key->pooled == UserEvents_QQuickkey4()->pooled) {
            result = 3;
        } else if (key->pooled == UserEvents_QQuickkey5()->pooled) {
            result = 4;
        } else if (key->pooled == UserEvents_QQuickkey6()->pooled) {
            result = 5;
        } else if (key->pooled == UserEvents_QQuickkey7()->pooled) {
            result = 6;
        } else if (key->pooled == UserEvents_QQuickkey8()->pooled) {
            result = 7;
        } else if (key->pooled == UserEvents_QQuickkey9()->pooled) {
            result = 8;
        } else if (key->pooled == UserEvents_QQuickkey10()->pooled) {
            result = 9;
        } else if (key->pooled == UserEvents_QQuickkey11()->pooled) {
            result = 10;
        } else if (key->pooled == UserEvents_QQuickkey12()->pooled) {
            result = 11;
        }
    }
    return result;
}
}   // namespace f4m_141271480

// @f4 0x141271660
// FavoritesManager::GetQuickkeyInvEntry   favoritesmenu.cpp:422
namespace f4m_141271670 {
struct Item_141271670;
struct Result_141271670;

// The search state handed to the visitor.
struct Search_141271670
{
    uint32_t*          id;     // 0x00
    Result_141271670** result; // 0x08
};

uint32_t lambda_d420987b_op_call(Search_141271670* search, Item_141271670* item); // 1 to continue

struct Manager_141271670
{
    Item_141271670** begin() { return size == 0 ? NULL : items; }
    Item_141271670** end() { return size == 0 ? NULL : items + size; }

    uint8_t          unk000[0x4A8];
    Item_141271670** items; // 0x4A8
    uint64_t         unk4B0;
    uint32_t         size;  // 0x4B8
};

extern Manager_141271670* DAT_1458d0af0;

// Finds the result for the id among the manager's items.
Result_141271670* FavoritesManager_GetQuickkeyInvEntry(void* unused, uint32_t id)
{
    Result_141271670* result = NULL;
    Search_141271670 search;
    search.id = &id;
    search.result = &result;
    for (Item_141271670* item : *DAT_1458d0af0)
    {
        if (lambda_d420987b_op_call(&search, item) != 1)
        {
            break;
        }
    }
    return result;
}
}   // namespace f4m_141271670

// @f4 0x141271da0
// FavoritesMenu::MapCodeObjectFunctions   favoritesmenu.cpp:723
namespace f4m_141271db0 {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void FavoritesMenu_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "useQuickkey", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "closeMenu", 1);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "PlaySound", 2);
}
}   // namespace f4m_141271db0

// @f4 0x141271df0
// FavoritesMenu::Call   favoritesmenu.cpp:733
namespace f4m_141271e00 {
namespace Scaleform {
namespace GFx {
class Movie;

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_UInt = 4,
        VT_String = 6,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f,
    };

    ValueType GetType() const { return static_cast<ValueType>(Type & VTC_TypeMask); }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsString() const { return GetType() == VT_String; }
    unsigned int GetUInt() const { return mValue.UIValue; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    } mValue;
    unsigned __int64 DataAux;
};

// A Scaleform callback.  src: PC_PDB_2019 (class name)
class FunctionHandler {
public:
    struct Params {
        Value* pRetVal;
        Movie* pMovie;
        Value* pThis;
        Value* pArgsWithThisRef;
        Value* pArgs;
        unsigned int ArgCount;
        void* pUserData;
    };
};
}  // namespace GFx
}  // namespace Scaleform

// The menu helpers.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    void PlayMenuSound(const char* soundName);
}

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Hide = 3,
};

// The names of the game's menus.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QFavoritesMenu();
}

// The queue of messages to menus.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};
// The UI message queue.  src: PC_PDB_2019 (UIMessageQueue* pinstanceS)
extern UIMessageQueue* DAT_1458d0ac8;

// The player's favorites and quick keys.  src: PC_PDB_2019 (class name)
class FavoritesManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool UseQuickkeyItem(int key);
};
// The favorites manager.  src: PC_PDB_2019 (FavoritesManager* pinstanceS)
extern FavoritesManager* DAT_145a5fc90;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order)
class IMenu : public SWFToCodeFunctionHandler {
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The favorites wheel.  src: PC_PDB_2019 (class name)
class FavoritesMenu : public GameMenuBase {
public:
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
};

// Answers the favorites menu's movie: callback 0 uses the quick key it passes and closes the menu, 1 closes it, 2
// plays the sound it names.
// src: PC_PDB_2019 0x141271e00
void FavoritesMenu::Call(const Scaleform::GFx::FunctionHandler::Params& params)
{
    switch (static_cast<int>(reinterpret_cast<intptr_t>(params.pUserData))) {
    case 0:
        if (params.ArgCount == 1 && params.pArgs[0].IsUInt()) {
            DAT_145a5fc90->UseQuickkeyItem(params.pArgs[0].GetUInt());
            UIMessageQueue* queue = DAT_1458d0ac8;
            queue->AddMessage(InterfaceStrings::QFavoritesMenu(), kMessage_Hide);
        }
        break;
    case 1: {
        UIMessageQueue* queue = DAT_1458d0ac8;
        queue->AddMessage(InterfaceStrings::QFavoritesMenu(), kMessage_Hide);
        break;
    }
    case 2:
        if (params.ArgCount == 1 && params.pArgs[0].IsString()) {
            UIUtils::PlayMenuSound(params.pArgs[0].GetString());
        }
        break;
    }
}
}   // namespace f4m_141271e00

// @f4 0x141271ea0
// FavoritesMenu::CanHandleWhenDisabled   favoritesmenu.cpp:761
namespace f4m_141271eb0 {
void BSFixedString_ctor(char**, const char*);
void atexit_f(char*);
extern char QPrimaryAttack_2_destroy_PrimaryAttackStr[];
extern char* DAT_145ad42f0;
extern uint32_t DAT_145ad42f8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FavoritesMenu_CanHandleWhenDisabled(char* arg0, char* arg1)
{
    uint32_t value1 = DAT_145ad42f8;
    if ((value1 & 1) == 0) {
        uint32_t value2 = value1 | 1;
        DAT_145ad42f8 = value2;
        BSFixedString_ctor(&DAT_145ad42f0, "PrimaryAttack");
        atexit_f(QPrimaryAttack_2_destroy_PrimaryAttackStr);
    }
    char* value6 = DAT_145ad42f0;
    char* value7 = *reinterpret_cast<char**>((arg1 + 0x28));
    bool value8 = value7 == value6;
    return value8;
}
}   // namespace f4m_141271eb0

// @f4 0x141272000
// <lambda_7baf8f7708bba696905f992025b24d26>::operator()   aiprocess.h:1380
namespace f4m_141272010 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_7baf8f77_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_141272010

// @f4 0x141272030
// <lambda_f009e72bb916333a4fc1a2ef6287c684>::operator()   aiprocess.h:1395
namespace f4m_141272040 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_f009e72b_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_141272040

// @f4 0x141272050
// `anonymous namespace'::GetCurrentWeaponQuickkey   favoritesmenu.cpp:157
namespace f4m_141272060 {
extern uint32_t BGSEquipIndex_DEFAULT;
extern void* pPlayer;

extern "C" void Actor_GetCurrentWeapon(void* manager, void* result, uint32_t type);
extern "C" uint32_t TESObjectREFR_GetInventoryItemStack(void* manager, void* result);
extern "C" void* TESObjectREFR_GetInventoryItem(void* manager, void* key);
extern "C" uint8_t BGSInventoryItem_GetQuickkeyIndex(void* object, uint32_t value);

struct RefCountedHandle_141272060
{
    virtual void unk00(uint32_t flags);
    long refCount;
};

struct LocalResult_141272060
{
    void* first;
    RefCountedHandle_141272060* second;
};

int GetCurrentWeaponQuickkey_f()
{
    LocalResult_141272060 result;
    int status = 12;

    Actor_GetCurrentWeapon(pPlayer, &result, BGSEquipIndex_DEFAULT);
    if (result.first != 0)
    {
        uint32_t key = TESObjectREFR_GetInventoryItemStack(pPlayer, &result);
        void* found = TESObjectREFR_GetInventoryItem(pPlayer, result.first);
        if (found != 0)
            status = (int8_t)BGSInventoryItem_GetQuickkeyIndex(found, key);
    }

    RefCountedHandle_141272060* handle = result.second;
    if (handle != 0 && _InterlockedDecrement(&handle->refCount) == 0)
        handle->unk00(1);

    return status;
}
}   // namespace f4m_141272060

// @f4 0x141272110
// <lambda_7ef4ad81b1c2379289e7459b1aa25a7f>::operator()   favoritesmenu.cpp:264
namespace f4m_141272120 {
extern "C" char ExtraDataList_GetQuickkeyIndex(void* self);
extern "C" void BGSInventoryInterface_SetQuickkeyIndex(void* a, void* b, uint16_t c, uint8_t d);
extern "C" void* DAT_1458d4980;

struct Cls_141272120 {
    int* unk00;
    void* unk08;
    uint16_t* unk10;
    uint8_t* unk18;
};

extern "C" bool lambda_7ef4ad81_op_call(Cls_141272120* self, void* arg)
{
    char result = ExtraDataList_GetQuickkeyIndex(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arg) + 0x18));
    int v = static_cast<int>(result);
    if (v == *self->unk00) {
        BGSInventoryInterface_SetQuickkeyIndex(DAT_1458d4980, self->unk08, *self->unk10, 0xfe);
        *self->unk18 = 1;
    }
    ++*self->unk10;
    return *self->unk18 == 0;
}
}   // namespace f4m_141272120

// @f4 0x141272190
// <lambda_2bdf1d2f340aa444c4f47a0c8eb1d37c>::operator()   favoritesmenu.cpp:280
namespace f4m_1412721a0 {
// src: PC_PDB_2019 0x1412721a0
// Clears the previous quickkey slot for an inventory stack and assigns a new quickkey index.

class BGSInventoryInterface
{
public:
    char GetQuickkeyIndex(const unsigned int& aHandleID, unsigned int aStackID);
    void SetQuickkeyIndex(const unsigned int& aHandleID, unsigned int aStackID, char aIndex);
};

extern BGSInventoryInterface* DAT_1458d4980;

struct QuickkeySlotArray
{
    uint32_t capacityAndFlags;
    uint32_t pad04;
    union
    {
        uint32_t* heapData;
        uint32_t localData[12];
    };

    uint32_t* Data()
    {
        return (capacityAndFlags & 0x80000000u) ? localData : heapData;
    }
};

struct FavoritesMenuData
{
    uint8_t pad00[0x1b0];
    QuickkeySlotArray quickkeySlots;
};

struct QuickkeyUpdateFunctor
{
    const unsigned int* pHandleID;
    FavoritesMenuData* pMenu;
    const char* pNewIndex;

    int lambda_2bdf1d2f_op_call(unsigned int auiStackID) const;
};

int QuickkeyUpdateFunctor::lambda_2bdf1d2f_op_call(unsigned int auiStackID) const
{
    unsigned int oldIndex = static_cast<unsigned int>(static_cast<int>(DAT_1458d4980->GetQuickkeyIndex(*pHandleID, auiStackID)));
    if (oldIndex <= 11)
    {
        pMenu->quickkeySlots.Data()[oldIndex] = 0xffffffffu;
    }
    DAT_1458d4980->SetQuickkeyIndex(*pHandleID, auiStackID, *pNewIndex);
    return 1;
}
}   // namespace f4m_1412721a0

// @f4 0x141272240
// <lambda_d420987bc5d86455ecdbce1765f58d89>::operator()   favoritesmenu.cpp:427
namespace f4m_141272250 {
namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint64_t data, uint32_t seed); // src: PC_PDB_2019 0x141b10830
}

// src: PC_PDB_2019, PipboyObject::GetPrimitiveMember key type
class BSFixedString {
public:
    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const char* data;
};

extern BSFixedString PipboyInventoryData_FavoriteKeySC;

// src: RTTI and the PipboyObject::GetPrimitiveMember<uint32_t> specialization
class PipboyValue {
public:
    virtual ~PipboyValue();

private:
    uintptr_t reserved0;
    uintptr_t reserved1;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    T value;
};

// src: reasoned names from the member lookup's bucket and collision chain
struct PipboyMember {
    BSFixedString key;
    PipboyValue* value;
};

struct PipboyMemberBucket {
    PipboyMember member;
    const PipboyMemberBucket* next;
};

struct PipboyMemberTable {
    struct Iterator {
        explicit Iterator(const PipboyMemberBucket* bucket = nullptr) : entry(bucket) {}

        bool operator!=(const Iterator& other) const { return entry != other.entry; }
        const PipboyMember* operator->() const { return &entry->member; }

        const PipboyMemberBucket* entry;
    };

    Iterator Find(const BSFixedString& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.data), 0);

        const PipboyMemberBucket* entry = buckets;
        if (!entry)
            return Iterator();

        // Q14: Widen the hash before applying the bucket mask.
        const size_t index = static_cast<size_t>(hash) & (bucketCount - 1);
        entry += index;
        if (!entry || !entry->next)
            return Iterator();

        Iterator found;
        do {
            if (entry->member.key == key) {
                found = Iterator(entry);
                break;
            }
        } while ((entry = entry->next) && entry != end);

        return found;
    }

    uintptr_t reserved0;
    uint32_t reserved1;
    uint32_t bucketCount;
    uint32_t freeCount;
    uint32_t freeOffset;
    const PipboyMemberBucket* end;
    uintptr_t allocatorState;
    const PipboyMemberBucket* buckets;
};

// src: RTTI
class PipboyObject : public PipboyValue {
public:
    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& key) const
    {
        const PipboyMemberTable::Iterator member = members.Find(key);
        if (member != PipboyMemberTable::Iterator())
            return static_cast<const PipboyPrimitiveValue<T>*>(member->value);
        return nullptr;
    }

private:
    PipboyMemberTable members;
};

// src: reasoned names from the ID comparison and the result assignment
struct FavoriteLookup {
    const uint32_t& itemId;
    const PipboyObject*& result;
};

// src: PC_PDB_2019 0x141272250
bool lambda_d420987b_op_call(const FavoriteLookup& capture, const PipboyObject* apEntry)
{
    const PipboyPrimitiveValue<uint32_t>* value = apEntry->GetPrimitiveMember<uint32_t>(PipboyInventoryData_FavoriteKeySC);
    if (value && value->value == capture.itemId)
        capture.result = apEntry;
    return capture.result == nullptr;
}
}   // namespace f4m_141272250

// @f4 0x141272310
// <lambda_298f7e052164680504a7b8cc5a141b62>::operator()   favoritesmenu.cpp:522
namespace f4m_141272320 {
// Game/Interface/Menus/FavoritesMenu.cpp
// FavoritesManager::DoesItemProvideComponentForFavoritedItem, local lambda body.

// src: PC_PDB_2019 0x141272320
// <lambda_298f7e052164680504a7b8cc5a141b62>::operator()
// (TESBoundObject const*, unsigned __int64)

struct TESBoundObject;

void BSCRC32_GenerateCRC(unsigned int* apuiCrc, unsigned __int64 aKey, unsigned int auiSeed);

// Key/value storage plus overflow chain of a scatter-table entry. // src: PDB 1.10.155
struct FavoriteComponentEntry
{
    const TESBoundObject* apForm;   // 0x00
    unsigned int uiCount;           // 0x08
    FavoriteComponentEntry* pNext;  // 0x10
};

// Scatter table of favorited components keyed by form. // src: PDB 1.10.155
struct FavoriteComponentTable
{
    char Reserved[0xC];
    unsigned int uiSize;                  // 0x0C
    unsigned int uiFree;                  // 0x10
    unsigned int uiLastFree;              // 0x14
    FavoriteComponentEntry* pTerminator;  // 0x18
    char Gap20[8];
    FavoriteComponentEntry* pTable;  // 0x28
};

// Favorites manager up to its favorited component table. // src: PDB 1.10.155
struct FavoriteComponentManager
{
    char Reserved[0x180];
    FavoriteComponentTable FavoritedComponents;  // 0x180
};

// Captured variables of the lambda. // src: PDB 1.10.155
struct DoesItemProvideComponentFunctor
{
    const FavoriteComponentManager* apManager;  // 0x00
    unsigned int* puiComponentFavCount;         // 0x08
    bool* pFoundComponent;                      // 0x10
};

int lambda_298f7e05_op_call(const DoesItemProvideComponentFunctor* apFunctor, const TESBoundObject* apComponent, unsigned __int64 aValue)
{
    unsigned int* puiFavCount = apFunctor->puiComponentFavCount;
    const FavoriteComponentTable* pTable = &apFunctor->apManager->FavoritedComponents;

    unsigned int uiHash;
    BSCRC32_GenerateCRC(&uiHash, (unsigned __int64)apComponent, 0);

    FavoriteComponentEntry* pFound = nullptr;
    if (pTable->pTable != nullptr)
    {
        FavoriteComponentEntry* pEntry = &pTable->pTable[uiHash & (unsigned __int64)(pTable->uiSize - 1)];
        if (pEntry != nullptr && pEntry->pNext != nullptr)
        {
        scan:
            if (pEntry->apForm == apComponent)
            {
                pFound = pEntry;
            }
            else
            {
                pEntry = pEntry->pNext;
                if (pEntry != nullptr && pEntry != pTable->pTerminator)
                    goto scan;
            }
        }
    }

    const bool bFound = pFound != nullptr;
    if (bFound)
    {
        *puiFavCount = pFound->uiCount;
        *apFunctor->pFoundComponent = bFound ? true : false;
    }

    return !*apFunctor->pFoundComponent;
}
}   // namespace f4m_141272320

// @f4 0x1412723e0
// <lambda_1cbf6be0ad5d3b69e3d41b09cd7271c9>::operator()   favoritesmenu.cpp:537
namespace f4m_1412723f0 {
void BGSSaveGameBuffer_SaveFormID(char*, void*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_1cbf6be0_op_call(char* p0, void* p1)
{
    char* v1 = *reinterpret_cast<char**>(p0);
    char* v2 = *reinterpret_cast<char**>(v1);
    BGSSaveGameBuffer_SaveFormID(v2, p1, 0);
    return 1;
}
}   // namespace f4m_1412723f0

// @f4 0x141272420
// <lambda_23b11a203f5671713ffa829e00cdeabf>::operator()   favoritesmenu.cpp:541
namespace f4m_141272430 {
// A growable byte buffer whose element cursor is a byte offset.  src: reasoned name
struct ByteBuffer {
    char pad00[0x08];
    char* data;         // +0x08
    uint32_t capacity;  // +0x10
    uint32_t count;     // +0x14
};

// The object holding the buffer pointer.  src: reasoned name
struct BufferOwner {
    ByteBuffer* buffer;   // +0x00
};

// The chunk appended before the value.  src: reasoned name
struct Chunk;

void BGSSaveGameBuffer_SaveFormID(ByteBuffer* buffer, Chunk* chunk, bool flag);
void BGSSaveGameBuffer_ExpandBuffer(ByteBuffer* buffer, uint32_t count);

// Appends the chunk and a 32-bit value.  src: reasoned name
int lambda_23b11a20_op_call(BufferOwner** self, Chunk** chunk, uint32_t* value)
{
    BGSSaveGameBuffer_SaveFormID((*self)->buffer, *chunk, false);

    uint32_t entry = *value;
    ByteBuffer* buffer = (*self)->buffer;

    uint32_t newCount = buffer->count + 4;
    if (newCount > buffer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(buffer, newCount);

    *(uint32_t*)(buffer->data + buffer->count) = entry;
    buffer->count = newCount;

    return 1;
}
}   // namespace f4m_141272430

// @f4 0x1412724b0
// <lambda_917479537c31b15b443b66a1869088ef>::operator()   favoritesmenu.cpp:589
namespace f4m_1412724c0 {
struct TableId;
void TableId_Lookup(TableId* id);   // src: symbol map (name as bound by the checker)

struct Holder_1412724c0
{
    int value;
};

struct Source_1412724c0
{
    uint64_t handle;    // 0x00
};

extern uint32_t hPlayer;
extern void* DAT_1458d4980;

uint32_t BGSInventoryItem_GetStackCount(Source_1412724c0* source);
int8_t BGSInventoryItem_GetQuickkeyIndex(Source_1412724c0* source, uint32_t index);
Holder_1412724c0* InventoryInterface_Handle_ctor(Holder_1412724c0* out, uint32_t* key, uint64_t handle);
void BGSInventoryInterface_SetQuickkeyIndex(void* manager, Holder_1412724c0* holder, uint32_t index, uint8_t flag);

struct Slots_1412724c0
{
    char pad00[0x90];
    uint64_t slot[12];      // 0x90
};

struct Equipper_1412724c0
{
    uint32_t* usedMask;         // 0x00
    Slots_1412724c0* slots;     // 0x08

    int lambda_91747953_op_call(Source_1412724c0* source);
};

int Equipper_1412724c0::lambda_91747953_op_call(Source_1412724c0* source)
{
    uint32_t count = BGSInventoryItem_GetStackCount(source);
    for (uint32_t i = 0; i < count; ++i)
    {
        int slot = BGSInventoryItem_GetQuickkeyIndex(source, i);
        if (slot == -1 || slot == -2)
            continue;
        uint32_t bit = 1u << slot;
        if (*usedMask & bit)
        {
            uint32_t key = hPlayer;
            Holder_1412724c0 tmp;
            BGSInventoryInterface_SetQuickkeyIndex(DAT_1458d4980, InventoryInterface_Handle_ctor(&tmp, &key, source->handle), i, 0xfe);
            TableId_Lookup((TableId*)&tmp);
        }
        else
        {
            *usedMask |= bit;
            uint64_t handle = source->handle;
            Slots_1412724c0* table = slots;
            for (int k = 0; k < 12; ++k)
                if (table->slot[k] == handle)
                    table->slot[k] = 0;
            if ((uint32_t)slot <= 11)
                table->slot[slot] = handle;
        }
    }
    return 1;
}
}   // namespace f4m_1412724c0

// @f4 0x141272a70
// <lambda_f02355a9202eb399ef9ea859a743d39a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141272a80 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_f02355a9_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141272a80

// @f4 0x141272af0
// <lambda_d00599393f7a5c7191ecbd219670d7bb>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141272b00 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_d0059939_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141272b00

// @f4 0x141272b70
// <lambda_88ae3bb1f55d9dca11cfc60c21d530b7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141272b80 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_88ae3bb1_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141272b80

// @f4 0x141272c00
// <lambda_41840e23bef78d2a526e427c7f6b6cc7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141272c10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_41840e23_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141272c10

// @f4 0x141272c50
// <lambda_41840e23bef78d2a526e427c7f6b6cc7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141272c60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_41840e23(ManagedObject* const& object)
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
}   // namespace f4m_141272c60

// @f4 0x141272cd0
// <lambda_71b9b4ca269aba778e3c5e42371f1c48>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141272ce0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_71b9b4ca_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141272ce0

// @f4 0x141272cf0
// <lambda_71b9b4ca269aba778e3c5e42371f1c48>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141272d00 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_71b9b4ca(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_141272d00

// @f4 0x141272d40
// <lambda_af817ee8ccd788b92381428cc0e0b4cf>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141272d50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_af817ee8_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141272d50

// @f4 0x141272d90
// <lambda_af817ee8ccd788b92381428cc0e0b4cf>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141272da0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_af817ee8(ManagedObject* const& object)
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
}   // namespace f4m_141272da0

// @f4 0x141272e10
// <lambda_e07637ce7e62874f8ac184a156765997>::operator()   aiprocess.h:1441
namespace f4m_141272e20 {
struct EntryFilter141272e20 { const uint8_t* acceptedType; void** receiver; };
void BSTArray_Add(void* receiver, const void* const* entry);

int lambda_e07637ce_op_call(const EntryFilter141272e20* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_Add(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_141272e20

// @f4 0x141272e50
// <lambda_4712f1c6524c96c7c284fd5b19f5047f>::operator()   aiprocess.h:1453
namespace f4m_141272e60 {
void BSTArray_Add_2(void* apArg1);

int lambda_4712f1c6_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_141272e60

// @f4 0x141272f40
// <lambda_59bd0590f6d5f25df5fec5803a2adc1c>::operator()   aiprocess.h:1441
namespace f4m_141272f50 {
struct Form_141272f50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_141272f50
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_141272f50** form);

struct Functor_141272f50
{
    const uint8_t* formType;
    Collector_141272f50** collector;

    uint32_t operator()(Form_141272f50** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_59bd0590_op_call(Functor_141272f50* self, Form_141272f50** form)
{
    return (*self)(form);
}
}   // namespace f4m_141272f50

// @f4 0x141272f70
// BSCRC32::CRC<TESBoundObject const *>   bscrc32.h:107
namespace f4m_141272f80 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_141272f80

// @f4 0x141272f90
// BSCRC32::CRC<TESBoundObject const *>   bscrc32.h:96
namespace f4m_141272fa0 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_141272fa0

// @f4 0x141272fb0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *,BGSConstructibleObject const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>,BSTScatt   bstscattertable.h:606
namespace f4m_141272fc0 {
struct ScatterTableEntry141272fc0
{
    uint64_t key;
    ScatterTableEntry141272fc0* next;
};

struct ScatterTable141272fc0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141272fc0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove_141272fc0(ScatterTable141272fc0* table, ScatterTableEntry141272fc0* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141272fc0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141272fc0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry141272fc0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141272fc0

// @f4 0x141273070
// BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject const *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:606
namespace f4m_141273080 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_141273080(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141273080

// @f4 0x141273140
// BSTArray<PipboyObject *,BSTArrayHeapAllocator>::ForEach<<lambda_0449f1fcb2ff5ba47bdbc6c119f73364> >   bstarray.h:712
namespace f4m_141273150 {
extern "C" int lambda_eaef85d2_op_call(void* functorFunc, void* element);

// BSTArray<PipboyObject*, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct PipboyObjectArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    char* begin() const
    {
        char* p = nullptr;
        if (base.size != 0)
            p = (char*)allocator.data;
        return p;
    }

    char* end() const
    {
        char* p = nullptr;
        if (base.size != 0)
            p = (char*)allocator.data + 8 * (uint64_t)base.size;
        return p;
    }
};

// src: PDB 1.10.155  BSTArray<PipboyObject*, BSTArrayHeapAllocator>::ForEach<lambda>
int BSTArray_ForEach_2(PipboyObjectArray* self, void* functor)
{
    char* pBuffer = self->begin();
    char* end = self->end();
    if (pBuffer != end)
    {
        int result;
        do
        {
            result = lambda_eaef85d2_op_call(*(void**)functor, *(void**)pBuffer);
            if (result != 1)
                break;
            pBuffer += 8;
        } while (pBuffer != end);
        return result;
    }
    return 1;
}
}   // namespace f4m_141273150

// @f4 0x1412731b0
// BSTSetBase<BSTSetTraits<BGSConstructibleObject const *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_1cbf6be0ad5d3b69e3d41b09cd7271c9> >   bstset.h:102
namespace f4m_1412731c0 {
class BGSConstructibleObject : public TESForm
{
};


namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

// A set stores only the key.
struct BSTSetKeyValuePolicy
{
};
template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy>
{
    Key kKey;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
public:
    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Key, template <class> class HashPolicy, template <class> class Allocator>
struct BSTSetTraits
{
    typedef Key key_type;
    typedef BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, HashPolicy<Key>, Allocator<BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> >, 8> table_traits;
};

// The scatter table sits at +8 (two empty bases before it).
template <class Traits>
class BSTSetBase : public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>, public BSTSetKeyValuePolicy,
                   public BSTScatterTableBase<typename Traits::table_traits>
{
public:
    typedef BSTScatterTableBase<typename Traits::table_traits> table_type;

    // Adapts a key-only functor for ForEachImpl.
    template <class F>
    struct SetForEachConstShimFunctor
    {
        BSContainer::ForEachResult operator()(const typename Traits::key_type& arKey) const { return (*pFunctor)(arKey); }
        const F* pFunctor;
    };

    template <class F>
    __forceinline void ForEach(const F& arFunctor) const
    {
        SetForEachConstShimFunctor<F> kShim = {&arFunctor};
        this->ForEachImpl(kShim);
    }
};



class BGSSaveGameBuffer
{
public:
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);
};

// The lambda passed to ForEach (captures the buffer by reference): save every recipe's form ID.
struct SaveRecipeFunctor
{
    BSContainer::ForEachResult operator()(const BGSConstructibleObject* const& arpRecipe) const
    {
        rpSaveGameBuffer->SaveFormID(arpRecipe, 0);
        return BSContainer::kContinue;
    }
    BGSSaveGameBuffer*& rpSaveGameBuffer;
};

typedef BSTSetBase<BSTSetTraits<const BGSConstructibleObject*, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> > TargetSet;

// BSTSetBase<...>::ForEach<SaveRecipeFunctor>; a lambda type cannot be named in a matching symbol, so the instantiation is written out here.
// src: PC_PDB_2019 0x1412731c0
void BSTSetBase_ForEach(const TargetSet* apSet, const SaveRecipeFunctor& arFunctor)
{
    apSet->ForEach(arFunctor);
}
}   // namespace f4m_1412731c0

// @f4 0x141273260
// BSTArray<unsigned int,BSTArrayHeapAllocator>::ForEach<<lambda_2bdf1d2f340aa444c4f47a0c8eb1d37c> >   bstarray.h:712
namespace f4m_141273270 {
struct IntArray_141273270
{
    int32_t* data;                  
    uint64_t unk08;                 
    uint32_t count;                 

    int32_t* begin() const
    {
        if (!count)
            return 0;
        return data;
    }

    int32_t* end() const
    {
        if (!count)
            return 0;
        return data + count;
    }
};

struct FlagArray_141273270
{
    uint8_t unk00[0x1b0];           
    uint32_t capacityAndStorage;    
    union
    {
        int32_t* heapSlots;         
        int32_t inlineSlots[2];     
    };                              

    int32_t* slots()
    {
        if (capacityAndStorage & 0x80000000)
            return inlineSlots;
        return heapSlots;
    }
};

struct Context_141273270
{
    void* unk00;                         
    FlagArray_141273270* flags;          
    uint8_t* mode;                       
};

extern void* DAT_1458d4980;

int8_t BGSInventoryInterface_GetQuickkeyIndex(void* global, void* object, int32_t value);
void BGSInventoryInterface_SetQuickkeyIndex(void* global, void* object, int32_t value, uint8_t mode);

int BSTArray_ForEach(IntArray_141273270* self, Context_141273270* context)
{
    int32_t* it = self->begin();
    int32_t* end = self->end();
    for (; it != end; ++it)
    {
        int32_t value = *it;
        int8_t code = BGSInventoryInterface_GetQuickkeyIndex(DAT_1458d4980, context->unk00, value);
        if ((uint32_t)code <= 0xb)
        {
            context->flags->slots()[(uint32_t)code] = -1;
        }
        BGSInventoryInterface_SetQuickkeyIndex(DAT_1458d4980, context->unk00, value, *context->mode);
    }
    return 1;
}
}   // namespace f4m_141273270

// @f4 0x141273320
// BSTArray<PipboyObject *,BSTArrayHeapAllocator>::ForEach<<lambda_4304d6ca70c2311906dadaf80c362e9c> >   bstarray.h:712
namespace f4m_141273330 {
// The callback tested for each element; returns 1 when the element passes.
int lambda_d420987b_op_call(void* value, void* element);

// An array of pointers with the engine's begin()/end() accessors.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int BSTArray_ForEach_3(PointerArray* array, void** value) {
    int result = 1;
    for (void* element : *array) {
        result = lambda_d420987b_op_call(*value, element);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_141273330

// @f4 0x141273390
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_917479537c31b15b443b66a1869088ef> >   bstarray.h:712
namespace f4m_1412733a0 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t lambda_91747953_op_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_4(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = lambda_91747953_op_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1412733a0

// @f4 0x141273400
// BGSInventoryList::ForEach<<lambda_917479537c31b15b443b66a1869088ef> >   bgsinventorylist.h:151
namespace f4m_141273410 {
void BSReadWriteLock_LockForRead(BSSpinLock* lock); // lock
void BSReadWriteLock_UnlockRead(BSSpinLock* lock); // unlock

// Holds a spin lock until released.
struct Locker_141273410
{
    Locker_141273410(BSSpinLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    void Release()
    {
        if (lock)
        {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSSpinLock* lock;
};

struct Item_141273410;

struct List_141273410
{
    void BSTArray_ForEach_4(Item_141273410* item);
};

struct Owner_141273410
{
    void BGSInventoryList_ForEach(Item_141273410* item);

    uint8_t        unk00[0x58];
    List_141273410 items; // 0x58
    uint8_t        unk59[0x1F];
    BSSpinLock     lock;  // 0x78
};

// Adds the item to the list under the lock.
void Owner_141273410::BGSInventoryList_ForEach(Item_141273410* item)
{
    Locker_141273410 locker(&lock);
    items.BSTArray_ForEach_4(item);
    locker.Release();
}
}   // namespace f4m_141273410

// @f4 0x141273450
// TESContainer::ForEachContainerObject<<lambda_11cf885d4b2bbbb04946f6efb755549f> >   tescontainer.h:183
namespace f4m_141273460 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t lambda_91747953_op_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = lambda_91747953_op_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_141273460

// @f4 0x1412734e0
// BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:1505
namespace f4m_1412734f0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The buffer a save game is written to.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (the
// data at +8, its capacity at +0x10, the bytes written at +0x14)
class BGSSaveGameBuffer {
public:
    // BGSSaveGameBuffer::SaveFormID  // src: modding community (Buffout 4 PDB)
    void BGSSaveGameBuffer_SaveFormID_2(uint32_t formID, uint32_t flags);
    // BGSSaveGameBuffer::SaveFormID  // src: modding community (Buffout 4 PDB)
    void BGSSaveGameBuffer_SaveFormID(TESForm* form, uint32_t flags);
    // BGSSaveGameBuffer::ExpandBuffer  // src: modding community (Buffout 4 PDB)
    void BGSSaveGameBuffer_ExpandBuffer(uint32_t size);

    // Writes one value.  src: modding community (Buffout 4 PDB, name)
    template <class T>
    void SaveSimpleData(T value)
    {
        uint32_t newSize = size + sizeof(T);
        if (newSize > capacity) {
            BGSSaveGameBuffer_ExpandBuffer(newSize);
        }
        *reinterpret_cast<T*>(data + size) = value;
        size = newSize;
    }

    uint64_t pad00;
    char* data;
    uint32_t capacity;
    uint32_t size;
};

// An object with bounds.  src: RTTI
class TESBoundObject : public TESForm {
};

// A hash table: objects to counts.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class CountTable {
public:
    struct Entry {
        TESBoundObject* key;
        uint32_t value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_23b11a203f5671713ffa829e00cdeabf_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_23b11a203f5671713ffa829e00cdeabf_: saves each key with its count (its type has no name in C++).
struct SaveCounts {
    BSContainer::ForEachResult operator()(TESBoundObject*& key, uint32_t& count)
    {
        buffer->BGSSaveGameBuffer_SaveFormID(key, 0);
        buffer->SaveSimpleData(count);
        return BSContainer::kContinue;
    }

    BGSSaveGameBuffer*& buffer;
};

// Calls the functor on each used entry until it says to stop.
template <>
void CountTable::BSTScatterTableBase_ForEachImpl<SaveCounts>(SaveCounts& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1412734f0

// @f4 0x1412735d0
// BSTScatterTableBase<BSTScatterTableTraits<BGSConstructibleObject const *,BGSConstructibleObject const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>,BSTScatter   bstscattertable.h:1505
namespace f4m_1412735e0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI
class TESForm;

// A recipe for crafting.  src: RTTI
class BGSConstructibleObject;

// The buffer a save game is written to.  src: modding community (Buffout 4 PDB, name)
class BGSSaveGameBuffer {
public:
    // BGSSaveGameBuffer::SaveFormID  // src: modding community (Buffout 4 PDB)
    void BGSSaveGameBuffer_SaveFormID(TESForm* form, uint32_t flags);
};

// src: RTTI
class TESForm {
};

// src: RTTI
class BGSConstructibleObject : public TESForm {
};

// A hash table: a set of recipes.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class RecipeSet {
public:
    struct Entry {
        BGSConstructibleObject* key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<BGSConstructibleObject*,BSTScatterTableDefaultHashPoli  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_2(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_1cbf6be0ad5d3b69e3d41b09cd7271c9_: saves the form id of each recipe (its type has no name in C++).
struct SaveRecipes {
    void operator()(BGSConstructibleObject* recipe) const
    {
        buffer->BGSSaveGameBuffer_SaveFormID(recipe, 0);
    }

    BGSSaveGameBuffer*& buffer;
};

// BSTSetBase<...>::SetForEachConstShimFunctor: calls a set functor that returns nothing.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachConstShimFunctor {
    BSContainer::ForEachResult operator()(BGSConstructibleObject* const& key)
    {
        functor(key);
        return BSContainer::kContinue;
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void RecipeSet::BSTScatterTableBase_ForEachImpl_2<SetForEachConstShimFunctor<SaveRecipes>>(SetForEachConstShimFunctor<SaveRecipes>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1412735e0

// @f4 0x141273700
// PipboyInventoryData::ForEachItem<<lambda_d420987bc5d86455ecdbce1765f58d89> >   pipboyinventorydata.h:444
namespace f4m_141273710 {
class Item;

class ItemVisitor
{
public:
    uint32_t lambda_d420987b_op_call(Item* item);
};

class ItemArray
{
public:
    void PipboyInventoryData_ForEachItem(ItemVisitor* visitor);

    uint8_t unknown000[0x150];
    Item** items;
    uint8_t unknown158[0x8];
    uint32_t count;
};

void ItemArray::PipboyInventoryData_ForEachItem(ItemVisitor* visitor)
{
    Item** begin = count == 0 ? 0 : items;
    Item** end = count == 0 ? 0 : items + count;
    for (Item** element = begin; element != end; ++element)
    {
        uint32_t result = visitor->lambda_d420987b_op_call(*element);
        if (result != 1)
            break;
    }
}
}   // namespace f4m_141273710

// @f4 0x141273770
// PipboyInventoryData::ForEachItem<<lambda_eaef85d283fa556c9c45e047921135dd> >   pipboyinventorydata.h:444
namespace f4m_141273780 {
class Item;

class ItemVisitor
{
public:
    uint32_t lambda_eaef85d2_op_call(Item* item);
};

class ItemArray
{
public:
    void PipboyInventoryData_ForEachItem_2(ItemVisitor* visitor);

    uint8_t unknown000[0x150];
    Item** items;
    uint8_t unknown158[0x8];
    uint32_t count;
};

void ItemArray::PipboyInventoryData_ForEachItem_2(ItemVisitor* visitor)
{
    Item** begin = count == 0 ? 0 : items;
    Item** end = count == 0 ? 0 : items + count;
    for (Item** element = begin; element != end; ++element)
    {
        uint32_t result = visitor->lambda_eaef85d2_op_call(*element);
        if (result != 1)
            break;
    }
}
}   // namespace f4m_141273780

// @f4 0x1412737e0
// BGSTypedFormValuePair::ForEachPair<<lambda_298f7e052164680504a7b8cc5a141b62> >   tesform.h:1571
namespace f4m_1412737f0 {
extern "C" int lambda_298f7e05_op_call(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!lambda_298f7e05_op_call(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_1412737f0

// @f4 0x141273850
// BGSInventoryItem::ForEachStack<<lambda_7ef4ad81b1c2379289e7459b1aa25a7f> >   bgsinventoryitem.h:265
namespace f4m_141273860 {
struct ListedForm
{
};

struct ListedFormNode
{
    char pad00[0x10];
    ListedFormNode* next;
    ListedForm* form;
};

struct ListedFormIndexSearch
{
    int* targetType;
    void* owner;
    uint16_t* index;
    bool* found;
};

struct ListedFormList
{
    void* vtbl;
    ListedFormNode* head;

    int VisitForType(ListedFormIndexSearch* search);
};

extern void* DAT_1458d4980;
int8_t ExtraDataList_GetQuickkeyIndex(ListedForm* form);
void BGSInventoryInterface_SetQuickkeyIndex(void* manager, void* owner, uint16_t index, uint8_t mode);

// src: reasoned name (walks the list until a form of the requested type is found)
int ListedFormList::VisitForType(ListedFormIndexSearch* search)
{
    int result = 1;
    ListedFormNode* node = head;
    while (result == 1 && node) {
        ListedForm* form = node->form;
        if (ExtraDataList_GetQuickkeyIndex(form) == *search->targetType) {
            BGSInventoryInterface_SetQuickkeyIndex(DAT_1458d4980, search->owner, *search->index, 0xfe);
            *search->found = true;
        }
        ++*search->index;
        node = node->next;
        result = *search->found == false;
    }
    return result;
}
}   // namespace f4m_141273860

// @f4 0x1412738d0
// BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject const *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:342
namespace f4m_1412738e0 {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->value;
    }
    return ok;
}
}   // namespace f4m_1412738e0

// @f4 0x1412739a0
// BSTScatterTableBase<BSTScatterTableTraits<BGSConstructibleObject const *,BGSConstructibleObject const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>,BSTScatter   bstscattertable.h:962
namespace f4m_1412739b0 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1412739b0

// @f4 0x141273a60
// BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:962
namespace f4m_141273a70 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_2(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_141273a70

// @f4 0x141273b20
// BGSLoadGameBuffer::LoadFormID<BGSComponent const >   bgsloadgamebuffer.h:123
namespace f4m_141273b30 {
// src: RTTI
class BGSComponent : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSComponent; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_2(Reader* reader, BGSComponent** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSComponent*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace f4m_141273b30

// @f4 0x141273b80
// BGSLoadGameBuffer::LoadFormID<BGSConstructibleObject>   bgsloadgamebuffer.h:123
namespace f4m_141273b90 {
// src: RTTI
class BGSConstructibleObject : public TESForm
{
};

struct Reader_141273b90
{
    bool BGSLoadGameBuffer_LoadFormID(uint32_t* formID); // reads a form ID
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID); // looks a form up by ID

// Reads a form ID and resolves it to a constructible object; returns whether the read succeeded.
bool BGSLoadGameBuffer_LoadFormID_3(Reader_141273b90* reader, BGSConstructibleObject** object)
{
    uint32_t formID = 0;
    bool result = reader->BGSLoadGameBuffer_LoadFormID(&formID);
    *object = dynamic_cast<BGSConstructibleObject*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace f4m_141273b90

// @f4 0x141273be0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *,BGSConstructibleObject const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>,BSTScatt   bstscattertable.h:438
namespace f4m_141273bf0 {
struct ScatterEntry_1403e6220 {
    uint64_t key;
    ScatterEntry_1403e6220* next;

    ScatterEntry_1403e6220(const uint64_t& newKey, ScatterEntry_1403e6220* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_1403e6220;
extern ScatterEntry_1403e6220* BSTScatterTableKernel_GetNewEntry(ScatterTable_1403e6220* table, ScatterEntry_1403e6220* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1403e6220 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1403e6220* sentinel;

    bool BSTScatterTableKernel_SetAt_2(ScatterEntry_1403e6220* entries, uint32_t hash, const uint64_t* key, const uint64_t* unusedVal);
};

// src: PC_PDB_2019 0x1403e6220
bool ScatterTable_1403e6220::BSTScatterTableKernel_SetAt_2(ScatterEntry_1403e6220* entries, uint32_t hash, const uint64_t* key, const uint64_t* unusedVal) {
    bool result = false;
    if (entries) {
        ScatterEntry_1403e6220* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1403e6220(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1403e6220* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1403e6220* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1403e6220* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1403e6220(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1403e6220), entry, sizeof(ScatterEntry_1403e6220));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1403e6220(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141273bf0

// @f4 0x141273d10
// BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject const *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:438
namespace f4m_141273d20 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_141273d20

// @f4 0x141273e80
// BSTScatterTableBase<BSTScatterTableTraits<BGSConstructibleObject const *,BGSConstructibleObject const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>,BSTScatter   bstscattertable.h:1058
namespace f4m_141273e90 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_141273e90

// @f4 0x141273f10
// BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:1058
namespace f4m_141273f20 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_141273f20

// @f4 0x141273fa0
// BSTArray<int,BSTSmallArrayHeapAllocator<48> >::BSTArray<int,BSTSmallArrayHeapAllocator<48> >   bstarray.inl:72
namespace f4m_141273fb0 {
void BSTArrayBase_ctor(char*);
uint8_t BSTArrayBase_InitialReserve(char*, void*, uint32_t, uint32_t);
extern char DAT_142c5bf48[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTArray_ctor(char* arg0, uint32_t arg1, uint32_t arg2)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    *reinterpret_cast<uint32_t*>(arg0) = 0x80000000;
    BSTArrayBase_ctor((arg0 + 0x38));
    uint32_t value2 = arg1 > arg2 ? arg1 : arg2;
    out1.f0 = DAT_142c5bf48;
    *reinterpret_cast<uint32_t*>((arg0 + 0x38)) = 0;
    out1.f8 = arg0;
    uint8_t result3 = BSTArrayBase_InitialReserve((arg0 + 0x38), &out1, value2, 4);
    if (result3 != 0) {
        if (arg2 != 0) {
            *reinterpret_cast<uint32_t*>((arg0 + 0x38)) = arg2;
        }
    }
    return arg0;
}
}   // namespace f4m_141273fb0

// @f4 0x141274030
// BSTArray<BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141274040 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor_2(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_141274040

// @f4 0x1412740b0
// BSTEventSource<FavoriteMgr_Events::ComponentFavoriteEvent>::BSTEventSource<FavoriteMgr_Events::ComponentFavoriteEvent>   bstevent.h:126
namespace f4m_1412740c0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists1412740C0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1412740C0();
};

// Starts unlocked with empty lists.
LockedLists1412740C0::LockedLists1412740C0() : flag(false)
{
}
}   // namespace f4m_1412740c0

// @f4 0x141274350
// BSTSmallArray<int,12>::BSTSmallArray<int,12>   bstsmallarray.inl:154
namespace f4m_141274360 {
void BSTArray_ctor(void* apThis);

void* BSTSmallArray_ctor(void* apThis)
{
	BSTArray_ctor(apThis);
	return apThis;
}
}   // namespace f4m_141274360

// @f4 0x141274380
// TMenuFactory<FavoritesMenu,&g_pFavoritesMenuNameA>::TMenuFactory<FavoritesMenu,&g_pFavoritesMenuNameA>   tmenufactory.h:39
namespace f4m_141274390 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the FavoritesMenu creator with the UI, creating the UI on first use.  src: STRING "FavoritesMenu"
Registration* TMenuFactory_ctor(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    UI_RegisterMenu(DAT_1458d0898, "FavoritesMenu", TMenuFactory_CreateMenu, argument);
    return registration;
}
}   // namespace f4m_141274390

// @f4 0x141274410
// BSTArray<int,BSTSmallArrayHeapAllocator<48> >::~BSTArray<int,BSTSmallArrayHeapAllocator<48> >   bstarray.inl:155
namespace f4m_141274420 {
// BSTArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141274420 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141274420 {
    void BSTArray_dtor();

    SmallArrayAllocator_141274420 allocator;  // 00
    BSTArrayBase              base;       // 38
};

void SmallArray_141274420::BSTArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_141274420

// @f4 0x141274450
// BSTArray<BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141274460 {
struct BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEvent;  // BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEventPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141274460

// @f4 0x1412744e0
// BSTEventSource<FavoriteMgr_Events::ComponentFavoriteEvent>::~BSTEventSource<FavoriteMgr_Events::ComponentFavoriteEvent>
namespace f4m_1412744f0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_1412744f0

// @f4 0x1412745c0
// BSTScatterTableBase<BSTScatterTableTraits<BGSConstructibleObject const *,BGSConstructibleObject const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>,BSTScatter   bstscattertable.h:1024
namespace f4m_1412745d0 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_2(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_1412745d0

// @f4 0x141274680
// BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:1024
namespace f4m_141274690 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_2(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_141274690

// @f4 0x141274810
// BSTSmallArray<int,12>::~BSTSmallArray<int,12>
namespace f4m_141274820 {
// BSTSmallArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141274820 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141274820 {
    void BSTSmallArray_dtor();

    SmallArrayAllocator_141274820 allocator;  // 00
    BSTArrayBase              base;       // 38
};

void SmallArray_141274820::BSTSmallArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_141274820

// @f4 0x141274970
// BSTSetBase<BSTSetTraits<BGSConstructibleObject const *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<<lambda_1cbf6be0ad5d3b69e3d41b09cd7271c9> >::operato   bstset.h:155
namespace f4m_141274980 {
void BGSSaveGameBuffer_SaveFormID(char*, void*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t BSTSetBase_SetForEachConstShimFunctor_op_call(char* p0, char* p1)
{
    char* v1 = *reinterpret_cast<char**>(p0);
    char* v2 = *reinterpret_cast<char**>(p1);
    char* v3 = *reinterpret_cast<char**>(v1);
    char* v4 = *reinterpret_cast<char**>(v3);
    BGSSaveGameBuffer_SaveFormID(v4, v2, 0);
    return 1;
}
}   // namespace f4m_141274980

// @f4 0x1412749f0
// BSTScatterTableEntry<BGSConstructibleObject const *,BGSConstructibleObject const *,BSTSetKeyValuePolicy>::`scalar deleting destructor'
namespace f4m_141274a00 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141274a00

// @f4 0x141274a40
// BSTScatterTableEntry<TESBoundObject const *,unsigned int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141274a50 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_destructor_2(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_141274a50

// @f4 0x141274a90
// FavoritesManager::`scalar deleting destructor'
namespace f4m_141274aa0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FavoritesManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* FavoritesManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    FavoritesManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_141274aa0

// @f4 0x141274af0
// FavoritesMenu::`scalar deleting destructor'
namespace f4m_141274b00 {
extern "C" void FavoritesMenu_dtor(void *obj);

struct AllocatorStub
{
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
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FavoritesMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::FavoritesMenu_scalar_deleting_destructor(unsigned int flag)
{
    FavoritesMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_141274b00

// @f4 0x141274b40
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *,BGSConstructibleObject const *,BSTSetKeyValuePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_141274b50 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141274b50

// @f4 0x141274b90
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject const *,unsigned int,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141274ba0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_2(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141274ba0

// @f4 0x141274c60
// BSTArray<int,BSTSmallArrayHeapAllocator<48> >::Clear   bstarray.inl:1188
namespace f4m_141274c70 {
struct InlineBufferString
{
    uint32_t sizeAndFlags;
    uint32_t pad04;
    char* heapData;
    char padding10[0x28];
    uint32_t length;

    const char* GetData() const { return (sizeAndFlags & 0x80000000) ? reinterpret_cast<const char*>(&heapData) : heapData; }
    void Clear(bool release);
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(InlineBufferString* str);

// src: reasoned name (empties the buffer, optionally releasing its storage)
void InlineBufferString::Clear(bool release)
{
    if (GetData()) {
        if (release)
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        length = 0;
    }
}
}   // namespace f4m_141274c70

// @f4 0x141274ca0
// BSTArray<BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141274cb0 {
struct BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEvent;  // BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>

// BSTArray<BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141274cb0

// @f4 0x141274e00
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSConstructibleObject const *,BGSConstructibleObject const *,BSTSetKeyValuePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_141274e10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141274e10

// @f4 0x141274e40
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject const *,unsigned int,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141274e50 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141274e50

// @f4 0x141274f70
// BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject const *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:301
namespace f4m_141274f80 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_141274f80

// @f4 0x141274fd0
// BSTScatterTableBase<BSTScatterTableTraits<BGSConstructibleObject const *,BGSConstructibleObject const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>,BSTScatter   bstscattertable.h:1133
namespace f4m_141274fe0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct _141274fe0_Entry {
    uint64_t val;
    _141274fe0_Entry* next;
};

struct _141274fe0_Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    _141274fe0_Entry* sentinel;
    uint64_t f18;
    _141274fe0_Entry* entries;

    // Looks up a 64-bit key in the scatter table and stores it on hit.
    // src: reasoned name
    bool Find_141274fe0(const uint64_t* key, uint64_t* out);
};

bool _141274fe0_Table::Find_141274fe0(const uint64_t* key, uint64_t* out) {
    uint32_t h;
    BSCRC32_GenerateCRC(&h, *key, 0);
    _141274fe0_Entry* found = 0;
    if (entries) {
        _141274fe0_Entry* cur = &entries[h & (capacity - 1)];
        if (cur && cur->next) {
            uint64_t k = *key;
            do {
                if (cur->val == k) {
                    found = cur;
                    break;
                }
                cur = cur->next;
            } while (cur && cur != sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *out = found->val;
    }
    return ok;
}
}   // namespace f4m_141274fe0

// @f4 0x141275060
// BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:1133
namespace f4m_141275070 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_141275070

// @f4 0x141275100
// BSTSetBase<BSTSetTraits<BGSConstructibleObject const *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::GetIsElement   bstset.h:68
namespace f4m_141275110 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_141275110 { uint64_t key; ScatterEntry_141275110* next; };

struct ScatterTable_141275110 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_141275110* sentinel;
    uint8_t pad18[8];
    ScatterEntry_141275110* entries;

    __forceinline ScatterEntry_141275110* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_141275110* result = 0;
        if (entries) {
            ScatterEntry_141275110* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_141275110 {
    uint8_t pad0[0x8];
    ScatterTable_141275110 table;
};

// src: reasoned name (hash-set membership test)
bool ScatterSetContains_141275110(Owner_141275110* owner, const uint64_t& key)
{
    return owner->table.find(key) ? true : false;
}
}   // namespace f4m_141275110

// @f4 0x141275190
// BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *,BGSConstructibleObject const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>,BSTScatt   bstscattertable.h:236
namespace f4m_1412751a0 {
struct HashEntry_1412751a0
{
    uint64_t value;     // 00
    HashEntry_1412751a0* next;    // 08
};

struct HashTable_1412751a0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1412751a0* BSTScatterTableKernel_GetNewEntry(HashTable_1412751a0* table, HashEntry_1412751a0* entries)
{
    HashEntry_1412751a0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1412751a0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1412751a0

// @f4 0x1412751e0
// BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject const *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:236
namespace f4m_1412751f0 {
// BSTScatterTableEntry<TESBoundObject*, uint>: one slot of the hash table.
struct TESBoundObjectUintEntry {
    void* key;
    uint32_t value;
    TESBoundObjectUintEntry* next;
};

// BSTScatterTableKernel for keys TESBoundObject* and values uint: the counts of a hash table.
struct TESBoundObjectUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESBoundObjectUintEntry* GetNewEntry(TESBoundObjectUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESBoundObjectUintEntry* TESBoundObjectUintEntryKernel::GetNewEntry(TESBoundObjectUintEntry* entries)
{
    TESBoundObjectUintEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1412751f0

// @f4 0x141275280
// BSTScatterTableDefaultHashPolicy<TESBoundObject const *>::Hash   bstscattertable.h:1634
namespace f4m_141275290 {
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_141275290

// @f4 0x141275340
// BSTArray<int,BSTSmallArrayHeapAllocator<48> >::InitialReserve   bstarray.inl:1486
namespace f4m_141275350 {
extern const void* const DAT_142c5bf48[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveInlineArrayFor4ByteEntries_141275350(uint8_t* fields, uint32_t count) {
    const void* callback[] = {DAT_142c5bf48, fields};
    return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(fields + 0x38), callback, count, 0x4);
}
}   // namespace f4m_141275350

// @f4 0x141275380
// BSTArray<int,BSTSmallArrayHeapAllocator<48> >::InitialSetup   bstarray.inl:1495
namespace f4m_141275390 {
extern const void* const DAT_142c5bf48[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveInlineArrayFor4ByteEntries(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x38);
    entries->size = 0;
    const void* callback[] = {DAT_142c5bf48, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0x4) && count) {
        entries->size = count;
    }
}
}   // namespace f4m_141275390

// @f4 0x141275420
// BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *,BGSConstructibleObject const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>,BSTScatt   bstscattertable.h:148
namespace f4m_141275430 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_141275430

// @f4 0x141275430
// BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject const *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:148
namespace f4m_141275440 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_141275440

// @f4 0x141275440
// BSTEventSource<FavoriteMgr_Events::ComponentFavoriteEvent>::Notify   bstevent.h:207
namespace f4m_141275450 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141275450Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown141275450Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent141275450;
class Unknown141275450;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141275450 {
public:
    virtual ~UnknownSink141275450();
    virtual int ProcessEvent(const UnknownEvent141275450* event, Unknown141275450* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141275450 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141275450*> sinks;
    BSTArray<UnknownSink141275450*> pendingRegisters;
    BSTArray<UnknownSink141275450*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent141275450* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141275450::BSTEventSource_Notify(const UnknownEvent141275450* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_141275450

// @f4 0x141275780
// UserEvents::QQuickkey10   usereventdefines.h:180
namespace f4m_141275790 {
extern int DAT_145adb798;
extern unsigned char DAT_145adb790[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QQuickkey10_2_destroy_Quickkey10Str();

void* UserEvents_QQuickkey10()
{
    if ((DAT_145adb798 & 1) == 0)
    {
        DAT_145adb798 = DAT_145adb798 | 1;
        BSFixedString_ctor(DAT_145adb790, "Quickkey10");
        atexit_f(QQuickkey10_2_destroy_Quickkey10Str);
    }
    return DAT_145adb790;
}
}   // namespace f4m_141275790

// @f4 0x1412757e0
// UserEvents::QQuickkey11   usereventdefines.h:181
namespace f4m_1412757f0 {
extern int DAT_145adb7a8;
extern unsigned char DAT_145adb7a0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QQuickkey11_2_destroy_Quickkey11Str();

void* UserEvents_QQuickkey11()
{
    if ((DAT_145adb7a8 & 1) == 0)
    {
        DAT_145adb7a8 = DAT_145adb7a8 | 1;
        BSFixedString_ctor(DAT_145adb7a0, "Quickkey11");
        atexit_f(QQuickkey11_2_destroy_Quickkey11Str);
    }
    return DAT_145adb7a0;
}
}   // namespace f4m_1412757f0

// @f4 0x141275840
// UserEvents::QQuickkey12   usereventdefines.h:182
namespace f4m_141275850 {
// The quick-key manager is held in static storage; the companion word records whether it
// has been set up (bit 0). The name hint comes from the "Quickkey12" literal passed at init.
struct QuickKeyStorage {
    void BSFixedString_ctor(const char* name);
    void* vftable;
};
extern QuickKeyStorage DAT_145adb7b0;
extern uint32_t DAT_145adb7b8;
extern void* QQuickkey12_2_destroy_Quickkey12Str;
void atexit_f(void* target);

// Returns the shared manager, creating and registering it on first use.
QuickKeyStorage* UserEvents_QQuickkey12()
{
    uint32_t state = DAT_145adb7b8;
    if (!(state & 1))
    {
        DAT_145adb7b8 = state | 1;
        QuickKeyStorage* storage = &DAT_145adb7b0;
        storage->BSFixedString_ctor("Quickkey12");
        atexit_f(&QQuickkey12_2_destroy_Quickkey12Str);
    }
    return &DAT_145adb7b0;
}
}   // namespace f4m_141275850

// @f4 0x1412758a0
// UserEvents::QQuickkey1   usereventdefines.h:171
namespace f4m_1412758b0 {
extern int DAT_145adb708;
extern unsigned char DAT_145adb700[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QQuickkey1_2_destroy_Quickkey1Str();

void* UserEvents_QQuickkey1()
{
    if ((DAT_145adb708 & 1) == 0)
    {
        DAT_145adb708 = DAT_145adb708 | 1;
        BSFixedString_ctor(DAT_145adb700, "Quickkey1");
        atexit_f(QQuickkey1_2_destroy_Quickkey1Str);
    }
    return DAT_145adb700;
}
}   // namespace f4m_1412758b0

// @f4 0x141275900
// UserEvents::QQuickkey2   usereventdefines.h:172
namespace f4m_141275910 {
extern int DAT_145adb718;
extern unsigned char DAT_145adb710[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QQuickkey2_2_destroy_Quickkey2Str();

void* UserEvents_QQuickkey2()
{
    if ((DAT_145adb718 & 1) == 0)
    {
        DAT_145adb718 = DAT_145adb718 | 1;
        BSFixedString_ctor(DAT_145adb710, "Quickkey2");
        atexit_f(QQuickkey2_2_destroy_Quickkey2Str);
    }
    return DAT_145adb710;
}
}   // namespace f4m_141275910

// @f4 0x141275960
// UserEvents::QQuickkey3   usereventdefines.h:173
namespace f4m_141275970 {
extern int DAT_145adb728;
extern unsigned char DAT_145adb720[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QQuickkey3_2_destroy_Quickkey3Str();

void* UserEvents_QQuickkey3()
{
    if ((DAT_145adb728 & 1) == 0)
    {
        DAT_145adb728 = DAT_145adb728 | 1;
        BSFixedString_ctor(DAT_145adb720, "Quickkey3");
        atexit_f(QQuickkey3_2_destroy_Quickkey3Str);
    }
    return DAT_145adb720;
}
}   // namespace f4m_141275970

// @f4 0x1412759c0
// UserEvents::QQuickkey4   usereventdefines.h:174
namespace f4m_1412759d0 {
extern int DAT_145adb738;
extern unsigned char DAT_145adb730[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QQuickkey4_2_destroy_Quickkey4Str();

void* UserEvents_QQuickkey4()
{
    if ((DAT_145adb738 & 1) == 0)
    {
        DAT_145adb738 = DAT_145adb738 | 1;
        BSFixedString_ctor(DAT_145adb730, "Quickkey4");
        atexit_f(QQuickkey4_2_destroy_Quickkey4Str);
    }
    return DAT_145adb730;
}
}   // namespace f4m_1412759d0

// @f4 0x141275a20
// UserEvents::QQuickkey5   usereventdefines.h:175
namespace f4m_141275a30 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern uint32_t DAT_145adb748;
extern FixedString DAT_145adb740;

void BSFixedString_ctor(FixedString* string, const char* text);
int atexit_f(void (*function)());
void QQuickkey5_2_destroy_Quickkey5Str();

// The "Quickkey5" control name, built on first use and released at exit.
const FixedString* UserEvents_QQuickkey5()
{
    if (!(DAT_145adb748 & 1))
    {
        DAT_145adb748 |= 1;
        BSFixedString_ctor(&DAT_145adb740, "Quickkey5");
        atexit_f(QQuickkey5_2_destroy_Quickkey5Str);
    }
    return &DAT_145adb740;
}
}   // namespace f4m_141275a30

// @f4 0x141275a80
// UserEvents::QQuickkey6   usereventdefines.h:176
namespace f4m_141275a90 {
extern int DAT_145adb758;
extern unsigned char DAT_145adb750[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QQuickkey6_2_destroy_Quickkey6Str();

void* UserEvents_QQuickkey6()
{
    if ((DAT_145adb758 & 1) == 0)
    {
        DAT_145adb758 = DAT_145adb758 | 1;
        BSFixedString_ctor(DAT_145adb750, "Quickkey6");
        atexit_f(QQuickkey6_2_destroy_Quickkey6Str);
    }
    return DAT_145adb750;
}
}   // namespace f4m_141275a90

// @f4 0x141275ae0
// UserEvents::QQuickkey7   usereventdefines.h:177
namespace f4m_141275af0 {
extern int DAT_145adb768;
extern unsigned char DAT_145adb760[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QQuickkey7_2_destroy_Quickkey7Str();

void* UserEvents_QQuickkey7()
{
    if ((DAT_145adb768 & 1) == 0)
    {
        DAT_145adb768 = DAT_145adb768 | 1;
        BSFixedString_ctor(DAT_145adb760, "Quickkey7");
        atexit_f(QQuickkey7_2_destroy_Quickkey7Str);
    }
    return DAT_145adb760;
}
}   // namespace f4m_141275af0

// @f4 0x141275b40
// UserEvents::QQuickkey8   usereventdefines.h:178
namespace f4m_141275b50 {
extern char DAT_145adb770;
extern uint32_t DAT_145adb778;
extern char QQuickkey8_2_destroy_Quickkey8Str;
extern void BSFixedString_ctor(void*, const char*);
extern void atexit_f(void*);

void* UserEvents_QQuickkey8()
{
    uint32_t fl = DAT_145adb778;
    if ((fl & 1) == 0) {
        fl |= 1;
        DAT_145adb778 = fl;
        BSFixedString_ctor(&DAT_145adb770, "Quickkey8");
        atexit_f(&QQuickkey8_2_destroy_Quickkey8Str);
    }
    return &DAT_145adb770;
}
}   // namespace f4m_141275b50

// @f4 0x141275ba0
// UserEvents::QQuickkey9   usereventdefines.h:179
namespace f4m_141275bb0 {
extern int DAT_145adb788;
extern unsigned char DAT_145adb780[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QQuickkey9_2_destroy_Quickkey9Str();

void* UserEvents_QQuickkey9()
{
    if ((DAT_145adb788 & 1) == 0)
    {
        DAT_145adb788 = DAT_145adb788 | 1;
        BSFixedString_ctor(DAT_145adb780, "Quickkey9");
        atexit_f(QQuickkey9_2_destroy_Quickkey9Str);
    }
    return DAT_145adb780;
}
}   // namespace f4m_141275bb0

// @f4 0x141275c00
// UserEvents::QQuickkeyDown   usereventdefines.h:168
namespace f4m_141275c10 {
extern int DAT_145adb6d8;
extern unsigned char DAT_145adb6d0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QQuickkeyDown_2_destroy_QuickkeyDownStr();

void* UserEvents_QQuickkeyDown()
{
    if ((DAT_145adb6d8 & 1) == 0)
    {
        DAT_145adb6d8 = DAT_145adb6d8 | 1;
        BSFixedString_ctor(DAT_145adb6d0, "QuickkeyDown");
        atexit_f(QQuickkeyDown_2_destroy_QuickkeyDownStr);
    }
    return DAT_145adb6d0;
}
}   // namespace f4m_141275c10

// @f4 0x141275c60
// UserEvents::QQuickkeyLeft   usereventdefines.h:169
namespace f4m_141275c70 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern uint32_t DAT_145adb6e8;
extern FixedString DAT_145adb6e0;

void BSFixedString_ctor(FixedString* string, const char* text);
int atexit_f(void (*function)());
void QQuickkeyLeft_2_destroy_QuickkeyLeftStr();

// The "QuickkeyLeft" control name, built on first use and released at exit.
const FixedString* UserEvents_QQuickkeyLeft()
{
    if (!(DAT_145adb6e8 & 1))
    {
        DAT_145adb6e8 |= 1;
        BSFixedString_ctor(&DAT_145adb6e0, "QuickkeyLeft");
        atexit_f(QQuickkeyLeft_2_destroy_QuickkeyLeftStr);
    }
    return &DAT_145adb6e0;
}
}   // namespace f4m_141275c70

// @f4 0x141275cc0
// UserEvents::QQuickkeyRight   usereventdefines.h:170
namespace f4m_141275cd0 {
extern int DAT_145adb6f8;
extern unsigned char DAT_145adb6f0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QQuickkeyRight_2_destroy_QuickkeyRightStr();

void* UserEvents_QQuickkeyRight()
{
    if ((DAT_145adb6f8 & 1) == 0)
    {
        DAT_145adb6f8 = DAT_145adb6f8 | 1;
        BSFixedString_ctor(DAT_145adb6f0, "QuickkeyRight");
        atexit_f(QQuickkeyRight_2_destroy_QuickkeyRightStr);
    }
    return DAT_145adb6f0;
}
}   // namespace f4m_141275cd0

// @f4 0x141275d20
// UserEvents::QQuickkeyUp   usereventdefines.h:167
namespace f4m_141275d30 {
extern int DAT_145adb6c8;
extern unsigned char DAT_145adb6c0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QQuickkeyUp_2_destroy_QuickkeyUpStr();

void* UserEvents_QQuickkeyUp()
{
    if ((DAT_145adb6c8 & 1) == 0)
    {
        DAT_145adb6c8 = DAT_145adb6c8 | 1;
        BSFixedString_ctor(DAT_145adb6c0, "QuickkeyUp");
        atexit_f(QQuickkeyUp_2_destroy_QuickkeyUpStr);
    }
    return DAT_145adb6c0;
}
}   // namespace f4m_141275d30

// @f4 0x141275d80
// UserEvents::QQuickkeys   usereventdefines.h:166
namespace f4m_141275d90 {
extern int DAT_145adb6b8;
extern unsigned char DAT_145adb6b0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QQuickkeys_2_destroy_QuickkeysStr();

void* UserEvents_QQuickkeys()
{
    if ((DAT_145adb6b8 & 1) == 0)
    {
        DAT_145adb6b8 = DAT_145adb6b8 | 1;
        BSFixedString_ctor(DAT_145adb6b0, "Quickkeys");
        atexit_f(QQuickkeys_2_destroy_QuickkeysStr);
    }
    return DAT_145adb6b0;
}
}   // namespace f4m_141275d90

// @f4 0x141275e60
// BSTScatterTableBase<BSTScatterTableTraits<BGSConstructibleObject const *,BGSConstructibleObject const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>,BSTScatter   bstscattertable.h:916
namespace f4m_141275e70 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_141275e70
{
    unsigned __int64 key;
    Entry_FUN_141275e70* next;
};

struct Table_FUN_141275e70
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141275e70* entries;
};

void BSTScatterTableKernel_SetAt_3(Table_FUN_141275e70* table, Entry_FUN_141275e70* entries, unsigned int hash, Entry_FUN_141275e70* source);

void BSTScatterTableBase_Rehash_2(Table_FUN_141275e70* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141275e70* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141275e70* entries = (Entry_FUN_141275e70*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141275e70), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_141275e70* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_3(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141275e70

// @f4 0x141275f70
// BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:916
namespace f4m_141275f80 {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_4(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141275f80

// @f4 0x141276080
// BSTHashMapBase<BSTHashMapTraits<TESBoundObject const *,unsigned int,BSTDefaultScatterTable<TESBoundObject const *,unsigned int> > >::Remove   bsthashmap.h:238
namespace f4m_141276090 {
struct UnkTable_141276090
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_141276090
{
    uint64_t unk00;
    UnkTable_141276090 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_141276090* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_141276090* owner, uint64_t* key)
{
    UnkTable_141276090* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_141276090

// @f4 0x1412760d0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *,BGSConstructibleObject const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>,BSTScatt   bstscattertable.h:691
namespace f4m_1412760e0 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_2(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_2(table, entries, count, key, &removed);
}
}   // namespace f4m_1412760e0

// @f4 0x1412760f0
// BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject const *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:691
namespace f4m_141276100 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_2(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt(table, entries, count, key, &removed);
}
}   // namespace f4m_141276100

// @f4 0x141276110
// BSTSetBase<BSTSetTraits<BGSConstructibleObject const *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::RemoveElement   bstset.h:84
namespace f4m_141276120 {
struct UnkTable_141276120
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_141276120
{
    uint64_t unk00;
    UnkTable_141276120 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_2(UnkTable_141276120* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTSetBase_RemoveElement(UnkOwner_141276120* owner, uint64_t* key)
{
    UnkTable_141276120* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_2(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_141276120

// @f4 0x141276160
// BSTScatterTableBase<BSTScatterTableTraits<BGSConstructibleObject const *,BGSConstructibleObject const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>,BSTScatter   bstscattertable.h:1159
namespace f4m_141276170 {
struct HashMap_141276170
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_2(HashMap_141276170* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl(HashMap_141276170* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_2(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_141276170

// @f4 0x1412761b0
// BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:1159
namespace f4m_1412761c0 {
struct HashMap_1412761c0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(HashMap_1412761c0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_2(HashMap_1412761c0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_1412761c0

// @f4 0x141276210
// BSTScatterTableKernel<BSTScatterTableTraits<BGSConstructibleObject const *,BGSConstructibleObject const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>,BSTScatt   bstscattertable.h:370
namespace f4m_141276220 {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_3(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_141276220

// @f4 0x1412763b0
// BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject const *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:370
namespace f4m_1412763c0 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1412763c0

// @f4 0x141276500
// BSTScatterTableBase<BSTScatterTableTraits<BGSConstructibleObject const *,BGSConstructibleObject const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>,BSTScatter   bstscattertable.h:1077
namespace f4m_141276510 {
struct HashMap_141276510
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_141276510* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_141276510* map);

void BSTScatterTableBase_SetAtImpl_3(HashMap_141276510* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_141276510

// @f4 0x141276590
// BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:1077
namespace f4m_1412765a0 {
struct HashMap_1412765a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1412765a0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1412765a0* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_1412765a0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1412765a0

// @f4 0x141276620
// BSTArray<int,BSTSmallArrayHeapAllocator<48> >::SetSize   bstarray.inl:380
namespace f4m_141276630 {
// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Allocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Allocate(uint32_t count, uint32_t itemSize, uint32_t localSize);
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Allocate(uint32_t count, uint32_t itemSize) { return BSTSmallArrayHeapAllocatorCore_Allocate(count, itemSize, LocalSize); }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
    {
        return BSTSmallArrayHeapAllocatorCore_Reallocate(minCount, frontCount, shiftCount, backCount, itemSize, LocalSize);
    }

    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<int, BSTSmallArrayHeapAllocator<48>>
struct IntArraySmall48 : BSTSmallArrayHeapAllocator<48>, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool IntArraySmall48::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (GetData()) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else {
        uint32_t capacity = GetCapacity();
        if (newSize > capacity) {
            if (capacity == 0) {
                result = Allocate(newSize, 4  /* sizeof(int) */);
            } else {
                result = Reallocate(newSize, size, 0, 0, 4  /* sizeof(int) */);
            }
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_141276630

// @f4 0x142ac8a80
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ac8a90 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142ac8a90

// @f4 0x142ac8aa0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ac8ab0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ac8ab0

// @f4 0x142ac8ac0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ac8ad0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ac8ad0

// @f4 0x142ac8ad0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ac8ae0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ac8ae0

// @f4 0x142ac8af0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ac8b00 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ac8b00

// @f4 0x142ac8b10
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ac8b20 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ac8b20

// @f4 0x142ac8b30
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ac8b40 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ac8b40

// @f4 0x142ac8b50
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ac8b60 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ac8b60

// @f4 0x142ac8b70
// `dynamic initializer for 'g_FavoritesMenuFactory''   favoritesmenu.cpp:48
namespace f4m_142ac8b80 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_CreateMenu();

uint64_t init_g_FavoritesMenuFactory()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    }

    return UI_RegisterMenu(DAT_1458d0898, "FavoritesMenu", (void*)&TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142ac8b80

// @f4 0x142ac8bb0
// `anonymous namespace'::`dynamic initializer for 'spInputLayer''   favoritesmenu.cpp:55
namespace f4m_142ac8bc0 {
void destroy_spInputLayer();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_spInputLayer()
{
    atexit_f(destroy_spInputLayer);
}
}   // namespace f4m_142ac8bc0

// @f4 0x142ac8bc0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ac8bd0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adb6a4;
extern float DAT_145adb6a8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adb6a4 = fBS2HkScaleSC_f;
	DAT_145adb6a8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ac8bd0

// @f4 0x142ac8bf0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ac8c00 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adb694;
extern float DAT_145adb698;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adb694 = fHk2BSScaleSC;
	DAT_145adb698 = fHk2BSScaleSC;
}
}   // namespace f4m_142ac8c00

// @f4 0x142bf1840
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf1850 {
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
void DestroyNiPtrArray_142bf1850() {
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
}   // namespace f4m_142bf1850

// @f4 0x142bf18e0
// `UserEvents::QQuickkey10'::`2'::`dynamic atexit destructor for 'Quickkey10Str''
namespace f4m_142bf18f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb790;
void BSFixedString_dtor(void *object);

void QQuickkey10_2_destroy_Quickkey10Str() { BSFixedString_dtor(&DAT_145adb790); }
}   // namespace f4m_142bf18f0

// @f4 0x142bf18f0
// `UserEvents::QQuickkey11'::`2'::`dynamic atexit destructor for 'Quickkey11Str''
namespace f4m_142bf1900 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb7a0;
void BSFixedString_dtor(void *object);

void QQuickkey11_2_destroy_Quickkey11Str() { BSFixedString_dtor(&DAT_145adb7a0); }
}   // namespace f4m_142bf1900

// @f4 0x142bf1900
// `UserEvents::QQuickkey12'::`2'::`dynamic atexit destructor for 'Quickkey12Str''
namespace f4m_142bf1910 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb7b0;
void BSFixedString_dtor(void *object);

void QQuickkey12_2_destroy_Quickkey12Str_2() { BSFixedString_dtor(&DAT_145adb7b0); }
}   // namespace f4m_142bf1910

// @f4 0x142bf1910
// `UserEvents::QQuickkey1'::`2'::`dynamic atexit destructor for 'Quickkey1Str''
namespace f4m_142bf1920 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb700;
void BSFixedString_dtor(void *object);

void QQuickkey1_2_destroy_Quickkey1Str() { BSFixedString_dtor(&DAT_145adb700); }
}   // namespace f4m_142bf1920

// @f4 0x142bf1920
// `UserEvents::QQuickkey2'::`2'::`dynamic atexit destructor for 'Quickkey2Str''
namespace f4m_142bf1930 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb710;
void BSFixedString_dtor(void *object);

void QQuickkey2_2_destroy_Quickkey2Str() { BSFixedString_dtor(&DAT_145adb710); }
}   // namespace f4m_142bf1930

// @f4 0x142bf1930
// `UserEvents::QQuickkey3'::`2'::`dynamic atexit destructor for 'Quickkey3Str''
namespace f4m_142bf1940 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb720;
void BSFixedString_dtor(void *object);

void QQuickkey3_2_destroy_Quickkey3Str() { BSFixedString_dtor(&DAT_145adb720); }
}   // namespace f4m_142bf1940

// @f4 0x142bf1940
// `UserEvents::QQuickkey4'::`2'::`dynamic atexit destructor for 'Quickkey4Str''
namespace f4m_142bf1950 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb730;
void BSFixedString_dtor(void *object);

void QQuickkey4_2_destroy_Quickkey4Str() { BSFixedString_dtor(&DAT_145adb730); }
}   // namespace f4m_142bf1950

// @f4 0x142bf1950
// `UserEvents::QQuickkey5'::`2'::`dynamic atexit destructor for 'Quickkey5Str''
namespace f4m_142bf1960 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb740;
void BSFixedString_dtor(void *object);

void QQuickkey5_2_destroy_Quickkey5Str_2() { BSFixedString_dtor(&DAT_145adb740); }
}   // namespace f4m_142bf1960

// @f4 0x142bf1960
// `UserEvents::QQuickkey6'::`2'::`dynamic atexit destructor for 'Quickkey6Str''
namespace f4m_142bf1970 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb750;
void BSFixedString_dtor(void *object);

void QQuickkey6_2_destroy_Quickkey6Str() { BSFixedString_dtor(&DAT_145adb750); }
}   // namespace f4m_142bf1970

// @f4 0x142bf1970
// `UserEvents::QQuickkey7'::`2'::`dynamic atexit destructor for 'Quickkey7Str''
namespace f4m_142bf1980 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb760;
void BSFixedString_dtor(void *object);

void QQuickkey7_2_destroy_Quickkey7Str() { BSFixedString_dtor(&DAT_145adb760); }
}   // namespace f4m_142bf1980

// @f4 0x142bf1980
// `UserEvents::QQuickkey8'::`2'::`dynamic atexit destructor for 'Quickkey8Str''
namespace f4m_142bf1990 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb770;
void BSFixedString_dtor(void *object);

void QQuickkey8_2_destroy_Quickkey8Str_2() { BSFixedString_dtor(&DAT_145adb770); }
}   // namespace f4m_142bf1990

// @f4 0x142bf1990
// `UserEvents::QQuickkey9'::`2'::`dynamic atexit destructor for 'Quickkey9Str''
namespace f4m_142bf19a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb780;
void BSFixedString_dtor(void *object);

void QQuickkey9_2_destroy_Quickkey9Str() { BSFixedString_dtor(&DAT_145adb780); }
}   // namespace f4m_142bf19a0

// @f4 0x142bf19a0
// `UserEvents::QQuickkeyDown'::`2'::`dynamic atexit destructor for 'QuickkeyDownStr''
namespace f4m_142bf19b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb6d0;
void BSFixedString_dtor(void *object);

void QQuickkeyDown_2_destroy_QuickkeyDownStr() { BSFixedString_dtor(&DAT_145adb6d0); }
}   // namespace f4m_142bf19b0

// @f4 0x142bf19b0
// `UserEvents::QQuickkeyLeft'::`2'::`dynamic atexit destructor for 'QuickkeyLeftStr''
namespace f4m_142bf19c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb6e0;
void BSFixedString_dtor(void *object);

void QQuickkeyLeft_2_destroy_QuickkeyLeftStr_2() { BSFixedString_dtor(&DAT_145adb6e0); }
}   // namespace f4m_142bf19c0

// @f4 0x142bf19c0
// `UserEvents::QQuickkeyRight'::`2'::`dynamic atexit destructor for 'QuickkeyRightStr''
namespace f4m_142bf19d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb6f0;
void BSFixedString_dtor(void *object);

void QQuickkeyRight_2_destroy_QuickkeyRightStr() { BSFixedString_dtor(&DAT_145adb6f0); }
}   // namespace f4m_142bf19d0

// @f4 0x142bf19d0
// `UserEvents::QQuickkeyUp'::`2'::`dynamic atexit destructor for 'QuickkeyUpStr''
namespace f4m_142bf19e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb6c0;
void BSFixedString_dtor(void *object);

void QQuickkeyUp_2_destroy_QuickkeyUpStr() { BSFixedString_dtor(&DAT_145adb6c0); }
}   // namespace f4m_142bf19e0

// @f4 0x142bf19e0
// `UserEvents::QQuickkeys'::`2'::`dynamic atexit destructor for 'QuickkeysStr''
namespace f4m_142bf19f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb6b0;
void BSFixedString_dtor(void *object);

void QQuickkeys_2_destroy_QuickkeysStr() { BSFixedString_dtor(&DAT_145adb6b0); }
}   // namespace f4m_142bf19f0

// @f4 0x142bf19f0
// `anonymous namespace'::`dynamic atexit destructor for 'spInputLayer''
namespace f4m_142bf1a00 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_145adb688;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
uint32_t BSInputEnableLayer_DecRef(void*);

void destroy_spInputLayer()
{
    void* value = DAT_145adb688;
    if (value != 0) {
        if (BSInputEnableLayer_DecRef(value) == 0) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, value, 0);
        }
    }
}
}   // namespace f4m_142bf1a00
