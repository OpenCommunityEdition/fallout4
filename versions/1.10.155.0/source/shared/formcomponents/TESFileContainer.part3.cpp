#include "f4_common.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>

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
