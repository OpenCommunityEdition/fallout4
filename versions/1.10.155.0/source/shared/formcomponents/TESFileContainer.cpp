#include "f4_common.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>

// @f4 0x140150950
// TESFileArray::GetFileArrayByIndex   tesfilecontainer.cpp:94
namespace f4m_140150960 {
extern uint32_t DAT_1458d36b0;
extern uint64_t DAT_1458d36a0;

uint64_t TESFileArray_GetFileArrayByIndex(uint64_t arg1)
{
    const uint32_t value1 = DAT_1458d36b0;
    if (!(static_cast<uint32_t>(static_cast<uint8_t>(arg1)) >= value1)) {
        const uint64_t value2 = DAT_1458d36a0;
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + (static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint8_t>(arg1))) * 8));
        return value3;
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_140150960

// @f4 0x140150980
// TESFileArray::GetIndexOf   tesfilecontainer.cpp:102
namespace f4m_140150990 {
extern uint32_t DAT_1458d36b0;
extern void** DAT_1458d36a0;

uint32_t TESFileArray_GetIndexOf(void* object)
{
    uint32_t count = DAT_1458d36b0;
    int found = -1;
    uint32_t index = 0;
    if (count != 0)
    {
        void** entries = DAT_1458d36a0;
        do
        {
            if (found != -1)
                break;
            if (*entries == object)
                found = (int)index;
            ++index;
            ++entries;
        } while (index < count);
    }
    return found == -1 ? 0xffu : (uint32_t)found;
}
}   // namespace f4m_140150990

// @f4 0x1401509c0
// TESFileArray::Add   tesfilecontainer.cpp:50
namespace f4m_1401509d0 {
class TESFile;
class MemoryManager;
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
struct FilePool : BSTArrayHeapAllocator, BSTArrayBase {};
extern FilePool DAT_1458d36a0;

template <class T> class BSStaticArray {
public:
  T *data;
  unsigned size;
};

class TESFileArray : public BSStaticArray<TESFile *> {
  TESFileArray(const BSStaticArray<TESFile *> &arArray, TESFile *apFile) throw();

public:
  static void *operator new(size_t aSize) throw() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(DAT_1438cc980), aSize, 0, false);
  }
  static void operator delete(void *) throw();

protected:
  const TESFileArray *Add(TESFile *apFile) const;
};

// src: PC_PDB_2019 0x1401509d0
const TESFileArray *TESFileArray::Add(TESFile *apFile) const {
  unsigned count = size;
  unsigned pos = 0;
  while (pos < count && data[pos] != apFile)
    ++pos;
  if (pos != count)
    return this;
  TESFileArray *found = 0;
  TESFileArray **entries = static_cast<TESFileArray **>(DAT_1458d36a0.data);
  for (unsigned i = 0; !found && i < DAT_1458d36a0.size; ++i) {
    TESFileArray *item = entries[i];
    bool same = item->size - 1 == count;
    unsigned j = 0;
    for (; same && j < count; ++j)
      same = item->data[j] == data[j];
    if (same)
      same = item->data[j] == apFile;
    if (same)
      found = item;
  }
  if (!found) {
    found = new TESFileArray(*this, apFile);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&DAT_1458d36a0);
    unsigned index = DAT_1458d36a0.AddUninitialized(allocator, DAT_1458d36a0.capacity, sizeof(found));
    if (index != -1)
      new (static_cast<TESFileArray **>(DAT_1458d36a0.data) + index) TESFileArray *(found);
  }
  return found;
}
}   // namespace f4m_1401509d0

// @f4 0x140150dd0
// TESFileArray::RemoveNonMasters   tesfilecontainer.cpp:211
namespace f4m_140150de0 {
// Elements of the source array are game objects carrying a flag at +0x334,
// tested by TESFile_GetMaster.
struct SourceObject;

// Layout of the input container: pointer array at +0, element count at +8.
struct SourceArray {
    SourceObject** objects;
    uint32_t count;
};

// A temporary array built on the stack while the filtered elements are gathered.
struct TempArray {
    void** data;
    void** cur;
    uint32_t capacity;
};

extern "C" {
bool TESFile_GetMaster(SourceObject* obj);
void* TESFileArray_GetOrCreate(void** items, uint32_t count);
void MemoryManager_AutoScrapBuffer_ctor(void*** out, uint64_t byteCount, uint32_t itemSize);
void MemoryManager_AutoScrapBuffer_dtor(void*** holder);
}

// TESFileArray_RemoveNonMasters: collects the flagged objects of the input array and returns the
// interned array object for the collected set (or null when nothing qualified).
void* TESFileArray_RemoveNonMasters(SourceArray* self)
{
    uint32_t n = self->count;
    if (n != 0) {
        TempArray temp;
        MemoryManager_AutoScrapBuffer_ctor(&temp.data, (uint64_t)n * 8u, 8u);
        temp.cur = temp.data;
        temp.capacity = n;

        void* result = nullptr;
        uint32_t kept = 0;
        for (uint32_t i = 0; i < self->count; ++i) {
            SourceObject* obj = self->objects[i];
            if (obj != nullptr && TESFile_GetMaster(obj))
                temp.cur[kept++] = obj;
        }

        if (kept != 0)
            result = TESFileArray_GetOrCreate(temp.cur, kept);
        MemoryManager_AutoScrapBuffer_dtor(&temp.data);
        return result;
    }
    return self;
}
}   // namespace f4m_140150de0

// @f4 0x140150eb0
// TESFileArray::AddNew   tesfilecontainer.cpp:83
namespace f4m_140150ec0 {
void TESFileArray_GetOrCreate(void* const* item, uint32_t count);

void TESFileArray_AddNew(void* item)
{
    TESFileArray_GetOrCreate(&item, 1);
}
}   // namespace f4m_140150ec0

// @f4 0x140150ee0
// TESFileArray::IndexInArray   tesfilecontainer.cpp:252
namespace f4m_140150ef0 {
// Reasoned: BSTArray-style find: the index of the pointer, or the count when absent.
struct FUN_140150ef0_Array
{
    uint32_t TESFileArray_IndexInArray(void* value) const;

    void**   data;  // 0x00
    uint32_t count; // 0x08
};

uint32_t FUN_140150ef0_Array::TESFileArray_IndexInArray(void* value) const
{
    uint32_t i = 0;
    for (; i < count; ++i)
    {
        if (data[i] == value)
            break;
    }
    return i;
}
}   // namespace f4m_140150ef0

// @f4 0x140150f10
// TESFileArray::TESFileArray   tesfilecontainer.cpp:187
namespace f4m_140150f20 {
// TESFileArray constructor: copy a file array and optionally append one file.

class TESFile;

template <class T>
class BSStaticArray {
public:
    void SetSize(uint32_t newSize);
    T* data;
    uint32_t size;
};

class TESFileArray : public BSStaticArray<TESFile*> {
};

TESFileArray* TESFileArray_ctor(TESFileArray* self, BSStaticArray<TESFile*>* source, TESFile* extra)
{
    self->data = 0;
    self->size = 0;
    uint32_t newSize = source->size + (extra ? 1 : -1);
    self->SetSize(newSize);
    uint32_t i = 0;
    for (; i < source->size; ++i) {
        if (i >= newSize)
            break;
        self->data[i] = source->data[i];
    }
    if (extra)
        self->data[i] = extra;
    return self;
}
}   // namespace f4m_140150f20

// @f4 0x140150fb0
// TESFileArray::TESFileArray   tesfilecontainer.cpp:172
namespace f4m_140150fc0 {
extern "C" void BSStaticArray_AllocateElements(void* self);

struct Cls_140150fc0 {
    void* data;
    uint32_t count;
};

extern "C" Cls_140150fc0* TESFileArray_ctor_2(Cls_140150fc0* self, uint64_t* src, uint32_t count)
{
    self->data = nullptr;
    self->count = count;
    BSStaticArray_AllocateElements(self);
    if (self->count > 0) {
        uint32_t i = 0;
        do {
            uint64_t* dst = static_cast<uint64_t*>(self->data);
            dst[i] = src[i];
            ++i;
        } while (i < self->count);
    }
    return self;
}
}   // namespace f4m_140150fc0

// @f4 0x1401510b0
// TESFileArray::WouldEqual   tesfilecontainer.cpp:297
namespace f4m_1401510c0 {
struct TESFile;

struct TESFileArray {
    TESFile** data;
    uint32_t size;

    bool WouldEqual(const TESFileArray& arArray, TESFile* apLast) const;
};

// src: PC_PDB_2019 0x1401510c0
bool TESFileArray::WouldEqual(const TESFileArray& arArray, TESFile* apLast) const
{
    uint32_t otherSize = arArray.size;
    bool equal = (size - 1 == otherSize);
    uint32_t index = 0;
    if (equal) {
        while (equal && index < otherSize) {
            equal = (data[index] == arArray.data[index]);
            ++index;
        }
        if (equal) {
            equal = (data[index] == apLast);
        }
    }
    return equal;
}
}   // namespace f4m_1401510c0

// @f4 0x140151320
// TESFileContainer::KillAll   tesfilecontainer.cpp:369
namespace f4m_140151330 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct OwnedBuffer {
    void* data;
};

struct BufferArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern BufferArray DAT_1458d36a0;

// Frees every buffer in the global list and empties it.
void TESFileContainer_KillAll() {
    for (uint32_t i = 0; i < DAT_1458d36a0.base.size; ++i) {
        OwnedBuffer* buffer = static_cast<OwnedBuffer**>(DAT_1458d36a0.allocator.data)[i];
        if (buffer) {
            void* data = buffer->data;
            if (data) {
                GetMemoryManager().Deallocate(data, false);
                buffer->data = 0;
            }
            GetMemoryManager().Deallocate(buffer, false);
        }
    }
    if (DAT_1458d36a0.allocator.data) {
        DAT_1458d36a0.allocator.Deallocate();
        DAT_1458d36a0.base.size = 0;
    }
}
}   // namespace f4m_140151330

// @f4 0x140151410
// TESFileContainer::GetMaster   tesfilecontainer.cpp:384
namespace f4m_140151420 {
struct ArrayOwner;

struct ItemArray_140151420 {
    void** data;      
    uint32_t unk08;   
};

struct ItemList_140151420 {
    ItemArray_140151420* items; 
};

bool TESFile_GetMaster(void* item);

void* TESFileContainer_GetMaster(ItemList_140151420* list, bool requireMatch)
{
    void* found = 0;
    if (list->items != 0) {
        uint32_t index = 0;
        while (index < list->items->unk08) {
            void* item = list->items->data[index];
            if (item != 0 && TESFile_GetMaster(item)) {
                found = item;
                if (requireMatch)
                    break;
            }
            ++index;
        }
    }
    return found;
}
}   // namespace f4m_140151420

// @f4 0x1401514e0
// Find<TESFileArray const *,ArrayEqualFunctor<TESFileArray const *,TESFileArray const *>,BSTArrayHeapAllocator,TESFileArray const *>   bstarrayalg.h:197
namespace f4m_1401514f0 {
struct TESFileArray;  // TESFileArray

// BSTArray<TESFileArray*, BSTArrayHeapAllocator>
struct TESFileArrayPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<TESFileArray*, TESFileArray*>: tells whether two items are the same.
struct TESFileArrayEqualFunctor {
    bool operator()(const TESFileArray* a, const TESFileArray* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_f(TESFileArrayPtrArray& array, TESFileArray*& key, uint32_t start, TESFileArrayEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<TESFileArray**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1401514f0

// @f4 0x140151530
// Find<TESFileArray const *,BSTArrayHeapAllocator,TESFileArray const *>   bstarrayalg.h:220
namespace f4m_140151540 {
struct TESFileArray;  // TESFileArray

// BSTArray<TESFileArray*, BSTArrayHeapAllocator>
struct TESFileArrayPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_2(TESFileArrayPtrArray& array, TESFileArray*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<TESFileArray**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140151540

// @f4 0x140151580
// BSStaticArray<TESFile *>::BSStaticArray<TESFile *>   bsstaticarray.h:129
namespace f4m_140151590 {
extern "C" {
    void BSStaticArray_AllocateElements(void* param1, uint32_t param2);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint32_t unk_field_1;
    uint32_t unk_field_2;
};

TargetObject* BSStaticArray_ctor(TargetObject* self, uint32_t unk_arg1) {
    self->unk_field_0 = 0;
    self->unk_field_1 = unk_arg1;
    BSStaticArray_AllocateElements(self, unk_arg1);
    return self;
}
}   // namespace f4m_140151590

// @f4 0x1401515c0
// BSTArray<TESFileArray const *,BSTArrayHeapAllocator>::BSTArray<TESFileArray const *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1401515d0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1401515d0

// @f4 0x1401515e0
// `anonymous namespace'::TESFileTempArray::TESFileTempArray   tesfilecontainer.cpp:35
namespace f4m_1401515f0 {
extern "C" void MemoryManager_AutoScrapBuffer_ctor(void* self, uint64_t size, uint32_t align);

struct FUN_1401515f0_Struct {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" FUN_1401515f0_Struct* TESFileTempArray_ctor(FUN_1401515f0_Struct* self, uint32_t count)
{
    MemoryManager_AutoScrapBuffer_ctor(self, static_cast<uint64_t>(count) << 3, 8);
    void* data = self->unk00;
    self->unk10 = count;
    self->unk08 = data;
    return self;
}
}   // namespace f4m_1401515f0

// @f4 0x140151620
// BSStaticArray<TESFile *>::~BSStaticArray<TESFile *>   bsstaticarray.h:136
namespace f4m_140151630 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSStaticArray_dtor(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_140151630

// @f4 0x140151680
// BSTArray<TESFileArray const *,BSTArrayHeapAllocator>::~BSTArray<TESFileArray const *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140151690 {
struct TESFileArray;  // TESFileArray
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESFileArray*, BSTArrayHeapAllocator>
struct TESFileArrayPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESFileArrayPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140151690

// @f4 0x1401516c0
// TESFileArray::~TESFileArray
namespace f4m_1401516d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void TESFileArray_dtor(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_1401516d0

// @f4 0x140151780
// TESFileArray::`scalar deleting destructor'
namespace f4m_140151790 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140151790 {
    void* head;
};

extern "C" Cls_140151790* TESFileArray_scalar_deleting_destructor(Cls_140151790* self, uint32_t flags)
{
    void* node = self->head;
    if (node != nullptr) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, node, false);
        self->head = nullptr;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140151790

// @f4 0x140151820
// BSTArray<TESFileArray const *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140151830 {
struct TESFileArray;  // TESFileArray

// BSTArray<TESFileArray*, BSTArrayHeapAllocator>
struct TESFileArrayPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add(TESFileArray* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t TESFileArrayPtrArray::BSTArray_Add(TESFileArray* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(TESFileArray*));
    if (index != (uint32_t)-1) {
        new (&static_cast<TESFileArray**>(data)[index]) TESFileArray*(item);
    }
    return index;
}
}   // namespace f4m_140151830

// @f4 0x140151880
// BSTArray<TESFileArray const *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140151890 {
struct TESFileArray;  // TESFileArray

// BSTArray<TESFileArray*, BSTArrayHeapAllocator>
struct TESFileArrayPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESFileArrayPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESFileArray*));
}
}   // namespace f4m_140151890

// @f4 0x1401518c0
// BSStaticArray<TESFile *>::AllocateElements   bsstaticarray.h:78
namespace f4m_1401518d0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_1401518d0_Struct
{
    void* data;
    uint32_t count;
};

extern "C" void BSStaticArray_AllocateElements(FUN_1401518d0_Struct* self)
{
    uint32_t count = self->count;
    if (count != 0) {
        uint64_t size = static_cast<uint64_t>(count) << 3;
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        self->data = MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    } else {
        self->data = nullptr;
    }
}
}   // namespace f4m_1401518d0

// @f4 0x140151930
// BSTArray<TESFileArray const *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140151940 {
struct TESFileArray;  // TESFileArray

// BSTArray<TESFileArray*, BSTArrayHeapAllocator>
struct TESFileArrayPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESFileArrayPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140151940

// @f4 0x140151970
// BSStaticArray<TESFile *>::DeallocateElements   bsstaticarray.h:95
namespace f4m_140151980 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSStaticArray_DeallocateElements(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_140151980

// @f4 0x1401519e0
// BSTArray<TESFileArray const *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1401519f0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_1401519f0

// @f4 0x1401519f0
// BSStaticArray<TESFile *>::QBase   bsstaticarray.h:41
namespace f4m_140151a00 {
// Returns the pointer stored at the start of the object.
void* BSStaticArray_QBase(void** object)
{
    return *object;
}
}   // namespace f4m_140151a00

// @f4 0x140151a00
// BSStaticArray<TESFile *>::SetSize   bsstaticarray.h:142
namespace f4m_140151a10 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct Buffer_140151a10
{
    void* data;     // 0x00
    int size;       // 0x08

    void BSStaticArray_AllocateElements();
    void BSStaticArray_SetSize(int newSize);
};

void Buffer_140151a10::BSStaticArray_SetSize(int newSize)
{
    if (newSize != size)
    {
        void* old = data;
        if (old)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, old, false);
            data = 0;
        }
        size = newSize;
        BSStaticArray_AllocateElements();
    }
}
}   // namespace f4m_140151a10

// @f4 0x1429abdc0
// `anonymous namespace'::`dynamic initializer for 'ArrayA''   tesfilecontainer.cpp:27
namespace f4m_1429abdd0 {
extern unsigned char DAT_1458d36a0[];
extern unsigned char DAT_1458d36b0[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_ArrayA();

void init_ArrayA()
{
    BSTArrayHeapAllocator_ctor(DAT_1458d36a0);
    BSTArrayBase_ctor(DAT_1458d36b0);
    atexit_f(destroy_ArrayA);
}
}   // namespace f4m_1429abdd0

// @f4 0x142b57ba0
// `anonymous namespace'::`dynamic atexit destructor for 'ArrayA''
namespace f4m_142b57bb0 {
// src: reasoned name. A global BSTArray of objects whose elements need destroying.
struct GlobalArray_142b57bb0 {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};
extern GlobalArray_142b57bb0 DAT_1458d36a0;
void BSTArray_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);  // destroys the elements
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x1458d36a0 at exit: its elements, its block, then the base and the allocator.
void destroy_ArrayA()
{
    if (DAT_1458d36a0.allocator.data) {
        BSTArray_DestructItems(&DAT_1458d36a0.allocator, 0, DAT_1458d36a0.base.size);
        DAT_1458d36a0.allocator.Deallocate();
        DAT_1458d36a0.base.size = 0;
    }
    BSTArrayBase_dtor(&DAT_1458d36a0.base);
    BSTArrayHeapAllocator_dtor(&DAT_1458d36a0.allocator);
}
}   // namespace f4m_142b57bb0
