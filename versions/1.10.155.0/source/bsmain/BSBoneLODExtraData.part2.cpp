#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include "BSTArray.h"
#include "NiObject.h"

// @f4 0x141cf8d40
// BSBoneLODExtraData::LoadBinary   bsbonelodextradata.cpp:85
namespace f4m_141cf8d50 {
struct NiBinaryStream {
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(ptrdiff_t offset) = 0;
    virtual size_t GetPosition() const;
    struct BufferInfo;
    virtual void GetBufferInfo(BufferInfo& info);
    virtual size_t DoRead(void* data, size_t size) = 0;
    virtual size_t DoWrite(const void* data, size_t size) = 0;
    size_t position;

    void ReadBytes(void* data, size_t size) {
        position += DoRead(data, size);
    }
};

class NiStream {
public:
    uint8_t unknown00[0x398];
    NiBinaryStream* input;
};

class NiExtraData {
public:
    uint8_t objectData[0x18];
    void LoadBinary(NiStream& stream) throw();
};

// src: symbol map (??0BSFixedString@@QEAA@PEBD@Z)
class BSFixedString
{
public:
    BSFixedString(const char* string) throw();
    ~BSFixedString() throw();

    const char* data;
};

extern const char DAT_142c4bb83[];

struct BoneLOD_141cf8d50 {
    uint32_t value;             // 0x00
    uint32_t pad04;
    BSFixedString* name;        // 0x08
};

struct BoneLODList_141cf8d50 {
    BoneLOD_141cf8d50* data;
    uint32_t size;

    void BSTArray_SetSize(uint32_t count) throw();
};

void NiStream_LoadFixedString(NiStream& stream, BSFixedString& name) throw();
void BSFixedString_op_assign(void* dst, const void* src) throw();

class BSBoneLODExtraData : public NiExtraData {
public:
    BoneLODList_141cf8d50 bones;    // 0x18
};

void BSBoneLODExtraData_LoadBinary(BSBoneLODExtraData* self, NiStream& stream, void* unused3, void* unused4)
{
    self->NiExtraData::LoadBinary(stream);
    uint32_t count;
    stream.input->ReadBytes(&count, 4);
    if (count != 0)
    {
        self->bones.BSTArray_SetSize(count);
        uint32_t value = 0;
        BSFixedString name(DAT_142c4bb83);
        for (uint32_t i = 0; i < count; ++i)
        {
            stream.input->ReadBytes(&value, 4);
            NiStream_LoadFixedString(stream, name);
            BoneLOD_141cf8d50* e = &self->bones.data[i];
            e->value = value;
            BSFixedString_op_assign(&e->name, &name);
        }
    }
}
}   // namespace f4m_141cf8d50

// @f4 0x141cf8f80
// BSBoneLODExtraData::CreateObject   bsbonelodextradata.cpp:166
namespace f4m_141cf8f90 {
extern unsigned int DAT_1438cce00, DAT_1458d4178;
extern char DAT_1438cc980[];
extern unsigned char DAT_142e33ad8[];
extern unsigned char BSBoneLODExtraData_TagS[];
extern unsigned char DAT_1458d4170[];
extern const char DAT_142c4bb83[];
extern void QEmptyString_2_destroy_empty();

void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void NiExtraData_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
void NiExtraData_SetName(void*, void*);
void BSFixedString_ctor(void*, const char*);

struct Alloc {
    void* data; // +0x0
    uint32_t capacity; // +0x8
};

struct Count {
    uint32_t size; // +0x0
};

struct MarkerArray {
    Alloc allocator; // +0x0
    Count base; // +0x10
    __forceinline MarkerArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~MarkerArray();
};

struct NodeBase {
    void* vtable; // +0x0
    uint64_t refCount; // +0x8
    void* name; // +0x10
    __forceinline NodeBase() {
        NiExtraData_ctor(this);
        ((void**)this)[0] = DAT_142e33ad8;
    }
};

struct Node : NodeBase {
    MarkerArray markers; // +0x18
    __forceinline Node() {
        NiExtraData_SetName(this, BSBoneLODExtraData_TagS);
    }
};

Node* BSBoneLODExtraData_CreateObject()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* storage = MemoryManager_Allocate(DAT_1438cc980, sizeof(Node), 0, false);
    Node* node = storage ? new(storage) Node : 0;
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
        atexit(QEmptyString_2_destroy_empty);
    }
    NiExtraData_SetName(node, DAT_1458d4170);
    return node;
}
}   // namespace f4m_141cf8f90

// @f4 0x141cf9100
// BSBoneLODExtraData::AddBoneLODData   bsbonelodextradata.cpp:44
namespace f4m_141cf9110 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141cf9110Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::InsertUninitialized.  src: f4decomp_symbols.json
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, Unknown141cf9110Functor& functor, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

// A pooled string.  src: modding community (BSFixedString)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& aString);
    ~BSFixedString();

    void* pString;
};

// A bone and the distance from which it is used.  src: PC_PDB_2019 (BSBoneLODTuple layout)
class BSBoneLODTuple {
public:
    BSBoneLODTuple(uint32_t auiDistance, const BSFixedString& aBoneName) : uiDistance(auiDistance), BoneName(aBoneName) {}
    BSBoneLODTuple(const BSBoneLODTuple& arTuple) : uiDistance(arTuple.uiDistance), BoneName(arTuple.BoneName) {}

    static int32_t Compare(const BSBoneLODTuple& arA, const BSBoneLODTuple& arB)
    {
        int32_t result = 0;
        if (arB.uiDistance > arA.uiDistance) {
            result = -1;
        } else if (arA.uiDistance > arB.uiDistance) {
            result = 1;
        }
        return result;
    }

    uint32_t uiDistance;
    BSFixedString BoneName;
};

// A BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator> kept sorted by distance.
class Unknown141cf9110Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t GetInsertIndex(const BSBoneLODTuple& arItem) const
    {
        uint32_t index = 0xffffffff;
        int32_t low = 0;
        if (size == 0) {
            index = 0;
        } else {
            int32_t high = size - 1;
            while (low <= high && index == 0xffffffff) {
                int32_t mid = low + ((high - low) >> 1);
                int32_t cmp = BSBoneLODTuple::Compare(static_cast<BSBoneLODTuple*>(data)[static_cast<uint32_t>(mid)], arItem);
                if (cmp < 0) {
                    low = mid + 1;
                } else if (cmp > 0) {
                    high = mid - 1;
                } else {
                    index = mid;
                }
            }
            if (index == 0xffffffff) {
                index = low;
            }
        }
        return index;
    }

    void Insert(uint32_t auiIndex, const BSBoneLODTuple& arItem)
    {
        Unknown141cf9110Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        bool inserted = BSTArrayBase_InsertUninitialized(this, functor, data, capacity, auiIndex, sizeof(BSBoneLODTuple));
        functor.vtable = DAT_142c496c8;
        if (inserted) {
            new (static_cast<BSBoneLODTuple*>(data) + auiIndex) BSBoneLODTuple(arItem);
        }
    }

    void InsertSorted(const BSBoneLODTuple& arItem)
    {
        uint32_t index = GetInsertIndex(arItem);
        if (index != 0xffffffff) {
            Insert(index, arItem);
        }
    }
};

// An extra data that lists the bones to use at each distance.  src: PC_PDB_2019 (BSBoneLODExtraData layout)
class BSBoneLODExtraData {
public:
    void AddBoneLODData(uint32_t auiDistance, const BSFixedString& aBoneName);

    void* vtable;
    uint32_t refCount;
    void* name;
    Unknown141cf9110Array BoneLODA;
};

// Adds a bone at its distance, keeping the list sorted.  src: PC_PDB_2019 0x141cf9110
void BSBoneLODExtraData::AddBoneLODData(uint32_t auiDistance, const BSFixedString& aBoneName)
{
    BSBoneLODTuple tuple(auiDistance, aBoneName);
    BoneLODA.InsertSorted(tuple);
}
}   // namespace f4m_141cf9110
