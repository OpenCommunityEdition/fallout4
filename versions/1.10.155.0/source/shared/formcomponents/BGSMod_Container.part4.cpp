#include "f4_common.h"
#include <typeinfo>
#include <stdint.h>
#include "TESForm.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14004a320
// BGSMod::Container::Data::Compare   bgsmod_container.cpp:269
namespace f4m_14004a320 {
class TESForm;

namespace BGSMod
{
    namespace Property
    {
        // src: PC_PDB_2019 (BGSMod::Property::Mod: one property change, 0x10 bytes)
        class Mod
        {
        public:
            bool Compare(const Mod& arMod) const;

            char cData[0x10];
        };
    }

    namespace Attachment
    {
        // src: PC_PDB_2019 (BGSMod::Attachment::Instance: one attached object, 0x10 bytes: the mod form, its index
        // and two flags; member names assumed)
        class Instance
        {
        public:
            bool operator==(const Instance& arInstance) const
            {
                return pMod == arInstance.pMod && cIndex == arInstance.cIndex && bFlag0 == arInstance.bFlag0 && bFlag1 == arInstance.bFlag1;
            }

            TESForm* pMod;               // 0x0
            char cIndex;                 // 0x8
            unsigned char bFlag0 : 1;    // 0x9
            unsigned char bFlag1 : 1;
        };
    }

    namespace Container
    {
        // src: PC_PDB_2019 (BGSMod::Container::Data: the attachments, the property changes and their counts)
        struct Data
        {
            bool Compare(const Data& arData) const;

            Attachment::Instance* AttachmentA;   // 0x00
            Property::Mod* PropertyModA;         // 0x08
            unsigned int uiAttachmentCount;      // 0x10
            unsigned int uiPropertyModCount;     // 0x14
        };

        // Whether the two differ: in their counts, in any attachment, or in any property change.
        // src: PC_PDB_2019 0x14004a320
        bool Data::Compare(const Data& arData) const
        {
            bool bDiffers = false;
            if (uiAttachmentCount != arData.uiAttachmentCount)
                bDiffers = true;
            else if (uiPropertyModCount != arData.uiPropertyModCount)
                bDiffers = true;
            else
            {
                unsigned int i = 0;
                while (!bDiffers && i < uiAttachmentCount)
                {
                    if (AttachmentA[i] == arData.AttachmentA[i])
                        bDiffers = false;
                    else
                        bDiffers = true;
                    ++i;
                }
                i = 0;
                while (!bDiffers && i < uiPropertyModCount)
                {
                    bDiffers = PropertyModA[i].Compare(arData.PropertyModA[i]);
                    ++i;
                }
            }
            return bDiffers;
        }
    }
}
}   // namespace f4m_14004a320

// @f4 0x14004a400
// BGSMod::Container::Data::Load   bgsmod_container.cpp:370
namespace f4m_14004a400 {
struct ScrapStreamer
{
    uint8_t pad0[0x10];
    uint8_t* pCur;
    uint16_t uiRemaining;

    ScrapStreamer& operator>>(uint32_t& value)
    {
        ((uint8_t*)&value)[0] = *pCur;
        ++pCur;
        ((uint8_t*)&value)[1] = *pCur;
        ++pCur;
        ((uint8_t*)&value)[2] = *pCur;
        ++pCur;
        ((uint8_t*)&value)[3] = *pCur;
        ++pCur;
        return *this;
    }
};

struct Data
{
    void* AttachmentA;
    void* PropertyModA;
    uint32_t uiAttachmentCount;
    uint32_t uiPropertyModCount;

    void Container_Data_Load(ScrapStreamer& arStream);
};

void Data::Container_Data_Load(ScrapStreamer& arStream)
{
    if (arStream.uiRemaining >= 0x30)
    {
        arStream >> uiAttachmentCount >> uiPropertyModCount;
    }
}
}   // namespace f4m_14004a400

// @f4 0x14004a7d0
// BGSMod::Container::CollectAttachments   bgsmod_container.cpp:734
namespace f4m_14004a7d0 {
// src: PC_PDB_2019
class BGSKeyword;
struct INSTANCE_FILTER;
template <class T> class BSScrapArray;
template <class First, class Second> struct BSTTuple;

class BSDataBufferHeapAllocator;

// src: reasoned name for the packed buffer's block table entry
struct BlockHeader {
    uint32_t byteSize : 24;
    uint32_t type : 8;
};

// src: PC_PDB_2019 for the buffer type, fields inferred from its block table lookup
template <unsigned int BlockCount, class Allocator>
class BSTDataBuffer {
protected:
    // src: reasoned name for the lookup of a typed block
    uint32_t FindBlock(uint8_t blockType, uint32_t elementSize, const uint8_t*& block) const
    {
        const uint8_t* data = buffer;
        if (data) {
            const BlockHeader* blockTable = reinterpret_cast<const BlockHeader*>(data + blockTableOffset);
            if (blockTable) {
                // src: reasoned names for the header cursor and cumulative payload offset
                struct BlockCursor {
                    const BlockHeader* header;
                    uint32_t offset;
                    uint32_t index;
                };
                BlockCursor cursor = { blockTable, 0, 0 };
                while (cursor.index < BlockCount) {
                    const uint8_t type = static_cast<uint8_t>(cursor.header->type);
                    if (type == blockType) {
                        block = data + cursor.offset;
                        return cursor.header->byteSize / elementSize;
                    }
                    if (type == 0xff)
                        break;
                    cursor.offset += cursor.header->byteSize;
                    ++cursor.index;
                    ++cursor.header;
                }
            }
        }
        block = nullptr;
        return 0;
    }

    const uint8_t* buffer;
    uint32_t blockTableOffset;
};

namespace BGSMod {
namespace Attachment {
struct Instance;
}

// src: PC_PDB_2019 for the container name, layout inferred from its block table lookup
class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator> {
public:
    void CollectAttachments(const INSTANCE_FILTER& arFilter,
                            BSScrapArray<Attachment::Instance>& arOutModA,
                            BSScrapArray<const BGSKeyword*>& arOutParentA,
                            BSScrapArray<BSTTuple<const BGSKeyword*, unsigned int> >& arUsedParentsA) const;
};
}

// src: PC_PDB_2019, CollectModsFromModInstance
extern "C" void BGSMod_CollectModsFromModInstance(const BGSMod::Attachment::Instance& attachment,
                              const INSTANCE_FILTER& filter,
                              BSScrapArray<BGSMod::Attachment::Instance>& mods,
                              BSScrapArray<const BGSKeyword*>& parents,
                              BSScrapArray<BSTTuple<const BGSKeyword*, unsigned int> >& usedParents,
                              BGSKeyword* parent, int level);

// src: PC_PDB_2019 0x14004a7d0
void BGSMod::Container::CollectAttachments(
    const INSTANCE_FILTER& arFilter,
    BSScrapArray<Attachment::Instance>& arOutModA,
    BSScrapArray<const BGSKeyword*>& arOutParentA,
    BSScrapArray<BSTTuple<const BGSKeyword*, unsigned int> >& arUsedParentsA) const
{
    // src: reasoned names from the attachment block type and record size
    const uint8_t attachmentBlockType = 0;
    const uint32_t attachmentSize = 16;
    const uint8_t* attachments;
    const uint32_t count = FindBlock(attachmentBlockType, attachmentSize, attachments);

    for (uint32_t index = 0; index < count; ++index, attachments += attachmentSize) {
        const Attachment::Instance& attachment = *reinterpret_cast<const Attachment::Instance*>(attachments);
        BGSMod_CollectModsFromModInstance(attachment, arFilter, arOutModA, arOutParentA, arUsedParentsA, nullptr, -1);
    }
}
}   // namespace f4m_14004a7d0

// @f4 0x14004b000
// BGSMod::Container::Compare   bgsmod_container.cpp:301
namespace f4m_14004b000 {
uint64_t BGSMod_Container_GetData(uint64_t, uint64_t);
uint64_t Container_Data_Compare(uint64_t, uint64_t);

uint64_t BGSMod_Container_Compare(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        uint64_t value3;
    };
    LocalHelperState1 localState1;
    struct LocalHelperState2 {
        uint64_t value1;
        uint64_t value2;
        uint64_t value3;
    };
    LocalHelperState2 localState2;
    localState2.value1 = static_cast<uint64_t>(0);
    localState2.value2 = static_cast<uint64_t>(0);
    localState2.value3 = static_cast<uint64_t>(0);
    localState1.value1 = static_cast<uint64_t>(0);
    localState1.value2 = static_cast<uint64_t>(0);
    localState1.value3 = static_cast<uint64_t>(0);
    const uint64_t callResult1 = BGSMod_Container_GetData(arg2, reinterpret_cast<uintptr_t>(&localState1));
    const uint64_t callResult2 = BGSMod_Container_GetData(arg1, reinterpret_cast<uintptr_t>(&localState2));
    const uint64_t callResult3 = Container_Data_Compare(callResult2, callResult1);
    return callResult3;
}
}   // namespace f4m_14004b000

// @f4 0x14004b240
// BGSMod::Container::SortPropertyMods   bgsmod_container.cpp:403
namespace f4m_14004b240 {
// src: PC_PDB_2019 0x14004b240
// Shared/FormComponents/BGSMod_Container.cpp

class BSDataBufferHeapAllocator
{
};

namespace BGSMod
{
namespace Property
{
class BridgeI
{
public:
    virtual void Unk00() = 0;
};

class Mod
{
public:
    Mod() : uiValue(0), uiPriority(0), uiType(0), usValue(0) { ClearData(); }
    void ClearData();

    unsigned long long unk00;   // 0x00
    unsigned int uiValue : 11;  // 0x08
    unsigned int uiPriority : 2;
    unsigned int uiType : 3;
    unsigned int uiUnk : 16;    // 0x0a
    unsigned short usValue;     // 0x0c
    unsigned short usUnk0E;     // 0x0e
};
} // namespace Property

// The packed block buffer: the block headers sit at the end of the buffer,
// each one carrying a 24-bit byte size and an 8-bit block type.
template <unsigned int N, class Allocator>
class BSTDataBuffer
{
public:
    void GetBlock(unsigned char aucType, unsigned int& auiCount,
                  Property::Mod*& apBlock)
    {
        if (pBuffer)
        {
            unsigned char* pHeader = (unsigned char*)pBuffer + uiSize;
            if (pHeader)
            {
                unsigned int uiOffset = 0;
                for (unsigned int i = 0; i < N; ++i)
                {
                    if (pHeader[3] == aucType)
                    {
                        apBlock = (Property::Mod*)((unsigned char*)pBuffer + uiOffset);
                        auiCount = (*(unsigned int*)pHeader >> 4) & 0xFFFFF;
                        return;
                    }
                    if (pHeader[3] == 0xFF)
                        break;

                    uiOffset += *(unsigned int*)pHeader & 0xFFFFFF;
                    pHeader += 4;
                }
            }
        }

        apBlock = 0;
        auiCount = 0;
    }

    void* pBuffer;          // 0x00
    unsigned int uiSize;    // 0x08
    unsigned int uiUnk0C;   // 0x0c
};

class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator>
{
public:
    void SortPropertyMods(Property::BridgeI const* apBridge);
};

void Container::SortPropertyMods(Property::BridgeI const* apBridge)
{
    unsigned int uiCount;
    Property::Mod* pMods;
    GetBlock(1, uiCount, pMods);

    Property::Mod swap;

    bool swapped;
    do
    {
        swapped = false;
        for (int i = 0; i < (int)uiCount - 1; ++i)
        {
            int iPriority = (int)pMods[i].uiPriority;
            int iNextPriority = (int)pMods[i + 1].uiPriority;
            if (iPriority > iNextPriority)
            {
                memcpy_s(&swap, sizeof(swap), &pMods[i], sizeof(Property::Mod));
                memcpy_s(&pMods[i], sizeof(Property::Mod), &pMods[i + 1],
                         sizeof(Property::Mod));
                memcpy_s(&pMods[i + 1], sizeof(Property::Mod), &swap,
                         sizeof(Property::Mod));
                swapped = true;
            }
        }
    } while (swapped);
}
} // namespace BGSMod
}   // namespace f4m_14004b240

// @f4 0x14004c2a0
// <lambda_4067664c7d6828bd6866f8e73cc2b239>::operator()   bgsmod_container.cpp:537
namespace f4m_14004c2a0 {
class BSScrapArrayAllocator;
template <class T, class Allocator> class BSTArray;
typedef BSTArray<void*, BSScrapArrayAllocator> ScrapPointerArray;

uint32_t AddUnique_f(ScrapPointerArray* entries, void* const& entry);

// src: the shared callee searches the scrap array and appends only missing pointers.
int CollectUniquePointer_14004c2a0(ScrapPointerArray* const& entries, void* entry)
{
    if (entry)
        AddUnique_f(entries, entry);
    return 1;
}
}   // namespace f4m_14004c2a0

// @f4 0x14004c530
// <lambda_d416128daad4ee2229b6c14787f05cf2>::operator()   bgsmod_container.cpp:768
namespace f4m_14004c530 {
class BSScrapArrayAllocator;
template <class T, class Allocator> class BSTArray;
typedef BSTArray<void*, BSScrapArrayAllocator> ScrapPointerArray;

uint32_t AddUnique_f(ScrapPointerArray* entries, void* const& entry);

// src: the shared callee searches the scrap array and appends only missing pointers.
int CollectUniquePointer_14004c530(ScrapPointerArray* const& entries, void* entry)
{
    if (entry)
        AddUnique_f(entries, entry);
    return 1;
}
}   // namespace f4m_14004c530

// @f4 0x14004c570
// <lambda_d8d906d4c0fb5745af880c05e6253efe>::operator()   bgsmod_container.cpp:796
namespace f4m_14004c570 {
class BSScrapArrayAllocator;
template <class T, class Allocator> class BSTArray;
typedef BSTArray<void*, BSScrapArrayAllocator> ScrapPointerArray;

bool RemoveFirstEqual_f(ScrapPointerArray* entries, void* const& entry);

// src: the callee searches for the pointer and shifts subsequent elements down.
int RemovePointerFromCollection(ScrapPointerArray* const& entries, void* entry)
{
    RemoveFirstEqual_f(entries, entry);
    return 1;
}
}   // namespace f4m_14004c570

// @f4 0x14004d140
// BGSTypedKeywordValueArray<2>::ForEachKeyword<<lambda_4067664c7d6828bd6866f8e73cc2b239> >   bgskeyword.h:463
namespace f4m_14004d140 {
void* BGSKeyword_GetTypedKeywordByIndex(uint32_t, uint16_t);
void AddUnique_f(void*, void**);

struct S {
    uint16_t* data;
    uint32_t count;
};

void BGSTypedKeywordValueArray_ForEachKeyword(S* self, void** out)
{
    for (uint32_t i = 0; i < self->count; i++) {
        void* r = BGSKeyword_GetTypedKeywordByIndex(2, self->data[i]);
        if (r)
            AddUnique_f(*out, &r);
    }
}
}   // namespace f4m_14004d140

// @f4 0x14004d1a0
// BGSTypedKeywordValueArray<2>::ForEachKeyword<<lambda_d416128daad4ee2229b6c14787f05cf2> >   bgskeyword.h:463
namespace f4m_14004d1a0 {
void* BGSKeyword_GetTypedKeywordByIndex(uint32_t, uint16_t);
void AddUnique_f(void*, void**);

struct S {
    uint16_t* data;
    uint32_t count;
};

void BGSTypedKeywordValueArray_ForEachKeyword_2(S* self, void** out)
{
    for (uint32_t i = 0; i < self->count; i++) {
        void* r = BGSKeyword_GetTypedKeywordByIndex(2, self->data[i]);
        if (r)
            AddUnique_f(*out, &r);
    }
}
}   // namespace f4m_14004d1a0

// @f4 0x14004d200
// BGSTypedKeywordValueArray<2>::ForEachKeyword<<lambda_d8d906d4c0fb5745af880c05e6253efe> >   bgskeyword.h:463
namespace f4m_14004d200 {
struct HandleList_14004d200
{
    uint16_t* keys;              
    uint32_t count;              
    uint32_t unk0c;              
};

struct HandleSet_14004d200
{
    uint8_t unk00[8];                       
    BSTArrayHeapAllocator heap;             
    BSTArrayBase items;                     
};

struct HandleHolder_14004d200
{
    HandleSet_14004d200* set;               
};

uint64_t BGSKeyword_GetTypedKeywordByIndex(uint32_t type, uint16_t id);

void BGSTypedKeywordValueArray_ForEachKeyword_3(HandleList_14004d200* list, HandleHolder_14004d200* holder)
{
    for (uint32_t i = 0; i < list->count; ++i)
    {
        uint64_t handle = BGSKeyword_GetTypedKeywordByIndex(2, list->keys[i]);
        HandleSet_14004d200* set = holder->set;
        uint32_t count = set->items.size;
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < count; ++index)
        {
            if (found != UINT32_MAX)
                break;
            if (static_cast<const uint64_t*>(set->heap.data)[index] == handle)
                found = index;
        }
        if (found != UINT32_MAX)
        {
            if (count == 1)
            {
                if (set->heap.data)
                    set->items.size = 0;
            }
            else
            {
                set->items.MoveItems(set->heap.data, found, found + 1, count - found - 1, sizeof(uint64_t));
                --set->items.size;
            }
        }
    }
}
}   // namespace f4m_14004d200

// @f4 0x14004dd10
// BSScrapArray<BSTTuple<BGSKeyword const *,unsigned int> >::~BSScrapArray<BSTTuple<BGSKeyword const *,unsigned int> >
namespace f4m_14004dd10 {
struct BSTTupleBGSKeywordUint;  // BSTTuple<BGSKeyword*,uint>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSScrapArrayAllocator>
struct BSTTupleBGSKeywordUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleBGSKeywordUintArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_14004dd10

// @f4 0x14004dd40
// BSScrapArray<BGSMod::Attachment::Instance>::~BSScrapArray<BGSMod::Attachment::Instance>
namespace f4m_14004dd40 {
struct BGSMod_Attachment_Instance;  // BGSMod::Attachment::Instance
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BGSMod::Attachment::Instance, BSScrapArrayAllocator>
struct BGSMod_Attachment_InstanceArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_2();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSMod_Attachment_InstanceArrayScrap::BSScrapArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_14004dd40

// @f4 0x14004e540
// BSTObjectArena<BGSMod::Attachment::Instance,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_14004e540 {
// The page allocator of an object arena: pages from the scrap heap.  src: modding community (Buffout 4 PDB)
class BSTObjectArenaScrapAlloc {
public:
    // BSTObjectArenaScrapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTObjectArenaScrapAlloc_Deallocate(void* block);

    void* heap;  // src: reasoned (8 bytes before the arena's fields)
};

// A stand-in for BGSMod::Attachment::Instance (16 bytes, read from the page size).  src: reasoned
struct BGSMod_Attachment_InstanceItem {
    uint8_t bytes[0x10];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void ClearFront(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Drops the front item (it needs no destructor); past the end of the first page, removes that page (RemoveHeadPage,
// with the page's link address kept).  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BGSMod_Attachment_InstanceItem, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool freePage)
{
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<BGSMod_Attachment_InstanceItem*>(link)) {
        Page* next = *link;
        if (page == last) {
            tail = &head;
            back = 0;
            front = 0;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePage) {
            BSTObjectArenaScrapAlloc_Deallocate(page);
            head = next;
        } else {
            *link = freePages;
            freePages = head;
            head = next;
        }
    }
    --size;
}
}   // namespace f4m_14004e540

// @f4 0x14004eaa0
// BSTDataBuffer<2,BSDataBufferHeapAllocator>::_AllocateBlock   bsdatabuffer.h:369
namespace f4m_14004eaa0 {
class BSDataBufferHeapAllocator;

template <unsigned int BlockCount, class Allocator>
class BSTDataBuffer {
    struct Block {
        unsigned int size : 24;
        unsigned int id : 8;
    };

    enum { unused = 0xff };

    char* pBuffer;
    unsigned int uiSize;

    Block* Blocks() const
    {
        return pBuffer ? reinterpret_cast<Block*>(pBuffer + uiSize) : 0;
    }

    Block* FindBlock(unsigned char id, unsigned int& offset) const
    {
        Block* block = Blocks();
        if (block) {
            unsigned int size = 0;
            for (unsigned int i = 0; i < BlockCount; ++i, ++block) {
                if (block->id == id) {
                    offset = size;
                    return block;
                }
                if (block->id == unused)
                    break;
                size += block->size;
            }
        }
        offset = 0;
        return 0;
    }

    char* _AllocateBlock(unsigned char aucID, unsigned int auiSize);
};

// src: PC_PDB_2019 0x14004eaa0
template <>
char* BSTDataBuffer<2, BSDataBufferHeapAllocator>::_AllocateBlock(unsigned char aucID, unsigned int auiSize)
{
    unsigned int offset;
    // The existing-ID lookup does not prevent allocation in the release build.
    FindBlock(aucID, offset);
    Block* block = FindBlock(unused, offset);
    char* result = 0;
    if (block) {
        result = pBuffer + offset;
        if (result + auiSize <= reinterpret_cast<char*>(Blocks())) {
            block->size = auiSize;
            block->id = aucID;
        } else {
            result = 0;
        }
    }
    return result;
}
}   // namespace f4m_14004eaa0
