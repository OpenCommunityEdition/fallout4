#include "f4_common.h"
#include <string.h>
#include <new>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1422e6150
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSScaleformImageLoader::TextureEntry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<   bstscattertable.h:962
namespace f4m_1422e6160 {
struct Entry {
    unsigned int key;       // +0
    void* value;            // +8
    uint64_t reserved10;    // +0x10
    uint64_t reserved18;    // +0x18
    void* link;             // +0x20
};

struct Table {
    unsigned int reserved0; // +0
    unsigned int count;     // +4
    unsigned int field8;    // +8
    unsigned int fieldC;    // +0xc
    uint64_t reserved10;    // +0x10
    uint64_t reserved18;    // +0x18
    Entry* table;           // +0x20
};

extern char DAT_1438cc980;
extern char DAT_1438cce00;

extern "C" void Scaleform_RefCountImpl_Release(void* obj);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* a, void* b, bool c);



// src: PC_PDB_2019 0x1422e6160
void BSTScatterTableBase_KillTable(Table* self, void (*functor)(unsigned int&, void*&), unsigned char freeMemory)
{
    Entry* p = self->table;
    unsigned int zero = 0;
    unsigned char doFree = freeMemory;
    if (p) {
        unsigned int n = self->count;
        if (n) {
            do {
                --n;
                if (p->link) {
                    functor(p->key, p->value);
                    void** pl = &p->link;
                    void** pv = &p->value;
                    *pl = 0;
                    if (*pv)
                        Scaleform_RefCountImpl_Release(*pv);
                }
                p = (Entry*)((char*)p + 0x28);
            } while (n);
        }
        if (doFree) {
            Entry* table = self->table;
            if (*(unsigned int*)&DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, table, false);
            self->count = zero;
            self->table = 0;
        }
    } else {
        self->count = zero;
    }
    unsigned int v = self->count;
    self->field8 = v;
    self->fieldC = v;
}
}   // namespace f4m_1422e6160

// @f4 0x1422e6230
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSScaleformImageLoader::TextureEntry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocato   bstscattertable.h:438
namespace f4m_1422e6240 {
extern "C" {
void Scaleform_RefCountImpl_AddRef(void* obj);
void Scaleform_RefCountImpl_Release(void* obj);
}
struct TexEntry_1422e6240 {
    void* obj;
    uint64_t b;
    uint32_t c;
    __forceinline void InitFrom(const TexEntry_1422e6240& o) {
        if (o.obj) { Scaleform_RefCountImpl_AddRef(o.obj); }
        obj = o.obj;
        b = o.b;
        c = o.c;
    }
    __forceinline void Assign(const TexEntry_1422e6240& o) {
        if (o.obj) { Scaleform_RefCountImpl_AddRef(o.obj); }
        if (obj) { Scaleform_RefCountImpl_Release(obj); }
        obj = o.obj;
        b = o.b;
        c = o.c;
    }
};
struct ScatterEntry_1422e6240;
struct ScatterTable_1422e6240;

extern "C" {
void BSTScatterTableKernel_ConstructEntry(ScatterEntry_1422e6240* dst, ScatterEntry_1422e6240* next, const uint32_t* key, const TexEntry_1422e6240* value);
}
extern ScatterEntry_1422e6240* BSTScatterTableKernel_GetNewEntry(ScatterTable_1422e6240* table, ScatterEntry_1422e6240* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterEntry_1422e6240 {
    uint32_t key;
    TexEntry_1422e6240 value;
    ScatterEntry_1422e6240* next;

    __forceinline ScatterEntry_1422e6240(ScatterEntry_1422e6240* nextEntry, const uint32_t& newKey, const TexEntry_1422e6240& newValue) {
        key = newKey; value.InitFrom(newValue); next = nextEntry;
    }
};

struct ScatterTable_1422e6240 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1422e6240* sentinel;

    bool SetAt(ScatterEntry_1422e6240* entries, uint32_t hash, const uint32_t* key, const TexEntry_1422e6240* value);
};

// src: PC_PDB_2019 0x1422e6240
bool ScatterTable_1422e6240::SetAt(ScatterEntry_1422e6240* entries, uint32_t hash, const uint32_t* key, const TexEntry_1422e6240* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1422e6240* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1422e6240(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1422e6240* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value.Assign(*value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1422e6240* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1422e6240* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1422e6240), entry, sizeof(ScatterEntry_1422e6240));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1422e6240

// @f4 0x1422e63d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSScaleformImageLoader::TextureEntry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<   bstscattertable.h:1058
namespace f4m_1422e63e0 {
struct Context_1422e63e0 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    void* unk20;    
};

struct Request_1422e63e0 {
    uint32_t unk00; 
};

void BSCRC32_GenerateCRC(uint32_t* result, uint32_t value, uint32_t flags);
bool BSTScatterTableKernel_SetAt(Context_1422e63e0* context, void* table, uint32_t hash, Request_1422e63e0* request, void* extra1, void* extra2);
void BSTScatterTableBase_Rehash(Context_1422e63e0* context);

void BSTScatterTableBase_SetAtImpl(Context_1422e63e0* context, Request_1422e63e0* request, void* extra1, void* extra2)
{
    uint32_t scratch;
    BSCRC32_GenerateCRC(&scratch, request->unk00, 0);
    uint32_t hash = scratch;

    while (!BSTScatterTableKernel_SetAt(context, context->unk20, hash, request, extra1, extra2))
        BSTScatterTableBase_Rehash(context);
}
}   // namespace f4m_1422e63e0

// @f4 0x1422e66b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSScaleformImageLoader::TextureEntry,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<   bstscattertable.h:1024
namespace f4m_1422e66c0 {
extern char DAT_1438cc980[];      // cbuffer
extern uint32_t DAT_1438cce00;    // uiinitFence

class MemoryManager {
public:
    void Deallocate(void*, bool) throw();
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }
protected:
    static void UpdateInitState(char*, uint32_t*) throw();
};

void Scaleform_RefCountImpl_Release(void* p) throw();

namespace BSScaleformImageLoader
{
    class TextureEntry
    {
    public:
        ~TextureEntry() throw()
        {
            if (pImage)
                Scaleform_RefCountImpl_Release(pImage);
        }
        void* pImage;
        char pad08[0x10];
    };
}

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* next;
};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
};

template <class Traits> class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;
    static void NoOpFunctor(const key_type&, const mapped_type&);
    uint32_t pad00;
    uint32_t uiCapacity;     // 0x04
    uint32_t uiFreeCount;    // 0x08
    uint32_t uiLastFree;     // 0x0c
    entry_type* pSentinel;   // 0x10
    char pad18[8];
};

template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef typename Traits::entry_type entry_type;
    entry_type* pTable;      // 0x20
protected:
    ~BSTScatterTableBase();
};

typedef BSTScatterTableTraits<unsigned int, BSScaleformImageLoader::TextureEntry, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSScaleformImageLoader::TextureEntry, BSTScatterTableDefaultKVStorage> >, 8> TextureEntryTraits;

// src: PC_PDB_2019 0x1422e66c0
template <>
BSTScatterTableBase<TextureEntryTraits>::~BSTScatterTableBase()
{
    entry_type* e = pTable;
    if (e)
    {
        uint32_t n = this->uiCapacity;
        while (n)
        {
            --n;
            if (e->next)
            {
                BSTScatterTableKernel<TextureEntryTraits>::NoOpFunctor(e->key, e->value);
                e->next = 0;
                e->value.~TextureEntry();
            }
            ++e;
        }
        entry_type* table = pTable;
        MemoryManager::GetSingleton().Deallocate(table, false);
        this->uiCapacity = 0;
        this->uiFreeCount = 0;
        pTable = 0;
        this->uiLastFree = 0;
    }
    else
    {
        this->uiCapacity = 0;
        this->uiFreeCount = 0;
        this->uiLastFree = 0;
    }
}
}   // namespace f4m_1422e66c0

// @f4 0x1422e68d0
// BSTScatterTableEntry<unsigned int,BSScaleformImageLoader::TextureEntry,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1422e68e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x10];
    void* m20; // +0x20
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void Scaleform_RefCountImpl_Release(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m20 = 0;
    if (apArg1->m8 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m8, apArg2);
    }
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
}   // namespace f4m_1422e68e0

// @f4 0x1422e6940
// BSScaleformImageLoader::`scalar deleting destructor'
namespace f4m_1422e6950 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    unsigned char m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142eb8ff8[];
extern unsigned char DAT_142ee8420[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);
void BSTScatterTableBase_dtor(void*, int);

void* BSScaleformImageLoader_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee8420;
    BSTScatterTableBase_dtor(&apArg1->m28, apArg2);
    if (apArg1->m18 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m18);
    }
    apArg1->m0 = DAT_142eb8ff8;
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422e6950

// @f4 0x1422e6bd0
// Scaleform::GFx::ImageCreator::GetBindKey   gfx_imagecreator.h:161
namespace f4m_1422e6be0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int GFx_ImageCreator_GetBindKey();
};

int BGSActionData::GFx_ImageCreator_GetBindKey() {
    return 0;
}
}   // namespace f4m_1422e6be0

// @f4 0x1422e6cf0
// BSScaleformExternalTexture::QRenderTarget   bsscaleformexternaltexture.h:47
namespace f4m_1422e6d00 {
struct Object_1422e6d00
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t BSScaleformExternalTexture_QRenderTarget(const Object_1422e6d00* object)
{
    return object->value;
}
}   // namespace f4m_1422e6d00
