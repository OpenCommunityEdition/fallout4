#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140150b60
// TESFileArray::Remove   tesfilecontainer.cpp:116
namespace f4m_140150b70 {
class TESFile;
class TESFileArray;
class MemoryManager {
public:
  struct AutoScrapBuffer {
    AutoScrapBuffer(size_t, size_t);
    ~AutoScrapBuffer();
    void *buffer;
  };
};
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
struct FilePool : BSTArrayHeapAllocator, BSTArrayBase {};
extern FilePool DAT_1458d36a0;

template <class T> struct BSStaticArray {
  T *data;
  unsigned size;
  void SetSize(unsigned);
};
struct FileScratch : MemoryManager::AutoScrapBuffer {
  BSStaticArray<TESFile *> files;
  explicit FileScratch(unsigned count)
      : AutoScrapBuffer(sizeof(TESFile *) * count, 8) {
    files.data = static_cast<TESFile **>(buffer);
    files.size = count;
  }
};
class TESFileArray : public BSStaticArray<TESFile *> {
  static const TESFileArray *GetOrCreate(TESFile *const *, unsigned);

protected:
  const TESFileArray *Remove(TESFile *) const;
};
// src: PC_PDB_2019 0x140150b70
const TESFileArray *TESFileArray::Remove(TESFile *apFile) const {
  const TESFileArray *found;
  unsigned count = size;
  unsigned pos = 0;
  while (pos < count && data[pos] != apFile)
    ++pos;
  switch (count - pos) {
  case 0:
    found = this;
    break;
  case 1: {
    found = 0;
    TESFileArray **entries = static_cast<TESFileArray **>(DAT_1458d36a0.data);
    for (unsigned i = 0; !found && i < DAT_1458d36a0.size; ++i) {
      TESFileArray *item = entries[i];
      bool same = item->size == count - 1;
      for (unsigned j = 0; same && j < item->size; ++j)
        same = item->data[j] == this->data[j];
      if (same)
        found = item;
    }
    if (!found) {
      TESFileArray *created = 0;
      if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
      void *storage =
          MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(DAT_1438cc980),
                        sizeof(TESFileArray), 0, false);
      if (storage) {
        created = new (storage) TESFileArray;
        created->data = 0;
        created->size = 0;
        unsigned n = this->size - 1;
        created->SetSize(n);
        for (unsigned i = 0; i < this->size && i < n; ++i)
          created->data[i] = this->data[i];
      } else
        created = 0;
      BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&DAT_1458d36a0);
      unsigned index = DAT_1458d36a0.AddUninitialized(
          allocator, DAT_1458d36a0.capacity, sizeof(created));
      if (index != -1)
        new (static_cast<TESFileArray **>(DAT_1458d36a0.data) + index)
            TESFileArray *(created);
      found = created;
    }
    break;
  }
  default:
    FileScratch fileA(count - 1);
    unsigned j = 0;
    for (; j < pos; ++j)
      fileA.files.data[j] = data[j];
    for (unsigned i = j + 1; i < size; ++i)
      fileA.files.data[j++] = data[i];
    found = GetOrCreate(fileA.files.data, fileA.files.size);
  }
  return found;
}
}   // namespace f4m_140150b70

// @f4 0x140151170
// TESFileArray::GetOrCreate   tesfilecontainer.cpp:343
namespace f4m_140151180 {
#define BSTARRAY_SPECIAL_MEMBERS

extern char DAT_1438cc980[];       // cbuffer
extern unsigned int DAT_1438cce00; // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t size, unsigned alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, unsigned* fence);
};

inline void* operator new(size_t size)
{
    return MemoryManager::GetSingleton().Allocate(size, 0, false);
}

template<class T>
class BSStaticArray
{
protected:
    BSStaticArray(unsigned count) : elements(0), size(count)
    {
        if (size)
            elements = static_cast<T*>(::operator new(size * sizeof(T)));
        else
            elements = 0;
    }
    T* elements; // field name inferred
    unsigned size; // field name inferred
};

class TESFile;

class TESFileArray : public BSStaticArray<TESFile*>
{
    TESFileArray(TESFile* const* files, unsigned count) : BSStaticArray<TESFile*>(count)
    {
        for (unsigned i = 0; i < size; ++i)
            elements[i] = files[i];
    }

    static const TESFileArray* GetOrCreate(TESFile* const* appFileA, unsigned auiSize);
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned Add(const T& value)
    {
        unsigned index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), capacity, sizeof(T));
        if (index != ~0u)
            new (static_cast<T*>(data) + index) T(value);
        return index;
    }
};

extern BSTArray<const TESFileArray*, BSTArrayHeapAllocator> DAT_1458d36a0; // ArrayA

// src: PC_PDB_2019 0x140151180
const TESFileArray* TESFileArray::GetOrCreate(TESFile* const* appFileA, unsigned auiSize)
{
    const TESFileArray* result = 0;
    for (unsigned i = 0; !result && i < DAT_1458d36a0.size; ++i) {
        const TESFileArray* entry = static_cast<const TESFileArray**>(DAT_1458d36a0.data)[i];
        bool equal = entry->size == auiSize;
        for (unsigned j = 0; equal && j < auiSize; ++j)
            equal = entry->elements[j] == appFileA[j];
        if (equal)
            result = entry;
    }
    if (!result) {
        result = new TESFileArray(appFileA, auiSize);
        DAT_1458d36a0.Add(result);
    }
    return result;
}
}   // namespace f4m_140151180
