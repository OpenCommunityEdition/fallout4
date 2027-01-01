#include "f4_common.h"
#include <stddef.h>
#include <intrin.h>
#include <new>
#include <utility>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "NiObject.h"
#include "MemoryManager.h"
#include "Setting.h"

// @f4 0x14280ddb0
// BSDeferredDecal::BSDFDecal::BSDFDecal   shadowscenenode.cpp:120
namespace f4m_14280ddc0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
static inline void *allocate(size_t bytes, unsigned alignment, bool aligned) {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
  return MemoryManager_Allocate(&DAT_1438cc980, bytes, alignment, aligned);
}
extern long NiRefObject_ms_uiObjects;
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long references;
  NiRefObject() : references(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
};
template <class T> struct NiPointer {
  T *object;
  NiPointer(T *value) : object(value) {
    if (value)
      _InterlockedIncrement(&value->references);
  }
  NiPointer(const NiPointer &rhs) : object(rhs.object) {
    T *next = rhs.object;
    if (next)
      _InterlockedIncrement(&next->references);
    object = next;
  }
  void set(T *next) {
    T *old = object;
    if (old != next) {
      if (next)
        _InterlockedIncrement(&next->references);
      object = next;
      if (old && !_InterlockedDecrement(&old->references))
        old->DeleteThis();
    }
  }
};
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &p) : x(p.x), y(p.y), z(p.z) {}
};
struct Matrix {
  __m128 row[3];
  Matrix(const Matrix &other) {
    _mm_store_ps((float *)&row[0], _mm_load_ps((const float *)&other.row[0]));
    _mm_store_ps((float *)&row[1], _mm_load_ps((const float *)&other.row[1]));
    _mm_store_ps((float *)&row[2], _mm_load_ps((const float *)&other.row[2]));
  }
};
struct BSMultiBoundShape;
extern void BSMultiBoundShape_ctor(BSMultiBoundShape *);
struct __declspec(novtable) BSMultiBoundShape {
  virtual ~BSMultiBoundShape();
  virtual void DeleteThis();
  long references;
  unsigned shapeState[4];
  BSMultiBoundShape() { BSMultiBoundShape_ctor(this); }
};

struct BSMultiBoundAABB : BSMultiBoundShape {
  virtual ~BSMultiBoundAABB();
  __declspec(align(16)) Point center;
  __declspec(align(16)) Point extents;
  BSMultiBoundAABB(const Point &p, const Point &half)
      : center(p), extents(half) {}
};
struct BSMultiBoundOBB : BSMultiBoundAABB {
  virtual ~BSMultiBoundOBB();
  Matrix rotation;
  BSMultiBoundOBB(const Point &p, const Point &half, const Matrix &m)
      : BSMultiBoundAABB(p, half), rotation(m) {}
};
struct Bound {
  char sceneState[0x18];
  NiPointer<BSMultiBoundShape> shape;
};
extern Bound *BSMultiBound_ctor(void *);
struct Texture;
struct ReleaseQueue {
  char state[24];
};
extern void BSResource_EntryQueue_Push(ReleaseQueue *, Texture *);
struct ReleaseBuckets {
  ReleaseQueue queues[64];
  volatile unsigned current;
  void enqueue(Texture *entry, unsigned ix) {
    BSResource_EntryQueue_Push(&queues[ix % 64], entry);
  }
  void release(Texture *entry) { enqueue(entry, current + 63); }
};
struct ResourceManager {
  char state[0x22700];
  ReleaseBuckets pending;
};
extern ResourceManager *DAT_1458d0800;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Texture *);

struct TextureRef {
  Texture *texture;
  TextureRef() : texture(0) {}
  void take(TextureRef &other) {
    Texture *old = texture;
    if (other.texture != old) {
      TextureRef transferred;
      std::swap(transferred.texture, other.texture);
      *this = transferred;
      if (old) {
        ResourceManager *manager = DAT_1458d0800;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(old))
          manager->pending.release(old);
      }
    }
  }
};
namespace BSDeferredDecal {
struct BSDFDecal : NiRefObject {
  virtual ~BSDFDecal();
  TextureRef textures[10];
  NiPointer<NiRefObject> parent;
  Bound *bound;
  Matrix rotation;
  Point position;
  __declspec(align(16)) Point dimensions;
  float falloff, opacity;
  unsigned short layer;
  unsigned char flags, mode, age, fade;
  unsigned short state;
  unsigned char channel;
  BSDFDecal(const Point &, const Matrix &, float, float, float, TextureRef *,
            unsigned char, unsigned short, NiRefObject *, float, unsigned char,
            unsigned char);
};
} // namespace BSDeferredDecal
// Constructs a deferred decal and its bounding box.
// src: PC_PDB_2019 0x14280ddc0
BSDeferredDecal::BSDFDecal::BSDFDecal(
    const Point &p, const Matrix &m, float width, float height, float depth,
    TextureRef *source, unsigned char decalFlags, unsigned short decalLayer,
    NiRefObject *owner, float attenuation, unsigned char decalChannel,
    unsigned char decalMode)
    : parent(owner), rotation(m), position(p) {
  opacity = 1.f;
  dimensions.x = width;
  dimensions.y = height;
  dimensions.z = depth;
  falloff = attenuation;
  layer = decalLayer;
  flags = decalFlags;
  mode = decalMode;
  age = 0;
  fade = 1;
  state = 0;
  channel = decalChannel;
  // Q14: explicit stride offset keeps SIB base/index order [rdi + r15 + 0x10].
  ptrdiff_t decalDelta =
      reinterpret_cast<char *>(this) - reinterpret_cast<char *>(source);
  for (unsigned i = 0; i < 10; ++i) {
    TextureRef *srcSlot = source + i;
    TextureRef *dstSlot = reinterpret_cast<TextureRef *>(
        reinterpret_cast<char *>(srcSlot) + decalDelta +
        offsetof(BSDFDecal, textures));
    dstSlot->take(*srcSlot);
  }
  if (decalLayer == 0) {
    void *mem = allocate(sizeof(Bound), 0, false);
    bound = mem ? BSMultiBound_ctor(mem) : 0;
    void *storage = allocate(sizeof(BSMultiBoundOBB), 16, true);
    BSMultiBoundOBB *box =
        storage
            ? new (storage)
                  BSMultiBoundOBB(position,
                                  Point(dimensions.x * .5f, dimensions.y * .5f,
                                        dimensions.z * .5f),
                                  rotation)
            : 0;
    bound->shape.set(box);
  } else
    bound = 0;
}
}   // namespace f4m_14280ddc0

// @f4 0x14280e130
// BSDeferredDecal::BSDFDecal::BSDFDecal   shadowscenenode.cpp:155
namespace f4m_14280e140 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
static inline void *allocate(size_t bytes, unsigned alignment, bool aligned) {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
  return MemoryManager_Allocate(&DAT_1438cc980, bytes, alignment, aligned);
}
extern long NiRefObject_ms_uiObjects;
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long references;
  NiRefObject() : references(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
};
template <class T> struct NiPointer {
  T *object;
  NiPointer(const NiPointer &rhs) : object(rhs.object) {
    T *next = rhs.object;
    if (next)
      _InterlockedIncrement(&next->references);
    object = next;
  }
  void set(T *next) {
    T *old = object;
    if (old != next) {
      if (next)
        _InterlockedIncrement(&next->references);
      object = next;
      if (old && !_InterlockedDecrement(&old->references))
        old->DeleteThis();
    }
  }
};
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &p) : x(p.x), y(p.y), z(p.z) {}
};
struct Matrix {
  __m128 row[3];
  Matrix(const Matrix &other) {
    _mm_store_ps((float *)&row[0], _mm_load_ps((const float *)&other.row[0]));
    _mm_store_ps((float *)&row[1], _mm_load_ps((const float *)&other.row[1]));
    _mm_store_ps((float *)&row[2], _mm_load_ps((const float *)&other.row[2]));
  }
};
struct BSMultiBoundShape;
extern void BSMultiBoundShape_ctor(BSMultiBoundShape *);
struct __declspec(novtable) BSMultiBoundShape {
  virtual ~BSMultiBoundShape();
  virtual void DeleteThis();
  long references;
  unsigned shapeState[4];
  BSMultiBoundShape() { BSMultiBoundShape_ctor(this); }
};

struct BSMultiBoundAABB : BSMultiBoundShape {
  virtual ~BSMultiBoundAABB();
  __declspec(align(16)) Point center;
  __declspec(align(16)) Point extents;
  BSMultiBoundAABB(const Point &p, const Point &half)
      : center(p), extents(half) {}
};
struct BSMultiBoundOBB : BSMultiBoundAABB {
  virtual ~BSMultiBoundOBB();
  Matrix rotation;
  BSMultiBoundOBB(const Point &p, const Point &half, const Matrix &m)
      : BSMultiBoundAABB(p, half), rotation(m) {}
};
struct Bound {
  char sceneState[0x18];
  NiPointer<BSMultiBoundShape> shape;
};
extern Bound *BSMultiBound_ctor(void *);
struct Texture;
struct ReleaseQueue {
  char state[24];
};
extern void BSResource_EntryQueue_Push(ReleaseQueue *, Texture *);
struct ReleaseBuckets {
  ReleaseQueue queues[64];
  volatile unsigned current;
  void enqueue(Texture *entry, unsigned ix) {
    BSResource_EntryQueue_Push(&queues[ix % 64], entry);
  }
  void release(Texture *entry) { enqueue(entry, current + 63); }
};
struct ResourceManager {
  char state[0x22700];
  ReleaseBuckets pending;
};
extern ResourceManager *DAT_1458d0800;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Texture *);

struct TextureRef {
  Texture *texture;
  TextureRef() : texture(0) {}
  void take(TextureRef &other) {
    Texture *old = texture;
    if (other.texture != old) {
      TextureRef transferred;
      std::swap(transferred.texture, other.texture);
      *this = transferred;
      if (old) {
        ResourceManager *manager = DAT_1458d0800;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(old))
          manager->pending.release(old);
      }
    }
  }
};
struct DecalData {
  char placement[0x68];
  NiPointer<NiRefObject> parent;
  char attachment[0x1c];
  Point dimensions;
  char materialState[8];
  float falloff;
  char surface[0x28];
  unsigned char flags, blend, channel, modes[3], mode;
  char renderFlags[0xe1 - 0xd3];
  unsigned char fade;
};
namespace BSDeferredDecal {
struct BSDFDecal : NiRefObject {
  virtual ~BSDFDecal();
  TextureRef textures[10];
  NiPointer<NiRefObject> parent;
  Bound *bound;
  Matrix rotation;
  Point position;
  __declspec(align(16)) Point dimensions;
  float falloff, opacity;
  unsigned short layer;
  unsigned char flags, mode, age, fade;
  unsigned short state;
  unsigned char channel;
  BSDFDecal(const Point &, const Matrix &, const DecalData &, TextureRef *,
            unsigned short);
};
} // namespace BSDeferredDecal
// Constructs a deferred decal and its bounds from the creation data.
// src: PC_PDB_2019 0x14280e140
BSDeferredDecal::BSDFDecal::BSDFDecal(const Point &p, const Matrix &m,
                                     const DecalData &data, TextureRef *source,
                                     unsigned short decalLayer)
    : parent(data.parent), rotation(m), position(p),
      dimensions(data.dimensions), falloff(data.falloff), opacity(1.f),
      layer(decalLayer), flags(data.flags), mode(data.mode), age(0),
      fade(data.fade), state(0), channel(data.channel) {
  for (unsigned i = 0; i < 10; ++i)
    textures[i].take(source[i]);
  if (decalLayer == 0) {
    void *mem = allocate(sizeof(Bound), 0, false);
    bound = mem ? BSMultiBound_ctor(mem) : 0;
    void *storage = allocate(sizeof(BSMultiBoundOBB), 16, true);
    BSMultiBoundOBB *box =
        storage
            ? new (storage)
                  BSMultiBoundOBB(position,
                                  Point(dimensions.x * .5f, dimensions.y * .5f,
                                        dimensions.z * .5f),
                                  rotation)
            : 0;
    bound->shape.set(box);
  } else
    bound = 0;
}
}   // namespace f4m_14280e140

// @f4 0x14280eba0
// ShadowSceneNode::~ShadowSceneNode   shadowscenenode.cpp:286
namespace f4m_14280ebb0 {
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
template<class T> class NiPointer {
public:
    T *m_pObject;
    ~NiPointer() {
        T *object = m_pObject;
        if (object)
            object->DecRefCount();
    }
};
class BSLight : public NiRefObject {};
class BSShadowDirectionalLight : public BSLight {};
class BSFogProperty : public NiRefObject {};
class NiTexture : public NiRefObject {};
namespace BSDeferredDecal { class BSDFDecal : public NiRefObject {}; }
template<class T, class A = BSTArrayHeapAllocator> class BSTArray : public A, public BSTArrayBase {
public:
    ~BSTArray();
    void Clear() {
        T *entries = static_cast<T *>(data);
        if (entries) {
            const unsigned count = size;
            for (unsigned i = 0; i < count; ++i)
                entries[i].~T();
            Deallocate();
            size = 0;
        }
    }
};
class BSShadowLight;
extern void BSTArrayBase_dtor(BSTArrayBase *self);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *self);
template<> inline BSTArray<BSShadowLight *>::~BSTArray() {
    Clear();
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
class NiNode {
public:
    virtual ~NiNode();
    char nodeState[0x138];
};
class ShadowSceneNode : public NiNode {
public:
    char visibleLightCounts[0x18];
    BSTArray<NiPointer<BSLight> > lLightList, lShadowLightList, lAmbientLightList, lLightQueueAdd, lLightQueueRemove;
    BSSpinLock SSNLightQueueCrit;
    BSTArray<NiPointer<BSDeferredDecal::BSDFDecal> > DecalList;
    unsigned __int64 DecalListLock;
    BSLight *pSunLight, *pCloudSunLight;
    BSShadowDirectionalLight *pSunShadowLight;
    BSLight *pLocalSunLight;
    float AverageLightPos[3];
    unsigned char cSceneGraphIndex;
    char lightSettings[11];
    NiPointer<BSFogProperty> spFog;
    class BSPortalGraph *pBSPortalGraph;
    BSTArray<BSShadowLight *> lShadowLightAccum;
    char lightingState[0x320 - 0x258];
    NiPointer<NiTexture> spWetnessEnvMap;
    float fWindMagnitude;
    virtual ~ShadowSceneNode();
};
extern ShadowSceneNode *BSShaderManager_St[];
extern void BSShaderManager_SetShadowSceneNode(int aiIndex, ShadowSceneNode *apSSN);
extern void ShadowSceneNode_RemoveAllLights(ShadowSceneNode *self);

// src: PC_PDB_2019 0x14280ebb0
ShadowSceneNode::~ShadowSceneNode() {
    if (BSShaderManager_St[cSceneGraphIndex] == this)
        BSShaderManager_SetShadowSceneNode(cSceneGraphIndex, 0);
    ShadowSceneNode_RemoveAllLights(this);
    delete pSunLight;
    delete pSunShadowLight;
    lLightQueueAdd.Clear();
    lLightQueueRemove.Clear();
    pBSPortalGraph = 0;
}
}   // namespace f4m_14280ebb0

// @f4 0x14280f940
// ShadowSceneNode::AddQueuedLight   shadowscenenode.cpp:864
namespace f4m_14280f950 {
// src: PC_PDB_2019 0x14280f950

extern "C" __declspec(thread) unsigned int etMemContextS;
class MemoryContext
{
public:
    MemoryContext(unsigned int context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = previous; }
private:
    unsigned int previous;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
template<class T> class NiPointer
{
public:
    NiPointer(T* value) : ptr(value) { if (value) _InterlockedIncrement(&value->refCount); }
    T* ptr;
};
class NiLight;
class BSLight : public NiRefObject
{
public:
    virtual void SetLight(NiLight*);
    virtual bool IsShadowLight() const;
    unsigned char prefix[168];
    NiPointer<NiLight> spLight;
    unsigned char properties[177];
    bool bAmbientLight;
    unsigned char rest[30];
};
template<class T> class BSTArray
{
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
    class iterator
    {
    public:
        explicit iterator(T* p) : current(p) {}
        T& operator*() const { return *current; }
        iterator& operator++() { ++current; return *this; }
        bool operator!=(const iterator& other) const { return current != other.current; }
        T* current;
    };
    bool empty() const { return count.size == 0; }
    iterator begin() { return iterator(empty() ? 0 : static_cast<T*>(allocator.data)); }
    iterator end() { return iterator(empty() ? 0 : static_cast<T*>(allocator.data) + count.size); }
    template<class U> void Emplace(U* value)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        unsigned int index = count.AddUninitialized(functor, allocator.capacity, sizeof(T));
        if (index != ~0u)
            new (static_cast<T*>(allocator.data) + index) T(value);
    }
};
class NiNode { public: unsigned char state[344]; };
class ShadowSceneNode : public NiNode
{
public:
    BSTArray<NiPointer<BSLight> > lLightList, lShadowLightList, lAmbientLightList;
    unsigned char sceneState[400];
    BSLight* AddQueuedLight(BSLight* apLight);
    void UpdateQueuedLight(BSLight*);
};
static_assert(sizeof(BSLight) == 400, "packet light layout");
static_assert(sizeof(ShadowSceneNode) == 816, "packet node layout");

BSLight* ShadowSceneNode::AddQueuedLight(BSLight* apLight)
{
    MemoryContext context(27);
    BSTArray<NiPointer<BSLight> >* list = &lLightList;
    if (apLight->IsShadowLight())
        list = &lShadowLightList;
    else if (apLight->bAmbientLight)
        list = &lAmbientLightList;
    auto&& it = list->begin();
    auto&& last = list->end();
    for (; it != last; ++it)
    {
        BSLight* current = (*it).ptr;
        if (current && current->spLight.ptr == apLight->spLight.ptr)
            return current;
    }
    list->Emplace(apLight);
    UpdateQueuedLight(apLight);
    return 0;
}
}   // namespace f4m_14280f950

// @f4 0x1428101d0
// ShadowSceneNode::ProcessQueuedLights   shadowscenenode.cpp:1270
namespace f4m_1428101e0 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    void DecRefCount() {
        unsigned int uiNewRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiNewRefCount == 0)
            DeleteThis();
    }
};

template <class T> class NiPointer {
public:
    T* m_pObject;
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
};

class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
    T* current;
    explicit BSTArrayIterator(T* p) : current(p) {}
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> Iterator;
    __forceinline Iterator begin() {
        T* first = 0;
        if (size) first = static_cast<T*>(this->data);
        return Iterator(first);
    }
    __forceinline Iterator end() { return Iterator(!size ? 0 : static_cast<T*>(this->data) + size); }
    void DestructItems(unsigned aiStartIndex, unsigned aiCount) {
        T* next = static_cast<T*>(this->data) + aiStartIndex;
        for (unsigned i = 0; i < aiCount; ++i, ++next)
            next->~T();
    }
    void Clear() {
        if (this->data) {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
    }
};

class BSLight : public NiRefObject {
};
class BSCullingProcess;

class NiNode {
public:
    virtual ~NiNode();
    char pad08[0x138];
};

class ShadowSceneNode : public NiNode {
public:
    void ProcessQueuedLights(BSCullingProcess* apCullingProcess);
    BSLight* AddQueuedLight(BSLight* apLight);
    void RemoveQueuedLight(const NiPointer<BSLight>& apSSLight);

protected:
    unsigned int UpdateLightList(BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>& arLightList, BSCullingProcess* apCullingProcess);

public:
    bool bFrustumAddedToVis;
    float fStoredFarClip;
    unsigned int uiVisibleNonShadowLights;
    unsigned int uiVisibleShadowLights;
    unsigned int uiVisibleAmbientLights;
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lLightList;
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lShadowLightList;
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lAmbientLightList;
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lLightQueueAdd;
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lLightQueueRemove;
    BSSpinLock SSNLightQueueCrit;
    char pad1d8[0x225 - 0x1d8];
    bool bDisableLightUpdate;
    char pad226[0x318 - 0x226];
    bool bAllowLightRemoveQueues;
};

// src: PC_PDB_2019 0x1428101e0
void ShadowSceneNode::ProcessQueuedLights(BSCullingProcess* apCullingProcess)
{
    SSNLightQueueCrit.Lock();
    for (NiPointer<BSLight>& spLight : lLightQueueAdd) {
        if (spLight)
            AddQueuedLight(spLight);
    }
    for (NiPointer<BSLight>& spLight : lLightQueueRemove) {
        if (spLight)
            RemoveQueuedLight(spLight);
    }
    lLightQueueAdd.Clear();
    lLightQueueRemove.Clear();
    bAllowLightRemoveQueues = true;
    if (!bDisableLightUpdate) {
        uiVisibleNonShadowLights = UpdateLightList(lLightList, apCullingProcess);
        uiVisibleShadowLights = UpdateLightList(lShadowLightList, apCullingProcess);
        uiVisibleAmbientLights = UpdateLightList(lAmbientLightList, apCullingProcess);
    }
    SSNLightQueueCrit.Unlock();
}
}   // namespace f4m_1428101e0

// @f4 0x142810950
// ShadowSceneNode::UpdateQueuedLight   shadowscenenode.cpp:1916
namespace f4m_142810960 {
// src: PC_PDB_2019 0x142810960

extern "C" __declspec(thread) unsigned int etMemContextS;
extern const float DAT_142c54428;
extern const NiPoint3 NiPoint3_ZERO;

class MemoryContext {
public:
    MemoryContext(unsigned int context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = previous; }
private:
    unsigned int previous;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};

template <class T>
class NiPointer {
public:
    T* ptr;
};

class NiBound {
public:
    NiBound() : m_kCenter(NiPoint3_ZERO), m_iRadius(0) {}
    void SetCenterAndRadius(const NiPoint3& arCenter, float afRadius)
    {
        m_kCenter = arCenter;
        m_fRadius = afRadius;
    }
    NiPoint3 m_kCenter;
    union {
        float m_fRadius;
        int m_iRadius;
    };
};

class NiAVObject;
class BSLight;
class BSPortalGraph;
class BSPortalGraphEntry;
class ShadowSceneNode;

extern ShadowSceneNode* BSShaderManager_St;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        explicit iterator(T* p) : current(p) {}
        T& operator*() const { return *current; }
        iterator& operator++() { ++current; return *this; }
        bool operator!=(const iterator& other) const { return current != other.current; }
        T* current;
    };

    bool empty() const { return size == 0; }
    iterator begin() { return iterator(empty() ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(empty() ? 0 : static_cast<T*>(this->data) + size); }

    void Clear(bool abFreeMemory);

    int Find(const T& arKey) const
    {
        int iResult = -1;
        for (unsigned int i = 0; i < size && iResult == -1; ++i) {
            if (static_cast<const T*>(this->data)[i] == arKey) {
                iResult = static_cast<int>(i);
            }
        }
        return iResult;
    }
};

class NiLight : public NiRefObject {
public:
    unsigned char pad10[0x90];
    NiPoint3 m_kWorldTranslate;   // +0xa0
    unsigned char padAC[0x5c];
    unsigned int m_uFlags;        // +0x108
    unsigned char pad10C[0x2c];
    float m_fRadius;              // +0x138
    unsigned char pad13C[0x08];
    float m_fDimmer;              // +0x144
};

class BSMultiBoundRoom {
public:
    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02(); virtual void VFunc03();
    virtual void VFunc04(); virtual void VFunc05(); virtual void VFunc06(); virtual void VFunc07();
    virtual void VFunc08(); virtual void VFunc09(); virtual void VFunc10(); virtual void VFunc11();
    virtual void VFunc12(); virtual void VFunc13(); virtual void VFunc14(); virtual void VFunc15();
    virtual void VFunc16(); virtual void VFunc17(); virtual void VFunc18(); virtual void VFunc19();
    virtual void VFunc20(); virtual void VFunc21(); virtual void VFunc22(); virtual void VFunc23();
    virtual void VFunc24(); virtual void VFunc25(); virtual void VFunc26(); virtual void VFunc27();
    virtual void VFunc28(); virtual void VFunc29(); virtual void VFunc30(); virtual void VFunc31();
    virtual void VFunc32(); virtual void VFunc33(); virtual void VFunc34(); virtual void VFunc35();
    virtual void VFunc36(); virtual void VFunc37(); virtual void VFunc38(); virtual void VFunc39();
    virtual void VFunc40(); virtual void VFunc41(); virtual void VFunc42(); virtual void VFunc43();
    virtual void VFunc44(); virtual void VFunc45(); virtual void VFunc46(); virtual void VFunc47();
    virtual void VFunc48(); virtual void VFunc49(); virtual void VFunc50(); virtual void VFunc51();
    virtual void VFunc52(); virtual void VFunc53(); virtual void VFunc54(); virtual void VFunc55();
    virtual void VFunc56(); virtual void VFunc57(); virtual void VFunc58(); virtual void VFunc59();
    virtual void VFunc60(); virtual void VFunc61(); virtual void VFunc62(); virtual void VFunc63();
    virtual void VFunc64(); virtual void VFunc65(); virtual void VFunc66(); virtual void VFunc67();
    virtual void VFunc68(); virtual void VFunc69();
    virtual int QIntersects(const NiBound& arBound); // slot 70 (+0x230)

    unsigned char pad08[0x190];
    BSTArray<BSLight*, BSTArrayHeapAllocator> kLights; // +0x198
};

class BSPortalGraph {
public:
    unsigned char pad00[0x40];
    BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator> kRooms; // +0x40
};

class BSLight : public NiRefObject {
public:
    virtual void SetLight(NiLight*);
    virtual bool IsShadowLight() const;

    void InsertUnusedFence();
    void RemoveUnusedGeom();
    void RemoveAllObjects();
    void UpdateGoboProjection();
    void AddLightToRoomAndPortals(BSPortalGraphEntry* apEntry, BSMultiBoundRoom* apRoom, bool abFlag);
    void RemoveLightFromRoomAndPortals(BSPortalGraphEntry* apEntry, BSMultiBoundRoom* apRoom);

    unsigned char pad10[0xa8];
    NiPointer<NiLight> spLight;       // +0xb8
    unsigned char padC0[0x78];
    BSPortalGraph* pPortalGraph;      // +0x138
    unsigned char pad140[0x18];
    void* pGoboData;                  // +0x158
    unsigned char pad160[0x12];
    bool bFlag172;                    // +0x172
    unsigned char pad173[0x45];
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> kAccumArray; // +0x1b8
};

void UpdateQueuedLightHelper(ShadowSceneNode* apNode, BSLight* apLight, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>* apArray, bool abFlag);

class ShadowSceneNode {
public:
    unsigned char pad00[0x238];
    BSPortalGraph* pPortalGraph; // +0x238

    void UpdateQueuedLight(BSLight* apLight);
};

// src: PC_PDB_2019 0x142810960
void ShadowSceneNode::UpdateQueuedLight(BSLight* apLight)
{
    MemoryContext context(27);

    if (!apLight->IsShadowLight() || (pPortalGraph && pPortalGraph->kRooms.size != 0)) {
        NiLight* pNiLight = apLight->spLight.ptr;
        if ((pNiLight->m_uFlags & 1) != 0 || pNiLight->m_fDimmer < DAT_142c54428) {
            apLight->RemoveAllObjects();
        } else {
            apLight->pPortalGraph = pPortalGraph;
            const bool bUseMainScene = apLight->bFlag172 && (this == BSShaderManager_St);

            if (!apLight->IsShadowLight()) {
                apLight->InsertUnusedFence();
            }

            BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>* pAccum = apLight->IsShadowLight() ? &apLight->kAccumArray : nullptr;
            if (pAccum) {
                pAccum->Clear(false);
                UpdateQueuedLightHelper(this, apLight, pAccum, bUseMainScene);
            } else if (pPortalGraph && pPortalGraph->kRooms.size != 0) {
                NiBound kBound;
                NiLight* pLight = apLight->spLight.ptr;
                kBound.SetCenterAndRadius(pLight->m_kWorldTranslate, pLight->m_fRadius);

                for (auto& spRoom : pPortalGraph->kRooms) {
                    BSMultiBoundRoom* pRoom = spRoom.ptr;
                    if (pRoom) {
                        if (pRoom->QIntersects(kBound)) {
                            if (spRoom.ptr->kLights.Find(apLight) == -1) {
                                apLight->AddLightToRoomAndPortals(nullptr, spRoom.ptr, false);
                            }
                        } else {
                            apLight->RemoveLightFromRoomAndPortals(nullptr, spRoom.ptr);
                        }
                    }
                }
            }

            if (!apLight->IsShadowLight()) {
                apLight->RemoveUnusedGeom();
            }
        }
    }

    if (apLight->pGoboData && !apLight->IsShadowLight()) {
        apLight->UpdateGoboProjection();
    }
}
}   // namespace f4m_142810960

// @f4 0x142811350
// ShadowSceneNode::SetSunLight   shadowscenenode.cpp:2408
namespace f4m_142811360 {
// src: PC_PDB_2019 0x142811360

struct NiColor
{
    float r, g, b;
};

// The engine's allocation service. Its initialisation fence is the last datum of the block, so the service is
// brought up the first time it is asked for and every later request only reads the fence.
class MemoryManager
{
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apuiFence);

public:
    static MemoryManager& Instance();
    void* Allocate(uint64_t auiSize, uint32_t auiAlignment, bool abClear);

    char cbuffer[0x480];       // +0x000
    unsigned int uiinitFence;  // +0x480
};

extern MemoryManager DAT_1438cc980;

// The colour words a new sun light starts from: three for the diffuse term, three for the specular term.
extern uint32_t NiColor_BLACK;
extern uint32_t DAT_145c0a04c;
extern uint32_t DAT_145c0a050;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cc980.uiinitFence != 2)
        MemoryManager::UpdateInitState(DAT_1438cc980.cbuffer, &DAT_1438cc980.uiinitFence);
    return DAT_1438cc980;
}

class NiDirectionalLight;

// A light: the diffuse and the specular term are the two three-word colours a shadow scene writes into it.
class NiLight
{
public:
    char cUnk000[0x120];       // +0x000
    uint32_t uiDiffuse[3];     // +0x120
    uint32_t uiSpecular[3];    // +0x12c
    char cUnk138[0x38];        // +0x138
};

// The light a shadow scene takes its sun from. It comes from the allocation service, aligned and cleared.
class NiDirectionalLight : public NiLight
{
public:
    NiDirectionalLight();

    static void* operator new(size_t auiSize)
    {
        return MemoryManager::Instance().Allocate(auiSize, 0x10, true);
    }

    NiPoint3 m_kWorldDir;      // +0x170
    NiColor kEffectColor;      // +0x17c
    char cUnk188[0x8];         // +0x188
};

// A light as the shadow scene keeps it: the light it stands for is handed over through its third virtual function.
class BSLight
{
public:
    BSLight();
    virtual ~BSLight();                                  // +0x000
    virtual void Unk_008();                              // +0x008
    virtual void SetLight(NiDirectionalLight* apLight);  // +0x010

    static void* operator new(size_t auiSize)
    {
        return MemoryManager::Instance().Allocate(auiSize, 0x10, true);
    }
    static void operator delete(void* apBlock);

    char cUnk008[0x190 - 0x8];  // +0x008
};

// The light that casts the shadows of a scene, kept beside the sun light.
class BSShadowDirectionalLight : public BSLight
{
};

class NiNode
{
public:
    virtual ~NiNode();
};

// The scene node lit objects are queued in: it owns the sun light and the shadow light that follows it.
class ShadowSceneNode : public NiNode
{
public:
    void SetSunLight(NiDirectionalLight* apLight);

    char cUnk008[0x1F8 - 0x8];                  // +0x008
    BSLight* pSunLight;                         // +0x1F8
    BSLight* pCloudSunLight;                    // +0x200
    BSShadowDirectionalLight* pSunShadowLight;  // +0x208
};

// The sun light is dropped first, then rebuilt around the light that came in: a light of the caller's, or a fresh
// directional light when the scene is asked to have none, and the shadow light follows the same light.
void ShadowSceneNode::SetSunLight(NiDirectionalLight* apLight)
{
    if (pSunLight)
    {
        delete pSunLight;
        pSunLight = NULL;
    }

    if (apLight)
    {
        pSunLight = new BSLight;
        pSunLight->SetLight(apLight);

        if (pSunShadowLight)
            pSunShadowLight->SetLight(apLight);
    }
    else
    {
        NiDirectionalLight* pNewLight = new NiDirectionalLight;

        pNewLight->uiDiffuse[0] = NiColor_BLACK;
        pNewLight->uiDiffuse[1] = DAT_145c0a04c;
        pNewLight->uiDiffuse[2] = DAT_145c0a050;
        pNewLight->uiSpecular[0] = NiColor_BLACK;
        pNewLight->uiSpecular[1] = DAT_145c0a04c;
        pNewLight->uiSpecular[2] = DAT_145c0a050;

        pSunLight = new BSLight;
        pSunLight->SetLight(pNewLight);
    }
}
}   // namespace f4m_142811360

// @f4 0x142811830
// ShadowSceneNode::GetLuminanceAtPoint   shadowscenenode.cpp:2565
namespace f4m_142811840 {
union AlignedPoint {
    NiPoint3 point;
    __m128 packed;
};

struct NiColor { float r, g, b; };

class NiLight {
public:
    char avObject[0x120];
    NiColor m_kAmb, m_kDiff, m_kSpec;
    float m_fDimmer;
};

class BSLight : public NiRefObject {
public:
    char shapeAndBounds[0xa8];
    NiLight *spLight;
    float GetLuminanceAtPoint(const NiPoint3 &apPoint, NiLight *apIgnore);
};

struct LightArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase storage;

    struct IteratorBase { ~IteratorBase() {} };
    struct Iterator : IteratorBase {
        BSLight **current;
        Iterator(BSLight **slot) : current(slot) {}
        BSLight *operator*() const { return *current; }
        Iterator &operator++() { ++current; return *this; }
        bool operator!=(const Iterator &other) const { return current != other.current; }
    };
    BSLight **data() const { return static_cast<BSLight **>(allocator.data); }
    Iterator begin() const { return Iterator(!storage.size ? 0 : data()); }
    Iterator end() const { return Iterator(!storage.size ? 0 : data() + storage.size); }
};

class BSBitFieldHeapAllocator;
template<class Allocator>
class BSBitField {
public:
    Allocator *allocator;
    union { unsigned local; unsigned *words; };
    unsigned size;

    bool test(unsigned bit) const {
        unsigned group = bit >> 5;
        unsigned word = group < size ? (size == 1 ? local : words[group]) : 0;
        return (word & (1u << (bit & 31))) != 0;
    }
};

class ShadowSceneNode {
public:
    char nodeAndVisibility[0x158];
    LightArray lLightList, lShadowLightList;
    char queuesAndDecals[0x70];
    BSLight *pSunLight, *pCloudSunLight, *pSunShadowLight, *pLocalSunLight;

    float GetLuminanceAtPoint(NiPoint3, int &, float &, float &, NiLight *, const BSBitField<BSBitFieldHeapAllocator> *);
};

extern NiTransform DAT_146721c70, DAT_146721c30;
extern void *DAT_146721d28;
extern const NiPoint3 NiPoint3_UNIT_Y;

// src: PC_PDB_2019 0x142811840
float ShadowSceneNode::GetLuminanceAtPoint(NiPoint3 apPoint, int &inumberlights,
    float &afAmbientLum, float &afDirectionalLum, NiLight *apIgnore,
    const BSBitField<BSBitFieldHeapAllocator> *apShadowLightMask)
{
    float total = 0;
    for (BSLight *light : lLightList) {
        if (light) {
            light->IncRefCount();
            total += light->GetLuminanceAtPoint(apPoint, apIgnore);
            if (total > 0)
                ++inumberlights;
            light->DecRefCount();
        }
    }

    unsigned index = 0;
    for (BSLight *light : lShadowLightList) {
        if (light)
            light->IncRefCount();
        if (light && (!apShadowLightMask || apShadowLightMask->test(index))) {
            total += light->GetLuminanceAtPoint(apPoint, apIgnore);
            if (total > 0)
                ++inumberlights;
        }
        ++index;
        if (light)
            light->DecRefCount();
    }

    const NiPoint3 axis = NiPoint3_UNIT_Y;
    const NiTransform &transform = DAT_146721d28 && pLocalSunLight ? DAT_146721c70 : DAT_146721c30;
    BSLight *sun = DAT_146721d28 && pLocalSunLight ? pLocalSunLight : pSunLight;
    __m128 scale = _mm_set1_ps(transform.m_fScale);
    AlignedPoint offset;
    offset.point.x = transform.m_Translate.x;
    offset.point.y = transform.m_Translate.y;
    offset.point.z = transform.m_Translate.z;
    AlignedPoint rotated;
    rotated.packed.m128_f32[0] =
        transform.m_Rotate.m_pEntry[0].m_pt[0] * axis.x +
        transform.m_Rotate.m_pEntry[1].m_pt[0] * axis.y +
        transform.m_Rotate.m_pEntry[2].m_pt[0] * axis.z;
    rotated.packed.m128_f32[1] =
        transform.m_Rotate.m_pEntry[0].m_pt[1] * axis.x +
        transform.m_Rotate.m_pEntry[1].m_pt[1] * axis.y +
        transform.m_Rotate.m_pEntry[2].m_pt[1] * axis.z;
    rotated.packed.m128_f32[2] =
        transform.m_Rotate.m_pEntry[0].m_pt[2] * axis.x +
        transform.m_Rotate.m_pEntry[1].m_pt[2] * axis.y +
        transform.m_Rotate.m_pEntry[2].m_pt[2] * axis.z;
    offset.packed = _mm_add_ps(offset.packed, _mm_mul_ps(rotated.packed, scale));
    const NiPoint3 &dir = offset.point;
    afAmbientLum = (dir.x + dir.y + dir.z) * (1.0f / 3.0f);
    if (sun) {
        float intensity = pSunLight->spLight->m_fDimmer;
        NiColor color = sun->spLight->m_kDiff;
        color.r *= intensity;
        color.g *= intensity;
        color.b *= intensity;
        afDirectionalLum = (color.r + color.g + color.b) * (1.0f / 3.0f);
    } else {
        afDirectionalLum = 0;
    }
    return total;
}
}   // namespace f4m_142811840

// @f4 0x142811e20
// ShadowSceneNode::UpdateRoomAndPortalVisibility   shadowscenenode.cpp:2939
namespace f4m_142811e30 {
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
    unsigned previous;
    __forceinline MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
    __forceinline ~MemoryContext() { etMemContextS = previous; }
};

struct ScrapFunctor {
    const void* const* vtable;
    void* allocator;
};

class BSScrapArrayAllocator {
public:
    void Deallocate();
    void* allocator;
    void* data;
    uint32_t capacity;
};

extern void BSTArrayBase_ctor(BSTArrayBase* self);
extern void BSTArrayBase_dtor(BSTArrayBase* self);

template <class T>
struct BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
    __forceinline BSScrapArray() {
        allocator = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
    }
    __forceinline ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    __forceinline T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    __forceinline void Add(const T& value) {
        ScrapFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            T* slot = &static_cast<T*>(data)[index];
            if (slot)
                *slot = value;
        }
    }
    __forceinline void Push(const T& value) {
        ScrapFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        if (index != 0xffffffff) {
            T* slot = &static_cast<T*>(data)[index];
            if (slot)
                *slot = value;
        }
    }
    __forceinline void PushDefault() {
        ScrapFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        T* slot = &static_cast<T*>(data)[AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T))];
        if (slot)
            *slot = 0;
    }
    __forceinline void RemoveFirst() {
        if (size == 1) {
            size = 0;
        } else {
            MoveItems(data, 0, 1, size - 1, sizeof(T));
            --size;
        }
    }
};

template <class T>
struct NiTListItem {
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

template <class T>
struct NiTPointerList {
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    unsigned m_uiCount;
    bool IsEmpty() const { return m_uiCount == 0; }
    NiTListItem<T>* GetHeadPos() const { return m_pkHead; }
    T& GetNext(NiTListItem<T>*& pos) const {
        T& element = pos->m_element;
        pos = pos->m_pkNext;
        return element;
    }
};

class NiCamera;
class NiFrustumPlanes;
class BSOcclusionShape;
class BSOcclusionPlane;
class BSMultiBoundRoom;
class BSPortal;
class BSCompoundFrustum;
class BSPortalGraphEntry;

extern void BSCompoundFrustum_SetCamera(BSCompoundFrustum* self, const NiCamera* apCamera);
extern void BSCompoundFrustum_AddOcclusionShapeIfBaseVisible(BSCompoundFrustum* self, BSOcclusionShape* apShape, const NiFrustumPlanes& aViewPlanes, bool& abAddIntersection);
extern void BSCompoundFrustum_EndGroup(BSCompoundFrustum* self);
extern BSCompoundFrustum* BSCompoundFrustum_Allocate();
extern void BSPortalGraphEntry_AddVisibilityToMap(BSPortalGraphEntry* self, void* apSpace, BSCompoundFrustum* apCompoundFrustum);
extern void BSPortalGraphEntry_AddRoomToAccumList(BSPortalGraphEntry* self, BSMultiBoundRoom* apRoom);
extern BSCompoundFrustum* BSPortalGraphEntry_GetVisibilityFromMap(const BSPortalGraphEntry* self, const void* apSpace);
extern void BSCompoundFrustum_PrethreadOpList(BSCompoundFrustum* self);
extern bool BSCompoundFrustum_ProcessPlane(BSCompoundFrustum* self, BSOcclusionPlane* apPlane);
extern void BSCompoundFrustum_MakeIntoUnion(BSCompoundFrustum* self);
extern void BSCompoundFrustum_StartGroupIntersection(BSCompoundFrustum* self);
extern void BSCompoundFrustum_AddCompoundFrustum(BSCompoundFrustum* self, BSCompoundFrustum* apFrustum);
extern void BSCompoundFrustum_AddPortal(BSCompoundFrustum* self, BSPortal* apPortal, bool);
extern void BSCompoundFrustum_AddOcclusionShapeIfVisible(BSCompoundFrustum* self, BSOcclusionShape* apShape, BSCompoundFrustum* apCompoundFrustum);
extern void BSCompoundFrustum_Reset(BSCompoundFrustum* self);
extern void BSCompoundFrustum_BuildForPortal(BSCompoundFrustum* self, BSCompoundFrustum* apExistingFrustum, BSPortal* apPortal);

class BSCompoundFrustum {
public:
    char pad00[0xc4];
    int iFreeOp;
    int padC8;
    bool bPrethreaded;
};

extern BSCompoundFrustum DAT_146722320;

class BSPortalGraphEntry {
public:
    char pad00[0x68];
    BSCompoundFrustum QBCompoundFrustum;
    bool bExteriorVisible;
};

class BSPortalGraph {
public:
    char pad00[0x10];
    NiTPointerList<BSOcclusionShape*> QOccluderList;
    NiTPointerList<BSPortal*> QPortalList;
};

class BSPortal {
public:
    char pad00[0x108];
    bool bVertexInside[4];
    char pad10c[0x130 - 0x10c];
    BSMultiBoundRoom* pRooms[2];
    void* pKey;
    __forceinline bool AllOutside() const {
        return ((((((bVertexInside[3] == 0) << 1) | (bVertexInside[2] == 0)) << 1 | (bVertexInside[1] == 0)) << 1) |
                (bVertexInside[0] == 0)) == 0xf;
    }
};

class BSMultiBoundRoom {
public:
    char pad00[0x150];
    NiTPointerList<BSPortal*> PortalList;
    NiTPointerList<BSOcclusionShape*> OccluderList;
};

class BSCullingProcess {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual bool TestBaseVisibility(BSPortal* apPortal);
    void* pad08;
    void* pad10;
    NiCamera* m_pkCamera;
    char pad20[0x150 - 0x20];
    BSPortalGraphEntry* pPortalGraphEntry;
};

class ShadowSceneNode {
public:
    char pad00[0x238];
    BSPortalGraph* pBSPortalGraph;
    void UpdateRoomAndPortalVisibility(BSMultiBoundRoom* apRoom, BSCullingProcess* apCullProc, const NiFrustumPlanes& apPlanes, bool abFirstRoom, bool abSimple);
};

// src: PC_PDB_2019 0x142811e30
void ShadowSceneNode::UpdateRoomAndPortalVisibility(BSMultiBoundRoom* apRoom, BSCullingProcess* apCullProc, const NiFrustumPlanes& apPlanes, bool abFirstRoom, bool abSimple)
{
    MemoryContext context(30);
    BSScrapArray<BSPortal*> lportalStack;
    BSScrapArray<BSMultiBoundRoom*> lroomQueue;
    NiCamera* pCamera = apCullProc->m_pkCamera;
    BSPortalGraphEntry* pEntry = apCullProc->pPortalGraphEntry;
    if (abFirstRoom)
        pEntry->bExteriorVisible = false;
    BSCompoundFrustum* pExterior = &pEntry->QBCompoundFrustum;
    BSCompoundFrustum_SetCamera(pExterior, pCamera);
    bool& bfirstocc = abFirstRoom;
    if (!apRoom) {
        if (!abSimple) {
            BSPortalGraph* pGraph = pBSPortalGraph;
            if (!pGraph->QOccluderList.IsEmpty()) {
                bfirstocc = true;
                NiTListItem<BSOcclusionShape*>* pos = pGraph->QOccluderList.GetHeadPos();
                while (pos) {
                    BSOcclusionShape* pShape = pGraph->QOccluderList.GetNext(pos);
                    if (pShape)
                        BSCompoundFrustum_AddOcclusionShapeIfBaseVisible(pExterior, pShape, apPlanes, bfirstocc);
                }
                if (!bfirstocc)
                    BSCompoundFrustum_EndGroup(pExterior);
            }
        }
        lroomQueue.PushDefault();
    } else {
        BSCompoundFrustum* pFrustum = BSCompoundFrustum_Allocate();
        BSCompoundFrustum_SetCamera(pFrustum, pCamera);
        bfirstocc = true;
        if (!abSimple && !apRoom->OccluderList.IsEmpty()) {
            NiTListItem<BSOcclusionShape*>* pos = apRoom->OccluderList.GetHeadPos();
            while (pos) {
                BSOcclusionShape* pShape = apRoom->OccluderList.GetNext(pos);
                if (pShape)
                    BSCompoundFrustum_AddOcclusionShapeIfBaseVisible(pFrustum, pShape, apPlanes, bfirstocc);
            }
            if (!bfirstocc)
                BSCompoundFrustum_EndGroup(pFrustum);
        }
        BSPortalGraphEntry_AddVisibilityToMap(pEntry, apRoom, pFrustum);
        lroomQueue.Push(apRoom);
    }
    while (lroomQueue.size) {
        BSMultiBoundRoom* pRoom = lroomQueue[0];
        lroomQueue.RemoveFirst();
        NiTPointerList<BSPortal*>* pPortals;
        BSCompoundFrustum* pRoomFrustum;
        if (pRoom) {
            BSPortalGraphEntry_AddRoomToAccumList(pEntry, pRoom);
            pPortals = &pRoom->PortalList;
            pRoomFrustum = BSPortalGraphEntry_GetVisibilityFromMap(pEntry, pRoom);
        } else {
            pEntry->bExteriorVisible = true;
            pRoomFrustum = pExterior;
            pPortals = &pBSPortalGraph->QPortalList;
        }
        BSCompoundFrustum_PrethreadOpList(pRoomFrustum);
        NiTListItem<BSPortal*>* portalPos = pPortals->GetHeadPos();
        while (portalPos) {
            BSPortal* pPortal = pPortals->GetNext(portalPos);
            if (!pPortal)
                continue;
            if (BSPortalGraphEntry_GetVisibilityFromMap(pEntry, pPortal->pKey))
                continue;
            if (!pRoomFrustum->bPrethreaded && !apCullProc->TestBaseVisibility(pPortal))
                continue;
            if (!abSimple && !BSCompoundFrustum_ProcessPlane(pRoomFrustum, (BSOcclusionPlane*)pPortal))
                continue;
            BSMultiBoundRoom* pOther = pPortal->pRooms[0];
            if (pOther == pRoom) {
                pOther = pPortal->pRooms[1];
                if (pOther == pRoom)
                    continue;
            }
            if (pOther != apRoom) {
                lroomQueue.Add(pOther);
                if (abSimple) {
                    if (pOther && !BSPortalGraphEntry_GetVisibilityFromMap(pEntry, pOther))
                        BSPortalGraphEntry_AddVisibilityToMap(pEntry, pOther, BSCompoundFrustum_Allocate());
                } else if (pOther) {
                    BSCompoundFrustum* pFrustum = BSPortalGraphEntry_GetVisibilityFromMap(pEntry, pOther);
                    if (pFrustum && pFrustum->iFreeOp) {
                        BSCompoundFrustum_MakeIntoUnion(pFrustum);
                        if (pRoomFrustum->iFreeOp || !pOther->OccluderList.IsEmpty()) {
                            BSCompoundFrustum_StartGroupIntersection(pFrustum);
                            if (pRoomFrustum->iFreeOp)
                                BSCompoundFrustum_AddCompoundFrustum(pFrustum, pRoomFrustum);
                        }
                        BSCompoundFrustum_AddPortal(pFrustum, pPortal, false);
                        NiTListItem<BSOcclusionShape*>* pos = pOther->OccluderList.GetHeadPos();
                        while (pos)
                            BSCompoundFrustum_AddOcclusionShapeIfVisible(pFrustum, pOther->OccluderList.GetNext(pos), pRoomFrustum);
                        BSCompoundFrustum_EndGroup(pFrustum);
                        if (pRoomFrustum->iFreeOp || !pOther->OccluderList.IsEmpty())
                            BSCompoundFrustum_EndGroup(pFrustum);
                    } else {
                        if (!pFrustum)
                            pFrustum = BSCompoundFrustum_Allocate();
                        BSCompoundFrustum_SetCamera(pFrustum, pCamera);
                        BSCompoundFrustum* pSavedFrustum = pRoomFrustum;
                        if (pRoomFrustum->iFreeOp > 25)
                            pRoomFrustum = 0;
                        if ((pRoomFrustum && pRoomFrustum->iFreeOp) || !pOther->OccluderList.IsEmpty()) {
                            BSCompoundFrustum_StartGroupIntersection(pFrustum);
                            if (pRoomFrustum && pRoomFrustum->iFreeOp) {
                                BSCompoundFrustum_Reset(&DAT_146722320);
                                BSCompoundFrustum_BuildForPortal(&DAT_146722320, pRoomFrustum, pPortal);
                                BSCompoundFrustum_AddCompoundFrustum(pFrustum, &DAT_146722320);
                            }
                        }
                        BSCompoundFrustum_AddPortal(pFrustum, pPortal, false);
                        NiTListItem<BSOcclusionShape*>* pos = pOther->OccluderList.GetHeadPos();
                        while (pos)
                            BSCompoundFrustum_AddOcclusionShapeIfVisible(pFrustum, pOther->OccluderList.GetNext(pos), pRoomFrustum);
                        if ((pRoomFrustum && pRoomFrustum->iFreeOp) || !pOther->OccluderList.IsEmpty()) {
                            if (pFrustum->iFreeOp == 1)
                                BSCompoundFrustum_SetCamera(pFrustum, pCamera);
                            else
                                BSCompoundFrustum_EndGroup(pFrustum);
                        }
                        if (!pRoomFrustum || pRoomFrustum->bPrethreaded || (!pRoomFrustum->iFreeOp && pPortal->AllOutside()))
                            pFrustum->bPrethreaded = true;
                        pRoomFrustum = pSavedFrustum;
                        if (!BSPortalGraphEntry_GetVisibilityFromMap(pEntry, pOther))
                            BSPortalGraphEntry_AddVisibilityToMap(pEntry, pOther, pFrustum);
                    }
                } else {
                    BSPortalGraph* pGraph = pBSPortalGraph;
                    if (!pExterior->iFreeOp) {
                        if (pRoomFrustum->iFreeOp || !pGraph->QOccluderList.IsEmpty()) {
                            BSCompoundFrustum_StartGroupIntersection(pExterior);
                            if (pRoomFrustum->iFreeOp) {
                                BSCompoundFrustum_Reset(&DAT_146722320);
                                BSCompoundFrustum_BuildForPortal(&DAT_146722320, pRoomFrustum, pPortal);
                                BSCompoundFrustum_AddCompoundFrustum(pExterior, &DAT_146722320);
                            }
                        }
                        BSCompoundFrustum_AddPortal(pExterior, pPortal, false);
                        NiTListItem<BSOcclusionShape*>* pos = pGraph->QOccluderList.GetHeadPos();
                        while (pos)
                            BSCompoundFrustum_AddOcclusionShapeIfVisible(pExterior, pGraph->QOccluderList.GetNext(pos), pRoomFrustum);
                        if (pRoomFrustum->iFreeOp || !pGraph->QOccluderList.IsEmpty())
                            BSCompoundFrustum_EndGroup(pExterior);
                        if (!pRoomFrustum->iFreeOp && pPortal->AllOutside())
                            pExterior->bPrethreaded = true;
                    } else {
                        BSCompoundFrustum_MakeIntoUnion(pExterior);
                        if (pRoomFrustum->iFreeOp || !pGraph->QOccluderList.IsEmpty()) {
                            BSCompoundFrustum_StartGroupIntersection(pExterior);
                            if (pRoomFrustum->iFreeOp)
                                BSCompoundFrustum_AddCompoundFrustum(pExterior, pRoomFrustum);
                        }
                        BSCompoundFrustum_AddPortal(pExterior, pPortal, false);
                        NiTListItem<BSOcclusionShape*>* pos = pGraph->QOccluderList.GetHeadPos();
                        while (pos)
                            BSCompoundFrustum_AddOcclusionShapeIfVisible(pExterior, pGraph->QOccluderList.GetNext(pos), pRoomFrustum);
                        BSCompoundFrustum_EndGroup(pExterior);
                        if (pRoomFrustum->iFreeOp || !pGraph->QOccluderList.IsEmpty())
                            BSCompoundFrustum_EndGroup(pExterior);
                    }
                }
            }
            BSPortalGraphEntry_AddVisibilityToMap(pEntry, pPortal->pKey, BSCompoundFrustum_Allocate());
        }
    }
}
}   // namespace f4m_142811e30

// @f4 0x1428128d0
// ShadowSceneNode::UpdateOcclusionPlaneVisibility   shadowscenenode.cpp:3369
namespace f4m_1428128e0 {
// src: PC_PDB_2019 0x1428128e0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and enumerator names, slots, layouts)

class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiCloningProcess;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiVisibleArray;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;

// src: PDB 1.10.155 (virtual slots 0 to 39, the reference count)
class NiTransform
{
public:
    uint8_t unknown000[0x30];
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiFrustum
{
public:
    uint8_t unknown000[0x1C];
};

// src: PDB 1.10.155 (members, the default constructor, out of line in the game)
class NiPlane
{
public:
    NiPlane();

    NiPoint3 m_kNormal;
    float m_fConstant;
};

// src: PDB 1.10.155 (members, the default constructor); the constructor marks all six planes active and all six base
// plane states set (0x3F), as the game's own copy of it (0x1401d11f0) stores them
class NiFrustumPlanes
{
public:
    NiFrustumPlanes()
    {
        m_uiActivePlanes = 0x3F;
        m_uiBasePlaneStates = 0x3F;
    }

private:
    NiPlane m_akCullingPlanes[6];
    unsigned int m_uiActivePlanes;
    unsigned int m_uiBasePlaneStates;
    uint8_t unknown068[0x8];
};

// src: PDB 1.10.155 (members, GetWorldTranslate)
class NiAVObject : public NiObject
{
public:
    const NiPoint3& GetWorldTranslate() const { return m_kWorld.m_Translate; }

private:
    uint8_t unknown010[0x60];
    NiTransform m_kWorld;
    uint8_t unknown0b0[0x70];
};

// src: PDB 1.10.155 (base, member, GetViewFrustum)
class NiCamera : public NiAVObject
{
public:
    const NiFrustum& GetViewFrustum() const { return m_kViewFrustum; }

private:
    uint8_t unknown120[0x40];
    NiFrustum m_kViewFrustum;
    uint8_t unknown17c[0x24];
};

// src: PDB 1.10.155 (members, constructor, virtual destructor, SetCamera and its parameter, GetCamera, SetFrustum)
class NiCullingProcess
{
public:
    NiCullingProcess(NiVisibleArray*);
    virtual ~NiCullingProcess();

    const NiCamera* GetCamera() const { return m_pkCamera; }
    void SetCamera(const NiCamera* apCamera) { m_pkCamera = apCamera; }
    void SetFrustum(const NiFrustum&);

private:
    uint8_t unknown008[0x10];
    const NiCamera* m_pkCamera;
    uint8_t unknown020[0x100];
};

// src: PDB 1.10.155 (list item members; the list base's head, GetHeadPos; the pointer list's GetNext)
template <class T>
class NiTListItem
{
public:
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

template <class T>
class NiTPointerList
{
public:
    void* GetHeadPos() const { return m_pkHead; }

    // the element at the position, which then moves on to the next item
    const T& GetNext(void*& position) const
    {
        const T& current = static_cast<NiTListItem<T>*>(position)->m_element;
        position = static_cast<NiTListItem<T>*>(position)->m_pkNext;
        return current;
    }

private:
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    uint8_t unknown010[0x8];
};

// src: PDB 1.10.155 (enumerators)
class BSMultiBoundShape
{
public:
    enum BSMBCullResult
    {
        BS_CULL_UNTESTED = 0,
        BS_CULL_VISIBLE = 1,
        BS_CULL_CULLED = 2,
        BS_CULL_OCCLUDED = 3
    };
};

// src: PDB 1.10.155 (slot 40 GetIsPlane, member, SetCullResult and its parameter)
class BSOcclusionShape : public NiObject
{
public:
    virtual bool GetIsPlane() = 0;  // slot 40

    void SetCullResult(BSMultiBoundShape::BSMBCullResult kcullres) { kCullResult = kcullres; }

private:
    uint8_t unknown010[0x40];
    BSMultiBoundShape::BSMBCullResult kCullResult;
};

// src: PDB 1.10.155 (WithinAdjustedFrustum, ViewerOnCorrectSide)
class BSOcclusionPlane : public BSOcclusionShape
{
public:
    bool WithinAdjustedFrustum(const NiPoint3&);
    bool ViewerOnCorrectSide(const NiPoint3&);
};

// src: PDB 1.10.155 (member)
class BSPortalGraph
{
public:
    uint8_t unknown000[0x10];
    NiTPointerList<BSOcclusionShape*> lOccluderList;
};

// src: PDB 1.10.155 (member, UpdateOcclusionPlaneVisibility)
class ShadowSceneNode
{
public:
    void UpdateOcclusionPlaneVisibility(NiCamera* apCamera);

private:
    uint8_t unknown000[0x238];
    BSPortalGraph* pBSPortalGraph;
};

// Marks each occlusion plane of the portal graph visible when the culling camera is within its adjusted frustum and
// the viewer is on its correct side, otherwise culled.
void ShadowSceneNode::UpdateOcclusionPlaneVisibility(NiCamera* apCamera)
{
    if (!pBSPortalGraph)
        return;

    NiCullingProcess kcullproc(0);
    kcullproc.SetCamera(apCamera);
    kcullproc.SetFrustum(apCamera->GetViewFrustum());

    NiTPointerList<BSOcclusionShape*>& occluders = pBSPortalGraph->lOccluderList;
    void* position = occluders.GetHeadPos();
    NiFrustumPlanes kPlanes;  // declared but never used, as the PDB and the game's code show
    while (position)
    {
        BSOcclusionShape* shape = occluders.GetNext(position);
        if (shape && shape->GetIsPlane())
        {
            BSOcclusionPlane* plane = static_cast<BSOcclusionPlane*>(shape);
            bool within = plane->WithinAdjustedFrustum(kcullproc.GetCamera()->GetWorldTranslate());
            bool correctSide = plane->ViewerOnCorrectSide(apCamera->GetWorldTranslate());
            plane->SetCullResult((within & correctSide) ? BSMultiBoundShape::BS_CULL_VISIBLE
                                                        : BSMultiBoundShape::BS_CULL_CULLED);
        }
    }
}
}   // namespace f4m_1428128e0

// @f4 0x142812b40
// ShadowSceneNode::SetFogProperty   shadowscenenode.cpp:4244
namespace f4m_142812b50 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext {
  explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
  ~ScopedMemoryContext() throw() { etMemContextS = saved; }

  uint32_t saved;
};

extern const float DAT_142c4b1a0;

template <class T>
class NiPointer {
public:
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }

  T *m_pObject;
};

struct FogColor {
  float r, g, b;
};

class BSFogProperty : public NiRefObject {
public:
  BSFogProperty() throw();
  static void *operator new(size_t aSize) throw() { return MemoryManager::Instance().Allocate(aSize, 0, false); }

  unsigned char pad10[0x20];
  FogColor kNearColor;     // 0x30
  FogColor kFarColor;      // 0x3c
  float fNearDistance;     // 0x48
  float fNearFarDistance;  // 0x4c
  float fFarNearDistance;  // 0x50
  float fFarDistance;      // 0x54
  unsigned char pad58[0x18];
  FogColor kAmbient;       // 0x70
  float fNearScale;        // 0x7c
  float fFarScale;         // 0x80
  unsigned char pad84[4];

  void SetDistances(float afNear, float afNearFar, float afNearScale, float afFarScale, float afFarNear,
                    float afFar) throw() {
    fNearDistance = afNear;
    fNearFarDistance = afNearFar;
    fNearScale = afNearScale;
    fFarScale = afFarScale;
    fFarNearDistance = afFarNear;
    fFarDistance = afFar;
  }
};

class ShadowSceneNode {
public:
  void SetFogProperty(BSFogProperty *apFog);

  unsigned char pad00[0x230];
  NiPointer<BSFogProperty> spFog;   // 0x230
};

// src: PC_PDB_2019 0x142812b50
void ShadowSceneNode::SetFogProperty(BSFogProperty *apFog) {
  ScopedMemoryContext scope(0x18);
  if (!apFog) {
    spFog = new BSFogProperty;
    float fColor = DAT_142c4b1a0;
    FogColor kColor = { fColor, fColor, fColor };
    spFog->SetDistances(500000.0f, 500000.0f, 1.0f, 1.0f, 500000.0f, 500000.0f);
    spFog->kNearColor = kColor;
    spFog->kFarColor = kColor;
    spFog->kAmbient = kColor;
  } else {
    spFog = apFog;
  }
}
}   // namespace f4m_142812b50

// @f4 0x1428143a0
// BSTArray<BSMultiBoundNode *,BSTArrayHeapAllocator>::Add<NiPointer<BSMultiBoundRoom> >   bstarray.inl:629
namespace f4m_1428143b0 {
// The scene-graph nodes are only used through pointers here; the reference counting is NiRefObject's inline
// IncRefCount / DecRefCount (the shared header does not declare them yet, so the node class carries them).
class BSMultiBoundNode : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        unsigned int uiCount = _InterlockedDecrement((long*)&m_uiRefCount);
        if (uiCount == 0)
            DeleteThis();
    }
};

class BSMultiBoundRoom : public BSMultiBoundNode
{
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& ptr)
    {
        T* pObject = ptr.m_pObject;
        m_pObject = pObject;
        if (pObject)
            pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* QData() { return static_cast<T*>(this->data); }

    template <class P0>
    unsigned int Add(P0 aP0);
};

// src: PC_PDB_2019 0x1428143b0
template <>
template <>
unsigned int BSTArray<BSMultiBoundNode*, BSTArrayHeapAllocator>::Add<NiPointer<BSMultiBoundRoom> >(NiPointer<BSMultiBoundRoom> aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int uiIndex = AddUninitialized(functor, capacity, sizeof(BSMultiBoundNode*));
    if (uiIndex != (unsigned int)-1)
    {
        NiPointer<BSMultiBoundRoom> spRoom(aP0);
        new (QData() + uiIndex) BSMultiBoundNode*(spRoom);
    }
    return uiIndex;
}
}   // namespace f4m_1428143b0

// @f4 0x142814450
// BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>::Add<NiPointer<BSMultiBoundRoom> >   bstarray.inl:629
namespace f4m_142814460 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject
{
};

class BSMultiBoundRoom : public NiAVObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* object) : m_pObject(object)
    {
        if (object)
            _InterlockedIncrement(&object->m_uiRefCount);
    }
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object)
        {
            long count = _InterlockedDecrement(&object->m_uiRefCount);
            if (count == 0)
                object->DeleteThis();
        }
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class Arg>
    unsigned int Add(Arg aP0);

};

// src: PC_PDB_2019 0x142814460
template <>
template <>
unsigned int BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::Add<NiPointer<BSMultiBoundRoom> >(NiPointer<BSMultiBoundRoom> aP0)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int index = AddUninitialized(functor, currentCapacity, sizeof(NiPointer<NiAVObject>));
    if (index != 0xFFFFFFFF)
    {
        NiPointer<NiAVObject> item(aP0);
        new (static_cast<NiPointer<NiAVObject>*>(data) + index) NiPointer<NiAVObject>(item);
    }
    return index;
}
}   // namespace f4m_142814460

// @f4 0x1428145b0
// BSTArray<NiPointer<BSLight>,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_024759aa3974c863099415bbd0383369> >   bstarray.h:614
namespace f4m_1428145c0 {
class BSLight;

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes items by moving as many of the last ones into their place.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        const uint32_t uiAvailable = size - auiIndex - auiCount;
        if (uiAvailable < uiMoveCount)
            uiMoveCount = uiAvailable;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(this->data)[auiIndex + i].~T();
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*it, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    it = RemoveFast(it);
                else
                    it = RemoveAt(it);
            }
            else
            {
                ++it;
            }
        }
    }

};

// src: PC_PDB_2019 (NiPointer<T>)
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

// src: PC_PDB_2019 (BSLight, a NiRefObject); only the reference count is used here
class BSLight : public NiRefObject
{
};

// The functor the light list update hands to ConditionalRemove.  src: PC_PDB_2019 (<lambda_024759aa3974c863099415bbd0383369>)
struct lambda_024759aa3974c863099415bbd0383369
{
    BSContainer::ForEachResult operator()(const NiPointer<BSLight>& arspLight, bool& abShouldDelete) const
    {
        return lambda_024759aa_op_call(arspLight, abShouldDelete);
    }

    // The lambda's body, kept out of line; the shared map names only its identical-code twin
    // UpdateLightListVisitor::operator() at this address, so it is declared under its address.
    BSContainer::ForEachResult lambda_024759aa_op_call(const NiPointer<BSLight>& arspLight, bool& abShouldDelete) const;
};

// src: PC_PDB_2019 0x1428145c0
template void BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>::ConditionalRemove<const lambda_024759aa3974c863099415bbd0383369>(
    const lambda_024759aa3974c863099415bbd0383369& aFunctor, bool abRemoveFast);
}   // namespace f4m_1428145c0

// @f4 0x142814780
// BSTArray<NiPointer<BSLight>,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_21473b4cc14076b4d48a864bb88c417f> >   bstarray.h:614
namespace f4m_142814790 {
class BSLight;

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes items by moving as many of the last ones into their place.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        const uint32_t uiAvailable = size - auiIndex - auiCount;
        if (uiAvailable < uiMoveCount)
            uiMoveCount = uiAvailable;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(this->data)[auiIndex + i].~T();
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*it, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    it = RemoveFast(it);
                else
                    it = RemoveAt(it);
            }
            else
            {
                ++it;
            }
        }
    }

};

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSLight; only the field compared here)
class BSLight : public NiRefObject
{
public:
    char cPad10[0xb8 - 0x10];
    void* pLight;   // +0xb8 src: reasoned name (the light object the entry wraps)
};

// The functor that drops the entries for a given light (<lambda_21473b4cc14076b4d48a864bb88c417f>): captures the light
// and a removed flag by reference.
struct lambda_21473b4cc14076b4d48a864bb88c417f
{
    BSLight*& rpLight;
    bool& rbRemoved;

    BSContainer::ForEachResult operator()(const NiPointer<BSLight>& arspLight, bool& abShouldDelete) const
    {
        if (arspLight && (arspLight->pLight == rpLight->pLight || arspLight == rpLight)) {
            rbRemoved = true;
            abShouldDelete = true;
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x142814790
template void BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>::ConditionalRemove<const lambda_21473b4cc14076b4d48a864bb88c417f>(
    const lambda_21473b4cc14076b4d48a864bb88c417f& aFunctor, bool abRemoveFast);
}   // namespace f4m_142814790

// @f4 0x142b4b5b0
// `dynamic initializer for 'bEnableWetnessMaterials''   shadowscenenode.cpp:85
namespace f4m_142b4b5c0 {
// src: PC_PDB_2019 0x142b4b5c0: bEnableWetnessMaterials. One definition, two functions: its dynamic initializer 0x142b4b5c0 and its atexit
// destructor 0x142c08fb0.
SettingT<INIPrefSettingCollection> bEnableWetnessMaterials("bEnableWetnessMaterials:Display", true);
}   // namespace f4m_142b4b5c0

// @f4 0x142c08fa0
// `dynamic atexit destructor for 'bEnableWetnessMaterials''
namespace f4m_142c08fb0 {
// src: PC_PDB_2019 0x142b4b5c0: bEnableWetnessMaterials. One definition, two functions: its dynamic initializer 0x142b4b5c0 and its atexit
// destructor 0x142c08fb0.
SettingT<INIPrefSettingCollection> bEnableWetnessMaterials("bEnableWetnessMaterials:Display", true);
}   // namespace f4m_142c08fb0
