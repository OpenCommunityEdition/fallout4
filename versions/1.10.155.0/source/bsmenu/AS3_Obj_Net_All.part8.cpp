#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <cstring>

// @f4 0x1421c35d0
// Scaleform::GFx::AS3::DefArgs3<Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &,bool>::~DefArgs3<Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &,bool>
namespace f4m_1421c35e0 {
// src: PC_PDB_2019 0x1421c35e0

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    ASStringNode* pPrev;    // 0x00
    ASStringNode* pNext;    // 0x08
    char*         pData;    // 0x10
    int           RefCount; // 0x18

    void ReleaseNode();
};

class ASString
{
public:
    ASStringNode* pNode;    // 0x00

    ~ASString()
    {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0)
            p->ReleaseNode();
    }
};

namespace AS3 {

template <class A1, class A2, class A3>
class DefArgs3
{
public:
    ASString Arg1;  // 0x00
    ASString Arg2;  // 0x08

    ~DefArgs3();
};

template <class A1, class A2, class A3>
DefArgs3<A1, A2, A3>::~DefArgs3()
{
}

template class DefArgs3<ASString const&, ASString const&, bool>;

} } }
}   // namespace f4m_1421c35e0

// @f4 0x1421c3650
// Scaleform::GFx::AS3::DefArgs3<Scaleform::GFx::ASString const &,bool,Scaleform::GFx::AS3::Value const &>::~DefArgs3<Scaleform::GFx::ASString const &,bool,Scaleform::GFx::AS3::Value const &>
namespace f4m_1421c3660 {
namespace Scaleform { namespace GFx {
class ASStringNode {
public:
    void ReleaseNode();
    void* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;   // 18
};
class ASString {
public:
    ~ASString() {
        ASStringNode* pnode = pNode;
        if (--pnode->RefCount == 0)
            pnode->ReleaseNode();
    }
    ASStringNode* pNode;
};
namespace AS3 {
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    ~Value() {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal();
        }
    }
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
private:
    void ReleaseWeakRef();
    void AS3_Value_ReleaseInternal();   // ReleaseInternal
public:
    uint32_t Flags;
    void* Bonus;
    void* value[2];
};
template <class T> struct ArgType { typedef T type; };
template <class T> struct ArgType<const T&> { typedef T type; };
template <class T1, class T2, class T3>
struct DefArgs3 {
    ~DefArgs3();
    typename ArgType<T1>::type _1;   // 00
    typename ArgType<T2>::type _2;   // 08
    typename ArgType<T3>::type _3;   // 10
};
}
}}

using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x1421c3660
template <>
AS3::DefArgs3<const ASString&, bool, const AS3::Value&>::~DefArgs3() {
}
}   // namespace f4m_1421c3660

// @f4 0x1421c3dc0
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &>::~UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASSt
namespace f4m_1421c3dd0 {
namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    unsigned char m_head[0x18];

    int m_refCount;   // +0x18

    void ReleaseNode();

    void Release()
    {
        if (--m_refCount == 0)
            ReleaseNode();
    }
};

class ASString {
public:
    ~ASString() { m_pNode->Release(); }

    ASStringNode* m_pNode;   // +0x00
};

namespace AS3 {

class Value;

template <class T>
class SPtr {
public:
    T* pObject;
};

template <class T, class A>
class UnboxArgV1 {
public:
    ~UnboxArgV1() {}

private:
    unsigned char m_pad[0x10];
    ASString m_value;   // +0x10
};

template <class T, class A, class B>
class UnboxArgV2 : public UnboxArgV1<T, A> {
public:
    ~UnboxArgV2() {}

private:
    ASString m_value;   // +0x18
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1421c3dd0
template class Scaleform::GFx::AS3::UnboxArgV2<
    Scaleform::GFx::AS3::Value const*,
    const Scaleform::GFx::ASString&,
    const Scaleform::GFx::ASString&>;
}   // namespace f4m_1421c3dd0

// @f4 0x1421c5100
// Scaleform::GFx::AS3::ClassTraits::fl_net::FileReference::`scalar deleting destructor'
namespace f4m_1421c5110 {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void Free(void* apMemory);
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release() {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    unsigned RefCount;   // 20
private:
    void ReleaseInternal() const;
};

template <class T>
class SPtr {
public:
    SPtr(const SPtr& other) : pObject(other.pObject) {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }
    T* GetPtr() const { return pObject; }
    T* pObject;
};
}}}

namespace Scaleform { namespace GFx { namespace AS3 {
class Class : public RefCountBaseGC<328> {
};
class Traits {
public:
    virtual ~Traits();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
};
namespace ClassTraits {
namespace fl_events {
class __declspec(novtable) EventDispatcher : public Traits {
};
}
namespace fl_net {
class __declspec(novtable) FileReference : public fl_events::EventDispatcher {
public:
    void* fl_net_FileReference_scalar_deleting_destructor(unsigned int flags);   // FileReference::`scalar deleting destructor'
    SPtr<Class> spClass;   // c8
};
}
}
}}}

// FileReference's scalar deleting destructor.
void* Scaleform::GFx::AS3::ClassTraits::fl_net::FileReference::fl_net_FileReference_scalar_deleting_destructor(unsigned int flags) {
    this->FileReference::~FileReference();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace f4m_1421c5110

// @f4 0x1421c5cf0
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLStream::`scalar deleting destructor'
namespace f4m_1421c5d00 {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // 60
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release() {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
public:
    uint32_t RefCount;   // 20
};
class Object : public RefCountBaseGC<328> {
};
template <class T>
class SPtr {
public:
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<char*>(pObject) - 1);
            else
                pObject->Release();
        }
    }
    T* GetPtr() const { return pObject; }
    T* pObject;
};
class Traits {
public:
    virtual ~Traits();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
};
namespace InstanceTraits { namespace fl_net { class URLStream : public Object {}; } }
namespace ClassTraits { namespace fl_net {
class __declspec(novtable) URLStream : public Traits {
public:
    void* fl_net_URLStream_scalar_deleting_destructor(unsigned int flags);   // scalar deleting destructor (unnamed)
    SPtr<InstanceTraits::fl_net::URLStream> pInstanceTraits;   // c8
};
}}
}}}

using namespace Scaleform::GFx::AS3;

// unnamed scalar deleting destructor of ClassTraits::fl_net::URLStream
void* ClassTraits::fl_net::URLStream::fl_net_URLStream_scalar_deleting_destructor(unsigned int flags) {
    this->URLStream::~URLStream();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace f4m_1421c5d00
