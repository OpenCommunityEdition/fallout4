#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "MemoryManager.h"

// @f4 0x1404a6bf0
// BGSCollisionLayer::BGSCollisionLayer   bgscollisionlayer.cpp:35
namespace f4m_1404a6c00 {
extern "C" void* DAT_142c8bd18;
extern "C" void* DAT_142c8bf78;

void TESForm_ctor(void* object);
void TESDescription_ctor(void* subobject);
void BSFixedString_ctor(void* subobject);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);

struct CollisionLayer_1404a6c00
{
    void** formVtable;               
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint16_t unk18;                  
    uint8_t flags;                   
    uint8_t unk1b;                   
    uint32_t unk1c;                  
    void** descriptionVtable;        
    uint64_t unk28;                  
    uint64_t unk30;                  
    uint32_t field38;                
    uint32_t field3c;                
    uint32_t unk40;                  
    uint32_t unk44;                  
    uint64_t unk48;                  
    BSTArrayHeapAllocator storage;   
    BSTArrayBase count;              
};

CollisionLayer_1404a6c00* BGSCollisionLayer_ctor(CollisionLayer_1404a6c00* object)
{
    TESForm_ctor(object);
    TESDescription_ctor(&object->descriptionVtable);
    object->formVtable = &DAT_142c8bd18;
    object->descriptionVtable = &DAT_142c8bf78;
    object->field38 = -1;
    object->field3c = 0;
    object->unk40 = 0;
    BSFixedString_ctor(&object->unk48);
    BSTArrayHeapAllocator_ctor(&object->storage);
    BSTArrayBase_ctor(&object->count);
    object->flags = 0x88;
    return object;
}
}   // namespace f4m_1404a6c00

// @f4 0x1404a6c60
// BGSCollisionLayer::~BGSCollisionLayer   bgscollisionlayer.cpp:41
namespace f4m_1404a6c70 {
extern "C" uint8_t DAT_142c8bd18[];  // src: RTTI - BGSCollisionLayer vtable
extern "C" uint8_t DAT_142c8bf78[];  // src: RTTI - BGSCollisionLayer TESDescription vtable
extern "C" uint8_t DAT_142c4bf38[];  // src: RTTI - BaseFormComponent vtable
extern "C" void BSTArrayBase_dtor(void* base);
extern "C" void BSTArrayHeapAllocator_dtor(void* allocator);
extern "C" void BSFixedString_dtor(void* string);
extern "C" void TESForm_dtor(void* form);

// The collision layer's element array: allocator block, element count, and the
// teardown the description base performs.  src: reasoned name
struct LayerArray
{
    BSTArrayHeapAllocator m_kAlloc;  // 0x00
    BSTArrayBase m_kBase;            // 0x10

    ~LayerArray() throw()
    {
        if (m_kAlloc.data != 0)
        {
            m_kAlloc.Deallocate();
            m_kBase.size = 0;
        }
        BSTArrayBase_dtor(&m_kBase);
        BSTArrayHeapAllocator_dtor(&m_kAlloc);
    }
};

// The editor-id string member.  src: reasoned name
struct LayerString
{
    void* m_pData;  // 0x00

    ~LayerString() throw()
    {
        BSFixedString_dtor(this);
    }
};

// The component base; its teardown only restores the component vtable.
// src: reasoned name
struct LayerBaseComponent
{
    void* m_pDescriptionVtable;  // 0x00

    ~LayerBaseComponent() throw()
    {
        m_pDescriptionVtable = DAT_142c4bf38;
    }
};

// The description base: the editor string, the array and their teardown.
// src: reasoned name
struct LayerDescriptionBase : LayerBaseComponent
{
    uint8_t m_auGap08[0x20];      // 0x08
    LayerString m_kEditorString;  // 0x28
    LayerArray m_kArray;          // 0x30

    __forceinline ~LayerDescriptionBase() throw()
    {
        if (m_kArray.m_kAlloc.data != 0)
        {
            m_kArray.m_kAlloc.Deallocate();
            m_kArray.m_kBase.size = 0;
        }
    }
};

// The form base whose destructor completes the teardown.  src: reasoned name
struct LayerFormBase
{
    void* m_pFormVtable;      // 0x00
    uint8_t m_auGap08[0x18];  // 0x08

    ~LayerFormBase() throw()
    {
        TESForm_dtor(this);
    }
};

// The collision layer form.  src: RTTI (??_7BGSCollisionLayer@@6B@)
struct BGSCollisionLayer : LayerFormBase, LayerDescriptionBase
{
    ~BGSCollisionLayer() throw();
};

// Destroys the layer: restores the vtables and runs the base-class teardown.
// src: RTTI (BGSCollisionLayer)
BGSCollisionLayer::~BGSCollisionLayer() throw()
{
    this->m_pFormVtable = DAT_142c8bd18;
    this->m_pDescriptionVtable = DAT_142c8bf78;
}
}   // namespace f4m_1404a6c70

// @f4 0x1404a6cf0
// BGSCollisionLayer::Load   bgscollisionlayer.cpp:48
namespace f4m_1404a6d00 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DESC = 0x43534544,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_GNAM = 0x4D414E47,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_INTV = 0x56544E49,
    CHUNK_CNAM = 0x4D414E43,
};

class TESFile
{
public:
    uint8_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData(char* buffer);                             // reads the chunk as a string
    bool TESFile_GetChunkData_2(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void Template_Items_Load(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void MemoryManager_AutoScrapBuffer_ctor(size_t size, size_t alignment);       // constructor: allocates the buffer
    void MemoryManager_AutoScrapBuffer_dtor();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t etMemContextS;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void TESForm_LoadForm(TESFile* file);                            // loads the record header
    void TESForm_SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    void TESForm_LoadVMData(TESFile* file);                            // loads VMAD
    void TESForm_LoadSoundTagComponent(TESFile* file);                            // loads STCP
    void TESForm_LoadData(TESFile* file, void* data, uint32_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                           // looks a form up by its form ID

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);
    const char* BSFixedString_QString() const;                            // the string (c_str)
    BSFixedString* BSFixedString_ctor_2(const char* string);             // constructor
    BSFixedString& BSFixedString_op_assign(BSFixedString& other);           // move assignment
    void BSFixedString_dtor();                                         // destructor
    uint32_t QLength() const;

    const char* m_data;
};

class ScrapHeap
{
public:
    void* ScrapHeap_Allocate(size_t size, uint32_t alignment);         // Allocate
    void ScrapHeap_Deallocate(void* memory);                             // Deallocate
};

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI (TESDescription)
class TESDescription
{
public:
    virtual ~TESDescription();
    static void LoadDescriptionData(TESDescription* description, TESFile* file);

    uint8_t pad08[0x18 - 0x08];
};

class BGSCollisionLayer;

// src: symbol map (BSTArray<BGSCollisionLayer*, BSTArrayHeapAllocator>)
class CollisionLayerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool BSTArray_SetSize(uint32_t count);                           // SetSize

    BGSCollisionLayer** data_() const { return static_cast<BGSCollisionLayer**>(data); }
};

// src: RTTI (BGSCollisionLayer)
class BGSCollisionLayer : public TESForm, public TESDescription
{
public:
    virtual bool Load(TESFile* file);

    uint32_t m_collisionIndex;          // 38 BNAM
    uint32_t m_debugColor;              // 3c FNAM
    uint32_t m_flags;                   // 40 GNAM
    BSFixedString m_name;               // 48 MNAM
    CollisionLayerArray m_collidesWith; // 50 CNAM
};

// src: symbol map (BGSCollisionLayer::Load)
bool BGSCollisionLayer::Load(TESFile* file)
{
    FormTypeScope outer(0x62);
    TESForm_LoadForm(file);
    uint32_t count = (uint32_t)-1;
    ChunkID chunk = file->TESFile_GetTESChunk();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->TESFile_GetChunkData_2(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            TESForm_LoadVMData(file);
            break;
        case CHUNK_DESC:
            TESDescription::LoadDescriptionData(static_cast<TESDescription*>(this), file);
            break;
        case CHUNK_BNAM:
            file->TESFile_GetChunkData_2(&m_collisionIndex, sizeof(m_collisionIndex));
            break;
        case CHUNK_FNAM:
            file->TESFile_GetChunkData_2(&m_debugColor, sizeof(m_debugColor));
            break;
        case CHUNK_GNAM:
            file->TESFile_GetChunkData_2(&m_flags, sizeof(m_flags));
            break;
        case CHUNK_MNAM: {
            char buffer[0x104];
            file->TESFile_GetChunkData_2(buffer, sizeof(buffer));
            BSFixedString name;
            m_name.BSFixedString_op_assign(*name.BSFixedString_ctor_2(buffer));
            name.BSFixedString_dtor();
            break;
        }
        case CHUNK_INTV:
            file->TESFile_GetChunkData_2(&count, sizeof(count));
            break;
        case CHUNK_CNAM:
            if (count) {
                uint32_t* formIDs = (uint32_t*)GetMemoryManager().GetThreadScrapHeap()->ScrapHeap_Allocate(count * sizeof(uint32_t), 8);
                file->TESFile_GetChunkData_2(formIDs, count * 4);
                m_collidesWith.BSTArray_SetSize(count);
                for (uint32_t i = 0; i < count; ++i)
                    m_collidesWith.data_()[i] = (BGSCollisionLayer*)(uintptr_t)formIDs[i];
                GetMemoryManager().GetThreadScrapHeap()->ScrapHeap_Deallocate(formIDs);
            }
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->Template_Items_Load(file);
            break;
        }
        case CHUNK_STCP:
            TESForm_LoadSoundTagComponent(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->TESFile_GetTESChunk();
    }
    outer.Restore();
    return true;
}
}   // namespace f4m_1404a6d00

// @f4 0x1404a7280
// BGSCollisionLayer::ClearData   bgscollisionlayer.cpp:150
namespace f4m_1404a7290 {
// Clears a collision layer form's data: frees its list of layers it collides with.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
// A BSTArray's layout over the shared headers: its heap block, then its element count.
struct CollisionLayerArray
{
    // Frees the heap block and empties the array.
    void FreeBlock()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: RTTI (BGSCollisionLayer)
class BGSCollisionLayer
{
public:
    void BGSCollisionLayer_ClearData();

    unsigned char unknown000[0x50];
    CollisionLayerArray collidesWith;
};

void BGSCollisionLayer::BGSCollisionLayer_ClearData()
{
    collidesWith.FreeBlock();
}
}   // namespace f4m_1404a7290

// @f4 0x1404a72b0
// BGSCollisionLayer::SetDelete   bgscollisionlayer.cpp:167
namespace f4m_1404a72c0 {
void TESForm_SetDelete();

void BGSCollisionLayer_SetDelete(void)
{
    TESForm_SetDelete();
    return;
}
}   // namespace f4m_1404a72c0

// @f4 0x1404a72c0
// BGSCollisionLayer::GenerateBitField   bgscollisionlayer.cpp:156
namespace f4m_1404a72d0 {
struct Cls_1404a72d0 {
    uint8_t unk00[0x50];
    void** data;
    uint8_t unk58[8];
    uint32_t count;
};

extern "C" uint64_t BGSCollisionLayer_GenerateBitField(Cls_1404a72d0* self)
{
    uint64_t result = 0;
    uint32_t count = self->count;
    if (count != 0) {
        void** p = self->data;
        uint64_t n = count;
        do {
            void* entry = *p;
            uint32_t shift = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(entry) + 0x38);
            result |= 1ULL << shift;
            p += 1;
            --n;
        } while (n != 0);
    }
    return result;
}
}   // namespace f4m_1404a72d0

// @f4 0x1404a7300
// BGSCollisionLayer::GetCollisionLayerFromIndex   bgscollisionlayer.cpp:184
namespace f4m_1404a7310 {
// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& arResult, unsigned int auiData, unsigned int auiSeed);
}

class BGSCollisionLayer;

// src: PC_PDB_2019 (BSTScatterTableEntry<unsigned int, BGSCollisionLayer*>)
struct CollisionLayerMapEntry
{
    unsigned int key;                 // 00
    BGSCollisionLayer* value;         // 08
    CollisionLayerMapEntry* pNext;    // 10
};

// src: PC_PDB_2019 (BSTHashMap<unsigned int, BGSCollisionLayer*>, reduced)
struct CollisionLayerMap
{
    bool GetAt(unsigned int auiKey, BGSCollisionLayer*& arValue) const
    {
        CollisionLayerMapEntry* pEntry = find(auiKey);
        if (pEntry)
        {
            arValue = pEntry->value;
            return true;
        }
        return false;
    }

    CollisionLayerMapEntry* find(unsigned int auiKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        CollisionLayerMapEntry* pResult = 0;
        if (pEntries)
        {
            CollisionLayerMapEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == auiKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    char unk00[0x0c];
    unsigned int uiCapacity;              // 0c
    unsigned int uiFree;                  // 10
    unsigned int uiLastFree;              // 14
    CollisionLayerMapEntry* pSentinel;    // 18
    void* pAllocatorData;                 // 20
    CollisionLayerMapEntry* pEntries;     // 28
};

extern CollisionLayerMap DAT_1436ebab8;

class BGSCollisionLayer
{
public:
    static const BGSCollisionLayer* GetCollisionLayerFromIndex(unsigned int auiIndex);
};

// src: PC_PDB_2019 0x1404a7310
const BGSCollisionLayer* BGSCollisionLayer::GetCollisionLayerFromIndex(unsigned int auiIndex)
{
    BGSCollisionLayer* pLayer = 0;
    DAT_1436ebab8.GetAt(auiIndex, pLayer);
    return pLayer;
}
}   // namespace f4m_1404a7310

// @f4 0x1404a7380
// BSScrapArray<BGSCollisionLayer *>::BSScrapArray<BGSCollisionLayer *><BGSCollisionLayer *,BSTArrayHeapAllocator>   bsscraparray.inl:84
namespace f4m_1404a7390 {
void BSTArray_ctor(void* apThis);

void* BSScrapArray_ctor(void* apThis)
{
	BSTArray_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1404a7390

// @f4 0x1404a73a0
// BSTArray<BGSCollisionLayer *,BSScrapArrayAllocator>::BSTArray<BGSCollisionLayer *,BSScrapArrayAllocator><BGSCollisionLayer *,BSTArrayHeapAllocator>   bstarray.inl:121
namespace f4m_1404a73b0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;
class BGSCollisionLayer;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1404a73b0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown1404a73b0Functor& functor, uint32_t count, uint32_t itemSize);

// A BSTArray<BGSCollisionLayer*> on the heap allocator.
class Unknown1404a73b0Source : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BGSCollisionLayer* const* begin() const
    {
        BGSCollisionLayer* const* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<BGSCollisionLayer* const*>(data);
        }
        return first;
    }
    BGSCollisionLayer* const* end() const
    {
        BGSCollisionLayer* const* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<BGSCollisionLayer* const*>(data) + size;
        }
        return last;
    }
};

// A BSScrapArray<BGSCollisionLayer*>.
class Unknown1404a73b0 : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // Builds the array as a copy of a heap array.  src: PC_PDB_2019 0x1404a73b0 (converting copy constructor)
    Unknown1404a73b0* BSTArray_ctor(const Unknown1404a73b0Source& aCopy);

    void InitialReserve(uint32_t count)
    {
        Unknown1404a73b0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, functor, count, sizeof(BGSCollisionLayer*));
    }

    void Add(BGSCollisionLayer* const& item)
    {
        Unknown1404a73b0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(BGSCollisionLayer*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BGSCollisionLayer**>(pBuffer) + index) BGSCollisionLayer*(item);
        }
    }
};

Unknown1404a73b0* Unknown1404a73b0::BSTArray_ctor(const Unknown1404a73b0Source& aCopy)
{
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    BSTArrayBase_ctor(this);
    InitialReserve(aCopy.size);
    BGSCollisionLayer* const* item = aCopy.begin();
    BGSCollisionLayer* const* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace f4m_1404a73b0

// @f4 0x1404a74c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCollisionLayer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:342
namespace f4m_1404a74d0 {
struct HashEntry
{
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t count;
    uint32_t capacity;
    HashEntry* entries;
    HashEntry* end;

    void Find(HashEntry*& found, HashEntry* buckets, uint32_t hash, const uint32_t& key) const
    {
        found = 0;
        if (buckets)
        {
            HashEntry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
    }

    bool BSTScatterTableKernel_GetAt(HashEntry* buckets, uint32_t hash, const uint32_t& key, void*& value) const;
};

bool HashTable::BSTScatterTableKernel_GetAt(HashEntry* buckets, uint32_t hash, const uint32_t& key, void*& value) const
{
    HashEntry* entry;
    Find(entry, buckets, hash, key);
    bool found = entry != 0;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace f4m_1404a74d0

// @f4 0x1404a7530
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCollisionLayer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:962
namespace f4m_1404a7540 {
struct Node {
    uint8_t unknown0[8];
    void* f8;
    void* f10;
};

struct Cont {
    uint8_t unknown0[4];
    int count;
    int f8;
    int fC;
    uint8_t unknown10[0x10];
    Node* list;
};

struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);

// Invokes the callback on each active node, optionally returns the list to the cache, and syncs the counts.
void BSTScatterTableBase_KillTable(Cont* cont, void (*cb)(Node*, void*), bool releaseFlag)
{
    Node* node = cont->list;
    if (node) {
        int i = cont->count;
        if (i != 0) {
            do {
                --i;
                if (node->f10) {
                    cb(node, &node->f8);
                    node->f10 = 0;
                }
                ++node;
            } while (i != 0);
        }
        if (releaseFlag) {
            Node* head = cont->list;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, head, 0);
            cont->count = 0;
            cont->list = 0;
        }
    } else {
        cont->count = 0;
    }
    int c = cont->count;
    cont->f8 = c;
    cont->fC = c;
}
}   // namespace f4m_1404a7540

// @f4 0x1404a75f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCollisionLayer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:438
namespace f4m_1404a7600 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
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
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1404a7600

// @f4 0x1404a7760
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCollisionLayer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:1058
namespace f4m_1404a7770 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_1404a7770

// @f4 0x1404a7800
// BSTArray<BGSCollisionLayer *,BSTArrayHeapAllocator>::BSTArray<BGSCollisionLayer *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1404a7810 {
struct ConditionStorage
{
    void* entries;
    uint32_t capacity;
};

struct ConditionCount
{
    uint32_t size;
};

struct ConditionArray
{
    ConditionStorage storage;
    ConditionCount count;
};

ConditionStorage* BSTArrayHeapAllocator_ctor(ConditionStorage* storage);
ConditionCount* BSTArrayBase_ctor(ConditionCount* count);

ConditionArray* BSTArray_ctor_2(ConditionArray* conditions)
{
    BSTArrayHeapAllocator_ctor(&conditions->storage);
    BSTArrayBase_ctor(&conditions->count);
    return conditions;
}
}   // namespace f4m_1404a7810

// @f4 0x1404a7930
// ConcreteFormFactory<BGSCollisionLayer,136>::ConcreteFormFactory<BGSCollisionLayer,136>   tesform.h:206
namespace f4m_1404a7940 {
class TESForm;
class BGSCollisionLayer;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSCollisionLayer, 136>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(136, this);
}
}   // namespace f4m_1404a7940

// @f4 0x1404a79a0
// BSScrapArray<BGSCollisionLayer *>::~BSScrapArray<BGSCollisionLayer *>
namespace f4m_1404a79b0 {
struct BGSCollisionLayer;  // BGSCollisionLayer
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BGSCollisionLayer*, BSScrapArrayAllocator>
struct BGSCollisionLayerPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSCollisionLayerPtrArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1404a79b0

// @f4 0x1404a79d0
// BSTArray<BGSCollisionLayer *,BSScrapArrayAllocator>::~BSTArray<BGSCollisionLayer *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1404a79e0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1404a79e0

// @f4 0x1404a7a00
// BSTArray<BGSCollisionLayer *,BSTArrayHeapAllocator>::~BSTArray<BGSCollisionLayer *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1404a7a10 {
struct BGSCollisionLayer;  // BGSCollisionLayer
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSCollisionLayer*, BSTArrayHeapAllocator>
struct BGSCollisionLayerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSCollisionLayerPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1404a7a10

// @f4 0x1404a7a90
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCollisionLayer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:1024
namespace f4m_1404a7aa0 {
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

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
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
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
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
}   // namespace f4m_1404a7aa0

// @f4 0x1404a7b80
// ConcreteFormFactory<BGSCollisionLayer,136>::~ConcreteFormFactory<BGSCollisionLayer,136>   tesform.h:207
namespace f4m_1404a7b90 {
class TESForm;
class BGSCollisionLayer;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSCollisionLayer, 136>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(136);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1404a7b90

// @f4 0x1404a7c60
// BSTScatterTableEntry<unsigned int,BGSCollisionLayer *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1404a7c70 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BGSCollisionLayer*>: one slot of the hash table.
struct UintBGSCollisionLayerEntry {
    uint32_t key;
    void* value;
    UintBGSCollisionLayerEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBGSCollisionLayerEntry* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBGSCollisionLayerEntry* UintBGSCollisionLayerEntry::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_1404a7c70

// @f4 0x1404a7cb0
// ConcreteFormFactory<BGSCollisionLayer,136>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1404a7cc0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSCollisionLayer;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSCollisionLayer, 136>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSCollisionLayer, 136>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSCollisionLayer, 136>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404a7cc0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404a7d20
// ConcreteObjectFormFactory<BGSCollisionLayer,136,99,4>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1404a7d30 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSCollisionLayer;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSCollisionLayer, 136>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSCollisionLayer, 136>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSCollisionLayer, 136>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404a7d30
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404a7d90
// BGSCollisionLayer::`scalar deleting destructor'
namespace f4m_1404a7da0 {
struct HeapManager;

extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void MemoryManager_Deallocate(HeapManager* manager, void* memory, bool aligned);

class BGSCollisionLayer
{
public:
    void BGSCollisionLayer_dtor();
    void* ScalarDeletingDestructor(uint32_t flags);
};

// src: RTTI (slot 0 of the BGSCollisionLayer vtable)
// Runs the destructor, then frees the block when bit 0 of flags is set.
void* BGSCollisionLayer::ScalarDeletingDestructor(uint32_t flags)
{
    BGSCollisionLayer_dtor();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1404a7da0

// @f4 0x1404a7df0
// BSTArray<BGSCollisionLayer *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1404a7e00 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_1404a7e00

// @f4 0x1404a7e50
// BSTArray<BGSCollisionLayer *,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_1404a7e60 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_Add_2(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_1404a7e60

// @f4 0x1404a7eb0
// BSTArray<BGSCollisionLayer *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1404a7ec0 {
struct BGSCollisionLayer;  // BGSCollisionLayer
class ScrapHeap;

// BSTArray<BGSCollisionLayer*, BSScrapArrayAllocator>
struct BGSCollisionLayerPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSCollisionLayerPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSCollisionLayer*));
}
}   // namespace f4m_1404a7ec0

// @f4 0x1404a7ef0
// BSTArray<BGSCollisionLayer *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1404a7f00 {
struct BGSCollisionLayer;  // BGSCollisionLayer

// BSTArray<BGSCollisionLayer*, BSTArrayHeapAllocator>
struct BGSCollisionLayerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSCollisionLayerPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSCollisionLayer*));
}
}   // namespace f4m_1404a7f00

// @f4 0x1404a7f30
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSCollisionLayer *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1404a7f40 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BGSCollisionLayer*>: one slot of the hash table.
struct UintBGSCollisionLayerEntry {
    uint32_t key;
    void* value;
    UintBGSCollisionLayerEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BGSCollisionLayer*>>
struct UintBGSCollisionLayerEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBGSCollisionLayerEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(UintBGSCollisionLayerEntry), 0, false);
}
}   // namespace f4m_1404a7f40

// @f4 0x1404a7f80
// BSTArray<BGSCollisionLayer *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1404a7f90 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1404a7f90

// @f4 0x1404a7fb0
// BSTArray<BGSCollisionLayer *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1404a7fc0 {
struct BGSCollisionLayer;  // BGSCollisionLayer

// BSTArray<BGSCollisionLayer*, BSTArrayHeapAllocator>
struct BGSCollisionLayerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSCollisionLayerPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1404a7fc0

// @f4 0x1404a8010
// ConcreteFormFactory<BGSCollisionLayer,136>::Create   tesform.h:210
namespace f4m_1404a8020 {
class MemoryManager;
class BGSCollisionLayer;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSCollisionLayer* BGSCollisionLayer_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSCollisionLayer, static_cast<ENUM_FORM_ID>(136)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSCollisionLayer* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSCollisionLayer* ConcreteFormFactory<BGSCollisionLayer, static_cast<ENUM_FORM_ID>(136)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x68;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BGSCollisionLayer_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1404a8020

// @f4 0x1404a8060
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSCollisionLayer *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1404a8070 {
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
}   // namespace f4m_1404a8070

// @f4 0x1404a80e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCollisionLayer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:301
namespace f4m_1404a80f0 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace f4m_1404a80f0

// @f4 0x1404a8140
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCollisionLayer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:1133
namespace f4m_1404a8150 {
void BSCRC32_GenerateCRC(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_1404a8150
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_1404a8150* next;
};

struct HashMap_1404a8150
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_1404a8150* sentinel;
    uint64_t unk18;
    HashMapEntry_1404a8150* entries;
};

bool BSTScatterTableBase_GetAtImpl(const HashMap_1404a8150* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, a_key, 0);

    const HashMapEntry_1404a8150* found = 0;
    if (a_map->entries) {
        const HashMapEntry_1404a8150* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_1404a8150

// @f4 0x1404a81d0
// ConcreteFormFactory<BGSCollisionLayer,136>::GetFormID   tesform.h:219
namespace f4m_1404a81e0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSCollisionLayer factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSCollisionLayerFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x88);
}
}   // namespace f4m_1404a81e0

// @f4 0x1404a81e0
// ConcreteFormFactory<BGSCollisionLayer,136>::GetFormName   tesform.h:215
namespace f4m_1404a81f0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404a81f0

// @f4 0x1404a81f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCollisionLayer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:236
namespace f4m_1404a8200 {
// BSTScatterTableEntry<uint, BGSCollisionLayer*>: one slot of the hash table.
struct UintBGSCollisionLayerEntry {
    uint32_t key;
    void* value;
    UintBGSCollisionLayerEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSCollisionLayer*: the counts of a hash table.
struct UintBGSCollisionLayerEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSCollisionLayerEntry* BSTScatterTableKernel_GetNewEntry(UintBGSCollisionLayerEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSCollisionLayerEntry* UintBGSCollisionLayerEntryKernel::BSTScatterTableKernel_GetNewEntry(UintBGSCollisionLayerEntry* entries)
{
    UintBGSCollisionLayerEntry* entry = nullptr;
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
}   // namespace f4m_1404a8200

// @f4 0x1404a8250
// ConcreteObjectFormFactory<BGSCollisionLayer,136,99,4>::GetObjectCategory   tesform.h:235
namespace f4m_1404a8260 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSCollisionLayer factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSCollisionLayerFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace f4m_1404a8260

// @f4 0x1404a8260
// ConcreteObjectFormFactory<BGSCollisionLayer,136,99,4>::GetObjectName   tesform.h:233
namespace f4m_1404a8270 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404a8270

// @f4 0x1404a8270
// ConcreteObjectFormFactory<BGSCollisionLayer,136,99,4>::GetObjectType   tesform.h:234
namespace f4m_1404a8280 {
class CollisionLayerFormFactory
{
public:
    unsigned int ConcreteObjectFormFactory_GetObjectType() const;
};

// The factory's registered object type for BGSCollisionLayer.
unsigned int CollisionLayerFormFactory::ConcreteObjectFormFactory_GetObjectType() const
{
    return 99;
}
}   // namespace f4m_1404a8280

// @f4 0x1404a8280
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCollisionLayer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:217
namespace f4m_1404a8290 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1404a8290

// @f4 0x1404a82a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCollisionLayer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:215
namespace f4m_1404a82b0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1404a82b0

// @f4 0x1404a82c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCollisionLayer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:213
namespace f4m_1404a82d0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1404a82d0

// @f4 0x1404a82d0
// BSTArray<BGSCollisionLayer *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1404a82e0 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1404a82e0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1404a82e0::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1404a82e0

// @f4 0x1404a8330
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCollisionLayer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:148
namespace f4m_1404a8340 {
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1404a8340

// @f4 0x1404a8340
// BSTScatterTableDefaultKVStorage<unsigned int,BGSCollisionLayer *>::QKey   bstscattertable.h:1615
namespace f4m_1404a8350 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey(void* self) { return self; }
}   // namespace f4m_1404a8350

// @f4 0x1404a8350
// BSTScatterTableEntry<unsigned int,BGSCollisionLayer *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1404a8360 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey(void* self) { return self; }
}   // namespace f4m_1404a8360

// @f4 0x1404a8360
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCollisionLayer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:163
namespace f4m_1404a8370 {
// src: reasoned name

extern unsigned char DAT_1436ebae8[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_1436ebae8;
}
}   // namespace f4m_1404a8370

// @f4 0x1404a8370
// BSTScatterTableDefaultKVStorage<unsigned int,BGSCollisionLayer *>::QValue   bstscattertable.h:1616
namespace f4m_1404a8380 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1404a8380

// @f4 0x1404a8380
// BSTScatterTableEntry<unsigned int,BGSCollisionLayer *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1404a8390 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1404a8390

// @f4 0x1404a8390
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCollisionLayer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1404a83a0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_2(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1404a83a0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1404a84b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCollisionLayer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:370
namespace f4m_1404a84c0 {
struct ScatterEntry
{
    uint32_t key;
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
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
}   // namespace f4m_1404a84c0

// @f4 0x1404a8600
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCollisionLayer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:1077
namespace f4m_1404a8610 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1404a8610
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1404a8610* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_1404a8610* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_2(HashMap_1404a8610* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_1404a8610

// @f4 0x1404a8690
// BSTArray<BGSCollisionLayer *,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1404a86a0 {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_1404a86a0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_SetSize(PointerArray_1404a86a0* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, count, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_1404a86a0

// @f4 0x1429cfbc0
// `anonymous namespace'::`dynamic initializer for 'CollisionLayerMap''   bgscollisionlayer.cpp:30
namespace f4m_1429cfbd0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_f(void (*)());
void destroy_CollisionLayerMap();

void init_CollisionLayerMap()
{
    atexit_f(destroy_CollisionLayerMap);
}
}   // namespace f4m_1429cfbd0

// @f4 0x1429cfbd0
// `anonymous namespace'::`dynamic initializer for 'sCollisionLayerFactory''   bgscollisionlayer.cpp:28
namespace f4m_1429cfbe0 {
extern void* sCollisionLayerFactory_f;
extern void* DAT_142c8c008[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sCollisionLayerFactory();
int atexit_f(void (*apFunc)());

void init_sCollisionLayerFactory()
{
	IFormFactory_RegisterFormFactory(0x88, &sCollisionLayerFactory_f);
	sCollisionLayerFactory_f = DAT_142c8c008;
	atexit_f(destroy_sCollisionLayerFactory);
}
}   // namespace f4m_1429cfbe0

// @f4 0x142b6b820
// `anonymous namespace'::`dynamic atexit destructor for 'CollisionLayerMap''
namespace f4m_142b6b830 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436ebac0;
void BSTScatterTableBase_dtor(void *object);

void destroy_CollisionLayerMap() { BSTScatterTableBase_dtor(&DAT_1436ebac0); }
}   // namespace f4m_142b6b830
