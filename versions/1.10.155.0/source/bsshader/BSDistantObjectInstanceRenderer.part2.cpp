#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <string.h>

// @f4 0x14282fd70
// BSDistantObjectInstanceRenderer::AddBlock   bsdistantobjectinstancerenderer.cpp:46
namespace f4m_14282fd80 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);

extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *);

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;

  void DecRefCount() {
    unsigned newRefCount = _InterlockedDecrement(&m_uiRefCount);
    if (newRefCount == 0)
      DeleteThis();
  }
};

class BSTriShape : public NiRefObject {};

template <class T> class NiPointer {
  T *m_pObject;

public:
  NiPointer() : m_pObject(0) {}
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    T *object = rhs.m_pObject;
    if (object)
      _InterlockedIncrement(&object->m_uiRefCount);
    m_pObject = object;
  }
  void operator=(T *object) {
    T *old = m_pObject;
    if (old != object) {
      if (object)
        _InterlockedIncrement(&object->m_uiRefCount);

      m_pObject = object;
      if (old)
        old->DecRefCount();
    }
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};

extern const void *DAT_142c4a948[];
extern const void *DAT_142c496c8[];
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() {
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor(this);
  }
  BSTArray(const BSTArray &);
  struct IteratorBase {
    ~IteratorBase() {}
  };
  struct Iterator : IteratorBase {
    T *current;
    Iterator(T *p) : current(p) {}
    T &operator*() const { return *current; }
    Iterator &operator++() {
      ++current;
      return *this;
    }
    bool operator!=(const Iterator &other) const {
      return current != other.current;
    }
  };
  Iterator begin() {
    return Iterator(!size ? 0 : static_cast<T *>(this->data));
  }
  Iterator end() {
    return Iterator(!size ? 0 : static_cast<T *>(this->data) + size);
  }
  void Add(const T &value) {
    struct Functor {
      const void *const *vtable;
      Allocator *owner;
    };
    Functor alloc = {DAT_142c4a948, this};
    unsigned i = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(alloc),
                                  this->capacity, sizeof(T));
    if (i != -1)
      new (static_cast<T *>(this->data) + i) T(value);
  }
  ~BSTArray() {
    if (this->data) {
      this->Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }

  void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
class BSDistantObjectInstanceDataBlock {
public:
  void *objectInfo[2];
  void *pData;
  unsigned *pIDs;
  unsigned uiInstanceCount, uiObject;
};
namespace BSGraphics {
class StructuredBuffer;
class Renderer {
public:
  StructuredBuffer *CreateStructuredBuffer(unsigned, unsigned, bool, bool,
                                           const void *, bool, bool);
};
extern Renderer BSGraphics_gRenderer;
} // namespace BSGraphics
class BSDistantObjectInstanceRenderer {
public:
  struct ID {
    unsigned value;
    static void *operator new[](size_t n) {
      if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
      return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(DAT_1438cc980), n,
                           0, false);
    }
  };
  struct InstanceBlock {
    unsigned uiHandle, uiInstanceCount, uiActiveInstanceCount;
    BSGraphics::StructuredBuffer *pTransforms, *pVisibility;
    ID *pIDs;
    unsigned State;
  };
  struct InstancedGeom {
    unsigned uiID;
    NiPointer<BSTriShape> spGeom;
    BSTArray<InstanceBlock, BSTArrayHeapAllocator> Blocks;
  };
  BSTArray<InstancedGeom, BSTArrayHeapAllocator> ObjectTypes;
  unsigned uiNextHandle;
  void *pPass;
  void *pMaterial;
  unsigned uiGeomCount;
  unsigned AddBlock(BSTriShape *, BSDistantObjectInstanceDataBlock *);

private:
  BSGraphics::StructuredBuffer *
  CreateVisibilityBuffer(BSDistantObjectInstanceDataBlock *);
};
// src: PC_PDB_2019 0x14282fd80
unsigned BSDistantObjectInstanceRenderer::AddBlock(
    BSTriShape *apGeometry, BSDistantObjectInstanceDataBlock *apInstanceData) {
  ++uiGeomCount;
  for (InstancedGeom &ig : ObjectTypes) {
    if (ig.uiID == apInstanceData->uiObject) {
      InstanceBlock block;
      block.uiHandle = uiNextHandle++;
      block.pTransforms = BSGraphics::BSGraphics_gRenderer.CreateStructuredBuffer(
          32, apInstanceData->uiInstanceCount, true, false,
          apInstanceData->pData, false, false);
      block.pVisibility = CreateVisibilityBuffer(apInstanceData);
      block.uiInstanceCount = apInstanceData->uiInstanceCount;
      block.uiActiveInstanceCount = block.uiInstanceCount;
      block.pIDs = new ID[block.uiInstanceCount];
      memcpy_s(block.pIDs, sizeof(ID) * block.uiInstanceCount,
               apInstanceData->pIDs, sizeof(ID) * block.uiInstanceCount);
      block.State = 1;
      ig.Blocks.Add(block);
      return block.uiHandle;
    }
  }
  InstancedGeom ig;
  ig.uiID = apInstanceData->uiObject;
  ig.spGeom = apGeometry;
  InstanceBlock block;
  block.uiHandle = uiNextHandle++;
  block.pTransforms = BSGraphics::BSGraphics_gRenderer.CreateStructuredBuffer(
      32, apInstanceData->uiInstanceCount, true, false, apInstanceData->pData,
      false, false);
  block.pVisibility = CreateVisibilityBuffer(apInstanceData);
  block.uiInstanceCount = apInstanceData->uiInstanceCount;
  block.uiActiveInstanceCount = block.uiInstanceCount;
  block.pIDs = new ID[block.uiInstanceCount];
  memcpy_s(block.pIDs, sizeof(ID) * block.uiInstanceCount, apInstanceData->pIDs,
           sizeof(ID) * block.uiInstanceCount);
  block.State = 1;
  ig.Blocks.Add(block);
  struct Functor {
    const void *const *vtable;
    BSTArrayHeapAllocator *allocator;
  } alloc = {DAT_142c4a948, &ObjectTypes};
  unsigned idx = ObjectTypes.AddUninitialized(
      reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(alloc),
      ObjectTypes.capacity, sizeof(ig));
  alloc.vtable = DAT_142c496c8;
  if (idx != -1)
    new (static_cast<InstancedGeom *>(ObjectTypes.data) + idx)
        InstancedGeom(ig);
  return block.uiHandle;
}
}   // namespace f4m_14282fd80

// @f4 0x142831020
// BSDistantObjectInstanceRenderer::InstancedGeom::~InstancedGeom
namespace f4m_142831030 {
// src: PC_PDB_2019 0x142831030
// BSDistantObjectInstanceRenderer::InstancedGeom::~InstancedGeom() (BSShader/BSDistantObjectInstanceRenderer.cpp):
// frees the instance blocks, then lets go of the geometry.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    BSTArrayHeapAllocator_dtor(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        DestroyAllocator(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: modding community (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;   // 08
};

class BSTriShape : public NiRefObject
{
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSDistantObjectInstanceRenderer)
class BSDistantObjectInstanceRenderer
{
public:
    // src: PC_PDB_2019 (BSDistantObjectInstanceRenderer::InstanceBlock, reduced)
    struct InstanceBlock
    {
        char data[0x10];
    };

    // src: PC_PDB_2019 (BSDistantObjectInstanceRenderer::InstancedGeom)
    struct InstancedGeom
    {
        ~InstancedGeom();

        unsigned int uiID;                                   // 00
        NiPointer<BSTriShape> spGeom;                        // 08
        BSTArray<InstanceBlock, BSTArrayHeapAllocator> Blocks;   // 10
    };
};

BSDistantObjectInstanceRenderer::InstancedGeom::~InstancedGeom()
{
}
}   // namespace f4m_142831030

// @f4 0x142831240
// BSTArray<BSDistantObjectInstanceRenderer::InstancedGeom,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_142831250 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown142831250Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A reference-counted geometry object whose count sits at 0x08.  src: PC_PDB_2019 BSTriShape (NiRefObject base)
class BSTriShape {
public:
    virtual ~BSTriShape();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }

    uint32_t m_uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& aPtr) : m_pObject(aPtr.m_pObject)
    {
        T* object = aPtr.m_pObject;
        if (object) {
            object->IncRefCount();
        }
        m_pObject = object;
    }

    T* m_pObject;
};

// The engine's dynamic array.  src: PC_PDB_2019 BSTArray (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray(const BSTArray& aSource);
};

class BSDistantObjectInstanceRenderer {
public:
    struct InstanceBlock;

    // src: PC_PDB_2019 BSDistantObjectInstanceRenderer::InstancedGeom
    struct InstancedGeom {
        uint32_t uiID;
        NiPointer<BSTriShape> spGeom;
        BSTArray<InstanceBlock, BSTArrayHeapAllocator> Blocks;
    };
};

// BSTArray<BSDistantObjectInstanceRenderer::InstancedGeom, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (layout)
class Unknown142831250Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // BSTArray<BSDistantObjectInstanceRenderer::InstancedGeom, BSTArrayHeapAllocator>::Add.  src: PC_PDB_2019 0x142831250
    uint32_t BSTArray_Add(const BSDistantObjectInstanceRenderer::InstancedGeom& aValue);
};

uint32_t Unknown142831250Array::BSTArray_Add(const BSDistantObjectInstanceRenderer::InstancedGeom& aValue)
{
    Unknown142831250Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSDistantObjectInstanceRenderer::InstancedGeom));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<BSDistantObjectInstanceRenderer::InstancedGeom*>(data) + index) BSDistantObjectInstanceRenderer::InstancedGeom(aValue);
    }
    return index;
}
}   // namespace f4m_142831250

// @f4 0x142831440
// BSTArray<BSDistantObjectInstanceRenderer::InstancedGeom,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_142831450 {
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;

    void DecRefCount()
    {
        unsigned newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0)
            DeleteThis();
    }
};

class BSTriShape : public NiRefObject {};

template<class T>
class NiPointer {
    T* m_pObject;
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }

    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

class BSDistantObjectInstanceRenderer {
public:
    struct InstanceBlock;
    struct InstancedGeom {
        unsigned uiID;
        NiPointer<BSTriShape> spGeom;
        BSTArray<InstanceBlock, BSTArrayHeapAllocator> Blocks;

    };
};

template<>
// src: PC_PDB_2019 0x142831450
void BSTArray<BSDistantObjectInstanceRenderer::InstancedGeom, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    typedef BSDistantObjectInstanceRenderer::InstancedGeom InstancedGeom;
    InstancedGeom* next = static_cast<InstancedGeom*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~InstancedGeom();
}
}   // namespace f4m_142831450
