#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <vector>
#include <xutility>
#include <intrin.h>

// @f4 0x1425eda50
// ??$?0P6AXPEAVNetworkLoop@bnet@@@ZPEAV01@@Thread@bnet@@QEAA@P6AXPEAVNetworkLoop@1@@Z0_KH@Z
namespace f4m_1425eda60 {
extern "C" void* bnet_Thread_Create(void* self, void* a, uint32_t b);
extern "C" void* impl_Memory_s_allocator;
extern "C" void* DAT_14304cf78;

struct Cls_1425eda60 {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
};

extern "C" Cls_1425eda60* bnet_Thread_ctor(Cls_1425eda60* self, void* a, void* b, void* c, uint32_t d)
{
    void* rsi = a;
    void* rdi = b;
    void* rbp = c;
    void* mem = reinterpret_cast<void*(*)(uint64_t)>(impl_Memory_s_allocator)(0x18);
    void* obj;
    if (mem != nullptr) {
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(mem) + 8) = rsi;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(mem) + 0x10) = rdi;
        *reinterpret_cast<void**>(mem) = &DAT_14304cf78;
        obj = mem;
    } else {
        obj = nullptr;
    }
    self->unk08 = nullptr;
    self->unk10 = 0;
    self->unk00 = obj;
    self->unk18 = bnet_Thread_Create(self, rbp, d);
    return self;
}
}   // namespace f4m_1425eda60

// @f4 0x1425edad0
// ??$?0PEAUHINSTANCE__@@@?$shared_ptr@$$CBU_SECURITY_FUNCTION_TABLE_A@@@std@@QEAA@AEBV?$shared_ptr@PEAUHINSTANCE__@@@1@PEBU_SECURITY_FUNCTION_TABLE_A@@@Z
namespace f4m_1425edae0 {
struct RefCounted_1425edae0
{
    void*         vtable;
    volatile long refCount; // 0x08
};

// A reference passed by value (the caller adds the reference).
struct Ref_1425edae0
{
    RefCounted_1425edae0* object;
};

struct Source_1425edae0
{
    void*                 unk00;
    RefCounted_1425edae0* object; // 0x08
};

struct Object_1425edae0;
void std_Ptr_base_Reset0(Object_1425edae0* object, void* value, Ref_1425edae0 ref);

struct Object_1425edae0
{
    Object_1425edae0* std_shared_ptr_ctor(const Source_1425edae0* source, void* value); // constructor

    void* unk00; // 0x00
    void* unk08; // 0x08
};

Object_1425edae0* Object_1425edae0::std_shared_ptr_ctor(const Source_1425edae0* source, void* value)
{
    unk00 = NULL;
    unk08 = NULL;
    Ref_1425edae0 ref;
    ref.object = source->object;
    if (ref.object)
    {
        _InterlockedIncrement(&ref.object->refCount);
    }
    std_Ptr_base_Reset0(this, value, ref);
    return this;
}
}   // namespace f4m_1425edae0

// @f4 0x1425edb10
// ??$?0PEAUHINSTANCE__@@@?$shared_ptr@PEAUHINSTANCE__@@@std@@QEAA@AEBV?$weak_ptr@PEAUHINSTANCE__@@@1@_N@Z
namespace f4m_1425edb20 {
extern "C" {
    void std_Ptr_base_Reset(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
};

TargetObject* std_shared_ptr_ctor_2(TargetObject* self) {
    self->unk_field_1 = 0;
    self->unk_field_2 = 0;

    std_Ptr_base_Reset(self);

    return self;
}
}   // namespace f4m_1425edb20

// @f4 0x1425edb30
// ??$?0PEAUHINSTANCE__@@UModuleDeleter@?A0xd063909a@bnet@@V?$StdAllocator@X@_impl@3@@?$shared_ptr@PEAUHINSTANCE__@@@std@@QEAA@PEAPEAUHINSTANCE__@@UModuleDeleter@?A0xd063909a@bnet@@V?$StdAllocator@X@_imp
namespace f4m_1425edb40 {
extern "C" {
    void FUN_1425ef600(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
};

TargetObject* FUN_1425edb30(TargetObject* self) {
    self->unk_field_1 = 0;
    self->unk_field_2 = 0;

    FUN_1425ef600(self);

    return self;
}
}   // namespace f4m_1425edb40

// @f4 0x1425edb50
// ??$?0U?$MemoryDeleter@$$CBU_SECURITY_FUNCTION_TABLE_A@@@_impl@bnet@@V?$StdAllocator@X@12@@?$shared_ptr@$$CBU_SECURITY_FUNCTION_TABLE_A@@@std@@QEAA@$$TU?$MemoryDeleter@$$CBU_SECURITY_FUNCTION_TABLE_A@@
namespace f4m_1425edb60 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void std_shared_ptr_Resetp(Object*, unsigned int);

Object* std_shared_ptr_ctor_3(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	std_shared_ptr_Resetp(apThis, 0);
	return apThis;
}
}   // namespace f4m_1425edb60

// @f4 0x1425edb80
// ??$?0U?$MemoryDeleter@PEAUHINSTANCE__@@@_impl@bnet@@V?$StdAllocator@X@12@@?$shared_ptr@PEAUHINSTANCE__@@@std@@QEAA@$$TU?$MemoryDeleter@PEAUHINSTANCE__@@@_impl@bnet@@V?$StdAllocator@X@34@@Z
namespace f4m_1425edb90 {
extern "C" {
    void std_shared_ptr_Resetp_2(void* self, uint32_t param);
}

struct TargetObject_1425edb90 {
    uint64_t field_0;
    uint64_t field_8;
};

void* std_shared_ptr_ctor_4(void* self) {
    TargetObject_1425edb90* obj = (TargetObject_1425edb90*)self;
    obj->field_0 = 0;
    obj->field_8 = 0;
    std_shared_ptr_Resetp_2(self, 0);
    return self;
}
}   // namespace f4m_1425edb90

// @f4 0x1425edbb0
// ??$?0V?$FixedVector@_K$0CA@$0A@V?$StdAllocator@_K@_impl@bnet@@@_impl@bnet@@V?$FixedVector@H$0CA@$0A@V?$StdAllocator@H@_impl@bnet@@@12@@ThreadOptions@ThreadContainer@Network@bnet@@QEAA@AEBV?$FixedVecto
namespace f4m_1425edbc0 {
namespace bnet {
namespace _impl {
template <class T> class StdAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef StdAllocator<U> other;
  };
  T *allocate(size_t);
  void deallocate(T *, size_t);
};
template <class T, int N, int Dynamic, class A = StdAllocator<T>>
class FixedVector;

template <class T, int N, class A> class FixedVector<T, N, 0, A> {
  size_t m_size;
  T m_buffer[N];

public:
  const T *begin() const { return m_buffer; }
  const T *end() const { return m_buffer + m_size; }
  size_t size() const { return m_size; }
};
extern void std_vector_Reallocate(void *, size_t);
extern void std_vector_push_back(void *, const int &);
extern void std_vector_push_back_2(void *, const unsigned __int64 &);
extern void impl_FixedVector_CopyStaticToDynamic(void *, size_t);
extern void impl_FixedVector_CopyStaticToDynamic_2(void *, size_t);
template <class T, int N, class A> class FixedVector<T, N, 1, A> {
  std::vector<T, A> m_dynamicBuffer;
  size_t m_size;
  T m_buffer[N];

public:
  FixedVector() : m_size(0) {}
  ~FixedVector();
  void reserve(size_t count);
  void push_back(const T &value);
};

template <>
inline void FixedVector<unsigned __int64, 4, 1>::reserve(size_t count) {
  size_t capacity = !m_dynamicBuffer.empty() ? m_dynamicBuffer.capacity() : 4;
  if (count > capacity && m_dynamicBuffer.capacity() < count) {
    if (count > m_dynamicBuffer.max_size())
      std::_Xlength_error("vector<T> too long");
    std_vector_Reallocate(&m_dynamicBuffer, count);
  }
}
template <> inline void FixedVector<int, 4, 1>::reserve(size_t count) {
  if (count > (!m_dynamicBuffer.empty() ? m_dynamicBuffer.capacity() : 4))
    m_dynamicBuffer.reserve(count);
}
template <>
inline void
FixedVector<unsigned __int64, 4, 1>::push_back(const unsigned __int64 &value) {
  if (!m_dynamicBuffer.empty()) {
    std_vector_push_back_2(&m_dynamicBuffer, value);
    m_size = m_dynamicBuffer.size();
  } else {
    size_t size = m_size + 1;
    if (size > 4) {
      impl_FixedVector_CopyStaticToDynamic(this, size);
      std_vector_push_back_2(&m_dynamicBuffer, value);
      m_size = m_dynamicBuffer.size();
    } else {
      new (m_buffer + (size - 1)) unsigned __int64(value);
      ++m_size;
    }
  }
}
template <> inline void FixedVector<int, 4, 1>::push_back(const int &value) {
  if (!m_dynamicBuffer.empty()) {
    m_dynamicBuffer.push_back(value);
    m_size = m_dynamicBuffer.size();
  } else {
    size_t size = m_size + 1;
    if (size > 4) {
      impl_FixedVector_CopyStaticToDynamic_2(this, size);
      std_vector_push_back(&m_dynamicBuffer, value);
      m_size = m_dynamicBuffer.size();
    } else {
      new (m_buffer + (size - 1)) int(value);
      ++m_size;
    }
  }
}
} // namespace _impl
namespace Network {
class ThreadContainer {
public:
  class ThreadOptions {
    _impl::FixedVector<unsigned __int64, 4, 1> affinity;
    _impl::FixedVector<int, 4, 1> priorities;

  public:
    template <class Affinity, class Priority>
    ThreadOptions(const Affinity &, const Priority &);
  };
};
typedef _impl::FixedVector<unsigned __int64, 32, 0> Affinity;
typedef _impl::FixedVector<int, 32, 0> Priority;
// src: PDB 1.10.155
template <>
ThreadContainer::ThreadOptions::ThreadOptions(const Affinity &cpus,
                                              const Priority &levels) {
  affinity.reserve(cpus.size());
  for (const unsigned __int64 *i = cpus.begin(), *last = cpus.end(); i != last;
       ++i)
    affinity.push_back(*i);
  priorities.reserve(levels.size());
  for (const int *i = levels.begin(), *last = levels.end(); i != last; ++i)
    priorities.push_back(*i);
}
} // namespace Network
} // namespace bnet
}   // namespace f4m_1425edbc0

// @f4 0x1425edfe0
// ??$?4PEAUHINSTANCE__@@@?$weak_ptr@PEAUHINSTANCE__@@@std@@QEAAAEAV01@AEBV?$shared_ptr@PEAUHINSTANCE__@@@1@@Z
namespace f4m_1425edff0 {
struct RefCounted_1425edff0 {
    void* vtable;
    uint32_t unk08;
    volatile long refCount;
};

struct Ptr_1425edff0 {
    void* ptr;
    RefCounted_1425edff0* ref;
};

extern "C" Ptr_1425edff0* std_weak_ptr_op_assign(Ptr_1425edff0* self, Ptr_1425edff0* src)
{
    RefCounted_1425edff0* newRef = src->ref;
    void* newPtr = src->ptr;
    if (newRef != nullptr) {
        _InterlockedIncrement(&newRef->refCount);
    }
    RefCounted_1425edff0* oldRef = self->ref;
    if (oldRef != nullptr) {
        if (_InterlockedDecrement(&oldRef->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(oldRef);
            reinterpret_cast<void(*)(RefCounted_1425edff0*)>(vt[1])(oldRef);
        }
    }
    self->ptr = newPtr;
    self->ref = newRef;
    return self;
}
}   // namespace f4m_1425edff0
