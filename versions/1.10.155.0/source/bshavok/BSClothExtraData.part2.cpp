#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "NiExtraData.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "havok_base.h"
#include <new>

// @f4 0x141da6050
// BSClothExtraData::SaveBinary   bsclothextradata.cpp:82
namespace f4m_141da6060 {
class hkRootLevelContainer {
public:
  struct NamedVariant {
    hkStringPtr m_name;
    hkStringPtr m_className;
    hkRefVariant m_variant;
  };
  __forceinline ~hkRootLevelContainer() {}
  hkArray<NamedVariant> m_namedVariants;
};

class NiStream;
namespace bhkStream {
unsigned int SaveBinary(NiStream &arStream, const hkRootLevelContainer &arRootContainer) throw();
}

class hclClothData;
class hkaSkeleton;
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct ClothDataFunctor;
struct SkeletonFunctor;
extern BSContainer::ForEachResult lambda_044ceb00_op_call(ClothDataFunctor *self, hclClothData *apData) throw();
extern BSContainer::ForEachResult lambda_aad48b3b_op_call(SkeletonFunctor *self, hkaSkeleton *apSkeleton) throw();
struct ClothDataFunctor {
  hkRootLevelContainer *pContainer;
  BSContainer::ForEachResult operator()(hclClothData *apData) throw() { return lambda_044ceb00_op_call(this, apData); }
};
struct SkeletonFunctor {
  hkRootLevelContainer *pContainer;
  BSContainer::ForEachResult operator()(hkaSkeleton *apSkeleton) throw() { return lambda_aad48b3b_op_call(this, apSkeleton); }
};

class BSTArrayIteratorBase {
public:
  ~BSTArrayIteratorBase() throw() {}
};
template <class T> struct ClothArray : BSTArrayHeapAllocator, BSTArrayBase {
  struct iterator : BSTArrayIteratorBase {
    T *ptr;
    iterator(T *p) throw() : ptr(p) {}
    T &operator*() const throw() { return *ptr; }
    void operator++() throw() { ++ptr; }
    bool operator!=(const iterator &o) const throw() { return ptr != o.ptr; }
  };
  iterator begin() throw() { T *p = 0; if (size) p = static_cast<T *>(data); return iterator(p); }
  iterator end() throw() { return iterator(!size ? 0 : static_cast<T *>(data) + size); }
  template <class F> BSContainer::ForEachResult ForEach(F &f) throw() {
    for (T &item : *this)
      if (f(item) != BSContainer::kContinue)
        return BSContainer::kStop;
    return BSContainer::kContinue;
  }
};

template <class K> struct SetEntry {
  K key;
  SetEntry *next;
};
template <class K> struct ClothSet {
  void *hashPolicy;
  unsigned traits, capacity, freeCount, lastFree;
  SetEntry<K> *sentinel;
  void *allocator;
  SetEntry<K> *entries;
  struct iterator;
  iterator begin() const throw() {
    iterator it;
    if (entries) {
      it.last = entries + capacity;
      it.cur = entries;
      it.Skip();
    }
    return it;
  }
  iterator end() const throw() {
    iterator it;
    it.cur = it.last = entries ? entries + capacity : 0;
    return it;
  }
  template <class F> __forceinline BSContainer::ForEachResult ForEach(F &f) throw() {
    iterator it = begin();
    iterator last = end();
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (it != last && result == BSContainer::kContinue) {
      result = f(it.cur->key);
      ++it;
    }
    return result;
  }
  struct iterator {
    SetEntry<K> *cur, *last;
    iterator() throw() : cur(0), last(0) {}
    bool AtEmpty() const throw() { return cur < last && !cur->next; }
    void Skip() throw() {
      while (AtEmpty())
        ++cur;
    }
    bool operator!=(const iterator &o) const throw() { return cur != o.cur; }
    void operator++() throw() {
      do
        ++cur;
      while (cur < last && !cur->next);
    }
  };
};

class BSClothExtraData : public NiExtraData {
public:
  ClothArray<hkRefPtr<hclClothData> > ClothDataA;   // 18
  ClothSet<hkRefPtr<hkaSkeleton> > SkeletonSet;     // 30
  virtual void SaveBinary(NiStream &arStream);
};

// src: PC_PDB_2019 0x141da6060
void BSClothExtraData::SaveBinary(NiStream &arStream) {
  hkRootLevelContainer rootContainer;
  ClothDataFunctor clothFunctor = {&rootContainer};
  ClothDataA.ForEach(clothFunctor);
  SkeletonFunctor skeletonFunctor = {&rootContainer};
  SkeletonSet.ForEach(skeletonFunctor);
  bhkStream::SaveBinary(arStream, rootContainer);
}
}   // namespace f4m_141da6060

// @f4 0x141da62c0
// BSClothExtraData::CreateClone   bsclothextradata.cpp:154
namespace f4m_141da62d0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kCloth = 0x32
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiCloningProcess;

class BSClothExtraData : public NiObject
{
public:
    __declspec(nothrow) BSClothExtraData();
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    void CopyMembers(BSClothExtraData* clone, NiCloningProcess& arCloning);

private:
    char clothData[0x70];
};

// src: PC_PDB_2019 0x141da62d0
NiObject* BSClothExtraData::CreateClone(NiCloningProcess& arCloning)
{
    AutoMemContext context(kCloth);
    BSClothExtraData* clone = new BSClothExtraData;
    CopyMembers(clone, arCloning);
    return clone;
}
}   // namespace f4m_141da62d0

// @f4 0x141da6710
// BSClothExtraData::~BSClothExtraData   bsclothextradata.cpp:54
namespace f4m_141da6720 {
struct Ref { virtual void Delete(unsigned);virtual void slot1();virtual void slot2();virtual void Release();
 union {long refs;struct {unsigned short count,flags;};};unsigned unk0c;
 void Add(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old+1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);}}
 void Drop(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old-1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);if((unsigned short)next==0)Release();}}
};

extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned n):old(etMemContextS){etMemContextS=n;}~Tag(){etMemContextS=old;}};
struct Array{BSTArrayHeapAllocator allocator;BSTArrayBase base;void BSTArray_Clear(bool);void BSTArray_Clear_2(bool);};void BSTArrayBase_dtor(BSTArrayBase*);void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
struct World:Ref{void hclBSWorld_RemoveClothInstances(Array*);};
struct Table{void* unk00;unsigned long long kernel00,kernel08,kernel10,kernel18,kernel20;};void BSTScatterTableBase_KillTable(void*,void(*)(),bool);void BSTScatterTableKernel_NoOpFunctor();extern void* DAT_142e42e48[];
struct Object{void** vtable;unsigned long long unk08,unk10;Array clothData;Table skeletons;Array instances;World* world;void NiExtraData_dtor();void BSClothExtraData_dtor();};
// src: PC_PDB_2019 0x141da6720
void Object::BSClothExtraData_dtor(){vtable=DAT_142e42e48;{Tag tag(0x32);if(world&&instances.base.size){world->hclBSWorld_RemoveClothInstances(&instances);if(world)world->Drop();world=0;}}if(world)world->Drop();world=0;instances.BSTArray_Clear(true);BSTArrayBase_dtor(&instances.base);BSTArrayHeapAllocator_dtor(&instances.allocator);BSTScatterTableBase_KillTable(&skeletons.kernel00,BSTScatterTableKernel_NoOpFunctor,true);clothData.BSTArray_Clear_2(true);BSTArrayBase_dtor(&clothData.base);BSTArrayHeapAllocator_dtor(&clothData.allocator);NiExtraData_dtor();}
}   // namespace f4m_141da6720

// @f4 0x141da6880
// BSClothExtraData::CreateInstance   bsclothextradata.cpp:169
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141da6890 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
class NiAVObject;
class NiMatrix3 {
public:
  __m128 rows[3];
};
class NiTransform {
public:
  NiMatrix3 rotate;
  __m128 translateAndScale;
};
class NiQuaternion {
public:
  float w, x, y, z;
};
extern void NiQuaternion_FromRotation(NiQuaternion *, const NiMatrix3 &);
extern void hkRotationf_set(hkRotationf *, const hkQuaternionf &);
extern __m128 DirectX_g_XMMask3;
extern __declspec(thread) unsigned etMemContextS;
struct HeapScope {
  unsigned previous;
  HeapScope() : previous(etMemContextS) { etMemContextS = 50; }
  ~HeapScope() { etMemContextS = previous; }
};
class hclClothInstance : public hkReferencedObject {};
struct SimCloth {
  char simData[224];
  int runtime;
};
struct Options {
  unsigned m_initialState;
  bool m_setPose;
  unsigned m_poseIndex;
  hkTransformf m_transform;
};
class hclClothData {
public:
  char objectData[24];
  SimCloth **simCloths;
  int count;
};
struct InstantiationInput {
  void *methods;
  NiAVObject *pRoot3d;
  const void *skeletonSet;
  NiTransform InitialTransform;
};
struct InstantiationOutput {
  void *buffer;
};
struct InstantiationUtil {
  char setup[32];
  NiAVObject *pCloth3d;
  char MeshA[64];
};
extern void hclClothData_InstanceOptions_ctor(Options *);
extern hclClothInstance *hclClothData_createInstance(const hclClothData *, Options *);
extern void BSClothUtils_BSInstantiationInput_ctor(InstantiationInput *, NiAVObject *, void *,
                          hclClothInstance *, const NiTransform &);
extern void BSClothUtils_BSInstantiationUtil_ctor(InstantiationUtil *, NiAVObject *,
                          InstantiationInput *, InstantiationOutput *);
extern void BSClothUtils_BSInstantiationUtil_instantiate(InstantiationUtil *);
extern void BSTObjectArena_dtor(void *);
class hclBSClothParameterizedWindAction {
public:
  char action[88];
  bool enabled;
};
extern hclBSClothParameterizedWindAction *bhkWorld_GetRandomWindActionFromPool();
extern void hclClothInstance_addAction(hclClothInstance *,
                          hclBSClothParameterizedWindAction *);
extern void *DAT_142c4a948[], *DAT_142c496c8[];
struct IteratorBase {
  ~IteratorBase() {}
};
template <class T> struct ClothIter : IteratorBase {
  T *p;
  ClothIter(T *v) : p(v) {}
  T &operator*() const { return *p; }
  ClothIter &operator++() {
    ++p;
    return *this;
  }
  bool operator!=(const ClothIter &it) const { return p != it.p; }
};
template <class T> struct ClothArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  ClothIter<T> begin() {
    T *p;
    if (!count.size)
      p = 0;
    else
      p = static_cast<T *>(allocator.data);
    return p;
  }
  ClothIter<T> end() {
    T *p;
    if (!count.size)
      p = 0;
    else
      p = static_cast<T *>(allocator.data) + count.size;
    return p;
  }
  void append(T value) {
    struct Functor {
      void *vtable;
      BSTArrayHeapAllocator *allocator;
    } f = {DAT_142c4a948, &allocator};
    unsigned i = count.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        allocator.capacity, sizeof(T));
    f.vtable = DAT_142c496c8;
    if (i != ~0u) {
      T *p = static_cast<T *>(allocator.data) + i;
      if (p) {
        if (value)
          value->addReference();
        new (p) T(value);
      }
    }
  }
};
class BSClothExtraData {
public:
  char extraData[24];
  ClothArray<hclClothData *> ClothDataA;
  char SkeletonSet[48];
  ClothArray<hclClothInstance *> ClothInstanceA;
  void *spClothWorld;
  bool CreateInstance(NiAVObject &, const NiTransform &, NiAVObject *);
};
// src: PC_PDB_2019 0x141da6890
bool BSClothExtraData::CreateInstance(NiAVObject &arCloth3d,
                                      const NiTransform &arRootTransf,
                                      NiAVObject *apRoot3d) {
  HeapScope scope;
  if (!ClothInstanceA.count.size) {
    for (auto cloth : ClothDataA) {
      NiQuaternion rotation;
      NiQuaternion_FromRotation(&rotation, arRootTransf.rotate);
      hkQsTransformf clothTransf;
      clothTransf.m_rotation.m_vec(0) = rotation.x;
      clothTransf.m_rotation.m_vec(1) = rotation.y;
      clothTransf.m_rotation.m_vec(2) = rotation.z;
      clothTransf.m_rotation.m_vec(3) = rotation.w;
      clothTransf.m_rotation.normalize();
      clothTransf.m_translation.m_quad =
          _mm_and_ps(arRootTransf.translateAndScale, DirectX_g_XMMask3);
      clothTransf.m_scale.m_quad = _mm_shuffle_ps(
          arRootTransf.translateAndScale, arRootTransf.translateAndScale, 255);
      Options options;
      hclClothData_InstanceOptions_ctor(&options);
      hkRotationf_set(&options.m_transform.getRotation(), clothTransf.m_rotation);
      options.m_transform.setTranslation(clothTransf.m_translation);
      bool enabled = true;
      for (int i = 0; i < cloth->count && enabled; ++i)
        enabled = cloth->simCloths[i] && cloth->simCloths[i]->runtime;
      options.m_setPose = enabled;
      options.m_poseIndex = 0;
      hclClothInstance *inst = hclClothData_createInstance(cloth, &options);
      InstantiationOutput bufferInstOut;
      InstantiationInput bufferInstInput;
      BSClothUtils_BSInstantiationInput_ctor(&bufferInstInput, apRoot3d, &SkeletonSet, inst,
                    arRootTransf);
      InstantiationUtil clothInstUtil;
      BSClothUtils_BSInstantiationUtil_ctor(&clothInstUtil, &arCloth3d, &bufferInstInput,
                    &bufferInstOut);
      BSClothUtils_BSInstantiationUtil_instantiate(&clothInstUtil);
      ClothInstanceA.append(inst);
      inst->removeReference();
      hclBSClothParameterizedWindAction *wind = bhkWorld_GetRandomWindActionFromPool();
      hclClothInstance_addAction(inst, wind);
      wind->enabled = true;
      BSTObjectArena_dtor(clothInstUtil.MeshA);
    }
  }
  return ClothInstanceA.count.size != 0;
}
}   // namespace f4m_141da6890
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141da7c20
// <lambda_044ceb003f8b6fa0488b947491a928b8>::operator()   bsclothextradata.cpp:85
namespace f4m_141da7c30 {
extern void* hkContainerHeapAllocator_s_alloc;

void* hclClothData_staticClass(void* obj);
void hkArrayUtil_reserveMore(void* alloc, void* arr, int32_t elemSize);
void hkStringPtr_ctor(void* dst, const void* src);
void hkStringPtr_dtor(void* str);

struct RefObj_141da7c30 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void DeleteThis(); // +0x18

    volatile long m_refAndFlags; // +0x08 (low 16 = refcount, high 16 = memSizeAndFlags)

    __forceinline void addReference() {
        if (*((uint16_t*)&m_refAndFlags + 1) != 0) {
            long cur, next;
            do {
                cur = m_refAndFlags;
                next = cur ^ (((cur + 1) ^ cur) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_refAndFlags, next, cur) != cur);
        }
    }

    __forceinline void removeReference() {
        if (*((uint16_t*)&m_refAndFlags + 1) != 0) {
            long cur, next;
            do {
                cur = m_refAndFlags;
                next = cur ^ (((cur - 1) ^ cur) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_refAndFlags, next, cur) != cur);
            if ((uint16_t)next == 0) {
                DeleteThis();
            }
        }
    }
};

struct Str_141da7c30 {
    void* ptr;
    __forceinline Str_141da7c30() {}
    __forceinline Str_141da7c30(const Str_141da7c30& o) { hkStringPtr_ctor(this, &o); }
    __forceinline ~Str_141da7c30() { hkStringPtr_dtor(this); }
};

struct RefPtr_141da7c30 {
    RefObj_141da7c30* ptr;
    __forceinline RefPtr_141da7c30() {}
    __forceinline RefPtr_141da7c30(const RefPtr_141da7c30& o) {
        if (o.ptr) o.ptr->addReference();
        ptr = o.ptr;
    }
    __forceinline ~RefPtr_141da7c30() {
        if (ptr) ptr->removeReference();
        ptr = 0;
    }
};

struct Entry_141da7c30 {
    Str_141da7c30 a;
    Str_141da7c30 b;
    RefPtr_141da7c30 ref;
    __forceinline Entry_141da7c30() {}
    __forceinline Entry_141da7c30(const Entry_141da7c30& o) : a(o.a), b(o.b), ref(o.ref) {}
    __forceinline ~Entry_141da7c30() {}
};

Entry_141da7c30* hkRootLevelContainer_NamedVariant_ctor(Entry_141da7c30* dst, void* p1, void* p2, void* p3);

struct Arr_141da7c30 {
    Entry_141da7c30* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct Ctx_141da7c30 {
    Arr_141da7c30* arr;
};

int32_t lambda_044ceb00_op_call(Ctx_141da7c30* ctx, void* arg)
{
    void* name = hclClothData_staticClass(ctx);
    Entry_141da7c30 tmp;
    Entry_141da7c30* src = hkRootLevelContainer_NamedVariant_ctor(&tmp, 0, arg, name);
    Arr_141da7c30* arr = ctx->arr;
    if (arr->m_size == (arr->m_capacityAndFlags & 0x3FFFFFFF)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, arr, sizeof(Entry_141da7c30));
    }
    Entry_141da7c30* dst = &arr->m_data[arr->m_size];
    if (dst) {
        new (dst) Entry_141da7c30(*src);
    }
    arr->m_size++;
    return 1;
}
}   // namespace f4m_141da7c30

// @f4 0x141da7d70
// <lambda_aad48b3b19e30714e2c1176f75d07630>::operator()   bsclothextradata.cpp:91
namespace f4m_141da7d80 {
extern void* hkContainerHeapAllocator_s_alloc;

void* hkaSkeleton_staticClass(void* obj);
void hkArrayUtil_reserveMore(void* alloc, void* arr, int32_t elemSize);
void hkStringPtr_ctor(void* dst, const void* src);
void hkStringPtr_dtor(void* str);

struct RefObj_141da7c30 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void DeleteThis(); // +0x18

    volatile long m_refAndFlags; // +0x08 (low 16 = refcount, high 16 = memSizeAndFlags)

    __forceinline void addReference() {
        if (*((uint16_t*)&m_refAndFlags + 1) != 0) {
            long cur, next;
            do {
                cur = m_refAndFlags;
                next = cur ^ (((cur + 1) ^ cur) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_refAndFlags, next, cur) != cur);
        }
    }

    __forceinline void removeReference() {
        if (*((uint16_t*)&m_refAndFlags + 1) != 0) {
            long cur, next;
            do {
                cur = m_refAndFlags;
                next = cur ^ (((cur - 1) ^ cur) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_refAndFlags, next, cur) != cur);
            if ((uint16_t)next == 0) {
                DeleteThis();
            }
        }
    }
};

struct Str_141da7c30 {
    void* ptr;
    __forceinline Str_141da7c30() {}
    __forceinline Str_141da7c30(const Str_141da7c30& o) { hkStringPtr_ctor(this, &o); }
    __forceinline ~Str_141da7c30() { hkStringPtr_dtor(this); }
};

struct RefPtr_141da7c30 {
    RefObj_141da7c30* ptr;
    __forceinline RefPtr_141da7c30() {}
    __forceinline RefPtr_141da7c30(const RefPtr_141da7c30& o) {
        if (o.ptr) o.ptr->addReference();
        ptr = o.ptr;
    }
    __forceinline ~RefPtr_141da7c30() {
        if (ptr) ptr->removeReference();
        ptr = 0;
    }
};

struct Entry_141da7c30 {
    Str_141da7c30 a;
    Str_141da7c30 b;
    RefPtr_141da7c30 ref;
    __forceinline Entry_141da7c30() {}
    __forceinline Entry_141da7c30(const Entry_141da7c30& o) : a(o.a), b(o.b), ref(o.ref) {}
    __forceinline ~Entry_141da7c30() {}
};

Entry_141da7c30* hkRootLevelContainer_NamedVariant_ctor(Entry_141da7c30* dst, void* p1, void* p2, void* p3);

struct Arr_141da7c30 {
    Entry_141da7c30* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct Ctx_141da7c30 {
    Arr_141da7c30* arr;
};

int32_t lambda_aad48b3b_op_call(Ctx_141da7c30* ctx, void* arg)
{
    void* name = hkaSkeleton_staticClass(ctx);
    Entry_141da7c30 tmp;
    Entry_141da7c30* src = hkRootLevelContainer_NamedVariant_ctor(&tmp, 0, arg, name);
    Arr_141da7c30* arr = ctx->arr;
    if (arr->m_size == (arr->m_capacityAndFlags & 0x3FFFFFFF)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, arr, sizeof(Entry_141da7c30));
    }
    Entry_141da7c30* dst = &arr->m_data[arr->m_size];
    if (dst) {
        new (dst) Entry_141da7c30(*src);
    }
    arr->m_size++;
    return 1;
}
}   // namespace f4m_141da7d80

// @f4 0x141daaa50
// hkArrayBase<hkRootLevelContainer::NamedVariant>::_pushBack   hkarray.inl:274
namespace f4m_141daaa60 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    __forceinline void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xffff0000) | ((oldValue + 1) & 0x0000ffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    union
    {
        mutable volatile long m_memSizeAndRefCount;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

template <class TYPE>
class hkRefPtr
{
public:
    __forceinline hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }

    TYPE* m_pntr;
};

class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

class hkStringPtr
{
public:
    hkStringPtr(const hkStringPtr& strRef);

    const char* m_stringAndFlag;
};

class hkRootLevelContainer
{
public:
    class NamedVariant
    {
    public:
        __forceinline NamedVariant(const NamedVariant& other)
            : m_name(other.m_name), m_className(other.m_className), m_variant(other.m_variant)
        {
        }

        hkStringPtr m_name;
        hkStringPtr m_className;
        hkRefVariant m_variant;
    };
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff
    };

    int getCapacity() const { return m_capacityAndFlags & static_cast<int>(CAPACITY_MASK); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141daaa60
template <>
void hkArrayBase<hkRootLevelContainer::NamedVariant>::_pushBack(hkMemoryAllocator& alloc,
                                                               const hkRootLevelContainer::NamedVariant& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, sizeof(hkRootLevelContainer::NamedVariant));
    new (&m_data[m_size]) hkRootLevelContainer::NamedVariant(t);
    m_size++;
}
}   // namespace f4m_141daaa60
