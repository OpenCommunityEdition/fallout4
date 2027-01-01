#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include "BSSpinLock.h"

// @f4 0x1404b2e20
// BGSMaterialType::BGSMaterialType   bgsmaterialtype.cpp:35
namespace f4m_1404b2e30 {
extern "C" void TESForm_ctor(void* self);
extern "C" void TESModel_ctor(void* self);
extern "C" void BSFixedString_ctor(void* self);
extern "C" void* DAT_142c90218;
extern "C" uint32_t NiColor_WHITE;
extern "C" uint32_t DAT_143848c24;
extern "C" uint32_t DAT_143848c28;

struct BGSMaterialType_1404b2e30 {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t unk1a;
    uint8_t unk1b[0x5];
    uint64_t unk20;
    uint8_t unk28[0x28];
    uint64_t unk50;
    uint64_t unk58;
    uint8_t unk60[0x8];
    uint32_t unk68;
    uint32_t unk6c;
    uint32_t unk70;
    uint32_t unk74;
    uint32_t unk78;
    uint32_t unk7c;
};

extern "C" BGSMaterialType_1404b2e30* BGSMaterialType_ctor(BGSMaterialType_1404b2e30* self)
{
    TESForm_ctor(self);
    self->vtable = &DAT_142c90218;
    TESModel_ctor(&self->unk20);
    self->unk50 = 0;
    self->unk58 = 0;
    BSFixedString_ctor(&self->unk60);
    self->unk68 = 0;
    self->unk6c = NiColor_WHITE;
    self->unk70 = DAT_143848c24;
    self->unk74 = DAT_143848c28;
    self->unk78 = 0x3f800000U;
    self->unk7c = 0;
    self->unk1a = 0x66;
    return self;
}
}   // namespace f4m_1404b2e30

// @f4 0x1404b3010
// BGSMaterialType::Load   bgsmaterialtype.cpp:71
namespace f4m_1404b3020 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_CNAM = 0x4D414E43,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_HNAM = 0x4D414E48,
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

class TESModel
{
public:
    virtual ~TESModel();
    void TESModel_LoadModelChunk(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
};

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);
    const char* BSFixedString_QString() const;                            // the string (c_str)
    BSFixedString* BSFixedString_ctor_2(const char* string);             // constructor
    BSFixedString& BSFixedString_op_assign(BSFixedString& other);           // move assignment
    void BSFixedString_dtor();                                         // destructor

    const char* m_data;
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void TESTexture_LoadTextureChunk(TESFile* file);                            // loads a texture path

    BSFixedString m_textureName;    // 08
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void fn01();
    virtual void fn02();
    virtual void fn03();
    virtual void fn04();
    virtual void fn05();
    virtual void fn06();
    virtual void fn07();
    virtual const char* GetFullName();                           // slot 8
    void TESFullName_LoadFullNameChunk(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};

// src: reasoned name (named member at 0x20, virtual setter at slot 8)
class MaterialTypeName
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void SetName(const char* name);                       // slot 8

    uint8_t pad08[0x30 - 0x08];
};

class BGSImpactDataSet;

// src: RTTI (BGSMaterialType)
class BGSMaterialType : public TESForm
{
public:
    virtual bool Load(TESFile* file);

    void BGSMaterialType_CalcMaterialID();                                         // CalcMaterialID

    MaterialTypeName m_name;                // 20 ANAM
    BGSMaterialType* m_parent;              // 50 PNAM
    BGSImpactDataSet* m_havokImpactDataSet; // 58 HNAM
    BSFixedString m_breakableFXModel;       // 60 MNAM
    uint8_t pad68[0x6c - 0x68];
    float m_color[3];                       // 6c CNAM
    float m_buoyancy;                       // 78 BNAM
    uint32_t m_flags;                       // 7c FNAM
};

// src: symbol map (BGSMaterialType::Load)
bool BGSMaterialType::Load(TESFile* file)
{
    FormTypeScope outer(0x62);
    TESForm_LoadForm(file);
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
        case CHUNK_ANAM: {
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor(file->m_chunkSize, 8);
            char* name = buffer.m_data;
            file->TESFile_GetChunkData(name);
            m_name.SetName(name);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            break;
        }
        case CHUNK_PNAM: {
            uint32_t formID = 0;
            file->TESFile_GetChunkData_2(&formID, sizeof(formID));
            m_parent = (BGSMaterialType*)(uintptr_t)formID;
            break;
        }
        case CHUNK_MNAM: {
            char buffer[0x104];
            file->TESFile_GetChunkData_2(buffer, sizeof(buffer));
            BSFixedString model;
            m_breakableFXModel.BSFixedString_op_assign(*model.BSFixedString_ctor_2(buffer));
            model.BSFixedString_dtor();
            BGSMaterialType_CalcMaterialID();
            break;
        }
        case CHUNK_CNAM:
            file->TESFile_GetChunkData_2(m_color, sizeof(m_color));
            break;
        case CHUNK_BNAM:
            file->TESFile_GetChunkData_2(&m_buoyancy, sizeof(m_buoyancy));
            break;
        case CHUNK_FNAM:
            file->TESFile_GetChunkData_2(&m_flags, sizeof(m_flags));
            break;
        case CHUNK_HNAM: {
            uint32_t formID = 0;
            file->TESFile_GetChunkData_2(&formID, sizeof(formID));
            m_havokImpactDataSet = (BGSImpactDataSet*)(uintptr_t)formID;
            break;
        }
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
}   // namespace f4m_1404b3020

// @f4 0x1404b3390
// BGSMaterialType::InitItemImpl   bgsmaterialtype.cpp:158
namespace f4m_1404b33a0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint32_t auiKey, uint32_t auiSeed);
}

extern __declspec(thread) uint32_t etMemContextS;  // memory context (form type) of this thread

// Saves the thread's form type and sets a new one.  src: reasoned name
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

class TESFile;

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);
    static void AddCompileIndex(uint32_t& arFormID, TESFile* apFile);
    TESFile* GetFile(int32_t aiIndex);
    // src: symbol map (TESForm::SetInitialized)
    void TESForm_SetInitialized(bool abInitialized);

    bool IsInitialized() const { return (iFormFlags >> 3) & 1; }

    uint8_t pad08[0x10 - 0x08];
    uint32_t iFormFlags;        // 10
    uint8_t pad14[0x1a - 0x14];
    uint8_t cFormType;          // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

// src: PC_PDB_2019
class BGSImpactDataSet : public TESForm
{
};

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, typename Traits::ValueType arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
};

class BGSMaterialType;

typedef BSTScatterTableTraits<uint32_t, BGSMaterialType*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<uint32_t>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, BGSMaterialType*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    MaterialTypeTraits;

extern BSTScatterTable<MaterialTypeTraits> DAT_1436ef340;    // the material ID -> material type map

// src: PC_PDB_2019
class BGSMaterialType : public TESForm
{
public:
    virtual void InitItemImpl();

    uint8_t BreakableFXModel[0x50 - 0x20];  // 20 (TESModel)
    BGSMaterialType* pParentType;           // 50
    BGSImpactDataSet* pHavokImpactDataSet;  // 58
    const char* MaterialName;               // 60 (BSFixedString)
    uint32_t uiMaterialID;                  // 68
    float MaterialColor[3];                 // 6c (NiColor)
    float fBuoyancy;                        // 78
    uint32_t uiFlags;                       // 7c
};

// src: PC_PDB_2019 0x1404b33a0
void BGSMaterialType::InitItemImpl()
{
    FormTypeScope scope(0x62);
    if (!IsInitialized()) {
        {
            uint32_t uitempint;
            if (pParentType) {
                uitempint = (uint32_t)(uintptr_t)pParentType;
                AddCompileIndex(uitempint, GetFile(-1));
                TESForm* pform = GetFormByNumericID(uitempint);
                if (pform && pform->cFormType == 0x66)
                    pParentType = static_cast<BGSMaterialType*>(pform);
                else
                    pParentType = 0;
            }
            if (pHavokImpactDataSet) {
                uitempint = (uint32_t)(uintptr_t)pHavokImpactDataSet;
                AddCompileIndex(uitempint, GetFile(-1));
                TESForm* pform = GetFormByNumericID(uitempint);
                if (pform && pform->cFormType == 0x68)
                    pHavokImpactDataSet = static_cast<BGSImpactDataSet*>(pform);
                else
                    pHavokImpactDataSet = 0;
            }
        }
        DAT_1436ef340.SetAt(uiMaterialID, this);
        TESForm_SetInitialized(true);
    }
    scope.Restore();
}
}   // namespace f4m_1404b33a0

// @f4 0x1404b3510
// BGSMaterialType::ClearData   bgsmaterialtype.cpp:63
namespace f4m_1404b3520 {
class FUN_1404b3520_Interface
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();    virtual void Run(); // 0x18
};

// Reasoned: forwards to the interface member at 0x20.
struct FUN_1404b3520_Owner
{
    void BGSMaterialType_ClearData();

    uint8_t                 unk00[0x20];
    FUN_1404b3520_Interface part; // 0x20
};

void FUN_1404b3520_Owner::BGSMaterialType_ClearData()
{
    part.Run();
}
}   // namespace f4m_1404b3520

// @f4 0x1404b3530
// BGSMaterialType::IsDescendant   bgsmaterialtype.cpp:284
namespace f4m_1404b3540 {
struct Node
{
    uint8_t unknown000[0x50];
    Node* unknown050;
};

bool BGSMaterialType_IsDescendant(Node* first, Node* last)
{
    bool found = false;
    if (last != nullptr && first != nullptr) {
        do {
            if (found)
                break;
            found = (first == last);
            if (!found)
                first = first->unknown050;
        } while (first != nullptr);
    }
    return found;
}
}   // namespace f4m_1404b3540

// @f4 0x1404b3560
// BGSMaterialType::GetModelForBreakableFX   bgsmaterialtype.cpp:274
namespace f4m_1404b3570 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

void* BGSMaterialType_GetModelForBreakableFX(UnkObject* self) {
    return &self->unk28;
}
}   // namespace f4m_1404b3570

// @f4 0x1404b3570
// BGSMaterialType::GetMaterialFromID   bgsmaterialtype.cpp:235
namespace f4m_1404b3580 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct BGSMaterialTypeHashEntry
{
    uint32_t key;
    uint8_t pad04[4];
    void* value;
    BGSMaterialTypeHashEntry* next;
};

extern uint32_t DAT_1436ef344;
extern BGSMaterialTypeHashEntry* DAT_1436ef350;
extern BGSMaterialTypeHashEntry* DAT_1436ef360;

__forceinline BGSMaterialTypeHashEntry* find_entry(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    BGSMaterialTypeHashEntry* result = 0;
    BGSMaterialTypeHashEntry* entries = DAT_1436ef360;
    if (entries)
    {
        BGSMaterialTypeHashEntry* entry = &entries[(uint64_t)(DAT_1436ef344 - 1) & hash];
        if (entry && entry->next)
        {
            BGSMaterialTypeHashEntry* sentinel = DAT_1436ef350;
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return result;
}

// src: PC_PDB_2019 0x1404b3580
void* BGSMaterialType_GetMaterialFromID(unsigned int auiID)
{
    void* value = 0;
    BGSMaterialTypeHashEntry* entry = find_entry(auiID);
    if (entry)
        value = entry->value;
    return value;
}
}   // namespace f4m_1404b3580

// @f4 0x1404b35f0
// BGSMaterialType::GetColorByMaterial   bgsmaterialtype.cpp:247
namespace f4m_1404b3600 {
uint64_t BGSMaterialType_GetMaterialFromID();

extern unsigned char NiColor_WHITE[];

uint64_t BGSMaterialType_GetColorByMaterial()
{
    const uint64_t callResult1 = BGSMaterialType_GetMaterialFromID();
    if (!(callResult1 == 0)) {
        return (callResult1 + 0x6c);
    }
    return reinterpret_cast<uintptr_t>(NiColor_WHITE);
}
}   // namespace f4m_1404b3600

// @f4 0x1404b3620
// BGSMaterialType::GetIsStairs   bgsmaterialtype.cpp:256
namespace f4m_1404b3630 {
struct FUN_1404b3630_Data
{
    uint8_t unk00[0x7c];
    uint8_t flag : 1; // 0x7c
    uint8_t unkHigh : 7;
};

struct FUN_1404b3630_Object;
FUN_1404b3630_Data* BGSMaterialType_GetMaterialFromID(FUN_1404b3630_Object* object);

// Reasoned: whether the object's data has the flag set (bit 0 at 0x7c).
struct FUN_1404b3630_Object
{
    bool BGSMaterialType_GetIsStairs();
};

bool FUN_1404b3630_Object::BGSMaterialType_GetIsStairs()
{
    FUN_1404b3630_Data* data = BGSMaterialType_GetMaterialFromID(this);
    if (data)
        return data->flag;
    return false;
}
}   // namespace f4m_1404b3630

// @f4 0x1404b3650
// BGSMaterialType::GetMaterialName   bgsmaterialtype.cpp:265
namespace f4m_1404b3660 {
struct Object;

struct Object
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
Object* BGSMaterialType_GetMaterialFromID(void*, void*);
void* BSFixedString_ctor_2(void*, void*);
void* BSFixedString_op_assign_2(void*, void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

bool BGSMaterialType_GetMaterialName(void* apArg1, void* apArg2)
{
    Object* result = (Object*)(BGSMaterialType_GetMaterialFromID(apArg1, apArg2));
    void* value4;
    if (result != 0)
    {
        value4 = &result->m60;
    }
    else
    {
        if ((DAT_1458d4178 & 1) == 0)
        {
            DAT_1458d4178 = DAT_1458d4178 | 1;
            BSFixedString_ctor_2(DAT_1458d4170, DAT_142c4bb83);
            atexit_f(QEmptyString_2_destroy_empty);
        }
        value4 = DAT_1458d4170;
    }
    BSFixedString_op_assign_2(apArg2, value4);
    return (result != 0);
}
}   // namespace f4m_1404b3660

// @f4 0x1404b36e0
// BGSMaterialType::CalcMaterialID   bgsmaterialtype.cpp:222
namespace f4m_1404b36f0 {
extern "C" void* BSFixedString_QString(void* self);
extern "C" void BSCRC32_GenerateCRC_2(void* self, void* ptr, uint32_t flag, uint32_t zero);

extern "C" void BGSMaterialType_CalcMaterialID(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* result = BSFixedString_QString(p + 0x60);
    if (result != nullptr) {
        BSCRC32_GenerateCRC_2(p + 0x68, result, 1, 0);
    } else {
        *reinterpret_cast<uint32_t*>(p + 0x68) = 0;
    }
}
}   // namespace f4m_1404b36f0

// @f4 0x1404b3720
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSMaterialType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:606
namespace f4m_1404b3730 {
struct ScatterTableEntry1404b3730
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry1404b3730* next;
};

struct ScatterTable1404b3730
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1404b3730* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_1404b3730(ScatterTable1404b3730* table, ScatterTableEntry1404b3730* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1404b3730* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1404b3730* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1404b3730* next = entry->next;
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
}   // namespace f4m_1404b3730

// @f4 0x1404b37f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSMaterialType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:342
namespace f4m_1404b3800 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_1404b3800

// @f4 0x1404b3860
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSMaterialType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:962
namespace f4m_1404b3870 {
// Empties a scatter table: calls the given function on the key and value of every used entry and unlinks it;
// when asked, also frees the entry array. The free count and index restart at the capacity.

typedef unsigned int uint32_t;

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* heap, int* state);                 // heap initialization
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);  // MemoryManager::Deallocate (src: CommonLibF4)

inline void FreeMemory(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, block, false);
}

// BSTScatterTable's bookkeeping (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char key[8];
        unsigned char value[8];
        Entry* next;
    };

    typedef void (*DestroyFunction)(void* key, void* value);

    void BSTScatterTableBase_KillTable(DestroyFunction destroy, bool release);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    unsigned char unknown010[0x10];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_KillTable(DestroyFunction destroy, bool release)
{
    if (entries)
    {
        Entry* entry = entries;
        uint32_t count = capacity;
        while (count--)
        {
            if (entry->next)
            {
                destroy(entry->key, entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (release)
        {
            FreeMemory(entries);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeIndex = capacity;
}
}   // namespace f4m_1404b3870

// @f4 0x1404b3920
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSMaterialType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:438
namespace f4m_1404b3930 {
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
}   // namespace f4m_1404b3930

// @f4 0x1404b3a90
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSMaterialType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:1058
namespace f4m_1404b3aa0 {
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
}   // namespace f4m_1404b3aa0

// @f4 0x1404b3c20
// ConcreteFormFactory<BGSMaterialType,102>::ConcreteFormFactory<BGSMaterialType,102>   tesform.h:206
namespace f4m_1404b3c30 {
class TESForm;
class BGSMaterialType;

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
ConcreteFormFactory<BGSMaterialType, 102>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(102, this);
}
}   // namespace f4m_1404b3c30

// @f4 0x1404b3cd0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSMaterialType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:1024
namespace f4m_1404b3ce0 {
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
}   // namespace f4m_1404b3ce0

// @f4 0x1404b3dc0
// ConcreteFormFactory<BGSMaterialType,102>::~ConcreteFormFactory<BGSMaterialType,102>   tesform.h:207
namespace f4m_1404b3dd0 {
class TESForm;
class BGSMaterialType;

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
ConcreteFormFactory<BGSMaterialType, 102>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(102);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1404b3dd0

// @f4 0x1404b3e40
// BSTScatterTableEntry<unsigned int,BGSMaterialType *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1404b3e50 {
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

// BSTScatterTableEntry<uint, BGSMaterialType*>: one slot of the hash table.
struct UintBGSMaterialTypeEntry {
    uint32_t key;
    void* value;
    UintBGSMaterialTypeEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBGSMaterialTypeEntry* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBGSMaterialTypeEntry* UintBGSMaterialTypeEntry::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_1404b3e50

// @f4 0x1404b3e90
// ConcreteFormFactory<BGSMaterialType,102>::`scalar deleting destructor'
namespace f4m_1404b3ea0 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for BGSMaterialType (form type 0x66).
struct BGSMaterialTypeFormFactory {
    const void* vtable;
};

extern const void* const DAT_142c90478; // ConcreteFormFactory<BGSMaterialType, 102> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(BGSMaterialTypeFormFactory* factory);

// src: RTTI ConcreteFormFactory<BGSMaterialType,102> (scalar deleting destructor)
BGSMaterialTypeFormFactory* BGSMaterialTypeFormFactory_DeletingDestructor(BGSMaterialTypeFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142c90478;
    IFormFactory_UnregisterFormFactory(0x66);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_1404b3ea0

// @f4 0x1404b3f00
// ConcreteObjectFormFactory<BGSMaterialType,102,75,6>::`scalar deleting destructor'
namespace f4m_1404b3f10 {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const DAT_142c90478[];
void IFormFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfBGSMaterialType; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfBGSMaterialType(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c90478;
    IFormFactory_UnregisterFormFactory(102);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404b3f10

// @f4 0x1404b3f70
// BGSMaterialType::`scalar deleting destructor'
namespace f4m_1404b3f80 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSMaterialType_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSMaterialType_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSMaterialType_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404b3f80

// @f4 0x1404b3fd0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSMaterialType *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1404b3fe0 {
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

// BSTScatterTableEntry<uint, BGSMaterialType*>: one slot of the hash table.
struct UintBGSMaterialTypeEntry {
    uint32_t key;
    void* value;
    UintBGSMaterialTypeEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BGSMaterialType*>>
struct UintBGSMaterialTypeEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBGSMaterialTypeEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(UintBGSMaterialTypeEntry), 0, false);
}
}   // namespace f4m_1404b3fe0

// @f4 0x1404b4040
// ConcreteFormFactory<BGSMaterialType,102>::Create   tesform.h:210
namespace f4m_1404b4050 {
class MemoryManager;
class BGSMaterialType;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSMaterialType* BGSMaterialType_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSMaterialType, static_cast<ENUM_FORM_ID>(102)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSMaterialType* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSMaterialType* ConcreteFormFactory<BGSMaterialType, static_cast<ENUM_FORM_ID>(102)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x80;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return BGSMaterialType_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1404b4050

// @f4 0x1404b4090
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSMaterialType *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1404b40a0 {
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
}   // namespace f4m_1404b40a0

// @f4 0x1404b40f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSMaterialType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:301
namespace f4m_1404b4100 {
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
}   // namespace f4m_1404b4100

// @f4 0x1404b4150
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSMaterialType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:1133
namespace f4m_1404b4160 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace f4m_1404b4160

// @f4 0x1404b41e0
// ConcreteFormFactory<BGSMaterialType,102>::GetFormID   tesform.h:219
namespace f4m_1404b41f0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSMaterialType factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSMaterialTypeFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x66);
}
}   // namespace f4m_1404b41f0

// @f4 0x1404b41f0
// ConcreteFormFactory<BGSMaterialType,102>::GetFormName   tesform.h:215
namespace f4m_1404b4200 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404b4200

// @f4 0x1404b4200
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSMaterialType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:236
namespace f4m_1404b4210 {
// BSTScatterTableEntry<uint, BGSMaterialType*>: one slot of the hash table.
struct UintBGSMaterialTypeEntry {
    uint32_t key;
    void* value;
    UintBGSMaterialTypeEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSMaterialType*: the counts of a hash table.
struct UintBGSMaterialTypeEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSMaterialTypeEntry* BSTScatterTableKernel_GetNewEntry(UintBGSMaterialTypeEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSMaterialTypeEntry* UintBGSMaterialTypeEntryKernel::BSTScatterTableKernel_GetNewEntry(UintBGSMaterialTypeEntry* entries)
{
    UintBGSMaterialTypeEntry* entry = nullptr;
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
}   // namespace f4m_1404b4210

// @f4 0x1404b4260
// ConcreteObjectFormFactory<BGSMaterialType,102,75,6>::GetObjectCategory   tesform.h:235
namespace f4m_1404b4270 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSMaterialType factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSMaterialTypeFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace f4m_1404b4270

// @f4 0x1404b4270
// ConcreteObjectFormFactory<BGSMaterialType,102,75,6>::GetObjectName   tesform.h:233
namespace f4m_1404b4280 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404b4280

// @f4 0x1404b4280
// ConcreteObjectFormFactory<BGSMaterialType,102,75,6>::GetObjectType   tesform.h:234
namespace f4m_1404b4290 {
class BGSMaterialType;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<BGSMaterialType, 102, 75, 6> {
public:
    virtual unsigned ConcreteObjectFormFactory_GetObjectType() const;
};

unsigned ConcreteObjectFormFactory<BGSMaterialType, 102, 75, 6>::ConcreteObjectFormFactory_GetObjectType() const
{
    return 75;
}
}   // namespace f4m_1404b4290

// @f4 0x1404b4290
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSMaterialType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:217
namespace f4m_1404b42a0 {
// 0x18-stride element.
struct Elem150 {
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

// Table descriptor: capacity-1 mask source at +4.
struct Cap150 {
    char pad1[4];           // Q4 debt (0x00-0x03)
    uint32_t f04;           // +0x04 capacity
};

void* BSTScatterTableKernel_HashToEntry(Cap150* p1, void* table, uint32_t key)
{
    Elem150* t = (Elem150*)table;
    return &t[(p1->f04 - 1) & key];
}
}   // namespace f4m_1404b42a0

// @f4 0x1404b42b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSMaterialType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:215
namespace f4m_1404b42c0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1404b42c0

// @f4 0x1404b42d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSMaterialType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:213
namespace f4m_1404b42e0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1404b42e0

// @f4 0x1404b42e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSMaterialType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:701
namespace f4m_1404b42f0 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void BSTScatterTableKernel_InitializeTable(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace f4m_1404b42f0

// @f4 0x1404b4300
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSMaterialType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:148
namespace f4m_1404b4310 {
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1404b4310

// @f4 0x1404b4310
// BGSMaterialType::QIsStairs   bgsmaterialtype.h:65
namespace f4m_1404b4320 {
struct Record_1404b4320
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6c;
    unsigned int unk70;
    unsigned int unk74;
    unsigned int unk78;
    unsigned int unk7c;
};
unsigned int BGSMaterialType_QIsStairs(const Record_1404b4320* record)
{
    return record->unk7c & 0x1u;
}
}   // namespace f4m_1404b4320

// @f4 0x1404b4320
// BSTScatterTableDefaultKVStorage<unsigned int,BGSMaterialType *>::QKey   bstscattertable.h:1615
namespace f4m_1404b4330 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey(void* self) { return self; }
}   // namespace f4m_1404b4330

// @f4 0x1404b4330
// BSTScatterTableEntry<unsigned int,BGSMaterialType *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1404b4340 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey(void* self) { return self; }
}   // namespace f4m_1404b4340

// @f4 0x1404b4340
// BGSMaterialType::QMaterialColor   bgsmaterialtype.h:63
namespace f4m_1404b4350 {
struct UnkObject {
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
    uint64_t unk60;
    uint32_t unk68;
    uint8_t unk6C;
};

void* BGSMaterialType_QMaterialColor(UnkObject* self) {
    return &self->unk6C;
}
}   // namespace f4m_1404b4350

// @f4 0x1404b4350
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSMaterialType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:163
namespace f4m_1404b4360 {
// src: reasoned name

extern unsigned char DAT_1436ef378[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_1436ef378;
}
}   // namespace f4m_1404b4360

// @f4 0x1404b4360
// BSTScatterTableDefaultKVStorage<unsigned int,BGSMaterialType *>::QValue   bstscattertable.h:1616
namespace f4m_1404b4370 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1404b4370

// @f4 0x1404b4370
// BSTScatterTableEntry<unsigned int,BGSMaterialType *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1404b4380 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1404b4380

// @f4 0x1404b4380
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSMaterialType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:916
namespace f4m_1404b4390 {
struct MemoryManager;
extern "C" void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void  MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void  BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

extern "C" MemoryManager DAT_1438cc980;
extern "C" uint32_t      DAT_1438cce00;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, 8-byte value> (24-byte entry)  // src: modding community
struct ScatterTableEntry {
    uint32_t           key;
    uint64_t           value;
    ScatterTableEntry* next;
};

struct BSTScatterTable;
extern "C" void BSTScatterTableKernel_SetAt_2(
    BSTScatterTable*   table,
    ScatterTableEntry* entries,
    uint32_t           hash,
    ScatterTableEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t                 tableFlags;
    uint32_t                 capacity;
    uint32_t                 freeCount;
    uint32_t                 lastFree;
    const ScatterTableEntry* sentinel;
    uint64_t                 allocatorTag;
    ScatterTableEntry*       entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash();
};

void BSTScatterTable::BSTScatterTableBase_Rehash() {
    uint32_t           oldCapacity = capacity;
    ScatterTableEntry* oldEntries  = entries;
    uint32_t           newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterTableEntry* newEntries = static_cast<ScatterTableEntry*>(MemoryManager_Allocate(
        MemoryManager::GetSingleton(),
        static_cast<size_t>(newCapacity) * sizeof(ScatterTableEntry),
        0,
        false));
    capacity  = newCapacity;
    freeCount = newCapacity;
    entries   = newEntries;
    lastFree  = newCapacity;

    if (newEntries) {
        ScatterTableEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterTableEntry* entry     = oldEntries;
        uint32_t           remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1404b4390

// @f4 0x1404b4490
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BGSMaterialType *,BSTDefaultScatterTable<unsigned int,BGSMaterialType *> > >::Remove   bsthashmap.h:238
namespace f4m_1404b44a0 {
struct UnkMap_1404b44a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_1404b44a0
{
    uint64_t unk00;
    UnkMap_1404b44a0 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_1404b44a0* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove(UnkOwner_1404b44a0* a_this, const uint32_t* a_key)
{
    UnkMap_1404b44a0* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_1404b44a0

// @f4 0x1404b44e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSMaterialType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:691
namespace f4m_1404b44f0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_1404b44f0

// @f4 0x1404b4500
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSMaterialType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:1159
namespace f4m_1404b4510 {
struct UnkMap_1404b4510
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_1404b4510* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl(UnkMap_1404b4510* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, key, &found);
}
}   // namespace f4m_1404b4510

// @f4 0x1404b4560
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSMaterialType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:370
namespace f4m_1404b4570 {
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
}   // namespace f4m_1404b4570

// @f4 0x1404b46b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSMaterialType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:1077
namespace f4m_1404b46c0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1404b46c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1404b46c0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_1404b46c0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_2(HashMap_1404b46c0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_1404b46c0

// @f4 0x1429cfe70
// `dynamic initializer for 'BGSMaterialType::MaterialIDMap''   bgsmaterialtype.cpp:25
namespace f4m_1429cfe80 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_f(void (*)());
void destroy_MaterialIDMap();

void init_MaterialIDMap()
{
    atexit_f(destroy_MaterialIDMap);
}
}   // namespace f4m_1429cfe80

// @f4 0x1429cfe80
// `anonymous namespace'::`dynamic initializer for 'sMaterialTypeFactory''   bgsmaterialtype.cpp:21
namespace f4m_1429cfe90 {
extern void* sMaterialTypeFactory_f;
extern void* DAT_142c904c8[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sMaterialTypeFactory();
int atexit_f(void (*apFunc)());

void init_sMaterialTypeFactory()
{
	IFormFactory_RegisterFormFactory(0x66, &sMaterialTypeFactory_f);
	sMaterialTypeFactory_f = DAT_142c904c8;
	atexit_f(destroy_sMaterialTypeFactory);
}
}   // namespace f4m_1429cfe90

// @f4 0x142b6bb60
// `dynamic atexit destructor for 'BGSMaterialType::MaterialIDMap''
namespace f4m_142b6bb70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436ef340;
void BSTScatterTableBase_dtor(void *object);

void destroy_MaterialIDMap() { BSTScatterTableBase_dtor(&DAT_1436ef340); }
}   // namespace f4m_142b6bb70
