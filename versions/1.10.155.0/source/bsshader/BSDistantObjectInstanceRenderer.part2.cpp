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
