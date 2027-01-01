#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdlib.h>
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include <float.h>

// @f4 0x141c58ad0
// NiPSysMeshEmitter::LinkObject   nipsysmeshemitter.cpp:651
namespace f4m_141c58ae0 {
// src: PDB 1.10.155 (NiPointer: the member m_pObject and the member Acquire; the constructors, assignment and destructor are the library's usual bodies)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject) { if (apObject) apObject->IncRefCount(); }
    NiPointer(const NiPointer& arPtr) : m_pObject(Acquire(arPtr.m_pObject)) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject) {
            T* pkPrevious = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            if (pkPrevious)
                pkPrevious->DecRefCount();
        }
        return *this;
    }
    bool operator==(const NiPointer& arPtr) const { return m_pObject == arPtr.m_pObject; }
    bool operator!=(const NiPointer& arPtr) const { return m_pObject != arPtr.m_pObject; }

    T* Acquire(T* apObject) { if (apObject) apObject->IncRefCount(); return apObject; }

    T* m_pObject;
};

// src: RTTI (NiObject)
class NiGeometry : public NiObject {
};
class BSTriShape : public NiObject {
};

// src: RTTI (NiTNewInterface)
template <class T>
class NiTNewInterface {
};

// src: PDB 1.10.155 (NiTArray: m_pBase, m_usMaxSize, m_usSize, m_usESize, m_usGrowBy and the methods SetSize, SetAt, AddFirstEmpty; bodies are the library's usual ones)
template <class T, class Interface>
class NiTArray {
public:
    virtual ~NiTArray();
    void SetSize(unsigned int auiMaxSize);                 // 0x141c5c390 (BSTriShape instance)
    void SetAt(unsigned int auiIndex, const T& arElement)
    {
        static const T kNull(0);
        if (auiIndex >= m_usSize) {
            m_usSize = auiIndex + 1;
            if (arElement != kNull)
                m_usESize++;
        } else if (arElement != kNull) {
            if (m_pBase[auiIndex] == kNull)
                m_usESize++;
        } else {
            if (m_pBase[auiIndex] != kNull)
                m_usESize--;
        }
        m_pBase[auiIndex] = arElement;
    }
    unsigned int AddFirstEmpty(const T& arElement)
    {
        if (arElement == T(0))
            return 0xffffffff;
        for (unsigned short i = 0; i < m_usSize; i++) {
            if (m_pBase[i] == T(0)) {
                m_pBase[i] = arElement;
                m_usESize++;
                return i;
            }
        }
        unsigned int uiIndex = m_usSize;
        if (uiIndex >= m_usMaxSize)
            SetSize(m_usGrowBy + uiIndex);
        SetAt(uiIndex, arElement);
        return uiIndex;
    }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PDB 1.10.155 (NiTObjectArray: NiTArray's derived array)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {
};

// src: PDB 1.10.155 (BSStreamHeader: uiVersion first; size 0x1c8)
struct BSStreamHeader {
    unsigned int uiVersion;
    unsigned char unknown004[0x1c4];
};

// src: PDB 1.10.155 (NiStream: m_BSStreamHeader at +0x8)
class NiStream {
public:
    virtual ~NiStream();
    unsigned int GetNumberOfLinkIDs();
    NiObject* GetObjectFromLinkID();

    BSStreamHeader m_BSStreamHeader;
};

// src: PDB 1.10.155 (NiPSysEmitter: size 0x70; the base's members are not needed here)
class NiPSysEmitter {
public:
    virtual ~NiPSysEmitter();
    void NiPSysEmitter_LinkObject(NiStream& kStream);   // NiPSysEmitter::LinkObject, no map name
    virtual void LinkObject(NiStream& kStream);
    unsigned char unknown008[0x68];
};

// src: PDB 1.10.155 (NiPSysMeshEmitter: bGeomListChanged +0xa0, the arrays +0xb0 and +0xc8)
class NiPSysMeshEmitter : public NiPSysEmitter {
public:
    virtual void LinkObject(NiStream& kStream);

    unsigned char unknown070[0x30];
    bool bGeomListChanged;
    unsigned char unknownA1[0xf];
    NiTObjectArray<NiPointer<BSTriShape> > m_kGeomEmitterArray;
    NiTObjectArray<NiPointer<NiGeometry> > m_kNiGeomEmitterArray;
};

// src: PC_PDB_2019 0x141c58ae0
void NiPSysMeshEmitter::LinkObject(NiStream& kStream)
{
    NiPSysEmitter_LinkObject(kStream);
    unsigned int uiSize = kStream.GetNumberOfLinkIDs();
    if (uiSize) {
        m_kGeomEmitterArray.SetSize(uiSize);
        for (unsigned int i = 0; i < uiSize; i++) {
            if (kStream.m_BSStreamHeader.uiVersion < 0x64) {
                m_kNiGeomEmitterArray.AddFirstEmpty(NiPointer<NiGeometry>(static_cast<NiGeometry*>(kStream.GetObjectFromLinkID())));
            } else {
                BSTriShape* pkShape = static_cast<BSTriShape*>(kStream.GetObjectFromLinkID());
                if (pkShape) {
                    m_kGeomEmitterArray.AddFirstEmpty(NiPointer<BSTriShape>(pkShape));
                    bGeomListChanged = true;
                }
            }
        }
    }
}
}   // namespace f4m_141c58ae0

// @f4 0x141c58dd0
// NiPSysMeshEmitter::CreateObject   nipsysmeshemitter.cpp:637
namespace f4m_141c58de0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects.  src: RTTI
// src: RTTI
class NiPSysMeshEmitter : public NiObject {
public:
    // NiPSysMeshEmitter::NiPSysMeshEmitter  // src: modding community (Buffout 4 PDB)
    NiPSysMeshEmitter* NiPSysMeshEmitter_ctor();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* NiPSysMeshEmitter::CreateObject()
{
    MemoryContextScope context(62);
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x100, 0x10, true);  // sizeof(NiPSysMeshEmitter)
    if (memory) {
        return static_cast<NiPSysMeshEmitter*>(memory)->NiPSysMeshEmitter_ctor();
    }
    return 0;
}
}   // namespace f4m_141c58de0

// @f4 0x141c59150
// NiPSysMeshEmitter::ProcessClone   nipsysmeshemitter.cpp:606
namespace f4m_141c59160 {
class BSTriShape : public NiObject {};
extern void BSCRC32_GenerateCRC(unsigned &crc, unsigned __int64 data, unsigned initialValue);
class NiCloningProcess {
public:
  struct Node {
    NiObject *key;
    NiObject *value;
    Node *next;
  };
  void *allocator;
  unsigned flags, capacity, freeCount, lastFree;
  Node *sentinel;
  void *allocStorage;
  Node *entries;

  Node *Find(NiObject *const &key) const {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
    Node *found = 0;
    if (entries) {
      Node *node = entries + (hash & (capacity - 1));
      if (node && node->next) {
        do {
          if (node->key == key) {
            found = node;
            break;
          }
          node = node->next;
        } while (node && node != sentinel);
      }
    }
    return found;
  }
  bool Lookup(NiObject *const &key, NiObject *&value) const {
    Node *found = Find(key);
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer(T *object) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  bool operator==(const NiPointer &rhs) const { return m_pObject == rhs.m_pObject; }
  NiPointer &operator=(const NiPointer &rhs) {
    T *object = rhs.m_pObject;
    T *old = m_pObject;
    if (old != object) {
      if (object)
        object->IncRefCount();
      m_pObject = object;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};
template <class T> class NiTNewInterface {};
template <class T, class Allocator> class NiTArray {
public:
  virtual ~NiTArray();
  T *m_pBase;
  unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
  void SetSize(unsigned);
};

typedef NiPointer<BSTriShape> ShapePointer;
typedef NiTNewInterface<ShapePointer> ShapeAllocator;
extern ShapePointer DAT_145c0bd78;
extern unsigned DAT_145c0bd80;
extern void SetAt_2_destroy_tcmp();

// SetAt receives the array as its first argument and the shape reference as its third.
// @f4-second-body 0x141c5c050
void NiTArray_SetAt(NiTArray<ShapePointer, ShapeAllocator> *slots, unsigned index,
                   const ShapePointer &element) {
  if (!(DAT_145c0bd80 & 1)) {
    DAT_145c0bd80 |= 1;
    DAT_145c0bd78.m_pObject = 0;
    atexit(SetAt_2_destroy_tcmp);
  }
  if (index >= slots->m_usSize) {
    slots->m_usSize = static_cast<unsigned short>(index + 1);
    if (!(element == DAT_145c0bd78))
      ++slots->m_usESize;
  } else if (!(element == DAT_145c0bd78)) {
    if (slots->m_pBase[index] == DAT_145c0bd78)
      ++slots->m_usESize;
  } else if (!(slots->m_pBase[index] == DAT_145c0bd78)) {
    --slots->m_usESize;
  }
  slots->m_pBase[index] = element;
}

// AddFirstEmpty receives the array and borrows the shape reference throughout insertion.
// @f4-second-body 0x141c5b900
unsigned NiTArray_AddFirstEmpty(NiTArray<ShapePointer, ShapeAllocator> *slots, const ShapePointer &element) {
  if (element == 0)
    return ~0u;
  for (unsigned short i = 0; i < slots->m_usSize; ++i) {
    if (slots->m_pBase[i] == 0) {
      slots->m_pBase[i] = element;
      ++slots->m_usESize;
      return i;
    }
  }
  unsigned index = slots->m_usSize;
  if (index >= slots->m_usMaxSize)
    slots->SetSize(index + slots->m_usGrowBy);
  NiTArray_SetAt(slots, index, element);
  return index;
}

template <class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T>> {};
class NiPSysModifier : public NiObject {
public:
  virtual void ProcessClone(NiCloningProcess &);
};
class NiPSysEmitter : public NiPSysModifier {
  char emitterParameters[0x70 - sizeof(NiPSysModifier)];
};
class NiPSysMeshEmitter : public NiPSysEmitter {
  typedef BSTArray<float, BSTArrayHeapAllocator> FloatArray;
  FloatArray GeomAreaCDF;
  BSTArray<FloatArray, BSTArrayHeapAllocator> TriangleAreaCDF;
  bool bGeomListChanged;
  float fSurfaceArea;
  bool bUseEmitterSizeAdjustments;
  NiTObjectArray<NiPointer<BSTriShape>> m_kGeomEmitterArray;

  void AddGeometryEmitter(BSTriShape *shape) {
    if (shape) {
      NiTArray_AddFirstEmpty(&m_kGeomEmitterArray, shape);
      bGeomListChanged = true;
    }
  }

public:
  virtual void ProcessClone(NiCloningProcess &kCloning);
};

// src: PC_PDB_2019 0x141c59160
void NiPSysMeshEmitter::ProcessClone(NiCloningProcess &kCloning) {
  NiPSysModifier::ProcessClone(kCloning);
  NiObject *clone = 0;
  kCloning.Lookup(this, clone);
  NiPSysMeshEmitter *dest = static_cast<NiPSysMeshEmitter *>(clone);
  const NiTObjectArray<NiPointer<BSTriShape>> &shapes = m_kGeomEmitterArray;
  for (unsigned i = 0; i < shapes.m_usESize; ++i) {
    BSTriShape *shape = i < shapes.m_usESize ? shapes.m_pBase[i].m_pObject : 0;
    if (shape) {
      NiObject *clonedShape;
      if (kCloning.Lookup(shape, clonedShape))
        dest->AddGeometryEmitter(static_cast<BSTriShape *>(clonedShape));
      else
        dest->AddGeometryEmitter(shape);
    }
  }
}
}   // namespace f4m_141c59160
