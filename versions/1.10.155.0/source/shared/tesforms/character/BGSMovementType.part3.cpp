#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x14056c7b0
// BGSMovementType::BGSMovementType   bgsmovementtype.cpp:48
namespace f4m_14056c7c0 {
// src: PC_PDB_2019 0x14056c7c0
// BGSMovementType::BGSMovementType (Shared/TESForms/Character/BGSMovementType.cpp): an empty movement type, every
// speed zero and a flight angle gain of 0.1.

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString() throw();
    ~BSFixedString();

    const char* data;
};

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    TESForm();
    virtual ~TESForm();

    char unk08[0x1a - 0x08];
    unsigned char formType;   // 1a
    char unk1b[0x20 - 0x1b];
};

namespace Movement
{
    // src: PC_PDB_2019 (Movement::MaxSpeeds, reduced to its 28 speed values)
    struct MaxSpeeds
    {
        MaxSpeeds()
        {
            for (int i = 0; i < 28; ++i) {
                speeds[i] = 0.0f;
            }
        }

        float speeds[28];
    };

    // src: PC_PDB_2019 (Movement::TypeData)
    struct TypeData
    {
        TypeData() : floatHeight(0.0f), flightAngleGain(0.1f) {}

        BSFixedString typeName;   // 00
        MaxSpeeds defaultData;    // 08
        float floatHeight;        // 78
        float flightAngleGain;    // 7c
    };
}

class BGSMovementType : public TESForm
{
public:
    BGSMovementType();
    virtual ~BGSMovementType();

    Movement::TypeData MovementTypeData;   // 20
};

BGSMovementType::BGSMovementType()
{
    formType = 0x83;   // FormType::MOVT
}
}   // namespace f4m_14056c7c0

// @f4 0x14056c8a0
// BGSMovementType::InitializeData   bgsmovementtype.cpp:63
namespace f4m_14056c8b0 {
struct AliasName_14056a6c0;

struct Object2_14056c8b0
{
    void* unk00;                      
};

struct Object_14056c8b0
{
    uint8_t unk00[0x20];              
    void* unk20;                      
    uint32_t unk28;                   
    uint32_t unk2c;                   
    uint32_t unk30;                   
    uint32_t unk34;                   
    uint32_t unk38;                   
    uint32_t unk3c;                   
    uint32_t unk40;                   
    uint32_t unk44;                   
    uint32_t unk48;                   
    uint32_t unk4c;                   
    uint32_t unk50;                   
    uint32_t unk54;                   
    uint32_t unk58;                   
    uint32_t unk5c;                   
    uint32_t unk60;                   
    uint32_t unk64;                   
    float matrix[3][4];               
    uint32_t unk98;                   
    uint32_t unk9c;                   
};

extern float fDefaultPitchSpeedC;
extern float fDefaultRollSpeedC;
extern float fDefaultYawSpeedC;
AliasName_14056a6c0* BSFixedString_ctor(AliasName_14056a6c0*,const char*);
void BSFixedString_dtor(void* string);
void BSFixedString_op_assign(void* destination, void* string);

void BGSMovementType_InitializeData(Object_14056c8b0* __restrict object)
{
    Object2_14056c8b0 temp;
    void* str = BSFixedString_ctor((AliasName_14056a6c0*)&temp, 0);
    BSFixedString_op_assign(&object->unk20, str);
    BSFixedString_dtor(&temp);

    object->unk2c = 0x42c80000;
    object->unk28 = 0;
    object->unk30 = 0x43c80000;
    object->unk34 = 0x442f0000;
    object->unk38 = 0;

    uint32_t count = 4;

    object->unk3c = 0x42c80000;
    object->unk40 = 0x43c80000;
    object->unk44 = 0x442f0000;
    object->unk48 = 0;

    object->unk4c = 0x42c80000;
    object->unk50 = 0x43c80000;
    object->unk54 = 0x442f0000;
    object->unk58 = 0;

    object->unk5c = 0x42c80000;
    object->unk60 = 0x43c80000;
    object->unk64 = 0x442f0000;

    for (uint32_t i = 0; i < count; ++i) {
        object->matrix[0][i] = fDefaultPitchSpeedC;
        object->matrix[1][i] = fDefaultRollSpeedC;
        object->matrix[2][i] = fDefaultYawSpeedC;
    }

    object->unk98 = 0;
    object->unk9c = 0x3dcccccd;
}
}   // namespace f4m_14056c8b0

// @f4 0x14056c990
// BGSMovementType::Load   bgsmovementtype.cpp:89
namespace f4m_14056c9a0 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_SPED = 0x44455053,
    CHUNK_JNAM = 0x4D414E4A,
    CHUNK_LNAM = 0x4D414E4C,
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
    BSFixedString* BSFixedString_ctor(const char* string);             // constructor
    BSFixedString& BSFixedString_op_assign(BSFixedString& other);           // move assignment
    void BSFixedString_dtor();                                         // destructor
    uint32_t QLength() const;

    const char* m_data;
};

namespace Movement
{
    // src: symbol map (Movement::MaxSpeeds)
    struct MaxSpeeds
    {
        uint8_t pad00[0x70];
    };
}

// src: RTTI (BGSMovementType)
class BGSMovementType : public TESForm
{
public:
    virtual bool Load(TESFile* file);
    static void LoadMaxSpeeds(TESFile* file, Movement::MaxSpeeds& speeds);

    BSFixedString m_typeName;           // 20
    Movement::MaxSpeeds m_maxSpeeds;    // 28
    float m_floatHeight;                // 98
    float m_flightAngleGain;            // 9c
};

// src: symbol map (BGSMovementType::Load)
bool BGSMovementType::Load(TESFile* file)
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
        case CHUNK_MNAM: {
            char buffer[0x104];
            file->TESFile_GetChunkData_2(buffer, sizeof(buffer));
            BSFixedString name;
            m_typeName.BSFixedString_op_assign(*name.BSFixedString_ctor(buffer));
            name.BSFixedString_dtor();
            m_typeName.QLength();
            break;
        }
        case CHUNK_SPED:
            LoadMaxSpeeds(file, m_maxSpeeds);
            break;
        case CHUNK_JNAM:
            file->TESFile_GetChunkData_2(&m_floatHeight, sizeof(m_floatHeight));
            break;
        case CHUNK_LNAM:
            file->TESFile_GetChunkData_2(&m_flightAngleGain, sizeof(m_flightAngleGain));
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
}   // namespace f4m_14056c9a0

// @f4 0x14056cc10
// BGSMovementType::InitItemImpl   bgsmovementtype.cpp:144
namespace f4m_14056cc20 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019 (copy constructor as a placeholder)
class BSFixedString
{
public:
    void BSFixedString_ctor_2(const BSFixedString& arOther);   // BSFixedString::BSFixedString(const BSFixedString&)

    bool operator==(const BSFixedString& arOther) const { return m_data == arOther.m_data; }

    const char* m_data;         // 00
};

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
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey.m_data, 0);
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
            entry->key.BSFixedString_ctor_2(arKey);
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
            free->key.BSFixedString_ctor_2(arKey);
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
            entry->key.BSFixedString_ctor_2(arKey);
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
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
};

class BGSMovementType;

typedef BSTScatterTableTraits<BSFixedString, BGSMovementType*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSMovementType*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    MovementTypeTraits;

extern BSTScatterTable<MovementTypeTraits> DAT_143713cb8;    // the type name -> movement type map

namespace Movement
{
    // src: PC_PDB_2019
    struct TypeData
    {
        BSFixedString sTypeName;            // 00
        uint8_t pad08[0x80 - 0x08];
    };
}

// src: PC_PDB_2019
class BGSMovementType : public TESForm
{
public:
    virtual void InitItemImpl();

    Movement::TypeData MovementTypeData;    // 20
};

// src: PC_PDB_2019 0x14056cc20
void BGSMovementType::InitItemImpl()
{
    FormTypeScope scope(0x62);
    if (!IsInitialized()) {
        DAT_143713cb8.SetAt(MovementTypeData.sTypeName, this);
        TESForm_SetInitialized(true);
    }
    scope.Restore();
}
}   // namespace f4m_14056cc20

// @f4 0x14056cd10
// BGSMovementType::LoadMaxSpeeds   bgsmovementtype.cpp:189
namespace f4m_14056cd20 {
// src: PC_PDB_2019 0x14056cd20

// The file object as far as this loader touches it: the stored format version
// of the record being read sits at offset 0x2B0.
struct TESFile {
    unsigned char m_reserved[0x2B0];
    unsigned short usRecordVersion;

    bool GetChunkData(void* apData, unsigned int auiSize);
};

namespace Movement {

// The seven speed entries of a movement type, four floats each, 112 bytes in total.
struct MaxSpeeds {
    float Speeds[7][4];
};

}

class BGSMovementType {
public:
    static void LoadMaxSpeeds(TESFile* apFile, Movement::MaxSpeeds& arSpeeds);
};

// src: PC_PDB_2019 0x14056cd20
void BGSMovementType::LoadMaxSpeeds(TESFile* apFile, Movement::MaxSpeeds& arSpeeds)
{
    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 4; ++j)
            arSpeeds.Speeds[i][j] *= 0.0f;
    }

    if (!apFile)
        return;

    const unsigned short usVersion = apFile->usRecordVersion;

    if (usVersion < 104) {
        float oldSpeeds[17];
        for (int k = 0; k < 17; ++k)
            oldSpeeds[k] = 0.0f;

        if (usVersion <= 27) {
            apFile->GetChunkData(oldSpeeds, 40);
            oldSpeeds[12] = oldSpeeds[8];
            oldSpeeds[13] = oldSpeeds[9];
            oldSpeeds[10] = oldSpeeds[8];
            oldSpeeds[11] = oldSpeeds[9];
        } else if (usVersion < 60) {
            apFile->GetChunkData(oldSpeeds, 44);
            oldSpeeds[12] = oldSpeeds[8];
            oldSpeeds[13] = oldSpeeds[9];
            oldSpeeds[10] = oldSpeeds[8];
            oldSpeeds[11] = oldSpeeds[9];
        } else {
            apFile->GetChunkData(oldSpeeds, 68);
        }

        arSpeeds.Speeds[0][1] = oldSpeeds[0];
        arSpeeds.Speeds[0][2] = oldSpeeds[1];
        arSpeeds.Speeds[1][1] = oldSpeeds[2];
        arSpeeds.Speeds[2][2] = oldSpeeds[5];
        arSpeeds.Speeds[2][1] = oldSpeeds[4];
        arSpeeds.Speeds[1][2] = oldSpeeds[3];
        arSpeeds.Speeds[5][1] = oldSpeeds[10];
        arSpeeds.Speeds[5][2] = oldSpeeds[11];
        arSpeeds.Speeds[5][0] = oldSpeeds[10];
        arSpeeds.Speeds[5][3] = oldSpeeds[11];
        arSpeeds.Speeds[6][2] = oldSpeeds[13];
        arSpeeds.Speeds[6][3] = oldSpeeds[13];
        arSpeeds.Speeds[3][1] = oldSpeeds[6];
        arSpeeds.Speeds[3][2] = oldSpeeds[7];
        arSpeeds.Speeds[4][1] = oldSpeeds[8];
        arSpeeds.Speeds[4][2] = oldSpeeds[9];
        arSpeeds.Speeds[4][0] = oldSpeeds[8];
        arSpeeds.Speeds[4][3] = oldSpeeds[9];
        arSpeeds.Speeds[6][1] = oldSpeeds[12];
        arSpeeds.Speeds[6][0] = oldSpeeds[12];
        arSpeeds.Speeds[2][3] = oldSpeeds[5] * 1.75f;
    } else {
        apFile->GetChunkData(&arSpeeds, sizeof(arSpeeds));
    }
}
}   // namespace f4m_14056cd20

// @f4 0x14056cf20
// BGSMovementType::GetMovementTypeFromID   bgsmovementtype.cpp:260
namespace f4m_14056cf30 {
// addr: 0x14056cf30
// src: public symbol PC_PDB_2019 0x14056cf30
// BGSMovementType::GetMovementTypeFromID(aTypeName)

// BSCRC32::GenerateCRC
extern void BSCRC32_GenerateCRC(uint32_t& crc, unsigned __int64 data, uint32_t seed);

// The type name is an interned string, held and compared as a single pointer.
typedef const void* TypeName_14056cf30;

class BGSMovementType_14056cf30;

struct Entry_14056cf30
{
    TypeName_14056cf30 key;             // 0x00
    BGSMovementType_14056cf30* value;   // 0x08
    Entry_14056cf30* next;              // 0x10
};

extern Entry_14056cf30* DAT_143713cd8;  // entries
extern uint32_t DAT_143713cbc;          // capacity
extern Entry_14056cf30* DAT_143713cc8;  // end-of-chain sentinel

class BGSMovementType_14056cf30
{
public:
    static BGSMovementType_14056cf30* BGSMovementType_GetMovementTypeFromID(const TypeName_14056cf30& aTypeName);

    bool IsDeleted() const { return (flags >> 5) & 1; }

    static Entry_14056cf30* Find(uint32_t hash, const TypeName_14056cf30& key)
    {
        Entry_14056cf30* result = 0;
        if (DAT_143713cd8)
        {
            Entry_14056cf30* entry = &DAT_143713cd8[hash & (DAT_143713cbc - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != DAT_143713cc8);
            }
        }
        return result;
    }

    char pad00[0x10];
    uint32_t flags;                     // 0x10
};

BGSMovementType_14056cf30* BGSMovementType_14056cf30::BGSMovementType_GetMovementTypeFromID(const TypeName_14056cf30& aTypeName)
{
    BGSMovementType_14056cf30* result = 0;
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, (unsigned __int64)aTypeName, 0);
    Entry_14056cf30* found = Find(hash, aTypeName);
    if (found)
    {
        result = found->value;
        if (result && result->IsDeleted())
            return 0;
    }
    return result;
}
}   // namespace f4m_14056cf30

// @f4 0x14056cfd0
// BGSMovementType::GetDefaultMovementType   bgsmovementtype.cpp:272
namespace f4m_14056cfe0 {
class TESForm;
class BGSMovementType;

class BGSDefaultObjectManager {
public:
    TESForm* defaultObjects[225];
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class BGSMovementType {
public:
    enum BaseMoveType {
        kWalk = 0,
        kRun = 1,
        kSneak = 2,
        kSprint = 3
    };

    static BGSMovementType* GetDefaultMovementType(BaseMoveType aeType);
};

// src: PC_PDB_2019 0x14056cfe0
BGSMovementType* BGSMovementType::GetDefaultMovementType(BaseMoveType aeType) {
    BGSMovementType* result = nullptr;
    switch (aeType) {
    case kWalk:
        result = (BGSMovementType*)BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().defaultObjects[221];
        break;
    case kRun:
        result = (BGSMovementType*)BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().defaultObjects[222];
        break;
    case kSneak:
        result = (BGSMovementType*)BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().defaultObjects[223];
        break;
    case kSprint:
        result = (BGSMovementType*)BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().defaultObjects[224];
        break;
    }
    return result;
}
}   // namespace f4m_14056cfe0

// @f4 0x14056d030
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSMovementType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:606
namespace f4m_14056d040 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/dtor names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ScatterTableEntry14056d040
{
    BSFixedString key;
    uint64_t value;
    ScatterTableEntry14056d040* next;
};

struct ScatterTable14056d040
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry14056d040* sentinel;
};

// src: reasoned name (BSTScatterTable remove keyed by BSFixedString: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_14056d040(ScatterTable14056d040* table, ScatterTableEntry14056d040* entries, uint32_t hash, const BSFixedString* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry14056d040* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry14056d040* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry14056d040* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        entry->key.~BSFixedString();
                    } else {
                        entry->next = 0;
                        entry->key.~BSFixedString();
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
}   // namespace f4m_14056d040

// @f4 0x14056d260
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSMovementType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:438
namespace f4m_14056d270 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_14056d270
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_14056d270* m_next;     // 10

	ScatterEntry_14056d270(const BSFixedString& a_key, void* const& a_value, ScatterEntry_14056d270* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry(ScatterEntry_14056d270* a_entry, ScatterEntry_14056d270* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_14056d270
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_14056d270* m_eolPtr;   // 10

	ScatterEntry_14056d270* BSTScatterTableKernel_GetNewEntry(ScatterEntry_14056d270* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_14056d270* Find(ScatterEntry_14056d270* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_14056d270* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt(ScatterEntry_14056d270* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_14056d270::BSTScatterTableKernel_SetAt(ScatterEntry_14056d270* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_14056d270* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_14056d270(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_14056d270* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_14056d270* freeEntry = BSTScatterTableKernel_GetNewEntry(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_14056d270* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_14056d270* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_14056d270), entry, sizeof(ScatterEntry_14056d270));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_14056d270

// @f4 0x14056d3d0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSMovementType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:1058
namespace f4m_14056d3e0 {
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
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_14056d3e0

// @f4 0x14056d980
// BGSMovementType::`scalar deleting destructor'
namespace f4m_14056d990 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSMovementType_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSMovementType_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSMovementType_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14056d990

// @f4 0x14056ddf0
// BGSMovementType::QTypeName   bgsmovementtype.h:62
namespace f4m_14056de00 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* BGSMovementType_QTypeName(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_14056de00

// @f4 0x1429d3ce0
// `dynamic initializer for 'BGSMovementType::MovementTypeMap''   bgsmovementtype.cpp:44
namespace f4m_1429d3cf0 {
void destroy_MovementTypeMap();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MovementTypeMap()
{
    atexit_f(destroy_MovementTypeMap);
}
}   // namespace f4m_1429d3cf0

// @f4 0x1429d3d90
// `anonymous namespace'::`dynamic initializer for 'sMovementTypeFactory''   bgsmovementtype.cpp:40
namespace f4m_1429d3da0 {
extern void* sMovementTypeFactory_f;
extern void* DAT_142cb5808[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sMovementTypeFactory();
int atexit_f(void (*apFunc)());

void init_sMovementTypeFactory()
{
	IFormFactory_RegisterFormFactory(0x83, &sMovementTypeFactory_f);
	sMovementTypeFactory_f = DAT_142cb5808;
	atexit_f(destroy_sMovementTypeFactory);
}
}   // namespace f4m_1429d3da0

// @f4 0x142b6d460
// `dynamic atexit destructor for 'BGSMovementType::MovementTypeMap''
namespace f4m_142b6d470 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143713cb8;
void BSTScatterTableBase_dtor(void *object);

void destroy_MovementTypeMap() { BSTScatterTableBase_dtor(&DAT_143713cb8); }
}   // namespace f4m_142b6d470
