#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <string.h>
#include <stdlib.h>
#include <windows.h>
#include <stddef.h>

// @f4 0x142155ce0
// Scaleform::GFx::AS3::ClassTraits::fl::Catch::MakeClassTraits   as3_obj_catch.cpp:140
namespace f4m_142155cf0 {
namespace Scaleform {

struct AllocInfo;

// The engine's memory heap interface (only the slots this function reaches are named).
class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, void* sysAlloc);
    virtual void DestroyArena(size_t arena);
    virtual bool ArenaIsEmpty(size_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(size_t newLimit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t align, const AllocInfo* info);
};

// Holds a newly created object until something takes ownership of it.
template <class T>
class Pickable {
public:
    explicit Pickable(T* p) : pV(p) {}
    T* operator->() const { return pV; }

    T* pV;
};

namespace GFx {
namespace AS3 {

struct ClassInfo;
class StringManager;
class FlashUI;

class VM {
public:
    virtual ~VM();
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager* StringManagerRef;
    void* GC;
    FlashUI* UI;
    int InInitializer;
    MemoryHeap* MHeap;
};

// Objects allocated in the virtual machine's heap.
struct HeapObject {
    static void* operator new(size_t size, MemoryHeap* heap) { return heap->Alloc(size, static_cast<const AllocInfo*>(0)); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Common part of class and instance traits.
class Traits : public HeapObject {
public:
    void** vtable;
    uint8_t traitsData[0x70];
    int traitsType;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {};
} // namespace InstanceTraits

namespace ClassTraits {
class Traits : public AS3::Traits {
public:
    Traits(VM& vm, const ClassInfo& ci);
    void SetInstanceTraits(Pickable<InstanceTraits::Traits> itr);
};
} // namespace ClassTraits

class Class : public HeapObject {
public:
    Class(ClassTraits::Traits& traits);

    void** vtable;
    uint8_t classData[0x48];
};

namespace InstanceTraits {
class CTraits : public InstanceTraits::Traits {
public:
    CTraits(VM& vm, const ClassInfo& ci);
};
} // namespace InstanceTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern const Scaleform::GFx::AS3::ClassInfo AS3_fl_CatchCI;
extern void* DAT_142ebfc60[];
extern void* DAT_142ebfbe0[];
extern void* DAT_142ebfcc0[];

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace InstanceTraits {
namespace fl {
// The instance traits of Catch.
class Catch : public InstanceTraits::CTraits {
public:
    Catch(VM& vm, const ClassInfo& ci) : CTraits(vm, ci)
    {
        vtable = DAT_142ebfbe0;
        traitsType = 16;
    }

    uint8_t instanceData[0x70];
};
} // namespace fl
} // namespace InstanceTraits

namespace Classes {
namespace fl {
// The class object of Catch.
class Catch : public Class {
public:
    Catch(ClassTraits::Traits& traits) : Class(traits)
    {
        vtable = DAT_142ebfcc0;
    }
};
} // namespace fl
} // namespace Classes

namespace ClassTraits {
namespace fl {
// The class traits of Catch.
class Catch : public ClassTraits::Traits {
public:
    Catch(VM& vm, const ClassInfo& ci) : Traits(vm, ci)
    {
        vtable = DAT_142ebfc60;
        traitsType = 16;
    }
    static Pickable<Traits> MakeClassTraits(VM& vm);

    uint8_t classTraitsData[0x50];
};

// Creates the class traits, instance traits and class object of Catch.  src: PC_PDB_2019 0x142155cf0
Pickable<Traits> Catch::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(new (mh) Catch(vm, AS3_fl_CatchCI));
    Pickable<InstanceTraits::Traits> itr(new (mh) InstanceTraits::fl::Catch(vm, AS3_fl_CatchCI));
    ctr->SetInstanceTraits(itr);
    new (mh) Classes::fl::Catch(*ctr.pV);
    return ctr;
}
} // namespace fl
} // namespace ClassTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142155cf0

// @f4 0x142156800
// Scaleform::GFx::AS3::InstanceTraits::fl::int_::toFixedProto   as3_obj_int.cpp:211
#pragma push_macro("SF_INLINE")
namespace f4m_142156810 {
// Scaleform GFx AS3: uint.prototype.toFixed thunk.
// Q14: Scaleform's SF_INLINE is __forceinline under MSVC (SF_Types.h).
#define SF_INLINE __forceinline

namespace Scaleform {

typedef unsigned long UInt32;

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
    SF_INLINE void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    SF_INLINE ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
private:
    bool Result;
};

class VM;

class Value
{
public:
    typedef double Number;
    enum KindType { kInt = 2 };
    enum { kKindMask = 0x1f, kWeakRef = 0x200 };

    union VU
    {
        long VInt;
        Number VNumber;
        struct { void* V1; void* V2; };
    };

    Value() : Flags(0) { Bonus.pWeakProxy = 0; }
    SF_INLINE ~Value() { Release(); }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }

    CheckResult Convert2Int32(long& result) const;

    SF_INLINE void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    SF_INLINE void SetSInt32(long v)
    {
        Release();
        SetKind(kInt);
        VU tmp;
        tmp.VInt = v;
        value = tmp;
    }

private:
    void ReleaseInternal();
    void ReleaseWeakRef();

    unsigned int Flags;
    union { void* pWeakProxy; } Bonus;
    VU value;
};

struct ThunkInfo;

class VM
{
public:
    enum ErrorID { eCheckTypeFailedError = 1034 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void ThrowUninitializedError(const Error& e);
};

namespace InstanceTraits { namespace fl {

class int_
{
public:
    static void AS3toFixed(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
    static void toFixedProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

static SF_INLINE bool CoerceInt(const Value& v, Value& result)
{
    long r;
    if (!v.Convert2Int32(r))
        return false;
    result.SetSInt32(r);
    return true;
}

// src: PC_PDB_2019 0x142156810
void int_::toFixedProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    VM& rvm = vm;
    Value coerced_this;
    if (!CoerceInt(_this, coerced_this))
        return rvm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, rvm));
    AS3toFixed(ti, vm, coerced_this, result, argc, argv);
}

} } } } } // namespace Scaleform::GFx::AS3::InstanceTraits::fl
}   // namespace f4m_142156810
#pragma pop_macro("SF_INLINE")

// @f4 0x142156a60
// Scaleform::GFx::AS3::InstanceTraits::fl::int_::toPrecisionProto   as3_obj_int.cpp:227
#pragma push_macro("SF_INLINE")
namespace f4m_142156a70 {
// Scaleform GFx AS3: uint.prototype.toPrecision thunk.
// Q14: Scaleform's SF_INLINE is __forceinline under MSVC (SF_Types.h).
#define SF_INLINE __forceinline

namespace Scaleform {

typedef unsigned long UInt32;

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
    SF_INLINE void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    SF_INLINE ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
private:
    bool Result;
};

class VM;

class Value
{
public:
    typedef double Number;
    enum KindType { kInt = 2 };
    enum { kKindMask = 0x1f, kWeakRef = 0x200 };

    union VU
    {
        long VInt;
        Number VNumber;
        struct { void* V1; void* V2; };
    };

    Value() : Flags(0) { Bonus.pWeakProxy = 0; }
    SF_INLINE ~Value() { Release(); }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }

    CheckResult Convert2Int32(long& result) const;

    SF_INLINE void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    SF_INLINE void SetSInt32(long v)
    {
        Release();
        SetKind(kInt);
        VU tmp;
        tmp.VInt = v;
        value = tmp;
    }

private:
    void ReleaseInternal();
    void ReleaseWeakRef();

    unsigned int Flags;
    union { void* pWeakProxy; } Bonus;
    VU value;
};

struct ThunkInfo;

class VM
{
public:
    enum ErrorID { eCheckTypeFailedError = 1034 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void ThrowUninitializedError(const Error& e);
};

namespace InstanceTraits { namespace fl {

class int_
{
public:
    static void AS3toPrecision(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
    static void toPrecisionProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

static SF_INLINE bool CoerceInt(const Value& v, Value& result)
{
    long r;
    if (!v.Convert2Int32(r))
        return false;
    result.SetSInt32(r);
    return true;
}

// src: PC_PDB_2019 0x142156a70
void int_::toPrecisionProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    VM& rvm = vm;
    Value coerced_this;
    if (!CoerceInt(_this, coerced_this))
        return rvm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, rvm));
    AS3toPrecision(ti, vm, coerced_this, result, argc, argv);
}

} } } } } // namespace Scaleform::GFx::AS3::InstanceTraits::fl
}   // namespace f4m_142156a70
#pragma pop_macro("SF_INLINE")

// @f4 0x1421570e0
// Scaleform::GFx::AS3::InstanceTraits::fl::String::AS3indexOf   as3_obj_string.cpp:112
namespace f4m_1421570f0 {
extern void AS3_Value_ReleaseInternal(void *);
extern unsigned long Scaleform_UTF8Util_DecodeNextChar_Advance0(const char **);
inline unsigned long nextChar(const char *&str) {
  unsigned long c = Scaleform_UTF8Util_DecodeNextChar_Advance0(&str);
  if (!c)
    --str;
  return c;
}
namespace Scaleform {
namespace GFx {
struct ASStringNode {
  const char *pData;
  void *pManager;
  ASStringNode *pLower;
  unsigned long RefCount, HashFlags, Size;
  void ReleaseNode();
};
class ASConstString {
public:
  ASStringNode *pNode;
  unsigned GetLength() const;
};
class ASString : public ASConstString {
public:
  explicit ASString(ASStringNode *p) {
    pNode = p;
    ++pNode->RefCount;
  }
  ASString(const ASString &rhs) {
    pNode = rhs.pNode;
    ++pNode->RefCount;
  }
  ~ASString() {
    ASStringNode *node = pNode;
    if (!--node->RefCount)
      node->ReleaseNode();
  }
};
namespace AS3 {
struct ThunkInfo;
class CheckResult {
public:
  bool Result;
  ~CheckResult() {}
};
class Value {
public:
  unsigned long Flags;
  void *Bonus;
  union Payload {
    double number;
    long integer;
    void *pointers[2];
  } value;
  void Release() {
    unsigned long flags = Flags;
    if (static_cast<int>(flags & 31) > 9) {
      if (static_cast<unsigned char>(flags >> 9) & 1)
        ReleaseWeakRef();
      else
        AS3_Value_ReleaseInternal(this);
    }
  }
  __forceinline void assignInt(long v) {
    Release();
    Flags = (Flags & ~31u) | 2;
    Payload next;
    next.integer = v;
    value = next;
  }
  void SetSInt32(long v);
  CheckResult Convert2Int32(long &) const;

private:
  void ReleaseWeakRef();

public:
  CheckResult Convert2String(ASString &) const;
};
class StringManager {
public:
  ASStringNode *Builtins[65];
  struct Manager {
    char pool[64];
    ASStringNode EmptyStringNode;
  } *pStringManager;
  ASStringNode *empty() const { return &pStringManager->EmptyStringNode; }
};
class VM {
public:
  void *vt;
  bool Initialized, InDestructor, LoadingAbcFile;
  StringManager &StringManagerRef;
};
namespace InstanceTraits {
namespace fl {
class String {
public:
  static void AS3indexOf(const ThunkInfo &, VM &, const Value &, Value &,
                         unsigned, const Value *);
};
// src: PC_PDB_2019 0x1421570f0
void String::AS3indexOf(const ThunkInfo &ti, VM &vm, const Value &_this,
                        Value &result, unsigned argc, const Value *argv) {
  if (!argc) {
    result.assignInt(-1);
    return;
  }
  StringManager &strings = vm.StringManagerRef;
  ASString thisStr(strings.empty());
  if (!_this.Convert2String(thisStr).Result)
    return;
  ASString searchAddRef(strings.empty());
  if (!argv[0].Convert2String(searchAddRef).Result)
    return;
  if (!searchAddRef.GetLength()) {
    result.SetSInt32(0);
    return;
  }
  const char *search = searchAddRef.pNode->pData;
  const char *str = thisStr.pNode->pData;
  long start;
  if (argc > 1) {
    start = 0;
    if (!argv[1].Convert2Int32(start).Result)
      return;
  } else
    start = 0;
  unsigned long first = nextChar(search);
  for (int index = 0;; ++index) {
    unsigned long c = nextChar(str);
    if (!c)
      break;
    if (index >= start && c == first) {
      const char *s1 = str;
      const char *s2 = search;
      unsigned long x, y;
      do {
        x = nextChar(s1);
        y = nextChar(s2);
      } while (x && y && x == y);
      if (!y) {
        result.SetSInt32(index);
        return;
      }
      if (!x) {
        result.SetSInt32(-1);
        return;
      }
    }
  }
  result.assignInt(-1);
}
} // namespace fl
} // namespace InstanceTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421570f0

// @f4 0x1421579d0
// Scaleform::GFx::AS3::InstanceTraits::fl::String::toStringProto   as3_obj_string.cpp:947
namespace f4m_1421579e0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: PC_PDB_2019 0x1421579e0
namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;              // +0x18
    unsigned int HashFlags;
};

class ASString
{
public:
    ~ASString() { ASStringNode* p = pNode; if (--p->RefCount == 0) p->ReleaseNode(); }
    ASStringNode* pNode;
};

namespace AS3 {

class Object;
class Class
{
public:
    Object& GetPrototype();
};
namespace Classes { namespace fl { class String : public Class {}; } }

class Value
{
public:
    enum { kString = 10, kObject = 12, kVTableInd = 15 };
    enum KindType { kObjectK = 12, kVTableIndK = 15 };
    int GetKind() const { return Flags & 0x1f; }
    bool IsObject() const { KindType k = (KindType)GetKind(); return k >= kObjectK && k <= kVTableIndK; }
    bool IsString() const { return GetKind() == kString; }
    Object* GetObject() const { return pObject; }
    void Assign(const ASString& v);
    void Assign(const Value& v);
    unsigned int Flags;      // +0x00
    void* Bonus;             // +0x08
    Object* pObject;         // +0x10
    void* pad18;
};

class StringManager
{
public:
    const ASString& GetEmptyString() const { return EmptyString; }
    ASString EmptyString;    // +0x00
};

struct ThunkInfo;

class VM
{
public:
    enum ErrorID { eInvokeOnIncompatibleObjectError = 1058 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    Classes::fl::String& GetClassString() const;
    void ThrowUninitializedError(const Error& e);
    StringManager& GetStringManager() const { return *pStringManager; }
    virtual ~VM();
    char pad08[8];
    StringManager* pStringManager;   // +0x10
};

namespace InstanceTraits { namespace fl {

class String
{
public:
    static void valueOfProto_1421579e0(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv);
};

void String::valueOfProto_1421579e0(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv)
{
    if (_this.IsObject() && _this.GetObject() == &vm.GetClassString().GetPrototype())
    {
        result.Assign(vm.GetStringManager().GetEmptyString());
        return;
    }
    if (!_this.IsString())
    {
        vm.ThrowUninitializedError(VM::Error(VM::eInvokeOnIncompatibleObjectError, vm));
        return;
    }
    result.Assign(_this);
}

} }

} } }
}   // namespace f4m_1421579e0

// @f4 0x142157c10
// Scaleform::GFx::AS3::InstanceTraits::fl::String::valueOfProto   as3_obj_string.cpp:956
namespace f4m_142157c20 {
// src: PC_PDB_2019 0x142157c20
namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;              // +0x18
    unsigned int HashFlags;
};

class ASString
{
public:
    ~ASString() { ASStringNode* p = pNode; if (--p->RefCount == 0) p->ReleaseNode(); }
    ASStringNode* pNode;
};

namespace AS3 {

class Object;
class Class
{
public:
    Object& GetPrototype();
};
namespace Classes { namespace fl { class String : public Class {}; } }

class Value
{
public:
    enum { kString = 10, kObject = 12, kVTableInd = 15 };
    enum KindType { kObjectK = 12, kVTableIndK = 15 };
    int GetKind() const { return Flags & 0x1f; }
    bool IsObject() const { KindType k = (KindType)GetKind(); return k >= kObjectK && k <= kVTableIndK; }
    bool IsString() const { return GetKind() == kString; }
    Object* GetObject() const { return pObject; }
    void Assign(const ASString& v);
    void Assign(const Value& v);
    unsigned int Flags;      // +0x00
    void* Bonus;             // +0x08
    Object* pObject;         // +0x10
    void* pad18;
};

class StringManager
{
public:
    const ASString& GetEmptyString() const { return EmptyString; }
    ASString EmptyString;    // +0x00
};

struct ThunkInfo;

class VM
{
public:
    enum ErrorID { eInvokeOnIncompatibleObjectError = 1058 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    Classes::fl::String& GetClassString() const;
    void ThrowUninitializedError(const Error& e);
    StringManager& GetStringManager() const { return *pStringManager; }
    virtual ~VM();
    char pad08[8];
    StringManager* pStringManager;   // +0x10
};

namespace InstanceTraits { namespace fl {

class String
{
public:
    static void valueOfProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv);
};

void String::valueOfProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv)
{
    if (_this.IsObject() && _this.GetObject() == &vm.GetClassString().GetPrototype())
    {
        result.Assign(vm.GetStringManager().GetEmptyString());
        return;
    }
    if (!_this.IsString())
    {
        vm.ThrowUninitializedError(VM::Error(VM::eInvokeOnIncompatibleObjectError, vm));
        return;
    }
    result.Assign(_this);
}

} }

} } }
}   // namespace f4m_142157c20

// @f4 0x142157ec0
// Scaleform::GFx::AS3::InstanceTraits::fl::XML::HasOwnPropertyProto   as3_obj_xml.cpp:4769
namespace f4m_142157ed0 {
namespace Scaleform
{
namespace GFx
{

class ASStringNode
{
public:
    void ReleaseNode();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t RefCount;
};

class ASString
{
public:
    explicit ASString(ASStringNode* pNode) : pNode(pNode)
    {
        ++pNode->RefCount;
    }

    ~ASString()
    {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0)
            p->ReleaseNode();
    }

    ASStringNode* pNode;
};

namespace AS3
{

struct ThunkInfo;
class VM;
class Object;
class Class;
class Traits;

class XMLSupport
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual Traits* GetITraitsXML() const;
};

class Traits
{
public:
    Class& GetConstructor() const;
};

class Class
{
public:
    Object& GetPrototype();
};

class Object
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual bool HasOwnProperty(const ASString& name);
};

class Value
{
public:
    bool IsObject() const
    {
        unsigned int k = Flags & 0x1fu;
        return k >= 12u && k <= 15u;
    }

    bool IsString() const
    {
        return (Flags & 0x1fu) == 10u;
    }

    Object* GetObject() const { return value.VObj; }
    ASStringNode* GetStringNode() const { return value.VStr; }

    void SetBool(bool v);

    uint32_t Flags;
    uint32_t unk04;
    uint64_t unk08;
    union
    {
        Object* VObj;
        ASStringNode* VStr;
    } value;
};

bool IsXMLObject(Object* obj);

class VM
{
public:
    enum ErrorID
    {
        eConvertNullToObjectError = 1004,
        eXMLIllegalPrefixPublicNamespace = 1508
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        int ID;
        uint32_t unk04;
        ASString Message;
    };

    void ThrowUninitializedError(const Error& e);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    XMLSupport* pXMLSupport;
};

namespace Instances
{
namespace fl
{
class Object
{
public:
    static void AS3hasOwnProperty(
        const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv);
};
}
}

namespace InstanceTraits
{
namespace fl
{
class XML
{
public:
    static void HasOwnPropertyProto(
        const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv);
};
}
}

}
}
}

Scaleform::GFx::AS3::Class* AS3_Traits_GetConstructor(Scaleform::GFx::AS3::Traits* pTraits);
void AS3_VM_ThrowArgumentError(Scaleform::GFx::AS3::VM& vm, const Scaleform::GFx::AS3::VM::Error& err);

// src: PC_PDB_2019 0x142157ed0
void Scaleform::GFx::AS3::InstanceTraits::fl::XML::HasOwnPropertyProto(
    const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv)
{
    if (_this.IsObject()) {
        Class* pCtor = AS3_Traits_GetConstructor(vm.pXMLSupport->GetITraitsXML());
        if (_this.GetObject() == &pCtor->GetPrototype()) {
            Instances::fl::Object::AS3hasOwnProperty(ti, vm, _this, result, argc, argv);
            return;
        }
    }

    if (_this.IsObject() && IsXMLObject(_this.GetObject())) {
        Object* pObj = _this.GetObject();
        if (argc >= 1 && argv[0].IsString()) {
            ASString sName(argv[0].GetStringNode());
            result.SetBool(pObj->HasOwnProperty(sName));
        } else {
            AS3_VM_ThrowArgumentError(vm, VM::Error(VM::eXMLIllegalPrefixPublicNamespace, vm));
        }
    } else {
        vm.ThrowUninitializedError(VM::Error(VM::eConvertNullToObjectError, vm));
    }
}
}   // namespace f4m_142157ed0

// @f4 0x142158060
// Scaleform::GFx::AS3::Instances::fl::QName::toStringProto   as3_obj_qname.cpp:115
namespace f4m_142158070 {
namespace Scaleform { namespace GFx {

class ASStringManager;
struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount;

    void ReleaseNode();
};
class ASString {
    ASStringNode* pNode;
public:
    explicit ASString(ASStringNode* node) : pNode(node) { ++pNode->RefCount; }
    ~ASString()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
};
class ASStringManager {
public:
    ASStringNode* GetEmptyStringNode()
    {
        return reinterpret_cast<ASStringNode*>(reinterpret_cast<char*>(this) + 0x40);
    }
};

namespace AS3 {
struct ThunkInfo;
class Value;
class Object;
class Class {
public:
    Object& GetPrototype();
};
class Traits {
public:
    enum { traitsQName = 12 };
    unsigned GetTraitsType() const
    {
        return *reinterpret_cast<const unsigned*>(reinterpret_cast<const char*>(this) + 0x78);
    }
    bool IsClassTraits() const
    {
        const uintptr_t flags = *reinterpret_cast<const uintptr_t*>(reinterpret_cast<const char*>(this) + 0x70);
        return static_cast<unsigned char>(flags >> 5) & 1;
    }
};
class StringManager {
    ASString Builtins[65];
    ASStringManager* pManager;
public:
    const ASString& GetEmptyString() const { return Builtins[0]; }
    ASStringManager& GetManager() const { return *pManager; }
};
class VM {
public:
    enum ErrorID { eIncompatibleObjectError = 1004 };
    class Error {
        ErrorID ID;
        ASString Message;
    public:
        Error(ErrorID id, VM& vm);
    };

    Class& AS3_VM_GetClassQName(); // Resolve the QName class.
    Traits& GetValueTraits(const Value& value) const;
    void ThrowUninitializedError(const Error& error);
    StringManager& GetStringManager() const
    {
        return **reinterpret_cast<StringManager* const*>(reinterpret_cast<const char*>(this) + 0x10);
    }
};
class Value {
    unsigned long Flags;
    uintptr_t Bonus;
    Object* pObject;
    uintptr_t Extra;
public:
    enum Kind { kObject = 12, kThunkFunction = 15 };
    bool IsObject() const
    {
        const unsigned kind = Flags & 0x1f;
        return kind >= kObject && kind <= kThunkFunction;
    }
    Object* GetObject() const { return pObject; }
    void Assign(const ASString& value);
};

namespace Instances { namespace fl {
class QName {
public:
    void AS3toString(ASString& result);
    static void toStringProto(const ThunkInfo&, VM& vm, const Value& self, Value& result,
                              unsigned argc, const Value* argv);
};

// src: reasoned from the registered QName method and sibling prototype helpers
void QName::toStringProto(const ThunkInfo&, VM& vm, const Value& self, Value& result, unsigned, const Value*)
{
    if (self.IsObject()) {
        const Object* object = self.GetObject();
        if (object == &vm.AS3_VM_GetClassQName().GetPrototype())
            return result.Assign(vm.GetStringManager().GetEmptyString());
    }
    const Traits& traits = vm.GetValueTraits(self);
    if (traits.GetTraitsType() == Traits::traitsQName && !traits.IsClassTraits()) {
        QName* qname = reinterpret_cast<QName*>(self.GetObject());
        ASString name(vm.GetStringManager().GetManager().GetEmptyStringNode());
        qname->AS3toString(name);
        result.Assign(name);
    } else {
        vm.ThrowUninitializedError(VM::Error(VM::eIncompatibleObjectError, vm));
    }
}

}}}}}
}   // namespace f4m_142158070

// @f4 0x142158740
// Scaleform::GFx::AS3::Instances::fl::XMLList::AS3hasOwnProperty   as3_obj_xmllist.cpp:182
namespace f4m_142158750 {
// src: PC_PDB_2019 0x142158750 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class VM;
            class WeakProxy;
            class Object;
            struct ThunkInfo;

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, destructor, Release)
            template <class T>
            class SPtr
            {
            public:
                ~SPtr() { Release(); }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                T* pObject;
            };

            // src: PDB 1.10.155 (members, KindType, kind tests, GetObject, SetBool, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kClassTraits = 9,
                    kNamespace = 11,
                    kThunkClosure = 0x10
                };

                union Extra
                {
                    WeakProxy* pWeakProxy;
                    uint8_t unknown000[0x8];
                };

                ~Value() { Release(); }

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                static bool IsObject(KindType kind) { return kind > kNamespace && kind < kThunkClosure; }
                bool IsObject() const { return IsObject(GetKind()); }

                Object* GetObject() const { return VObj; }
                void SetBool(bool v);

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            AS3_Value_ReleaseInternal();
                        }
                    }
                }

                void AS3_Value_ReleaseInternal();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                Object* VObj;
                uint8_t unknown018[0x8];

            private:
                void ReleaseWeakRef();
            };

            namespace Abc
            {
                // src: PDB 1.10.155 (enum value)
                enum MultinameKind
                {
                    MN_QName = 0
                };
            }

            // src: PDB 1.10.155 (members, constructor)
            class Multiname
            {
            public:
                Multiname(VM& vm, const Value& v);

                Abc::MultinameKind Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            // src: PDB 1.10.155 (base, slots)
            class Object : public GASRefCountBase
            {
            public:
                virtual void unknown018();
                virtual void unknown020();
                virtual void unknownVirtual028();
                virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);

                uint8_t unknown028[0x18];
            };

            // src: PDB 1.10.155 (IsXMLListObject)
            bool IsXMLListObject(Object* obj);
            inline bool IsXMLListObject(const Value& v) { return v.IsObject() && IsXMLListObject(v.GetObject()); }

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base, AS3hasOwnProperty)
                    class Object : public AS3::Object
                    {
                    public:
                        static void AS3hasOwnProperty(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                                                      const Value* argv);
                    };

                    // src: PDB 1.10.155 (base, AS3hasOwnProperty)
                    class XMLList : public Object
                    {
                    public:
                        static void AS3hasOwnProperty(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                                                      const Value* argv);
                    };

                    void XMLList::AS3hasOwnProperty(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                                                    const Value* argv)
                    {
                        // a property of the list itself answers true; otherwise the object's own answer
                        if (argc > 0 && IsXMLListObject(_this))
                        {
                            XMLList* xmlList = static_cast<XMLList*>(_this.GetObject());
                            Multiname prop_name(vm, argv[0]);

                            // the prototype is not searched
                            const bool found = xmlList->HasProperty(prop_name, false);

                            if (found)
                            {
                                result.SetBool(found);
                                return;
                            }
                        }

                        Object::AS3hasOwnProperty(ti, vm, _this, result, argc, argv);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142158750

// @f4 0x1421592d0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl::RegExp,8,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object>,Scaleform::GFx::ASString const &>::Func   as3_marshalling.h:2636
namespace f4m_1421592e0 {
// src: PDB 1.10.155

extern "C" void GFx_ASStringNode_ReleaseNode(void* node);
extern "C" void AS3_Value_Convert2String(const void* val, void* outRes, void* outStr);
extern "C" void AS3_UnboxArgV1_dtor(void* args);
extern "C" void (*AS3_ThunkFunc1_Method_15)(void* obj, void* res, void* a1);
extern "C" int32_t DAT_14657dc48;

struct ASStringNode_1421592e0 {
    uint64_t f00;
    uint8_t* pMgr;
    uint64_t f10;
    uint32_t RefCount;
    void AddRef() {
        if (++RefCount == 0) {
            GFx_ASStringNode_ReleaseNode(this);
        }
    }
    void Release() {
        if (--RefCount == 0) {
            GFx_ASStringNode_ReleaseNode(this);
        }
    }
};

struct ASString_1421592e0 {
    ASStringNode_1421592e0* pNode;
    ASString_1421592e0(ASStringNode_1421592e0* n) : pNode(n) { pNode->AddRef(); }
    ~ASString_1421592e0() { pNode->Release(); }
};

struct StringMgr_1421592e0 {
    uint8_t unk00[0x40];
    ASStringNode_1421592e0 EmptyStringNode;
};

struct FlashUI_1421592e0 {
    uint8_t unk00[0x208];
    StringMgr_1421592e0* pStringMgr;
};

struct VM_1421592e0 {
    uint8_t unk00[0x10];
    FlashUI_1421592e0* pUI;
    uint8_t unk18[0x90];
    uint8_t ExceptionThrown;
};

struct Value_1421592e0 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t f08;
    uint8_t* pObj;
};

struct CallArgs_1421592e0 {
    VM_1421592e0* pVM;
    void* pResult;
    void* resObj;
    ASStringNode_1421592e0* arg1;
};

struct ThunkFunc1_1421592e0 {
    static void Func_1421592e0(const void*, VM_1421592e0& vm, const Value_1421592e0& _this, void* result, uint32_t argc, const Value_1421592e0* argv);
};

void ThunkFunc1_1421592e0::Func_1421592e0(const void*, VM_1421592e0& vm, const Value_1421592e0& _this, void* result, uint32_t argc, const Value_1421592e0* argv) {
    uint8_t* obj = _this.pObj;
    ASString_1421592e0 emptyStr(&vm.pUI->pStringMgr->EmptyStringNode);
    CallArgs_1421592e0 args;
    args.pVM = &vm;
    args.pResult = result;
    args.resObj = 0;
    args.arg1 = emptyStr.pNode;
    ++emptyStr.pNode->RefCount;
    if (argc > 0) {
        uint32_t kind = argv->Flags & 0x1fu;
        if (((kind - 12u) <= 3u || kind == 10u) && argv->pObj == 0) {
            ASStringNode_1421592e0* nullNode = reinterpret_cast<ASStringNode_1421592e0*>(args.arg1->pMgr + 0x68);
            ++nullNode->RefCount;
            args.arg1->Release();
            args.arg1 = nullNode;
        } else {
            AS3_Value_Convert2String(argv, &argc, &args.arg1);
        }
    }
    if (!vm.ExceptionThrown) {
        AS3_ThunkFunc1_Method_15(obj + DAT_14657dc48, &args.resObj, &args.arg1);
    }
    AS3_UnboxArgV1_dtor(&args);
}
}   // namespace f4m_1421592e0

// @f4 0x142159830
// Scaleform::GFx::AS3::InstanceTraits::fl::uint::toExponentialProto   as3_obj_uint.cpp:195
#pragma push_macro("SF_INLINE")
namespace f4m_142159840 {
// Scaleform GFx AS3: uint.prototype.toExponential thunk.
// Q14: Scaleform's SF_INLINE is __forceinline under MSVC (SF_Types.h).
#define SF_INLINE __forceinline

namespace Scaleform {

typedef unsigned long UInt32;

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
    SF_INLINE void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    SF_INLINE ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
private:
    bool Result;
};

class VM;

class Value
{
public:
    typedef double Number;
    enum KindType { kUInt = 3 };
    enum { kKindMask = 0x1f, kWeakRef = 0x200 };

    union VU
    {
        UInt32 VUInt;
        Number VNumber;
        struct { void* V1; void* V2; };
    };

    Value() : Flags(0) { Bonus.pWeakProxy = 0; }
    SF_INLINE ~Value() { Release(); }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }

    CheckResult Convert2UInt32(UInt32& result) const;

    SF_INLINE void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    SF_INLINE void SetUInt32(UInt32 v)
    {
        Release();
        SetKind(kUInt);
        VU tmp;
        tmp.VUInt = v;
        value = tmp;
    }

private:
    void ReleaseInternal();
    void ReleaseWeakRef();

    unsigned int Flags;
    union { void* pWeakProxy; } Bonus;
    VU value;
};

struct ThunkInfo;

class VM
{
public:
    enum ErrorID { eCheckTypeFailedError = 1034 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void ThrowUninitializedError(const Error& e);
};

namespace InstanceTraits { namespace fl {

class uint
{
public:
    static void AS3toExponential(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
    static void toExponentialProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

static SF_INLINE bool CoerceUInt(const Value& v, Value& result)
{
    UInt32 r;
    if (!v.Convert2UInt32(r))
        return false;
    result.SetUInt32(r);
    return true;
}

// src: PC_PDB_2019 0x142159840
void uint::toExponentialProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    VM& rvm = vm;
    Value coerced_this;
    if (!CoerceUInt(_this, coerced_this))
        return rvm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, rvm));
    AS3toExponential(ti, vm, coerced_this, result, argc, argv);
}

} } } } } // namespace Scaleform::GFx::AS3::InstanceTraits::fl
}   // namespace f4m_142159840
#pragma pop_macro("SF_INLINE")

// @f4 0x142159a60
// Scaleform::GFx::AS3::InstanceTraits::fl::uint::toFixedProto   as3_obj_uint.cpp:211
#pragma push_macro("SF_INLINE")
namespace f4m_142159a70 {
// Scaleform GFx AS3: uint.prototype.toFixed thunk.
// Q14: Scaleform's SF_INLINE is __forceinline under MSVC (SF_Types.h).
#define SF_INLINE __forceinline

namespace Scaleform {

typedef unsigned long UInt32;

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
    SF_INLINE void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    SF_INLINE ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
private:
    bool Result;
};

class VM;

class Value
{
public:
    typedef double Number;
    enum KindType { kUInt = 3 };
    enum { kKindMask = 0x1f, kWeakRef = 0x200 };

    union VU
    {
        UInt32 VUInt;
        Number VNumber;
        struct { void* V1; void* V2; };
    };

    Value() : Flags(0) { Bonus.pWeakProxy = 0; }
    SF_INLINE ~Value() { Release(); }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }

    CheckResult Convert2UInt32(UInt32& result) const;

    SF_INLINE void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    SF_INLINE void SetUInt32(UInt32 v)
    {
        Release();
        SetKind(kUInt);
        VU tmp;
        tmp.VUInt = v;
        value = tmp;
    }

private:
    void ReleaseInternal();
    void ReleaseWeakRef();

    unsigned int Flags;
    union { void* pWeakProxy; } Bonus;
    VU value;
};

struct ThunkInfo;

class VM
{
public:
    enum ErrorID { eCheckTypeFailedError = 1034 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void ThrowUninitializedError(const Error& e);
};

namespace InstanceTraits { namespace fl {

class uint
{
public:
    static void AS3toFixed(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
    static void toFixedProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

static SF_INLINE bool CoerceUInt(const Value& v, Value& result)
{
    UInt32 r;
    if (!v.Convert2UInt32(r))
        return false;
    result.SetUInt32(r);
    return true;
}

// src: PC_PDB_2019 0x142159a70
void uint::toFixedProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    VM& rvm = vm;
    Value coerced_this;
    if (!CoerceUInt(_this, coerced_this))
        return rvm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, rvm));
    AS3toFixed(ti, vm, coerced_this, result, argc, argv);
}

} } } } } // namespace Scaleform::GFx::AS3::InstanceTraits::fl
}   // namespace f4m_142159a70
#pragma pop_macro("SF_INLINE")

// @f4 0x142159ca0
// Scaleform::GFx::AS3::InstanceTraits::fl::uint::toPrecisionProto   as3_obj_uint.cpp:227
#pragma push_macro("SF_INLINE")
namespace f4m_142159cb0 {
// Scaleform GFx AS3: uint.prototype.toPrecision thunk.
// Q14: Scaleform's SF_INLINE is __forceinline under MSVC (SF_Types.h).
#define SF_INLINE __forceinline

namespace Scaleform {

typedef unsigned long UInt32;

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
    SF_INLINE void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    SF_INLINE ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
private:
    bool Result;
};

class VM;

class Value
{
public:
    typedef double Number;
    enum KindType { kUInt = 3 };
    enum { kKindMask = 0x1f, kWeakRef = 0x200 };

    union VU
    {
        UInt32 VUInt;
        Number VNumber;
        struct { void* V1; void* V2; };
    };

    Value() : Flags(0) { Bonus.pWeakProxy = 0; }
    SF_INLINE ~Value() { Release(); }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }

    CheckResult Convert2UInt32(UInt32& result) const;

    SF_INLINE void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    SF_INLINE void SetUInt32(UInt32 v)
    {
        Release();
        SetKind(kUInt);
        VU tmp;
        tmp.VUInt = v;
        value = tmp;
    }

private:
    void ReleaseInternal();
    void ReleaseWeakRef();

    unsigned int Flags;
    union { void* pWeakProxy; } Bonus;
    VU value;
};

struct ThunkInfo;

class VM
{
public:
    enum ErrorID { eCheckTypeFailedError = 1034 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void ThrowUninitializedError(const Error& e);
};

namespace InstanceTraits { namespace fl {

class uint
{
public:
    static void AS3toPrecision(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
    static void toPrecisionProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

static SF_INLINE bool CoerceUInt(const Value& v, Value& result)
{
    UInt32 r;
    if (!v.Convert2UInt32(r))
        return false;
    result.SetUInt32(r);
    return true;
}

// src: PC_PDB_2019 0x142159cb0
void uint::toPrecisionProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    VM& rvm = vm;
    Value coerced_this;
    if (!CoerceUInt(_this, coerced_this))
        return rvm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, rvm));
    AS3toPrecision(ti, vm, coerced_this, result, argc, argv);
}

} } } } } // namespace Scaleform::GFx::AS3::InstanceTraits::fl
}   // namespace f4m_142159cb0
#pragma pop_macro("SF_INLINE")

// @f4 0x142159dd0
// Scaleform::GFx::AS3::InstanceTraits::fl::Number::toExponentialProto   as3_obj_number.cpp:223
#pragma push_macro("SF_INLINE")
namespace f4m_142159de0 {
// Scaleform GFx AS3: Number.prototype.toExponential thunk.
// Q14: Scaleform's SF_INLINE is __forceinline under MSVC (SF_Types.h).
#define SF_INLINE __forceinline

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
    SF_INLINE void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    SF_INLINE ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};

namespace AS3 {

class CheckResult
{
public:
    operator bool() const { return Result; }
private:
    bool Result;
};

class VM;

class Value
{
public:
    typedef double Number;
    enum KindType { kNumber = 4 };
    enum { kKindMask = 0x1f, kWeakRef = 0x200 };

    union VU
    {
        Number VNumber;
        struct { void* V1; void* V2; };
    };

    Value() : Flags(0) { Bonus.pWeakProxy = 0; }
    SF_INLINE ~Value() { Release(); }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }

    CheckResult Convert2Number(Number& result) const;

    SF_INLINE void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    SF_INLINE void SetNumber(Number v)
    {
        Release();
        SetKind(kNumber);
        VU t;
        t.VNumber = v;
        value = t;
    }

private:
    void ReleaseInternal();
    void ReleaseWeakRef();

    unsigned int Flags;
    union { void* pWeakProxy; } Bonus;
    VU value;
};

struct ThunkInfo;

class VM
{
public:
    enum ErrorID { eCheckTypeFailedError = 1034 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void ThrowUninitializedError(const Error& e);
};

namespace InstanceTraits { namespace fl {

static SF_INLINE bool CoerceNumber(const Value& v, Value& result)
{
    Value::Number r;
    if (!v.Convert2Number(r))
        return false;
    result.SetNumber(r);
    return true;
}

class Number
{
public:
    static void AS3toExponential(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
    static void toExponentialProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

// src: PC_PDB_2019 0x142159de0
void Number::toExponentialProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    VM& rvm = vm;
    Value coerced_this;
    if (!CoerceNumber(_this, coerced_this))
        return rvm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, rvm));
    AS3toExponential(ti, vm, coerced_this, result, argc, argv);
}

} } } } } // namespace Scaleform::GFx::AS3::InstanceTraits::fl
}   // namespace f4m_142159de0
#pragma pop_macro("SF_INLINE")

// @f4 0x142159f00
// Scaleform::GFx::AS3::InstanceTraits::fl::Number::toFixedProto   as3_obj_number.cpp:239
#pragma push_macro("SF_INLINE")
namespace f4m_142159f10 {
// Scaleform GFx AS3: Number.prototype.toFixed thunk.
// Q14: Scaleform's SF_INLINE is __forceinline under MSVC (SF_Types.h).
#define SF_INLINE __forceinline

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
    SF_INLINE void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    SF_INLINE ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};

namespace AS3 {

class CheckResult
{
public:
    operator bool() const { return Result; }
private:
    bool Result;
};

class VM;

class Value
{
public:
    typedef double Number;
    enum KindType { kNumber = 4 };
    enum { kKindMask = 0x1f, kWeakRef = 0x200 };

    union VU
    {
        Number VNumber;
        struct { void* V1; void* V2; };
    };

    Value() : Flags(0) { Bonus.pWeakProxy = 0; }
    SF_INLINE ~Value() { Release(); }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }

    CheckResult Convert2Number(Number& result) const;

    SF_INLINE void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    SF_INLINE void SetNumber(Number v)
    {
        Release();
        SetKind(kNumber);
        VU t;
        t.VNumber = v;
        value = t;
    }

private:
    void ReleaseInternal();
    void ReleaseWeakRef();

    unsigned int Flags;
    union { void* pWeakProxy; } Bonus;
    VU value;
};

struct ThunkInfo;

class VM
{
public:
    enum ErrorID { eCheckTypeFailedError = 1034 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void ThrowUninitializedError(const Error& e);
};

namespace InstanceTraits { namespace fl {

static SF_INLINE bool CoerceNumber(const Value& v, Value& result)
{
    Value::Number r;
    if (!v.Convert2Number(r))
        return false;
    result.SetNumber(r);
    return true;
}

class Number
{
public:
    static void AS3toFixed(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
    static void toFixedProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

// src: PC_PDB_2019 0x142159f10
void Number::toFixedProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    VM& rvm = vm;
    Value coerced_this;
    if (!CoerceNumber(_this, coerced_this))
        return rvm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, rvm));
    AS3toFixed(ti, vm, coerced_this, result, argc, argv);
}

} } } } } // namespace Scaleform::GFx::AS3::InstanceTraits::fl
}   // namespace f4m_142159f10
#pragma pop_macro("SF_INLINE")

// @f4 0x14215a250
// Scaleform::GFx::AS3::InstanceTraits::fl::Number::toPrecisionProto   as3_obj_number.cpp:255
#pragma push_macro("SF_INLINE")
namespace f4m_14215a260 {
// Scaleform GFx AS3: Number.prototype.toPrecision thunk.
// Q14: Scaleform's SF_INLINE is __forceinline under MSVC (SF_Types.h).
#define SF_INLINE __forceinline

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
    SF_INLINE void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    SF_INLINE ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};

namespace AS3 {

class CheckResult
{
public:
    operator bool() const { return Result; }
private:
    bool Result;
};

class VM;

class Value
{
public:
    typedef double Number;
    enum KindType { kNumber = 4 };
    enum { kKindMask = 0x1f, kWeakRef = 0x200 };

    union VU
    {
        Number VNumber;
        struct { void* V1; void* V2; };
    };

    Value() : Flags(0) { Bonus.pWeakProxy = 0; }
    SF_INLINE ~Value() { Release(); }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }

    CheckResult Convert2Number(Number& result) const;

    SF_INLINE void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    SF_INLINE void SetNumber(Number v)
    {
        Release();
        SetKind(kNumber);
        VU t;
        t.VNumber = v;
        value = t;
    }

private:
    void ReleaseInternal();
    void ReleaseWeakRef();

    unsigned int Flags;
    union { void* pWeakProxy; } Bonus;
    VU value;
};

struct ThunkInfo;

class VM
{
public:
    enum ErrorID { eCheckTypeFailedError = 1034 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void ThrowUninitializedError(const Error& e);
};

namespace InstanceTraits { namespace fl {

static SF_INLINE bool CoerceNumber(const Value& v, Value& result)
{
    Value::Number r;
    if (!v.Convert2Number(r))
        return false;
    result.SetNumber(r);
    return true;
}

class Number
{
public:
    static void AS3toPrecision(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
    static void toPrecisionProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

// src: PC_PDB_2019 0x14215a260
void Number::toPrecisionProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    VM& rvm = vm;
    Value coerced_this;
    if (!CoerceNumber(_this, coerced_this))
        return rvm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, rvm));
    AS3toPrecision(ti, vm, coerced_this, result, argc, argv);
}

} } } } } // namespace Scaleform::GFx::AS3::InstanceTraits::fl
}   // namespace f4m_14215a260
#pragma pop_macro("SF_INLINE")

// @f4 0x14215b880
// Scaleform::GFx::AS3::Instances::FunctionBase::call   as3_obj_function.cpp:297
namespace f4m_14215b890 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
struct ThunkInfo;
class Value;
namespace Instances {
namespace fl {
class GlobalObjectScript;
}
} // namespace Instances
class Object {};
namespace Instances {
namespace fl {
class GlobalObjectScript : public Object {};
} // namespace fl
} // namespace Instances
class VM {
public:
private:
  void ExecuteInternalUnsafe(const Value &, const Value &, Value &, unsigned,
                             const Value *, bool);

public:
  void ExecuteUnsafe(const Value &f, const Value &t, Value &v, unsigned n,
                     const Value *args) {
    ExecuteInternalUnsafe(f, t, v, n, args, false);
  }
  Instances::fl::GlobalObjectScript *GetGlobalObject() const;
};
extern void AS3_Value_ReleaseInternal(void *);

class Value {
public:
  unsigned Flags;
  void *Bonus;
  void *V1;
  void *V2;
  static const Value &GetUndefined();

  void Swap(Value &);

private:
  void AddRefWeakRef() const;
  void AddRefInternal() const;
  void ReleaseWeakRef();

public:
  int kind() const { return Flags & 31; }
  void AddRef() const {
    if (kind() > 9) {
      if (static_cast<unsigned char>(Flags >> 9) & 1)
        AddRefWeakRef();
      else
        AddRefInternal();
    }
  }
  Value(const Value &v) : Flags(v.Flags), Bonus(v.Bonus), V1(v.V1), V2(v.V2) {
    v.AddRef();
  }
  ~Value() {
    if (kind() > 9) {
      if (static_cast<unsigned char>(Flags >> 9) & 1)
        ReleaseWeakRef();
      else
        AS3_Value_ReleaseInternal(this);
    }
  }
  bool IsNull() const {
    int k = Flags & 31;
    return ((k >= 12 && k <= 15) || k == 10) && !V1;
  }
};

extern Value AS3_Value_ctor(Object *);
inline bool IsNullOrUndefined(const Value &v) {
  return v.kind() == 0 || v.IsNull();
}
void Instances_FunctionBase_call(const ThunkInfo &, VM &vm, const Value &function,
                   Value &result, unsigned argc, const Value *argv) {
  Value ret(Value::GetUndefined());
  if (argc < 1)
    vm.ExecuteUnsafe(function, AS3_Value_ctor(vm.GetGlobalObject()), ret, argc,
                     argv);
  else
    vm.ExecuteUnsafe(function,
                     IsNullOrUndefined(argv[0])
                         ? AS3_Value_ctor(vm.GetGlobalObject())
                         : argv[0],
                     ret, argc - 1, argv + 1);
  result.Swap(ret);
}
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14215b890

// @f4 0x142169ec0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object>,Scaleform::GFx::ASString const &>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Inst
namespace f4m_142169ed0 {
// src: PC_PDB_2019 0x142169ed0
// Scaleform AS3 UnboxArgV1<SPtr<Object>, const ASString&>'s destructor: drops the unboxed string argument,
// then (unless the VM is handling an exception) boxes the returned display object into the result value, and
// finally drops the returned pointer.

namespace Scaleform
{
namespace GFx
{
class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    uint8_t unk00[0x18];
    int RefCount;
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl
{
class Object : public AS3::Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    template <class U>
    SPtr(const SPtr<U>& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Value
{
public:
    void AS3_Value_AssignUnsafe(Object* apObject);   // stores the object into the value
};

template <class T>
inline void BoxArgV(Value& arResult, const SPtr<T>& arValue)
{
    Value& rResult = arResult;
    SPtr<Object> value(arValue);
    rResult.AS3_Value_AssignUnsafe(value.pObject);
}

template <class T>
struct UnboxClean
{
    typedef T type;
};

template <class T>
struct UnboxClean<const T&>
{
    typedef T type;
};

template <class R>
struct UnboxArgV0
{
    __forceinline ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    ~UnboxArgV1();

    typename UnboxClean<A0>::type a0;
};

template <>
UnboxArgV1<SPtr<Instances::fl::Object>, const ASString&>::~UnboxArgV1()
{
}
}
}
}
}   // namespace f4m_142169ed0

// @f4 0x14216a010
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XMLList>,Scaleform::GFx::AS3::Value const &>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::I
namespace f4m_14216a020 {
// src: PC_PDB_2019 0x14216a020
namespace Scaleform { namespace GFx { namespace AS3 {

template <int Stat> class RefCountBaseGC
{
public:
    void AddRef() const { RefCount = (RefCount + 1) & 0x8FBFFFFF; }
    void Release() const
    {
        if ((RefCount & 0x3FFFFF) != 0)
        {
            --RefCount;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
public:
    char pad[0x20];
    mutable unsigned int RefCount; // 0x20
};

template <class T> class SPtr
{
public:
    SPtr(const SPtr& o) : pObject(o.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((unsigned __int64)pObject & 1)
                pObject = (T*)((unsigned __int64)pObject - 1);
            else
                pObject->Release();
        }
    }
    T* pObject;
};

class Object;
namespace Instances { namespace fl { class XMLList : public RefCountBaseGC<328> {}; } }

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
    bool IsException() const { return HandleException; }
};

class Value
{
public:
    void AssignUnsafe(Object* v);
    template <class T> __forceinline void Assign(SPtr<T> v) { AssignUnsafe((Object*)v.pObject); }
    char data[0x20];
};

template <typename R> class UnboxArgV0
{
public:
    VM& vm;
    Value& result;
    R r;
    __forceinline ~UnboxArgV0()
    {
        if (!vm.IsException())
        {
            Value& res = result;
            res.Assign(r);
        }
    }
};

template <typename R, typename A0> class UnboxArgV1 : public UnboxArgV0<R> { public: A0 a0; ~UnboxArgV1(); };

template <> UnboxArgV1<SPtr<Instances::fl::XMLList>, const Value&>::~UnboxArgV1()
{
}

} } }
}   // namespace f4m_14216a020

// @f4 0x14216fdf0
// Scaleform::GFx::AS3::Instances::fl::Date::AS3Constructor   as3_obj_date.cpp:1380
namespace f4m_14216fe00 {
// src: PC_PDB_2019 0x14216fe00 (function name, class names)
// src: PDB 1.10.155 (members, parameter, local and helper names, layouts, base classes, template arguments, enum values)
namespace Scaleform
{
    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (members, ReleaseNode, AddRef, Release)
        struct ASStringNode
        {
            void ReleaseNode();
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            const char* pData;
            uint8_t unknown008[0x10];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, ToCStr)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            const char* ToCStr() const { return pNode->pData; }
        };

        // src: PDB 1.10.155 (base, constructor from a node, destructor)
        class ASString : public ASConstString
        {
        public:
            ASString(ASStringNode* node)
            {
                pNode = node;
                pNode->AddRef();
            }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (members, GetStringManager)
        template <class Kind, int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASStringManager* GetStringManager() const { return pStringManager; }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
        };

        namespace AS3
        {
            class WeakProxy;

            // src: PDB 1.10.155 (the builtin string kind; only its name is used here)
            enum BuiltinType
            {
            };

            // src: PDB 1.10.155 (base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (member, constructor, destructor, operator!)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}

                bool operator!() const { return !Result; }

                bool Result;
            };

            // src: PDB 1.10.155 (members, KindType, Hint, unions, constructor, destructor, kind and release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kClassTraits = 9,
                    kString = 10
                };

                enum Hint
                {
                    hintNone = 0,
                    hintNumber = 1,
                    hintString = 2
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    ASStringNode* VStr;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    V1U _1;
                    uint8_t unknown008[0x8];
                };

                union VU
                {
                    double VNumber;
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                Value() : Flags(kUndefined), Bonus() {}
                ~Value() { Release(); }

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsString() const { return GetKind() == kString; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

                double AsNumber() const { return value.VNumber; }
                ASStringNode* AsStringNode() const { return value.VS._1.VStr; }
                ASString AsString() const { return ASString(AsStringNode()); }

                CheckResult Convert2PrimitiveValueUnsafe(ASStringManager& sm, Value& result, Hint hint) const;
                CheckResult ToNumberValue();

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            AS3_Value_ReleaseInternal();
                        }
                    }
                }

                void AS3_Value_ReleaseInternal();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                VU value;

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (member, GetStringManager)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }

                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, operator*)
            template <class T>
            class SPtr
            {
            public:
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (slots, member, GetTraits, GetVM, GetStringManager)
            class Object
            {
            public:
                virtual void unknownVirtual000();
                virtual ~Object();

                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }
                StringManager& GetStringManager() const { return GetVM().GetStringManager(); }

                uint8_t unknown008[0x20];
                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };

                    // src: PDB 1.10.155 (base, members, Parser, AS3Constructor and the static helpers)
                    class Date : public Object
                    {
                    public:
                        struct Parser
                        {
                            Parser(const char* str);
                            double MakeDate(int localTZA) const;

                            bool Valid;
                            uint8_t unknown001[0x27];
                        };

                        static void GetCurrentTimeValue(double* timeValue, int* localTZA);
                        static double TimeClip(double time);
                        static double decodeUTCArgs(unsigned int argc, const Value* const argv, double localTZA);

                        virtual void AS3Constructor(unsigned int argc, const Value* argv);

                        int LocalTZA;
                        bool UseDST;
                        double TimeValue;
                    };

                    void Date::AS3Constructor(unsigned int argc, const Value* argv)
                    {
                        GetCurrentTimeValue(&TimeValue, &LocalTZA);

                        switch (argc)
                        {
                        case 0:
                            // without arguments the date is now, with daylight saving applied
                            UseDST = true;
                            break;
                        case 1:
                            {
                                // one argument: a date string to parse, or else a time value
                                Value arg;
                                if (!argv[0].Convert2PrimitiveValueUnsafe(*GetStringManager().GetStringManager(), arg,
                                                                          Value::hintString))
                                {
                                    return;
                                }

                                if (arg.IsString())
                                {
                                    Parser parsedDate(arg.AsString().ToCStr());
                                    TimeValue = parsedDate.MakeDate(LocalTZA);
                                }
                                else
                                {
                                    if (!arg.ToNumberValue())
                                    {
                                        return;
                                    }
                                    TimeValue = TimeClip(arg.AsNumber());
                                }
                            }
                            break;
                        default:
                            // year, month and the optional fields, taken as local time
                            TimeValue = decodeUTCArgs(argc, argv, (double)LocalTZA);
                            break;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14216fe00

// @f4 0x14216ff40
// Scaleform::GFx::AS3::Instances::fl::Domain::AS3Constructor   as3_obj_domain.cpp:144
namespace f4m_14216ff50 {
struct HeapDispatch {
  void *operations[12];
  void (*Free)(void *, void *);
};
struct HeapInstance {
  HeapDispatch *dispatch;
};
extern HeapInstance *Scaleform_Memory_pGlobalHeap;
extern void AS3_RefCountBaseGC_ReleaseInternal(const void *);

namespace Scaleform {
class String {
public:
  struct DataDesc {
    size_t Size;
    volatile long RefCount;
  };
  size_t HeapTypeBits;
  DataDesc *data() const {
    return reinterpret_cast<DataDesc *>(HeapTypeBits & ~size_t(3));
  }
  bool IsEmpty() const { return !(data()->Size & 0x7fffffffffffffffULL); }
  String GetPath() const;
  void operator=(const String &);
  ~String() {
    DataDesc *p = data();
    if (!_InterlockedDecrement(&p->RefCount))
      Scaleform_Memory_pGlobalHeap->dispatch->Free(Scaleform_Memory_pGlobalHeap, p);
  }
};
namespace GFx {
namespace AS3 {
class VM;
class VMAppDomain;
template <class T> class SPtr {
public:
  T *pObject;
  ~SPtr() {
    if (pObject && !(reinterpret_cast<size_t>(pObject) & 1))
      pObject->Release();
  }
  SPtr &operator=(const SPtr &other) {
    if (&other != this) {
      if (other.pObject)
        other.pObject->AddRef();
      if (pObject) {
        if (reinterpret_cast<size_t>(pObject) & 1)
          pObject =
              reinterpret_cast<T *>(reinterpret_cast<size_t>(pObject) - 1);
        else
          pObject->Release();
      }
      pObject = other.pObject;
    }
    return *this;
  }
};
class VMAppDomain {
  char gcState[32];
  unsigned RefCount;

public:
  void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
  void Release() {
    if (RefCount & 0x3fffff) {
      --RefCount;
      AS3_RefCountBaseGC_ReleaseInternal(this);
    }
  }
  SPtr<VMAppDomain> AddNewChild(VM &);
};
namespace Abc {
struct File {
  char fileState[24];
  String Source;
  const String &GetSource() const { return Source; }
};
} // namespace Abc
struct VMAbcFile {
  char fileState[152];
  Abc::File *File;
  const Abc::File &GetAbcFile() const { return *File; }
};
struct CallFrame {
  char frameState[40];
  VMAbcFile *pFile;
  char executionState[88];
  const VMAbcFile &GetFile() const { return *pFile; }
};
class CallStackPages {
public:
  char allocatorBase;
  size_t Size, NumPages, MaxPages;
  CallFrame **Pages;
  size_t GetSize() const { return Size; }
  const CallFrame &operator[](size_t i) const { return Pages[i >> 6][i & 63]; }
  const CallFrame &Back() const { return (*this)[GetSize() - 1]; }
};
class VM {
public:
  char runtimeState[232];
  CallStackPages CallStack;
  VMAppDomain &GetFrameAppDomain() const;
  const CallFrame &GetCurrCallFrame() const { return CallStack.Back(); }
};
class Traits {
public:
  char traitState[128];
  VM *pVM;
};
class Object {
public:
  char gcState[32];
  Traits *pTraits;
  void *DynAttrs, *pUserDataHolder;
  virtual void AS3Constructor(unsigned, const class Value *);
};
class Value {
public:
  unsigned Flags;
  void *Bonus;
  Object *pObject;
  size_t extra;
  bool IsObject() const {
    unsigned kind = Flags & 31;
    return kind >= 12 && kind <= 15;
  }
};
namespace Instances {
namespace fl {
class Domain : public Object {
public:
  virtual void AS3Constructor(unsigned argc, const Value *argv);
  SPtr<VMAppDomain> VMDomain;
  String Path;
};

// src: PC_PDB_2019 0x14216ff50
void Domain::AS3Constructor(unsigned argc, const Value *argv) {
  VM &vm = *pTraits->pVM;
  if (argc && argv->IsObject() && argv->pObject &&
      pTraits == argv->pObject->pTraits) {
    Domain *parent = static_cast<Domain *>(argv->pObject);
    VMDomain = parent->VMDomain.pObject->AddNewChild(vm);
    if (parent->Path.IsEmpty()) {
      if (vm.CallStack.GetSize() > 0)
        Path =
            vm.GetCurrCallFrame().GetFile().GetAbcFile().GetSource().GetPath();
    } else {
      Path = parent->Path;
    }
  } else {
    VMDomain = vm.GetFrameAppDomain().AddNewChild(vm);
    if (vm.CallStack.GetSize() > 0)
      Path = vm.GetCurrCallFrame().GetFile().GetAbcFile().GetSource().GetPath();
  }
}
} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14216ff50

// @f4 0x1421704d0
// Scaleform::GFx::AS3::Instances::fl::QName::AS3Constructor   as3_obj_qname.cpp:177
namespace f4m_1421704e0 {
extern void AS3_RefCountBaseGC_ReleaseInternal(void *);
extern void *AS3_SPtr_SetPtr(void *, void *);
extern void *AS3_SPtr_op_assign(void *, const void *);

namespace Scaleform {
namespace GFx {
class ASStringNode {
public:
  const char *text;
  char hashLinks[16];
  unsigned refCount;
  void ReleaseNode();
  void Release() {
    if (!--refCount)
      ReleaseNode();
  }
};
class ASString {
public:
  ASStringNode *node;
  explicit ASString(ASStringNode *p) : node(p) { ++p->refCount; }
  ~ASString() { node->Release(); }
  __forceinline ASString &operator=(const ASString &other) {
    ASStringNode *p = other.node;
    ++p->refCount;
    node->Release();
    node = p;
    return *this;
  }
};
namespace AS3 {
class CheckResult {
public:
  bool result;
};
class Value {
public:
  unsigned flags;
  char valueHeader[12];
  void *object;
  void *extra;
  CheckResult Convert2String(ASString &) const;
  static const Value &GetUndefined();
  unsigned kind() const { return flags & 31; }
};
bool IsQNameObject(const Value &);
namespace Instances {
namespace fl {
class Namespace;
}
} // namespace Instances
} // namespace AS3
} // namespace GFx
template <class T> class Pickable {
public:
  T *ptr;
};
namespace GFx {
namespace AS3 {
extern void *AS3_SPtr_op_assign_2(void *, Pickable<Instances::fl::Namespace>);
namespace Abc {
enum NamespaceKind { Public };
}
class NamespaceInstanceFactory {
public:
  Pickable<Instances::fl::Namespace>
  MakeNamespace(Abc::NamespaceKind, const ASString &, const Value &);
};
struct NamespaceTraits {
  char info[0xf0];
  NamespaceInstanceFactory *factory;
};
struct Builtins {
  char info[0xc8];
  NamespaceTraits *ns;
};
struct StringManager {
  char state[0x40];
  ASStringNode empty;
};
struct StringManagerRef {
  char slots[0x208];
  StringManager *manager;
};
struct VM {
  char state[0x10];
  StringManagerRef *strings;
  char traits[0x1c8];
  Builtins *builtins;
};
struct Traits {
  char state[0x80];
  VM *vm;
};
namespace Instances {
namespace fl {
class Namespace {
public:
  char objectData[0x20];
  unsigned refCount;
  char namespaceFields[0x24];
  Value uri;
};
class QName {
public:
  char objectState[0x20];
  Traits *traits;
  char instanceFields[0x10];
  ASString name;
  Namespace *ns;
  virtual void AS3Constructor(unsigned argc, const Value *argv);
  __forceinline void ClearNamespace() {
    Namespace *p = ns;
    if (p) {
      if (reinterpret_cast<size_t>(p) & 1)
        ns = reinterpret_cast<Namespace *>(reinterpret_cast<size_t>(p) - 1);
      else if (p->refCount & 0x3fffff) {
        --p->refCount;
        AS3_RefCountBaseGC_ReleaseInternal(p);
      }
      ns = 0;
    }
  }
};
// src: PC_PDB_2019 0x1421704e0
void QName::AS3Constructor(unsigned argc, const Value *argv) {
  StringManagerRef *strings = traits->vm->strings;
  if (argc == 0)
    name = ASString(&strings->manager->empty);
  else if (argc == 1) {
    if (argv[0].kind() && !argv[0].Convert2String(name).result)
      return;
    if (!strcmp(name.node->text, "*"))
      ClearNamespace();
  } else {
    ClearNamespace();
    unsigned kind = argv[0].kind();
    if (!((kind >= 12 && kind <= 15 || kind == 10) && !argv[0].object)) {
      if (kind == 11)
        AS3_SPtr_SetPtr(&ns, argv[0].object);
      else if (IsQNameObject(argv[0]))
        AS3_SPtr_op_assign(&ns, &static_cast<QName *>(argv[0].object)->ns);
      else {
        ASString uri(&strings->manager->empty);
        if (argv[0].Convert2String(uri).result) {
          NamespaceTraits *nt = traits->vm->builtins->ns;
          Pickable<Namespace> created = nt->factory->MakeNamespace(
              Abc::Public, uri, Value::GetUndefined());
          AS3_SPtr_op_assign_2(&ns, created);
        }
      }
    }
    if (argv[1].kind() == 11) {
      static_cast<const Namespace *>(argv[0].object)->uri.Convert2String(name);
    } else if (IsQNameObject(argv[1]))
      name = static_cast<QName *>(argv[1].object)->name;
    else if (!argv[1].kind())
      name = ASString(&strings->manager->empty);
    else
      argv[1].Convert2String(name);
  }
}
} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421704e0

// @f4 0x142170760
// Scaleform::GFx::AS3::Instances::fl::RegExp::AS3Constructor   as3_obj_regexp.cpp:248
namespace f4m_142170770 {
struct real_pcre;

extern "C" {
real_pcre* pcre_compile(
    const char* pattern,
    int options,
    const char** errptr,
    int* erroffset,
    const unsigned char* tableptr);
}

namespace Scaleform {

typedef uint64_t UPInt;
typedef int64_t SPInt;

class String {
public:
    struct DataDesc {
        UPInt Size;
        int32_t RefCount;
        char Data[1];
    };

    void operator=(const char* pstr);

    DataDesc* GetData() const {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<UPInt>(3));
    }

    const char* ToCStr() const {
        return GetData()->Data;
    }

    UPInt GetSize() const {
        return GetData()->Size & static_cast<UPInt>(0x7FFFFFFFFFFFFFFFULL);
    }

    UPInt HeapTypeBits;
};

namespace GFx {

struct ASStringNode {
    void ReleaseNode();

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    uint32_t RefCount;
    uint32_t HashFlags;
    uint32_t Size;
};

class ASString {
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ASString(const ASString& other) : pNode(other.pNode) {
        pNode->AddRef();
    }

    ~ASString() {
        pNode->Release();
    }

    ASString& operator=(const ASString& other) {
        ASStringNode* p = other.pNode;
        p->AddRef();
        pNode->Release();
        pNode = p;
        return *this;
    }

    const char* ToCStr() const {
        return pNode->pData;
    }

    ASStringNode* pNode;
};

class ASStringManager {
public:
    ASStringNode* CreateStringNode(const char* pstr, UPInt length);

    uint64_t Header[8];
    ASStringNode EmptyStringNode;
};

namespace AS3 {

class VM;
class VMAppDomain;
class Traits;
class Object;

class CheckResult {
public:
    CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}

    operator bool() const { return Result; }

private:
    bool Result;
};

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kString = 10,
        kObject = 12,
        kClass = 13,
        kNamespace = 14,
        kMethodClosure = 15
    };

    union Extra {
        void* pWeakProxy;
    };

    union VU {
        Object* VObj;
        ASStringNode* VStr;
        uint64_t Raw0;
    };

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1Fu);
    }

    bool IsUndefined() const {
        return GetKind() == kUndefined;
    }

    bool IsNull() const {
        const KindType k = GetKind();
        return ((k >= kObject && k <= kMethodClosure) || k == kString) && value.VObj == NULL;
    }

    bool IsNullOrUndefined() const {
        return IsUndefined() || IsNull();
    }

    bool IsObject() const {
        const KindType k = GetKind();
        return k >= kObject && k <= kMethodClosure;
    }

    Object* GetObject() const {
        return value.VObj;
    }

    CheckResult Convert2String(ASString& result) const;

    unsigned long Flags;
    Extra Bonus;
    VU value;
    uint64_t AuxValue;
};

class StringManager {
public:
    ASString CreateEmptyString() const {
        return ASString(&pStringManager->EmptyStringNode);
    }

    ASString CreateString(const String& str) const {
        ASStringManager* mgr = pStringManager;
        const String::DataDesc* d = str.GetData();
        return ASString(mgr->CreateStringNode(
            d->Data, d->Size & static_cast<UPInt>(0x7FFFFFFFFFFFFFFFULL)));
    }

    uint64_t Header[65];
    ASStringManager* pStringManager;
};

class VM {
public:
    enum ErrorID {
        eRegExpFlagsArgumentError = 1100
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);

        ErrorID ID;
        ASString Message;
    };

    StringManager& GetStringManager() const { return *StringManagerRef; }
    VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

    bool IsOfType(const Value& v, const char* type_name, VMAppDomain& appDomain);
    void ThrowUninitializedError(const Error& e);

    uint64_t Header[2];
    StringManager* StringManagerRef;
    uint64_t Mid[49];
    VMAppDomain* CurrentDomain;
};

class Traits {
public:
    VM& GetVM() const { return *pVM; }

    uint64_t Header[16];
    VM* pVM;
};

class GASRefCountBase {
public:
    virtual ~GASRefCountBase();

    uint64_t RefCountAndFlags;
    void* pRCC;
    uint64_t AllocNode;
    uint64_t AllocNode2;
};

class Object : public GASRefCountBase {
public:
    Traits& GetTraits() const { return *pTraits; }
    VM& GetVM() const { return GetTraits().GetVM(); }
    StringManager& GetStringManager() const { return GetVM().GetStringManager(); }

    Traits* pTraits;
    uint64_t DynAttrs0;
    uint64_t DynAttrs1;
};

namespace Instances {
namespace fl {

class Object : public AS3::Object {
};

class RegExp : public fl::Object {
protected:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);

    ASString optionFlagsGet();

    void sourceGet(ASString& result) {
        result = GetStringManager().CreateString(Pattern);
    }

    ASString sourceGet() {
        ASString result = GetStringManager().CreateEmptyString();
        sourceGet(result);
        return result;
    }

    real_pcre* CompRegExp;
    long MatchOffset;
    long MatchLength;
    String Pattern;
    bool IsGlobal;
    long LastIndex;
    int OptionFlags;
    bool HasNamedGroups;
};

}  // namespace fl
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 0x142170770
void Scaleform::GFx::AS3::Instances::fl::RegExp::AS3Constructor(
    unsigned int argc,
    const Value* argv) {
    if (argc >= 1 && !argv[0].IsNullOrUndefined()) {
        VM& vm = GetVM();
    StringManager& sm = vm.GetStringManager();
    ASString src = sm.CreateEmptyString();
    ASString opt = sm.CreateEmptyString();

    if (argv[0].IsObject() && vm.IsOfType(argv[0], "RegExp", vm.GetCurrentAppDomain())) {
        RegExp* re = static_cast<RegExp*>(argv[0].GetObject());
        src = re->sourceGet();
        opt = re->optionFlagsGet();

        if (argc >= 2 && !argv[1].IsNullOrUndefined()) {
            vm.ThrowUninitializedError(VM::Error(VM::eRegExpFlagsArgumentError, vm));
            return;
        }
    } else {
        if (!argv[0].Convert2String(src)) {
            return;
        }
        if (argc >= 2 && !argv[1].IsNullOrUndefined()) {
            if (!argv[1].Convert2String(opt)) {
                return;
            }
        }
    }

    const char* s = src.ToCStr();
    const char* flags = opt.ToCStr();
    Pattern = s;

    int slashCount = 0;

    for (; *s != '\0'; ++s) {
        if (s[0] == '(' && s[1] == '?' && s[2] == 'P' && s[3] == '<') {
            HasNamedGroups = true;
        } else if (flags == NULL && *s == '/') {
            if (s == src.ToCStr() || s[-1] != '\\') {
                if (slashCount++ > 0) {
                    flags = s;
                }
            }
        }
    }

    if (flags != NULL) {
        while (char c = *flags) {
            switch (c) {
            case 'g':
                IsGlobal = true;
                break;
            case 'i':
                OptionFlags |= 1;
                break;
            case 'm':
                OptionFlags |= 2;
                break;
            case 's':
                OptionFlags |= 4;
                break;
            case 'x':
                OptionFlags |= 8;
                break;
            }
            ++flags;
        }
    }

    const char* error;
    int errorOffset;
    CompRegExp = pcre_compile(Pattern.ToCStr(), OptionFlags, &error, &errorOffset, NULL);
    }
}
}   // namespace f4m_142170770

// @f4 0x142170ae0
// Scaleform::GFx::AS3::InstanceTraits::UserDefined::AS3Constructor   as3_obj_userdefined.cpp:341
namespace f4m_142170af0 {
namespace Scaleform {

typedef uint64_t UPInt;
typedef int64_t SPInt;

class MemoryHeap;

template <class T, int SID>
struct AllocatorPagedCC {
};

template <class T, int PageShift, int PtrPoolInc, class Allocator>
class ArrayPagedBase {
public:
    static const UPInt PageSize = static_cast<UPInt>(1) << PageShift;
    static const UPInt PageMask = PageSize - 1;

    UPInt GetSize() const { return Size; }

    void PushBack(const T& val) {
        UPInt nb = Size >> PageShift;
        if (nb >= NumPages) {
            allocatePage(nb);
        }
        T* dst = &Pages[nb][Size & PageMask];
        ::new (dst) T(val);
        ++Size;
    }

private:
    void allocatePage(UPInt nb);

    MemoryHeap* pHeap;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;
};

namespace GFx {

struct ASStringNode {
    void ReleaseNode();

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    uint32_t RefCount;
    uint32_t Size;
    uint32_t HashFlags;
};

class ASString {
public:
    ~ASString() {
        pNode->Release();
    }

    ASStringNode* pNode;
};

namespace AS3 {

class VM;
class VMAbcFile;
class Traits;
class Class;
class Value;
class CallFrame;
class Object;
namespace Instances { class Function; }

namespace Classes {
class UserDefined;
}

namespace Instances {
namespace fl {
class Namespace;
class GlobalObjectScript;
}
}

namespace Abc {

struct MiInd { int32_t Ind; explicit MiInd(int32_t i) : Ind(i) {} SPInt Get() const { return Ind; } };
struct MbiInd { int32_t Ind; explicit MbiInd(int32_t i) : Ind(i) {} SPInt Get() const { return Ind; } };

class MethodInfo {
public:
    MbiInd GetMethodBodyInfoInd() const { return MbiInd(MethodBodyInfoInd); }

    uint64_t MethodHeader;
    int32_t MethodBodyInfoInd;
};

class MethodBodyInfo {
public:
    uint64_t BodyHeader0;
    uint64_t BodyHeader1;
    uint64_t BodyHeader2;
    int32_t method_info_ind;
    uint16_t max_stack;
    uint16_t init_scope_depth;
    uint16_t local_count;
};

class ClassInfo {
public:
    MiInd GetInstanceInitInd() const { return MiInd(reinterpret_cast<const int32_t*>(ClassInfoData)[6]); }
    int32_t GetStaticInitInd() const { return StaticInitInd; }

    uint64_t ClassInfoData[12];
    int32_t StaticInitInd;
};

class File {
public:
    const MethodInfo& GetMethodInfo(SPInt ind) const { return *Methods[ind]; }
    const MethodBodyInfo& GetMethodBodyInfo(UPInt ind) const { return *MethodBodies[ind]; }

    uint64_t FileHeader[28];
    MethodInfo** Methods;
    uint64_t FileMid[14];
    MethodBodyInfo** MethodBodies;
};

}  // namespace Abc

template <int STAT>
class RefCountBaseGC {
public:
    void Release() const {
        if ((RefCount & 0x3FFFFFu) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

    uint64_t GCData0;
    uint64_t GCData1;
    uint64_t GCData2;
    uint64_t GCData3;
    mutable uint32_t RefCount;
};

namespace Instances {
namespace fl {

class Namespace : public RefCountBaseGC<328> {
};

}  // namespace fl
}  // namespace Instances

template <typename T>
class SPtr {
public:
    SPtr() : pObject(NULL) {}
    explicit SPtr(T* p) : pObject(p) {}

    T* GetPtr() const { return pObject; }

    SPtr& SetPtr(T* p);

    SPtr& operator=(const SPtr& other) {
        if (&other != this) {
            if (pObject != NULL) {
                if ((reinterpret_cast<UPInt>(pObject) & 1) != 0) {
                    pObject = reinterpret_cast<T*>(reinterpret_cast<UPInt>(pObject) - 1);
                } else {
                    pObject->Release();
                }
            }
            pObject = other.pObject;
        }
        return *this;
    }

private:
    T* pObject;
};

extern "C" {
Value* AS3_Value_ctor(Value* self, Object* v);
void AS3_VM_ThrowError(VM* vm, const void* e);
}

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kVTableIndClosure = 9,
        kString = 10,
        kObject = 12,
        kFunction = 14,
        kThunkFunction = 15
    };

    union Extra {
        void* pWeakProxy;
    };

    union VU {
        struct {
            uint64_t First;
            uint64_t Second;
        } Raw;
    };

    Value() {}
    static const Value& GetUndefined();
    Value(Object* v) {
        AS3_Value_ctor(this, v);
    }
    Value(Instances::Function* v);

    bool IsUndefined() const { return GetKind() == kUndefined; }
    bool IsNull() const {
        const KindType k = GetKind();
        return ((k >= kObject && k <= kThunkFunction) || k == kString) && value.Raw.First == 0;
    }
    bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        other.AddRef();
    }

    ~Value() {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                ReleaseInternal();
            }
        }
    }

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1Fu);
    }

    bool IsWeakRef() const {
        return (Flags & 0x200u) != 0;
    }

    void AddRef() const {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                AddRefWeakRef();
            } else {
                AddRefInternal();
            }
        }
    }

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void ReleaseWeakRef();
    void ReleaseInternal();

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

class ValueStack {
public:
    void Reserve(uint16_t n);

    Value* pCurrent;
    Value* pStack;
    uint64_t Reserved0;
    uint64_t Reserved1;
};

class ValueRegisterFile {
public:
    void Reserve(uint16_t n);

    uint64_t RegData[5];
};

struct ScopeStackType {
    UPInt GetSize() const { return Size; }

    Value* Data;
    UPInt Size;
    UPInt PolicyCapacity;
    MemoryHeap* pHeap;
};

class VMAbcFile {
public:
    VM& GetVM() const { return *pVM; }
    const Abc::File& GetAbcFile() const { return *pAbcFile; }
    Abc::MbiInd GetMethodBodyInfoInd(Abc::MiInd ind) const { return GetAbcFile().GetMethodInfo(ind.Get()).GetMethodBodyInfoInd(); }

    uint64_t FileBase[5];
    VM* pVM;
    uint64_t FileMid[13];
    Abc::File* pAbcFile;
};

class CheckResult {
public:
    operator bool() const { return Result; }
    bool Result;
};

namespace Abc { class HasTraits; class ScriptInfo; }

class Traits {
    friend class Instances::fl::GlobalObjectScript;
    friend class Instances::Function;
protected:
    CheckResult SetupSlotValues(VMAbcFile& file, const Abc::HasTraits& t, Object& obj) const;
public:
    VM& GetVM() const { return *pVM; }
    const ScopeStackType& GetSavedScope() const { return SavedScope; }

    virtual void AS3Constructor(const Traits& ot, const Value& _this, unsigned argc, const Value* argv) const;
    uint64_t TraitsData[15];
    VM* pVM;
    Class* pConstructor;
    const Traits* pParent;
    void* pVTable;
    uint64_t TraitsMidA0;
    ScopeStackType SavedScope;
    uint64_t TraitsPost;
};

namespace ClassTraits {

class UserDefined : public Traits {
public:
    VMAbcFile& GetFile() const { return *pFile; }
    const Abc::ClassInfo& GetClassInfo() const { return *pClassInfo; }

    VMAbcFile* pFile;
    const Abc::ClassInfo* pClassInfo;
};

}  // namespace ClassTraits

class VM {
public:
    enum ErrorID {
        eStackOverflowError = 1023
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);

        ErrorID ID;
        ASString Message;
    };

    bool IsException() const { return HandleException; }
private:
    friend class Instances::fl::GlobalObjectScript;
    int ExecuteCode(unsigned max_stack_depth);
public:
    void AddFrame(const Value& invoker, VMAbcFile& file, Abc::MbiInd mbi_ind, const Value& _this, unsigned argc,
                  const Value* argv, bool discard_result, const ScopeStackType& saved_scope, const Traits& ot);

    void ThrowError(const Error& e) {
        AS3_VM_ThrowError(this, &e);
    }

    uint64_t VMHeader[6];
    MemoryHeap* MHeap;
    uint64_t VMMid0;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ScopeStackType ScopeStack;
    bool HandleException;
    uint8_t VMStateFlags[7];
    uint64_t VMMid1[7];
    ArrayPagedBase<CallFrame, 6, 64, AllocatorPagedCC<CallFrame, 329> > CallStack;
    uint64_t VMPost[46];
    SPtr<Instances::fl::Namespace> DefXMLNamespace;
};

class CallFrame {
public:
    CallFrame(const CallFrame& other);
    ~CallFrame();

    __forceinline CallFrame(
        const Value& invoker,
        VM& vm,
        VMAbcFile& file,
        Abc::MbiInd mbi_ind,
        bool discard_result,
        const ScopeStackType& saved_scope,
        const Traits* ot)
        : DiscardResult(discard_result)
        , ACopy(false)
        , ScopeStackBaseInd(vm.ScopeStack.GetSize())
        , CP(NULL)
        , pRegisterFile(&vm.RegisterFile)
        , pHeap(vm.MHeap)
        , pFile(&file)
        , MBIInd(mbi_ind.Ind)
        , pSavedScope(&saved_scope)
        , OriginationTraits(ot)
        , pScopeStack(&vm.ScopeStack)
        , DefXMLNamespace()
        , Invoker(invoker) {
    }

    __forceinline void InitStackAndNamespace(VM& vm) {
        ValueStack& opStack = vm.OpStack;
        PrevFirstStackPos = opStack.pCurrent;
        PrevInitialStackPos = opStack.pStack;

        const Abc::MethodBodyInfo& mbi = pFile->GetAbcFile().GetMethodBodyInfo(static_cast<SPInt>(MBIInd));
        opStack.Reserve(static_cast<uint16_t>(mbi.max_stack + 1));
        pRegisterFile->Reserve(mbi.local_count);

        SPtr<Instances::fl::Namespace>& vm_ns = pFile->GetVM().DefXMLNamespace;
        if (vm_ns.GetPtr() != NULL) {
            DefXMLNamespace.SetPtr(vm_ns.GetPtr());
            vm_ns = SPtr<Instances::fl::Namespace>(NULL);
        }
    }

    void SetACopy() { ACopy = true; }

private:
    friend class VM;

    void SetupRegisters(
        const Abc::MethodInfo& mi,
        const Value& _this,
        unsigned int argc,
        const Value* argv);

    bool DiscardResult;
    bool ACopy;
    UPInt ScopeStackBaseInd;
    const uint8_t* CP;
    ValueRegisterFile* pRegisterFile;
    MemoryHeap* pHeap;
    VMAbcFile* pFile;
    int32_t MBIInd;
    const ScopeStackType* pSavedScope;
    const Traits* OriginationTraits;
    ScopeStackType* pScopeStack;
    Value* PrevFirstStackPos;
    SPtr<Instances::fl::Namespace> DefXMLNamespace;
    Value* PrevInitialStackPos;
    Value Invoker;
};

class GASRefCountBase {
public:
    virtual ~GASRefCountBase();

    uint64_t RefCountAndFlags;
    void* pRCC;
    uint64_t AllocNode;
    mutable uint32_t RefCount;
    uint32_t RefCountExtra;

    void AddRef() const { RefCount = (RefCount + 1) & 0x8fbfffffu; }
};

class Object : public GASRefCountBase {
public:
    Traits& GetTraits() const { return *pTraits; }

    Traits* pTraits;
    uint64_t DynAttrs0;
    uint64_t DynAttrs1;
};

class Class : public Object {
public:
    uint64_t ClassData[2];
};

namespace Abc {
class HasTraits {
public:
    uint64_t HasTraitsData[3];
};
class ScriptInfo : public HasTraits {
public:
    int32_t GetMethodInfoInd() const { return MethodInfoInd; }
    int32_t MethodInfoInd;
};
}  // namespace Abc

namespace InstanceTraits {
class CTraits : public Traits {
public:
    uint64_t CTraitsData[4];
};
class Function : public CTraits {
public:
    int32_t GetMethodInfoInd() const { return MethodInfoInd; }
    VMAbcFile& GetFile() const { return *pFile; }
    const Traits& GetOriginationTraits() const { return pOrigination->GetTraits(); }

    int32_t MethodInfoInd;
    VMAbcFile* pFile;
    Object* pOrigination;
};
}  // namespace InstanceTraits

namespace Instances {
class FunctionBase : public Object {
public:
    uint64_t FunctionBaseData;
    virtual void Execute(const Value& _this, unsigned argc, const Value* argv, bool discard_result);
};
class Function : public FunctionBase {
public:
    virtual void Execute(const Value& _this, unsigned argc, const Value* argv, bool discard_result);
    InstanceTraits::Function& GetFunctionTraits() const { return static_cast<InstanceTraits::Function&>(GetTraits()); }

    ScopeStackType StoredScopeStack;
};
}  // namespace Instances

namespace InstanceTraits {
namespace fl {
class GlobalObjectScript : public CTraits {
public:
    VMAbcFile& GetFile() const { return *pFile; }
    VMAbcFile* pFile;
};
}  // namespace fl
}  // namespace InstanceTraits

namespace Instances {
namespace fl {
class GlobalObject : public Object {
public:
    virtual void vf01(); virtual void vf02(); virtual void vf03(); virtual void vf04(); virtual void vf05();
    virtual void vf06(); virtual void vf07(); virtual void vf08(); virtual void vf09(); virtual void vf10();
    virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
};
class GlobalObjectScript : public GlobalObject {
public:
    virtual void Execute();
    VMAbcFile& GetFile() const { return static_cast<InstanceTraits::fl::GlobalObjectScript&>(GetTraits()).GetFile(); }
    void InitOnDemand() {
        if (!Initialized) {
            Execute();
            if (!GetTraits().GetVM().IsException())
                GetTraits().GetVM().ExecuteCode(1);
        }
    }

    bool Initialized;
};
}  // namespace fl
}  // namespace Instances

namespace InstanceTraits {
class RTraits : public Traits {
public:
    uint64_t RTraitsData;
};
class UserDefined : public RTraits {
public:
    virtual void AS3Constructor(const Traits& ot, const Value& _this, unsigned argc, const Value* argv) const;
    VMAbcFile& GetFile() const { Script.GetPtr()->InitOnDemand(); return Script.GetPtr()->GetFile(); }
    const Abc::ClassInfo& GetClassInfo() const { return class_info; }

    SPtr<Instances::fl::GlobalObjectScript> Script;
    const Abc::ClassInfo& class_info;
};
}  // namespace InstanceTraits

inline Value::Value(Instances::Function* v) : Flags(kFunction) {
    Bonus.pWeakProxy = NULL;
    value.Raw.First = reinterpret_cast<uint64_t>(v);
    v->AddRef();
}

__forceinline void VM::AddFrame(const Value& invoker, VMAbcFile& file, Abc::MbiInd mbi_ind, const Value& _this, unsigned argc,
                                const Value* argv, bool discard_result, const ScopeStackType& saved_scope, const Traits& ot) {
    if (CallStack.GetSize() == 128) {
        ThrowError(VM::Error(VM::eStackOverflowError, *this));
    } else {
        CallFrame cf(invoker, file.GetVM(), file, mbi_ind, discard_result, saved_scope, &ot);
        cf.InitStackAndNamespace(file.GetVM());
        const Abc::File& abc = file.GetAbcFile();
        const Abc::MethodBodyInfo& mbi = abc.GetMethodBodyInfo(mbi_ind.Get());
        cf.SetupRegisters(abc.GetMethodInfo(mbi.method_info_ind), _this, argc, argv);

        if (IsException()) {
            cf.SetACopy();
        } else {
            CallStack.PushBack(cf);
        }
    }
}
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 0x142170af0
void Scaleform::GFx::AS3::InstanceTraits::UserDefined::AS3Constructor(const Traits& ot, const Value& _this, unsigned argc, const Value* argv) const {
    const Abc::MbiInd mbi_ind = GetFile().GetMethodBodyInfoInd(GetClassInfo().GetInstanceInitInd());
    const Traits& parent = *ot.pParent;
    GetVM().AddFrame(Value::GetUndefined(), GetFile(), mbi_ind, _this, argc, argv, true, parent.GetSavedScope(), parent);
}
}   // namespace f4m_142170af0

// @f4 0x142171880
// Scaleform::GFx::AS3::Instances::fl::XML::AS3attribute   as3_obj_xml.cpp:3552
namespace f4m_142171890 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned long UInt32;

    typedef __int64 SPInt;

    namespace Alg
    {
        template <class T>
        inline T Min(T a, T b) { return (a < b) ? a : b; }
    }

    class StringDataPtr
    {
    public:
        StringDataPtr(const char* pstr, UPInt sz) : pStr(pstr), Size(sz) {}

        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }
        SPInt FindLastChar(char c, UPInt initialPos = ~UPInt(0)) const;
        StringDataPtr GetTrimLeft(UPInt size) const
        {
            const UPInt lsize = Alg::Min(Size, size);
            return StringDataPtr(pStr + lsize, Size - lsize);
        }

        const char* pStr;
        UPInt Size;
    };

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        enum AddRefType { AddRef };
        Pickable(T* p, AddRefType) : pV(p)
        {
            if (pV)
                pV->AddRef();
        }
        T* GetPtr() const { return pV; }

        T* pV;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASConstString
        {
        public:
            ASConstString(ASStringNode* pnode) : pNode(pnode) {}

            UPInt GetSize() const { return pNode->Size; }
            bool IsEmpty() const { return GetSize() == 0; }
            const char* ToCStr() const { return pNode->pData; }
            ASStringNode* SubstringNode(int start, int end) const;

            ASStringNode* pNode;
        };

        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* pnode) : ASConstString(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : ASConstString(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASString Substring(int start, int end) const { return ASString(SubstringNode(start, end)); }
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, UInt32 stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, UInt32 stringFlags = 0) { return ASString(CreateConstStringNode(pstr, length, stringFlags)); }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
        };

        namespace AS3
        {
            // GC ref-counted base: the count shares its dword with GC flag bits
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF,
                    Mask_Flags = 0x70400000
                };

                void AddRef()
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }
                void Release()
                {
                    if ((RefCount & Mask_RefCount) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;

            public:
                void* unk00[4];
                unsigned RefCount;
            };

            // AS3 smart pointer: a set low bit marks a pointer that holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }

                SPtr& operator=(Pickable<T> v);
                // SPtr<T>::SetPtr: the symbol map only names the identical-code-folded SPtr<GASRefCountBase> copy
                SPtr& AS3_SPtr_SetPtr_2(T* p);
                SPtr& operator=(T* p) { return AS3_SPtr_SetPtr_2(p); }
                SPtr& SetPtr(T* p);
                SPtr& Pick(T* p)
                {
                    if (p != pObject)
                    {
                        Release();
                        pObject = p;
                    }
                    return *this;
                }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            class NamespaceSet : public GASRefCountBase
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace : public GASRefCountBase
                    {
                    };
                }
            }

            class Traits
            {
            public:
                // Traits flag bit 5 clear: an instance (not a class) traits
                bool IsInstanceTraits() const { return ((unsigned char)~(unsigned char)((unsigned __int64)Flags >> 5) & 1) != 0; }
                enum { Traits_QName = 12 };
                int GetTraitsType() const { return TraitsType; }

                void* unk00[14];
                __int64 Flags;
                int TraitsType;
            };

            // stand-in: only the traits pointer is reached here
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }

                void* unk00[5];
                Traits* pTraits;
            };

            struct WeakProxy
            {
                int RefCount;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kString = 10,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15
                };

                Value() : Flags(kUndefined), Bonus() {}

                static const Value& GetUndefined();

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsString() const { return GetKind() == kString; }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsObject() const { return GetKind() >= kObject && GetKind() <= kThunkFunction; }
                bool IsNull() const { return (IsObject() || IsString()) && value.VS.p1 == 0; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                // object-kind test written as a switch (compiles to add eax,-0xc)
                bool IsObjectKind() const
                {
                    switch (GetKind())
                    {
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        return true;
                    default:
                        return false;
                    }
                }
                Object* GetObject() const { return (Object*)value.VS.p1; }
                void AssignUnsafe(const Value& other);
                // copies other without an AddRef; other is left as is
                void PickUnsafe(const Value& other)
                {
                    Flags = other.Flags;
                    Bonus = other.Bonus;
                    value = other.value;
                }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                void Release()
                {
                    if (IsWeakRef())
                    {
                        WeakProxy* p = Bonus.pWeakProxy;
                        if (--p->RefCount == 0)
                            Scaleform_Memory_pGlobalHeap->Free(p);
                        Flags &= ~(0x1Fu | 0x200u);
                        Bonus.pWeakProxy = 0;
                        value.VS.p1 = 0;
                        value.VS.p2 = 0;
                    }
                    else
                        ReleaseInternal();
                }
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }
                void ReleaseIfRefCounted()
                {
                    if (IsRefCounted())
                        Release();
                }

            private:
                void ReleaseInternal();
                void ReleaseWeakRef();

            public:
                const ASString& AsString() const { return reinterpret_cast<const ASString&>(value.VS.p1); }
                __declspec(noalias) void Assign(const ASString& v);
                Value& operator=(const ASString& v)
                {
                    Assign(v);
                    return *this;
                }

                unsigned Flags;
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                    void* pPtr;
                } Bonus;
                union
                {
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                } value;
            };
        }
    }
}

// Value::GetUndefined()::v, its init guard and its atexit destructor thunk (unnamed in the symbol map)
extern Scaleform::GFx::AS3::Value v_f;
extern unsigned int DAT_146577d28;
void __cdecl GetUndefined_2_destroy_v();

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            inline const Value& Value::GetUndefined()
            {
                if (!(DAT_146577d28 & 1))
                {
                    DAT_146577d28 |= 1;
                    ::new (&v_f) Value();
                    atexit(GetUndefined_2_destroy_v);
                }
                return v_f;
            }

            namespace Abc
            {
                enum NamespaceKind
                {
                    NS_Public = 0
                };

                enum MultinameKind
                {
                    MN_QName = 0,
                    MN_RTNS = 2,
                    MN_RTName = 4,
                    // set when the name was written with a leading '@'
                    MN_Attr = 8
                };
            }

            namespace InstanceTraits
            {
                namespace fl
                {
                    class Namespace
                    {
                    public:
                        Pickable<Instances::fl::Namespace> MakeInternedInstance(Abc::NamespaceKind kind, const ASString& uri, const Value& prefix);
                    };
                }
            }

            namespace ClassTraits
            {
                namespace fl
                {
                    // stand-in: only the instance traits pointer is reached here
                    class Namespace
                    {
                    public:
                        InstanceTraits::fl::Namespace& GetInstanceTraits() const { return *ITraits; }

                        void* unk00[25];
                        InstanceTraits::fl::Namespace* ITraits;
                    };
                }
            }

            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            struct TypeInfo
            {
                void* unk00[2];
                const char* Name;
                const char* PkgName;
            };

            class VMAppDomain;
            class Multiname;

            namespace ClassTraits
            {
                class Traits;
            }

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.pObject; }
                ClassTraits::fl::Namespace& GetClassTraitsNamespace() const { return *TraitsNamespace.pObject; }
                Pickable<Instances::fl::Namespace> MakeInternedNamespace(Abc::NamespaceKind kind, const ASString& uri) const;
                const ClassTraits::Traits* Resolve2ClassTraits(const Multiname& mn, VMAppDomain& appDomain);
                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

                enum ErrorID
                {
                    eInvalidArgumentError = 1508
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                bool IsException() const { return HandleException; }
                // ThrowRangeError and friends are folded into this name in the symbol map
                void ThrowUninitializedError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[18];
                bool HandleException;
                void* unkb0[30];
                VMAppDomain* CurrentDomain;
                SPtr<Instances::fl::Namespace> PublicNamespace;
                void* unk1b0[6];
                SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
            };

            inline Pickable<Instances::fl::Namespace> MakePickable(Instances::fl::Namespace* p)
            {
                if (p)
                    p->AddRef();
                return Pickable<Instances::fl::Namespace>(p);
            }

            inline Pickable<Instances::fl::Namespace> VM::MakeInternedNamespace(Abc::NamespaceKind kind, const ASString& uri) const
            {
                if (uri.IsEmpty())
                    return Pickable<Instances::fl::Namespace>(&GetPublicNamespace(), Pickable<Instances::fl::Namespace>::AddRef);
                InstanceTraits::fl::Namespace& itr = GetClassTraitsNamespace().GetInstanceTraits();
                return itr.MakeInternedInstance(kind, uri, Value::GetUndefined());
            }

            namespace Abc
            {
                class Multiname
                {
                public:
                    int GetKind() const { return Kind; }
                    int GetNameInd() const { return NameIndex; }
                    int GetNamespaceInd() const { return NamespaceIndex; }
                    bool IsAnyType() const { return Kind == MN_QName && NameIndex == 0 && NamespaceIndex == 0; }

                    int NamespaceIndex;
                    int NamespaceSetIndex;
                    int NameIndex;
                    int Kind;
                };
            }

            // stand-in: the value stack keeps a pointer to its top value
            class VSBase
            {
            public:
                Value& Top() const { return *pCurrent; }
                __forceinline void PopBack()
                {
                    Top().ReleaseIfRefCounted();
                    --pCurrent;
                }
                // drops the top without releasing it (its reference was picked)
                __forceinline void Drop() { --pCurrent; }

                Value* pCurrent;
            };

            namespace Instances
            {
                namespace fl
                {
                    // stand-in: only the local name and the namespace are reached here
                    class QName : public AS3::Object
                    {
                    public:
                        const ASString& GetLocalName() const { return LocalName; }
                        Namespace* GetNamespace() const { return pNamespace; }

                        void* unk30[2];
                        ASString LocalName;
                        Namespace* pNamespace;
                    };
                }
            }

            class VMFile
            {
            public:
                ASString GetInternedString(UPInt ind);
                Instances::fl::Namespace& GetInternedNamespace(UPInt ind);
                NamespaceSet& GetInternedNamespaceSet(UPInt ind);
            };

            class Multiname
            {
            public:
                Multiname(VM& vm, const Value& v);
                void PickRTNameUnsafe(VSBase& vs);

                __forceinline void PostProcessName()
                {
                    if (Name.IsString())
                    {
                        const ASString str = Name.AsString();
                        if (!str.IsEmpty() && str.ToCStr()[0] == '@')
                        {
                            Kind |= Abc::MN_Attr;
                            ASStringNode* node = str.SubstringNode(1, (int)str.GetSize());
                            node->AddRef();
                            {
                                ASStringNode* view = node;
                                Name.Assign(reinterpret_cast<const ASString&>(view));
                            }
                            node->Release();
                        }
                    }
                }

                int Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            inline bool IsQNameObject(const Value& v)
            {
                return v.IsObjectKind() && v.GetObject() && v.GetObject()->GetTraits().GetTraitsType() == Traits::Traits_QName &&
                       v.GetObject()->GetTraits().IsInstanceTraits();
            }


            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            // stand-in: traits keep the VM pointer at 0x80
            class TraitsVM
            {
            public:
                VM& GetVM() const { return *pVM; }

                void* unk00[16];
                VM* pVM;
            };

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;

                    // stand-in: vtable slot 54 collects the matching attributes into a list
                    class XML
                    {
                    public:
                        virtual void vf00();
                        virtual void vf08();
                        virtual void vf10();
                        virtual void vf18();
                        virtual void vf20();
                        virtual void vf28();
                        virtual void vf30();
                        virtual void vf38();
                        virtual void vf40();
                        virtual void vf48();
                        virtual void vf50();
                        virtual void vf58();
                        virtual void vf60();
                        virtual void vf68();
                        virtual void vf70();
                        virtual void vf78();
                        virtual void vf80();
                        virtual void vf88();
                        virtual void vf90();
                        virtual void vf98();
                        virtual void vfa0();
                        virtual void vfa8();
                        virtual void vfb0();
                        virtual void vfb8();
                        virtual void vfc0();
                        virtual void vfc8();
                        virtual void vfd0();
                        virtual void vfd8();
                        virtual void vfe0();
                        virtual void vfe8();
                        virtual void vff0();
                        virtual void vff8();
                        virtual void vf100();
                        virtual void vf108();
                        virtual void vf110();
                        virtual void vf118();
                        virtual void vf120();
                        virtual void vf128();
                        virtual void vf130();
                        virtual void vf138();
                        virtual void vf140();
                        virtual void vf148();
                        virtual void vf150();
                        virtual void vf158();
                        virtual void vf160();
                        virtual void vf168();
                        virtual void vf170();
                        virtual void vf178();
                        virtual void vf180();
                        virtual void vf188();
                        virtual void vf190();
                        virtual void vf198();
                        virtual void vf1a0();
                        virtual void vf1a8();
                        virtual CheckResult GetAttributes(const Multiname& prop_name, XMLList* list);

                        VM& GetVM() const { return pTraits->GetVM(); }
                        Pickable<XMLList> MakeXMLListInstance(const Multiname& prop_name);
                        void AS3attribute(SPtr<XMLList>& result, const Value& arg);

                        void* unk08[4];
                        TraitsVM* pTraits;
                    };
                }
            }

            // src: PC_PDB_2019 0x142171890
            void Instances::fl::XML::AS3attribute(SPtr<XMLList>& result, const Value& arg)
            {
                VM& vm = GetVM();
                if (arg.IsNullOrUndefined())
                    return vm.ThrowUninitializedError(VM::Error(VM::eInvalidArgumentError, vm));

                Multiname mn(vm, arg);
                mn.Kind |= Abc::MN_Attr;
                if (vm.IsException())
                    return;

                result = MakeXMLListInstance(mn);
                GetAttributes(mn, result.pObject);
            }
        }
    }
}
}   // namespace f4m_142171890

// @f4 0x1421719f0
// Scaleform::GFx::AS3::Instances::fl::XMLList::AS3attribute   as3_obj_xmllist.cpp:229
namespace f4m_142171a00 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

class MemoryHeap;
struct ArrayDefaultPolicy { UPInt Capacity; };

template<class T> class Pickable
{
public:
    Pickable(T* p) : pV(p) {}
private:
    T* pV;
};

template<class T, int SID, class SizePolicy> class ArrayLH
{
public:
    UPInt GetSize() const { return Data.Size; }
    T& operator[](UPInt index) { return Data.Data[index]; }
private:
    struct ArrayData
    {
        T* Data;
        UPInt Size;
        SizePolicy Policy;
    } Data;
};

namespace GFx {

struct ASStringNode
{
    const char* pData;
    class ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;

    void ReleaseNode();
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASConstString
{
public:
    ~ASConstString() { pNode->Release(); }
    ASStringNode* pNode;
};
class ASString : public ASConstString {};

namespace AS3 {

template<int Stat> class RefCountCollector;

template<int Stat> class RefCountBaseGC
{
public:
    enum { Mask_RefCount = 0x3FFFFF };

    void Release()
    {
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    void* pVtbl;                        // virtual table, slots declared in the derived classes
    RefCountCollector<Stat>* pCollector;
    RefCountBaseGC* pNext;
    RefCountBaseGC* pPrev;
    unsigned RefCount;
};

typedef RefCountBaseGC<328> GASRefCountBase;

template<class T> class SPtr
{
public:
    ~SPtr()
    {
        if (pObject && (reinterpret_cast<UPInt>(pObject) & 1) == 0)
            pObject->Release();
    }

    SPtr& operator=(Pickable<T> other);

    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }

    T* pObject;
};

class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kNamespace = 9,
        kFunction = 10,
        kObject = 12,
        kClass = 13,
        kThunkFunction = 14,
        kVTableIndFunction = 15
    };
    enum { kKindMask = 0x1f };

    ~Value()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    KindType GetKind() const { return (KindType)(Flags & kKindMask); }
    bool IsUndefined() const { return GetKind() == kUndefined; }
    bool IsNullable() const
    {
        KindType k = GetKind();
        return (k >= kObject && k <= kVTableIndFunction) || k == kFunction;
    }
    bool IsNull() const { return IsNullable() && value.VObj == 0; }
    bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

private:
    void ReleaseWeakRef();
    void ReleaseInternal();

    unsigned long Flags;
    union Extra { void* pWeakProxy; } Bonus;
    struct VU
    {
        void* VObj;
        void* pExtra;  // second word, meaning unknown here
    } value;
};

class VM;

namespace Instances { namespace fl {
class Namespace : public GASRefCountBase {};
}}

class Multiname
{
public:
    Multiname(VM& vm, const Value& v);

    void SetAttr() { Kind |= 8; }  // attribute bit of the name kind

private:
    int Kind;
    SPtr<Instances::fl::Namespace> Obj;
    Value Name;
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

private:
    void* pVtbl;                    // virtual table, not used here
    unsigned __int64 uiUnknown08;   // meaning unknown
    unsigned __int64 uiUnknown10;   // meaning unknown
    unsigned __int64 uiUnknown18;   // meaning unknown
    unsigned __int64 uiUnknown20;   // meaning unknown
    unsigned __int64 uiUnknown28;   // meaning unknown
    unsigned __int64 uiUnknown30;   // meaning unknown
    unsigned __int64 uiUnknown38;   // meaning unknown
    unsigned __int64 uiUnknown40;   // meaning unknown
    unsigned __int64 uiUnknown48;   // meaning unknown
    unsigned __int64 uiUnknown50;   // meaning unknown
    unsigned __int64 FirstOwnSlotInd;
    unsigned __int64 FixedValueSlotNumber;
    unsigned int MemSize;
    __int64 Flags;
    int TraitsType;
    VM* pVM;
};

class VM
{
public:
    enum ErrorID
    {
        eInvalidArgumentError = 1508   // reasoned name from the AS3 error list: invalid argument value
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        ErrorID ID;
        ASString Message;
    };

    bool IsException() const { return HandleException; }
    void ThrowUninitializedError(const Error& e);

    virtual ~VM();

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    class StringManager* pStringManagerRef;  // a reference in the real class
    void* GC;                                // GCGuard, meaning unknown here
    class FlashUI* pUI;                      // a reference in the real class
    int InInitializer;
    MemoryHeap* MHeap;
    void* XMLSupport_;
    struct ValueStack
    {
        Value* pCurrent;
        unsigned __int64 uiUnknown08;  // meaning unknown
        unsigned __int64 uiUnknown10;  // meaning unknown
        unsigned __int64 uiUnknown18;  // meaning unknown
    } OpStack;
    struct ValueRegisterFile
    {
        unsigned __int64 uiUnknown00;  // meaning unknown
        unsigned __int64 uiUnknown08;  // meaning unknown
        unsigned __int64 uiUnknown10;  // meaning unknown
        unsigned __int64 uiUnknown18;  // meaning unknown
        unsigned __int64 uiUnknown20;  // meaning unknown
    } RegisterFile;
    struct ValueArrayDH
    {
        Value* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
        MemoryHeap* pHeap;
    } ScopeStack;
    bool HandleException;
};

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }
private:
    bool Result;
};

class Object : public GASRefCountBase
{
public:
    VM& GetVM() const { return pTraits->GetVM(); }

private:
    Traits* pTraits;
    void* pDynamicAttributeTable;
    void* pUserData;
};

namespace Instances { namespace fl {

class XMLList;

class XML : public Object
{
public:
    // Slots 0 to 53 are placeholders, not used here.
    virtual void UnknownVirtual000();
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual028();
    virtual void UnknownVirtual030();
    virtual void UnknownVirtual038();
    virtual void UnknownVirtual040();
    virtual void UnknownVirtual048();
    virtual void UnknownVirtual050();
    virtual void UnknownVirtual058();
    virtual void UnknownVirtual060();
    virtual void UnknownVirtual068();
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual078();
    virtual void UnknownVirtual080();
    virtual void UnknownVirtual088();
    virtual void UnknownVirtual090();
    virtual void UnknownVirtual098();
    virtual void UnknownVirtual0A0();
    virtual void UnknownVirtual0A8();
    virtual void UnknownVirtual0B0();
    virtual void UnknownVirtual0B8();
    virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8();
    virtual void UnknownVirtual0D0();
    virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8();
    virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8();
    virtual CheckResult GetProperty(const Multiname& prop_name, XMLList& list);
};

class XMLList : public Object
{
public:
    void AS3attribute(SPtr<XMLList>& result, const Value& arg);
    Pickable<XMLList> MakeInstance(const Multiname& prop_name);

private:
    SPtr<Object> TargetObject;
    ASStringNode* TargetProperty;
    SPtr<Namespace> TargetNamespace;
    ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> List;
};

// src: PC_PDB_2019 0x142171a00
void XMLList::AS3attribute(SPtr<XMLList>& result, const Value& arg)
{
    VM& vm = GetVM();

    if (arg.IsNullOrUndefined())
        return vm.ThrowUninitializedError(VM::Error(VM::eInvalidArgumentError, vm));

    Multiname prop_name(vm, arg);
    prop_name.SetAttr();
    if (vm.IsException())
        return;

    result = MakeInstance(prop_name);

    const UPInt size = List.GetSize();
    for (UPInt i = 0; i < size; ++i)
    {
        if (!List[i]->GetProperty(prop_name, *result))
            return;
    }
}

}} // namespace Instances::fl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142171a00

// @f4 0x142171c40
// Scaleform::GFx::AS3::Instances::fl::XMLList::AS3attributes   as3_obj_xmllist.cpp:257
namespace f4m_142171c50 {
// Scaleform::GFx::AS3::Instances::fl::XMLList vftable (unnamed in the symbol map)
extern const void* const DAT_142ec25a0[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }

        T* pV;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASStringNode* GetNode() const { return pNode; }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASString CreateEmptyString() { return ASString(&EmptyStringNode); }
            ASString GetNullString() { return ASString(&NullStringNode); }

            void* unk00[8];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };
    }

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        ArrayData() : ArrayDataBase<T, Allocator, SizePolicy>() {}

        void Append(const T* const other, UPInt count);
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        const T& operator[](UPInt index) const { return Data.Data[index]; }
        const T* GetDataPtr() const { return Data.Data; }
        void Append(const T* other, UPInt count) { Data.Append(other, count); }

        ArrayLH() : Data() {}

        ArrayData<T, AllocatorLH<T, SID>, SizePolicy> Data;
    };

    namespace GFx
    {
        namespace AS3
        {
            // GC ref-counted base: the count shares its dword with GC flag bits
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF
                };

                void Release()
                {
                    if ((RefCount & Mask_RefCount) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;

            public:
                const void* const* vfptr;
                void* unk08[3];
                unsigned RefCount;
            };

            // AS3 smart pointer: a set low bit marks a pointer that holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }

                SPtr& SetPtr(T* p);
                SPtr& operator=(const Pickable<T>& v)
                {
                    if (v.GetPtr() != pObject)
                    {
                        Release();
                        pObject = v.GetPtr();
                    }
                    return *this;
                }
                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            class StringManager
            {
            public:
                ASStringManager* GetStringManager() const { return pStringManager; }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace : public RefCountBaseGC<328>
                    {
                    };
                }
            }

            namespace InstanceTraits
            {
                class Traits;
            }

            class XMLSupport
            {
            public:
                virtual void vf00();
                virtual void vf08();
                virtual void vf10();
                virtual void vf18();
                virtual void vf20();
                virtual void vf28();
                virtual void vf30();
                virtual void vf38();
                virtual void vf40();
                virtual void vf48();
                virtual void vf50();
                virtual void vf58();
                virtual InstanceTraits::Traits& GetITraitsXMLList() const;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.pObject; }
                XMLSupport& GetXMLSupport() const { return *pXMLSupport; }

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[4];
                XMLSupport* pXMLSupport;
                void* unk40[45];
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            // stand-in: traits keep the VM pointer at 0x80
            class Traits
            {
            public:
                void* Alloc() const;
                VM& GetVM() const { return *pVM; }

                void* unk00[16];
                VM* pVM;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            // stand-in: the instance base; its constructor is out of line and the
            // derived constructor stores its own vftable by hand
            class Instance : public RefCountBaseGC<328>
            {
            public:
                Instance(InstanceTraits::Traits& t);

                InstanceTraits::Traits& GetInstanceTraits() const { return *pTraits; }
                VM& GetVM() const { return pTraits->GetVM(); }

                InstanceTraits::Traits* pTraits;
                void* unk30[2];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    public:
                        Object(InstanceTraits::Traits& t) : Instance(t) {}
                        // the derived class passes its vftable (unnamed in the symbol map)
                        Object(InstanceTraits::Traits& t, const void* const* vt) : Instance(t) { vfptr = vt; }
                    };

                    class XMLList;

                    // stand-in: vtable slot 26 returns the node kind
                    class XML
                    {
                    public:
                        enum Kind
                        {
                            kElement = 1
                        };

                        virtual void vf000();
                        virtual void vf008();
                        virtual void vf010();
                        virtual void vf018();
                        virtual void vf020();
                        virtual void vf028();
                        virtual void vf030();
                        virtual void vf038();
                        virtual void vf040();
                        virtual void vf048();
                        virtual void vf050();
                        virtual void vf058();
                        virtual void vf060();
                        virtual void vf068();
                        virtual void vf070();
                        virtual void vf078();
                        virtual void vf080();
                        virtual void vf088();
                        virtual void vf090();
                        virtual void vf098();
                        virtual void vf0a0();
                        virtual void vf0a8();
                        virtual void vf0b0();
                        virtual void vf0b8();
                        virtual void vf0c0();
                        virtual void vf0c8();
                        virtual Kind GetKind() const;
                        virtual void vf0d8();
                        virtual void vf0e0();
                        virtual void vf0e8();
                        virtual void vf0f0();
                        virtual void vf0f8();
                        virtual void vf100();
                        virtual void vf108();
                        virtual void vf110();
                        virtual void vf118();
                        virtual void CollectChildren(XMLList* list, int kind, const ASString* name);
                        virtual void vf128();
                        virtual void vf130();
                        virtual void vf138();
                        virtual void vf140();
                        virtual void vf148();
                        virtual void vf150();
                        virtual void vf158();
                        virtual void CollectAttributes(XMLList* list);

                        VM& GetVM() const { return pTraits->GetVM(); }

                        void* unk08[4];
                        Traits* pTraits;

                    };

                    class XMLList : public Object
                    {
                    public:
                        XMLList(InstanceTraits::Traits& t) : Object(t, DAT_142ec25a0), TargetProperty(0)
                        {
                        }

                        void SetTargetProperty(const ASString& tprop)
                        {
                            if (TargetProperty)
                                TargetProperty->Release();
                            TargetProperty = tprop.GetNode();
                            TargetProperty->AddRef();
                        }

                        static Pickable<XMLList> MakeInstance(InstanceTraits::Traits& t, Object& tobj, const ASString& tprop, Namespace& tns)
                        {
                            XMLList* p = new (t.Alloc()) XMLList(t);
                            p->TargetObject.SetPtr(&tobj);
                            p->SetTargetProperty(tprop);
                            p->TargetNamespace.SetPtr(&tns);
                            return Pickable<XMLList>(p);
                        }

                        static Pickable<XMLList> MakeInstance(InstanceTraits::Traits& t)
                        {
                            return Pickable<XMLList>(new (t.Alloc()) XMLList(t));
                        }

                        void AS3attributes(SPtr<XMLList>& result);

                        Pickable<XMLList> MakeList(InstanceTraits::Traits& itr)
                        {
                            if (TargetNamespace.GetPtr() && TargetObject.GetPtr() && TargetProperty)
                                return MakeInstance(itr, *TargetObject.GetPtr(), ASString(TargetProperty), *TargetNamespace.GetPtr());
                            return MakeInstance(itr);
                        }

                        SPtr<Object> TargetObject;
                        ASStringNode* TargetProperty;
                        SPtr<Namespace> TargetNamespace;
                        ArrayLH<SPtr<XML> > List;
                    };

                    // src: PC_PDB_2019 0x142171c50
                    void XMLList::AS3attributes(SPtr<XMLList>& result)
                    {
                        InstanceTraits::Traits& itr = GetInstanceTraits();
                        Pickable<XMLList> list = MakeList(itr);
                        result = list;

                        const UPInt size = List.GetSize();
                        for (UPInt i = 0; i < size; ++i)
                            List[i]->CollectAttributes(list.GetPtr());
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142171c50

// @f4 0x142171de0
// Scaleform::GFx::AS3::InstanceTraits::fl::String::AS3charAt   as3_obj_string.cpp:289
namespace f4m_142171df0 {
// src: PC_PDB_2019 0x142171df0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            uint8_t unknown000[0x18];
            unsigned long RefCount;
            uint8_t unknown01c[0x8];
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, GetLength, GetCharAt, AppendCharNode)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            unsigned int GetLength() const;
            unsigned long GetCharAt(unsigned int index) const;
            ASStringNode* AppendCharNode(unsigned long ch) const;
        };

        // src: PDB 1.10.155 (base, constructor, destructor, AppendChar, operator=, AssignNode)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node)
            {
                pNode = node;
                pNode->AddRef();
            }
            ~ASString() { pNode->Release(); }

            ASString AppendChar(unsigned long ch) const { return ASString(AppendCharNode(ch)); }
            void operator=(const ASString& other) { AssignNode(other.pNode); }

        private:
            void AssignNode(ASStringNode* node)
            {
                node->AddRef();
                pNode->Release();
                pNode = node;
            }
        };

        // src: PDB 1.10.155 (member, GetEmptyStringNode)
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }

            uint8_t unknown000[0x40];
            ASStringNode EmptyStringNode;
        };

        // src: PDB 1.10.155 (members, CreateEmptyString)
        template <class Kind, int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateEmptyString() const { return ASString(pStringManager->GetEmptyStringNode()); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            enum BuiltinType
            {
            };

            // src: PDB 1.10.155 (base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            struct ThunkInfo;

            // src: PDB 1.10.155 (member, constructor, destructor, conversion)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}

                operator bool() const { return Result; }

                bool Result;
            };

            // src: PDB 1.10.155 (Number, conversions, Assign, operator=, layout)
            class Value
            {
            public:
                typedef double Number;

                CheckResult Convert2String(ASString& result) const;
                CheckResult Convert2Number(Number& result) const;

                void Assign(const ASString& v);
                Value& operator=(const ASString& v)
                {
                    Assign(v);
                    return *this;
                }

                uint8_t unknown000[0x20];
            };

            // src: PDB 1.10.155 (member, GetStringManager)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }

                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
            };

            namespace InstanceTraits
            {
                namespace fl
                {
                    class Object
                    {
                    };

                    // src: PDB 1.10.155 (base, AS3charAt)
                    class String : public Object
                    {
                    public:
                        static void AS3charAt(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                                              const Value* argv);
                    };

                    void String::AS3charAt(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                                           const Value* argv)
                    {
                        // the method is generic: any value converted to a string will do
                        StringManager& strings = vm.GetStringManager();
                        ASString thisStr = strings.CreateEmptyString();
                        if (!_this.Convert2String(thisStr))
                        {
                            return;
                        }

                        // the index is taken as a Number and truncated
                        Value::Number index = 0.0;
                        if (argc > 0)
                        {
                            if (!argv[0].Convert2Number(index))
                            {
                                return;
                            }
                        }

                        const int position = static_cast<int>(index);
                        ASString retVal = strings.CreateEmptyString();
                        if (position >= 0 && static_cast<unsigned int>(position) < thisStr.GetLength())
                        {
                            retVal = retVal.AppendChar(thisStr.GetCharAt(static_cast<unsigned int>(position)));
                        }

                        result = retVal;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142171df0

// @f4 0x142171f10
// Scaleform::GFx::AS3::InstanceTraits::fl::String::AS3charCodeAt   as3_obj_string.cpp:322
namespace f4m_142171f20 {
namespace Scaleform { namespace GFx {
class ASStringManager;
struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount;
    unsigned HashFlags;
    unsigned Size;

    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();
};

class ASConstString
{
public:
    unsigned GetLength() const;
    unsigned long GetCharAt(unsigned index) const;

protected:
    ASStringNode* pNode;
};

class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* node) { pNode = node; pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
};

class ASStringManager
{
public:
    ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }

private:
    unsigned char AllocatorState[0x40];
    ASStringNode EmptyStringNode;
};

namespace NumberUtil { double POSITIVE_INFINITY(); }

namespace AS3 {
struct ThunkInfo;
class WeakProxy;
class Value;
extern "C" void AS3_Value_ReleaseInternal(Value*);

class CheckResult
{
public:
    operator bool() const { return Result; }

private:
    bool Result;
};

class StringManager
{
public:
    ASStringManager& GetManager() const { return *pManager; }

private:
    ASString Builtins[65];
    ASStringManager* pManager;
};

class VM
{
public:
    StringManager& GetStringManager() const { return StringManagerRef; }

private:
    unsigned char RuntimeState[0x10];
    StringManager& StringManagerRef;
};

class Value
{
public:
    CheckResult Convert2String(ASString& string) const;
    CheckResult Convert2Number(double& number) const;
    void SetNumber(double number);

    void Assign(double number)
    {
        Release();
        Flags = (Flags & ~KindMask) | kNumber;
        value = VU(number);
    }

private:
    enum { kNumber = 4, kLastPrimitive = 9, KindMask = 0x1f };
    union Extra { WeakProxy* pWeakProxy; };
    union VU
    {
        explicit VU(double number) : VNumber(number) {}
        double VNumber;
        struct { uintptr_t first, second; } VS;
    };

    void ReleaseWeakRef();
    void Release()
    {
        if (GetKind() > kLastPrimitive)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
    int GetKind() const { return Flags & KindMask; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

namespace InstanceTraits { namespace fl {
class String
{
public:
    static void AS3charCodeAt(const ThunkInfo&, VM&, const Value&, Value&, unsigned, const Value*);
};

// src: PC_PDB_2019 0x142171f20
void String::AS3charCodeAt(const ThunkInfo&, VM& vm, const Value& self,
                           Value& result, unsigned argc, const Value* argv)
{
    ASString text(vm.GetStringManager().GetManager().GetEmptyStringNode());
    if (!self.Convert2String(text))
        return;

    double number = 0;
    if (argc > 0 && !argv[0].Convert2Number(number))
        return;

    const int index = static_cast<int>(number);
    if (index >= 0 && static_cast<unsigned>(index) < text.GetLength())
        result.SetNumber(text.GetCharAt(index));
    else
        result.Assign(NumberUtil::POSITIVE_INFINITY());
}
}} // namespace InstanceTraits::fl
} // namespace AS3
}} // namespace Scaleform::GFx
}   // namespace f4m_142171f20

// @f4 0x142172050
// Scaleform::GFx::AS3::Instances::fl::XML::AS3child   as3_obj_xml.cpp:3581
namespace f4m_142172060 {
namespace Scaleform {

struct ArrayDefaultPolicy;
template<class T, int SID, class SizePolicy> class ArrayLH;
template<class C, class HashF, class AltHashF, int SID, class Entry> class HashSetDH;
template<class C> class FixedSizeHash;
template<class C, class HashF> class HashsetCachedEntry;
class StringBuffer;

template<class T>
class Pickable
{
public:
    T* pV;
};

namespace GFx {

struct ASStringNode
{
    const char* pData;
    class ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;

    void ReleaseNode();
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};

namespace AS3 {

class VM;
class Traits;
class Multiname;
class PropRef;
class SlotInfo;
class GlobalSlotIndex;
class AbsoluteIndex;
class NamespaceArray;
template<int Stat> class RefCountCollector;
namespace Instances { namespace fl { class Namespace; class XML; class XMLList; class QName; } }

enum Boolean3 { undefined3, true3, false3 };   // enumerator names and order inferred

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
private:
    bool Result;
};

template<int Stat>
class RefCountBaseGC
{
public:
    enum { Mask_RefCount = 0x3FFFFF };

    virtual void ForEachChild_GC(RefCountCollector<Stat>* prcc,
        void (*op)(RefCountCollector<Stat>* prcc, const RefCountBaseGC<Stat>** pchild)) const;
    virtual ~RefCountBaseGC();

    void Release() const
    {
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

protected:
    virtual void Finalize_GC();

private:
    void ReleaseInternal() const;

    // Collector list links; names follow the Scaleform SDK.
    mutable const RefCountBaseGC<Stat>* pNext;
    mutable const RefCountBaseGC<Stat>* pPrev;
    mutable RefCountCollector<Stat>* pRCC;
    mutable unsigned int RefCount;
};

template<class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject)
        {
            if (((size_t)pObject & 1) == 0)
                pObject->Release();
        }
    }

    SPtr& operator=(Pickable<T> other);
    T& operator*() const { return *pObject; }

    T* pObject;
};

class Value
{
public:
    // Kind numbers used here: 0 undefined, 10 string, 12..15 object kinds (names inferred).
    enum KindType
    {
        kUndefined = 0,
        kString = 10,
        kNamespace = 11,
        kObject = 12,
        kClass = 13,
        kFunction = 14,
        kThunkFunction = 15
    };
    enum { kWeakRefBit = 9 };

    ~Value() { Release(); }

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
    bool IsUndefined() const { return GetKind() == kUndefined; }
    bool IsString() const { return GetKind() == kString; }
    bool IsObjectStruct() const { return GetKind() >= kObject && GetKind() <= kThunkFunction; }
    bool IsNull() const { return (IsObjectStruct() || IsString()) && value.VS._1.VObj == NULL; }
    bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> kWeakRefBit) & 1) != 0; }

    void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    unsigned long Flags;
    union Extra { void* pWeakProxy; } Bonus;   // member name inferred
    union VU
    {
        struct VSType
        {
            union { void* VObj; } _1;
            union { void* VObj; } _2;
        } VS;
    } value;

private:
    void ReleaseWeakRef();
    void ReleaseInternal();
};

class Multiname
{
public:
    Multiname(VM& vm, const Value& v);

    int Kind;
    SPtr<Instances::fl::Namespace> Obj;
    Value Name;
};

class VM
{
public:
    enum ErrorID { eInvalidArgumentError = 0x5E4 };   // inferred name

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        ErrorID ID;
        ASString Message;
    };

    bool IsException() const { return HandleException; }
    void ThrowUninitializedError(const Error& e);

    virtual ~VM();
    void* uiUnknown08;   // meaning unknown
    void* uiUnknown10;   // meaning unknown
    void* uiUnknown18;   // meaning unknown
    void* uiUnknown20;   // meaning unknown
    void* uiUnknown28;   // meaning unknown
    void* uiUnknown30;   // meaning unknown
    void* uiUnknown38;   // meaning unknown
    void* uiUnknown40;   // meaning unknown
    void* uiUnknown48;   // meaning unknown
    void* uiUnknown50;   // meaning unknown
    void* uiUnknown58;   // meaning unknown
    void* uiUnknown60;   // meaning unknown
    void* uiUnknown68;   // meaning unknown
    void* uiUnknown70;   // meaning unknown
    void* uiUnknown78;   // meaning unknown
    void* uiUnknown80;   // meaning unknown
    void* uiUnknown88;   // meaning unknown
    void* uiUnknown90;   // meaning unknown
    void* uiUnknown98;   // meaning unknown
    void* uiUnknownA0;   // meaning unknown
    bool HandleException;   // A8, name inferred
};

class Traits : public RefCountBaseGC<328>
{
public:
    VM& GetVM() const { return *pVM; }

    void* uiUnknown28;   // meaning unknown
    void* uiUnknown30;   // meaning unknown
    void* uiUnknown38;   // meaning unknown
    void* uiUnknown40;   // meaning unknown
    void* uiUnknown48;   // meaning unknown
    void* uiUnknown50;   // meaning unknown
    void* uiUnknown58;   // meaning unknown
    void* uiUnknown60;   // meaning unknown
    void* uiUnknown68;   // meaning unknown
    void* uiUnknown70;   // meaning unknown
    void* uiUnknown78;   // meaning unknown
    VM* pVM;             // 80
};

class SlotInfo { public: enum Attribute { aDontEnum }; };   // enumerator name inferred

class Object : public RefCountBaseGC<328>
{
public:
    Traits& GetTraits() const { return *pTraits.pObject; }
    VM& GetVM() const { return GetTraits().GetVM(); }

protected:
    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
public:
    virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
    virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
protected:
    virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
    virtual CheckResult DeleteProperty(const Multiname& prop_name);
public:
    virtual void Call(const Value& _this, Value& result, unsigned int argc, const Value* const argv);
    virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned int argc, const Value* argv);
    virtual void AS3Constructor(unsigned int argc, const Value* argv);
    virtual void Construct(Value& _this, unsigned int argc, const Value* argv, bool extCall);
    virtual void UnknownVirtual068();   // slot name not known
    virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v, SlotInfo::Attribute a);
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
    virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
protected:
    virtual PropRef FindDynamicSlot(const Multiname& mn);
public:
    virtual const SlotInfo* InitializeOnDemand(const SlotInfo* si, const ASString& name,
        const Instances::fl::Namespace& ns, unsigned __int64& index);

    SPtr<Traits> pTraits;
};

class Instance : public Object {};

namespace Instances {
namespace fl {

class Object : public Instance {};
class Namespace : public Object {};

class XML : public Object
{
public:
    enum Kind { kElement };   // enumerator names not needed here

    virtual const ArrayLH<SPtr<Namespace>, 2, ArrayDefaultPolicy>* GetInScopeNamespaces() const;
    virtual void AddInScopeNamespace(const Namespace& ns);
    virtual void AppendChild(const SPtr<XML>& child);
    virtual CheckResult AppendChild(const Value& child);
    virtual void ToString(StringBuffer& buf, long ident);
    virtual void ToXMLString(StringBuffer& buf, long ident, const NamespaceArray* ancestorNamespaces,
        const NamespaceArray* usedNotDeclared);
    virtual Kind GetKind() const;
    virtual Boolean3 EqualsInternal(const XML& other);
    virtual bool HasSimpleContent() const;
    virtual bool HasOwnProperty(const ASString& p);
    virtual const ASString& GetName() const;
    virtual const Namespace& GetNamespace() const;
    virtual void SetNamespace(Namespace& ns);
    virtual void UnknownVirtual108();   // slot name not known
    virtual Namespace& GetCurrNamespace() const;
    virtual Pickable<XML> DeepCopy(XML* parent);
    virtual void GetChildren(XMLList& list, const Multiname& prop_name);
    virtual void GetChildren(XMLList& list, Kind k, const ASString* name);
    virtual CheckResult GetChildIndex(unsigned __int64& ind) const;
    virtual CheckResult InsertChildAt(unsigned __int64 pos, const Value& child);
    virtual CheckResult InsertChildAfter(const Value& child1, const Value& child2);
    virtual CheckResult InsertChildBefore(const Value& child1, const Value& child2);
    virtual void DeleteChildren(XML* list);
    virtual void DeleteByIndex(unsigned __int64 ind);
    virtual void GetAttributes(XMLList& list);
    virtual SPtr<QName> GetQName();
    virtual void Normalize();
    virtual Namespace* FindNamespaceByPrefix(const ASString& prefix, XML* lastAncestor) const;
    virtual Namespace* FindNamespaceByURI(const ASString& uri, XML* lastAncestor) const;
    virtual void ResolveNamespaces(HashSetDH<ASString, FixedSizeHash<ASString>, FixedSizeHash<ASString>, 2,
        HashsetCachedEntry<ASString, FixedSizeHash<ASString> > >& nsSet, XML* lastAncestor) const;
    virtual XML* RemoveNamespace(const Value& ns);
    virtual CheckResult Replace(const Multiname& prop_name, const Value& value);
    virtual CheckResult AS3Replace(const Multiname& prop_name, const Value& value);
    virtual void SetChildren(const Value& value);
    virtual CheckResult GetProperty(const Multiname& prop_name, XMLList& list);

    Pickable<XMLList> MakeXMLListInstance(const Multiname& mn);
    void AS3child(SPtr<XMLList>& result, const Value& propertyName);
};

// src: PC_PDB_2019 0x142172060
void XML::AS3child(SPtr<XMLList>& result, const Value& propertyName)
{
    VM& vm = GetVM();

    if (propertyName.IsNullOrUndefined())
        return vm.ThrowUninitializedError(VM::Error(VM::eInvalidArgumentError, vm));

    Multiname prop_name(vm, propertyName);
    if (vm.IsException())
        return;

    result = MakeXMLListInstance(prop_name);
    GetProperty(prop_name, *result);
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142172060

// @f4 0x1421721c0
// Scaleform::GFx::AS3::Instances::fl::XMLList::AS3child   as3_obj_xmllist.cpp:271
namespace f4m_1421721d0 {
// Scaleform::GFx::AS3::Instances::fl::XMLList vftable (unnamed in the symbol map)
extern const void* const DAT_142ec25a0[];
// vftable of the XMLList child-collecting callback (unnamed in the symbol map)
extern const void* const DAT_142ec2a58[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }

        T* pV;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASStringNode* GetNode() const { return pNode; }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASString CreateEmptyString() { return ASString(&EmptyStringNode); }
            ASString GetNullString() { return ASString(&NullStringNode); }
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0) { return ASString(CreateConstStringNode(pstr, length, stringFlags)); }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }

            void* unk00[8];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };
    }

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        ArrayData() : ArrayDataBase<T, Allocator, SizePolicy>() {}

        void Append(const T* const other, UPInt count);
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        const T& operator[](UPInt index) const { return Data.Data[index]; }
        const T* GetDataPtr() const { return Data.Data; }
        void Append(const T* other, UPInt count) { Data.Append(other, count); }

        ArrayLH() : Data() {}

        ArrayData<T, AllocatorLH<T, SID>, SizePolicy> Data;
    };

    namespace GFx
    {
        namespace AS3
        {
            // GC ref-counted base: the count shares its dword with GC flag bits
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF
                };

                void Release()
                {
                    if ((RefCount & Mask_RefCount) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;

            public:
                const void* const* vfptr;
                void* unk08[3];
                unsigned RefCount;
            };

            // AS3 smart pointer: a set low bit marks a pointer that holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }

                SPtr& SetPtr(T* p);
                SPtr& operator=(const Pickable<T>& v)
                {
                    if (v.GetPtr() != pObject)
                    {
                        Release();
                        pObject = v.GetPtr();
                    }
                    return *this;
                }
                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            class Object;

            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kString = 10
                };

                Value(const ASString& v);
                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), p1(other.p1), p2(other.p2)
                {
                    if (other.IsRefCounted())
                    {
                        if (other.IsWeakRef())
                            other.AddRefWeakRef();
                        else
                            other.AddRefInternal();
                    }
                }
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsString() const { return GetKind() == kString; }
                bool IsObject() const { return GetKind() >= 12 && GetKind() <= 15; }
                bool IsNull() const { return (IsObject() || IsString()) && p1 == 0; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                const ASString& AsString() const { return reinterpret_cast<const ASString&>(p1); }
                void Pick(Object* v);
                CheckResult Convert2String(ASString& result) const;

            private:
                void AddRefInternal() const;
                void AddRefWeakRef() const;
                void ReleaseInternal();
                void ReleaseWeakRef();

            public:
                unsigned Flags;
                void* Bonus;
                void* p1;
                void* p2;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            class VM;

            class Multiname
            {
            public:
                const Value& GetName() const { return Name; }
                int GetNsKind() const { return Kind & 3; }
                enum NsType { NS_Qualified = 0, NS_Runtime = 1, NS_Multi = 2, NS_Mask = 3 };
                NsType GetNsType() const { return static_cast<NsType>(Kind & NS_Mask); }
                bool IsQName() const
                {
                    switch (GetNsType())
                    {
                    case NS_Qualified:
                    case NS_Runtime:
                        return true;
                    default:
                        return false;
                    }
                }
                // GetNamespace: out of line and unnamed in the symbol map
                Instances::fl::Namespace& AS3_Multiname_GetNamespace() const;
                Multiname(Instances::fl::Namespace& ns, const Value& name);
                Multiname(VM& vm);
                bool IsAttr() const { return (Kind & 8) != 0; }

                int Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateEmptyString() { return pStringManager->CreateEmptyString(); }
                ASStringManager* GetStringManager() const { return pStringManager; }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            namespace Instances
            {
                namespace fl
                {
                    // stand-in: only the URI and the prefix are reached here
                    class Namespace : public RefCountBaseGC<328>
                    {
                    public:
                        const ASString& GetUri() const { return Uri; }
                        const Value& GetPrefix() const { return Prefix; }

                        void* unk28[2];
                        ASString Uri;
                        void* unk40;
                        Value Prefix;
                    };
                }
            }

            namespace InstanceTraits
            {
                class Traits;
            }

            // stand-in: class traits keep the instance traits at 0xc8
            class ClassTraitsXMLList
            {
            public:
                InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                void* unk00[25];
                InstanceTraits::Traits* ITraits;
            };

            class XMLSupport
            {
            public:
                virtual void vf00();
                virtual void vf08();
                virtual void vf10();
                virtual void vf18();
                virtual void vf20();
                virtual void vf28();
                virtual void vf30();
                virtual void vf38();
                virtual void vf40();
                virtual void vf48();
                virtual void vf50();
                virtual void vf58();
                virtual ClassTraitsXMLList& GetClassTraitsXMLList() const;
                InstanceTraits::Traits& GetITraitsXMLList() const { return GetClassTraitsXMLList().GetInstanceTraits(); }
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.pObject; }
                XMLSupport& GetXMLSupport() const { return *pXMLSupport; }
                Instances::fl::Namespace* GetDefXMLNamespace() const { return DefXMLNamespace.pObject; }

                enum ErrorID
                {
                    eInvalidArgumentError = 1508
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                // ThrowRangeError and friends are folded into this name in the symbol map
                void ThrowUninitializedError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[4];
                XMLSupport* pXMLSupport;
                void* unk40[45];
                SPtr<Instances::fl::Namespace> PublicNamespace;
                void* unk1b0[26];
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
            };

            // stand-in: traits keep the VM pointer at 0x80
            class Traits
            {
            public:
                void* Alloc() const;
                VM& GetVM() const { return *pVM; }

                void* unk00[16];
                VM* pVM;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            // stand-in: the instance base; its constructor is out of line and the
            // derived constructor stores its own vftable by hand
            class Instance : public RefCountBaseGC<328>
            {
            public:
                Instance(InstanceTraits::Traits& t);

                InstanceTraits::Traits& GetInstanceTraits() const { return *pTraits; }
                VM& GetVM() const { return pTraits->GetVM(); }

                InstanceTraits::Traits* pTraits;
                void* unk30[2];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    public:
                        Object(InstanceTraits::Traits& t) : Instance(t) {}
                        // the derived class passes its vftable (unnamed in the symbol map)
                        Object(InstanceTraits::Traits& t, const void* const* vt) : Instance(t) { vfptr = vt; }
                    };

                    class XMLList;

                    // stand-in: vtable slot 26 returns the node kind
                    class XML
                    {
                    public:
                        enum Kind
                        {
                            kElement = 1
                        };

                        virtual void vf000();
                        virtual void vf008();
                        virtual void vf010();
                        virtual void vf018();
                        virtual void vf020();
                        virtual void vf028();
                        virtual void vf030();
                        virtual void vf038();
                        virtual void vf040();
                        virtual void vf048();
                        virtual void vf050();
                        virtual void vf058();
                        virtual void vf060();
                        virtual void vf068();
                        virtual void vf070();
                        virtual void vf078();
                        virtual void vf080();
                        virtual void vf088();
                        virtual void vf090();
                        virtual void vf098();
                        virtual void vf0a0();
                        virtual void vf0a8();
                        virtual void vf0b0();
                        virtual void vf0b8();
                        virtual void vf0c0();
                        virtual void vf0c8();
                        virtual Kind GetKind() const;
                        virtual void vf0d8();
                        virtual void vf0e0();
                        virtual void vf0e8();
                        virtual void vf0f0();
                        virtual void vf0f8();
                        virtual void vf100();
                        virtual void vf108();
                        virtual void vf110();
                        virtual void vf118();
                        virtual void CollectChildren(XMLList* list, int kind, const ASString* name);
                        virtual void GetElements(XMLList* list, const Multiname& mn);
                        virtual void vf130();
                        virtual void vf138();
                        virtual void vf140();
                        virtual void vf148();
                        virtual void vf150();
                        virtual void vf158();
                        virtual void CollectAttributes(XMLList* list);
                        virtual void vf168();
                        virtual void vf170();
                        virtual void vf178();
                        virtual Namespace* FindNamespaceByURI(const ASString& uri, XML* stop);
                        virtual void vf188();
                        virtual void vf190();
                        virtual void vf198();
                        virtual void vf1a0();
                        virtual void vf1a8();
                        virtual CheckResult GetChildren(const Multiname& prop_name, XMLList* list);

                        VM& GetVM() const { return pTraits->GetVM(); }


                        void* unk08[4];
                        Traits* pTraits;

                    };

                    class XMLList : public Object
                    {
                    public:
                        XMLList(InstanceTraits::Traits& t) : Object(t, DAT_142ec25a0), TargetProperty(0)
                        {
                        }

                        void SetTargetProperty(const ASString& tprop)
                        {
                            if (TargetProperty)
                                TargetProperty->Release();
                            TargetProperty = tprop.GetNode();
                            TargetProperty->AddRef();
                        }

                        static Pickable<XMLList> MakeInstance(InstanceTraits::Traits& t, Object& tobj, const ASString& tprop, Namespace& tns)
                        {
                            XMLList* p = new (t.Alloc()) XMLList(t);
                            p->TargetObject.SetPtr(&tobj);
                            p->SetTargetProperty(tprop);
                            p->TargetNamespace.SetPtr(&tns);
                            return Pickable<XMLList>(p);
                        }

                        static Pickable<XMLList> MakeInstance(InstanceTraits::Traits& t)
                        {
                            return Pickable<XMLList>(new (t.Alloc()) XMLList(t));
                        }


                        // base of the callbacks ForEachChild calls; the derived ones store their vftable by hand
                        class CallBack
                        {
                        public:
                            CallBack(const void* const* vt) : vfptr(vt) {}

                            const void* const* vfptr;
                        };

                        unsigned long ForEachChild(const Multiname& prop_name, CallBack& cb);
                        void AS3child(SPtr<XMLList>& result, const Value& name);
                        Pickable<XMLList> MakeListX(InstanceTraits::Traits& itr)
                        {
                            if (TargetNamespace.GetPtr() && TargetObject.GetPtr() && TargetProperty)
                                return MakeInstance(itr, *TargetObject.GetPtr(), ASString(TargetProperty), *TargetNamespace.GetPtr());
                            return MakeInstance(itr);
                        }

                        SPtr<Object> TargetObject;
                        ASStringNode* TargetProperty;
                        SPtr<Namespace> TargetNamespace;
                        ArrayLH<SPtr<XML> > List;
                    };

                    // src: PC_PDB_2019 0x1421721d0
                    void XMLList::AS3child(SPtr<XMLList>& result, const Value& name)
                    {
                        if (name.IsNullOrUndefined())
                        {
                            VM& vm = GetVM();
                            return vm.ThrowUninitializedError(VM::Error(VM::eInvalidArgumentError, vm));
                        }

                        Pickable<XMLList> list = MakeListX(GetInstanceTraits());
                        result = list;

                        Multiname prop_name(GetVM().GetPublicNamespace(), name);
                        const UPInt size = List.GetSize();
                        for (UPInt i = 0; i < size; ++i)
                            List[i]->GetElements(list.GetPtr(), prop_name);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421721d0

// @f4 0x142172610
// Scaleform::GFx::AS3::Instances::fl::XMLList::AS3children   as3_obj_xmllist.cpp:289
namespace f4m_142172620 {
// Scaleform::GFx::AS3::Instances::fl::XMLList vftable (unnamed in the symbol map)
extern const void* const DAT_142ec25a0[];
// vftable of the XMLList child-collecting callback (unnamed in the symbol map)
extern const void* const DAT_142ec2a58[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }

        T* pV;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASStringNode* GetNode() const { return pNode; }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASString CreateEmptyString() { return ASString(&EmptyStringNode); }
            ASString GetNullString() { return ASString(&NullStringNode); }
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0) { return ASString(CreateConstStringNode(pstr, length, stringFlags)); }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }

            void* unk00[8];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };
    }

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        ArrayData() : ArrayDataBase<T, Allocator, SizePolicy>() {}

        void Append(const T* const other, UPInt count);
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        const T& operator[](UPInt index) const { return Data.Data[index]; }
        const T* GetDataPtr() const { return Data.Data; }
        void Append(const T* other, UPInt count) { Data.Append(other, count); }

        ArrayLH() : Data() {}

        ArrayData<T, AllocatorLH<T, SID>, SizePolicy> Data;
    };

    namespace GFx
    {
        namespace AS3
        {
            // GC ref-counted base: the count shares its dword with GC flag bits
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF
                };

                void Release()
                {
                    if ((RefCount & Mask_RefCount) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;

            public:
                const void* const* vfptr;
                void* unk08[3];
                unsigned RefCount;
            };

            // AS3 smart pointer: a set low bit marks a pointer that holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }

                SPtr& SetPtr(T* p);
                SPtr& operator=(const Pickable<T>& v)
                {
                    if (v.GetPtr() != pObject)
                    {
                        Release();
                        pObject = v.GetPtr();
                    }
                    return *this;
                }
                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            class Object;

            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kString = 10
                };

                Value(const ASString& v);
                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), p1(other.p1), p2(other.p2)
                {
                    if (other.IsRefCounted())
                    {
                        if (other.IsWeakRef())
                            other.AddRefWeakRef();
                        else
                            other.AddRefInternal();
                    }
                }
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsString() const { return GetKind() == kString; }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                const ASString& AsString() const { return reinterpret_cast<const ASString&>(p1); }
                void Pick(Object* v);
                CheckResult Convert2String(ASString& result) const;

            private:
                void AddRefInternal() const;
                void AddRefWeakRef() const;
                void ReleaseInternal();
                void ReleaseWeakRef();

            public:
                unsigned Flags;
                void* Bonus;
                void* p1;
                void* p2;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            class VM;

            class Multiname
            {
            public:
                const Value& GetName() const { return Name; }
                int GetNsKind() const { return Kind & 3; }
                enum NsType { NS_Qualified = 0, NS_Runtime = 1, NS_Multi = 2, NS_Mask = 3 };
                NsType GetNsType() const { return static_cast<NsType>(Kind & NS_Mask); }
                bool IsQName() const
                {
                    switch (GetNsType())
                    {
                    case NS_Qualified:
                    case NS_Runtime:
                        return true;
                    default:
                        return false;
                    }
                }
                // GetNamespace: out of line and unnamed in the symbol map
                Instances::fl::Namespace& AS3_Multiname_GetNamespace() const;
                Multiname(Instances::fl::Namespace& ns, const Value& name);
                Multiname(VM& vm);
                bool IsAttr() const { return (Kind & 8) != 0; }

                int Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateEmptyString() { return pStringManager->CreateEmptyString(); }
                ASStringManager* GetStringManager() const { return pStringManager; }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            namespace Instances
            {
                namespace fl
                {
                    // stand-in: only the URI and the prefix are reached here
                    class Namespace : public RefCountBaseGC<328>
                    {
                    public:
                        const ASString& GetUri() const { return Uri; }
                        const Value& GetPrefix() const { return Prefix; }

                        void* unk28[2];
                        ASString Uri;
                        void* unk40;
                        Value Prefix;
                    };
                }
            }

            namespace InstanceTraits
            {
                class Traits;
            }

            // stand-in: class traits keep the instance traits at 0xc8
            class ClassTraitsXMLList
            {
            public:
                InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                void* unk00[25];
                InstanceTraits::Traits* ITraits;
            };

            class XMLSupport
            {
            public:
                virtual void vf00();
                virtual void vf08();
                virtual void vf10();
                virtual void vf18();
                virtual void vf20();
                virtual void vf28();
                virtual void vf30();
                virtual void vf38();
                virtual void vf40();
                virtual void vf48();
                virtual void vf50();
                virtual void vf58();
                virtual ClassTraitsXMLList& GetClassTraitsXMLList() const;
                InstanceTraits::Traits& GetITraitsXMLList() const { return GetClassTraitsXMLList().GetInstanceTraits(); }
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.pObject; }
                XMLSupport& GetXMLSupport() const { return *pXMLSupport; }
                Instances::fl::Namespace* GetDefXMLNamespace() const { return DefXMLNamespace.pObject; }

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[4];
                XMLSupport* pXMLSupport;
                void* unk40[45];
                SPtr<Instances::fl::Namespace> PublicNamespace;
                void* unk1b0[26];
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
            };

            // stand-in: traits keep the VM pointer at 0x80
            class Traits
            {
            public:
                void* Alloc() const;
                VM& GetVM() const { return *pVM; }

                void* unk00[16];
                VM* pVM;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            // stand-in: the instance base; its constructor is out of line and the
            // derived constructor stores its own vftable by hand
            class Instance : public RefCountBaseGC<328>
            {
            public:
                Instance(InstanceTraits::Traits& t);

                InstanceTraits::Traits& GetInstanceTraits() const { return *pTraits; }
                VM& GetVM() const { return pTraits->GetVM(); }

                InstanceTraits::Traits* pTraits;
                void* unk30[2];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    public:
                        Object(InstanceTraits::Traits& t) : Instance(t) {}
                        // the derived class passes its vftable (unnamed in the symbol map)
                        Object(InstanceTraits::Traits& t, const void* const* vt) : Instance(t) { vfptr = vt; }
                    };

                    class XMLList;

                    // stand-in: vtable slot 26 returns the node kind
                    class XML
                    {
                    public:
                        enum Kind
                        {
                            kElement = 1
                        };

                        virtual void vf000();
                        virtual void vf008();
                        virtual void vf010();
                        virtual void vf018();
                        virtual void vf020();
                        virtual void vf028();
                        virtual void vf030();
                        virtual void vf038();
                        virtual void vf040();
                        virtual void vf048();
                        virtual void vf050();
                        virtual void vf058();
                        virtual void vf060();
                        virtual void vf068();
                        virtual void vf070();
                        virtual void vf078();
                        virtual void vf080();
                        virtual void vf088();
                        virtual void vf090();
                        virtual void vf098();
                        virtual void vf0a0();
                        virtual void vf0a8();
                        virtual void vf0b0();
                        virtual void vf0b8();
                        virtual void vf0c0();
                        virtual void vf0c8();
                        virtual Kind GetKind() const;
                        virtual void vf0d8();
                        virtual void vf0e0();
                        virtual void vf0e8();
                        virtual void vf0f0();
                        virtual void vf0f8();
                        virtual void vf100();
                        virtual void vf108();
                        virtual void vf110();
                        virtual void vf118();
                        virtual void CollectChildren(XMLList* list, int kind, const ASString* name);
                        virtual void GetElements(XMLList* list, const Multiname& mn);
                        virtual void vf130();
                        virtual void vf138();
                        virtual void vf140();
                        virtual void vf148();
                        virtual void vf150();
                        virtual void vf158();
                        virtual void CollectAttributes(XMLList* list);
                        virtual void vf168();
                        virtual void vf170();
                        virtual void vf178();
                        virtual Namespace* FindNamespaceByURI(const ASString& uri, XML* stop);
                        virtual void vf188();
                        virtual void vf190();
                        virtual void vf198();
                        virtual void vf1a0();
                        virtual void vf1a8();
                        virtual CheckResult GetChildren(const Multiname& prop_name, XMLList* list);

                        VM& GetVM() const { return pTraits->GetVM(); }


                        void* unk08[4];
                        Traits* pTraits;

                    };

                    class XMLList : public Object
                    {
                    public:
                        XMLList(InstanceTraits::Traits& t) : Object(t, DAT_142ec25a0), TargetProperty(0)
                        {
                        }

                        void SetTargetProperty(const ASString& tprop)
                        {
                            if (TargetProperty)
                                TargetProperty->Release();
                            TargetProperty = tprop.GetNode();
                            TargetProperty->AddRef();
                        }

                        static Pickable<XMLList> MakeInstance(InstanceTraits::Traits& t, Object& tobj, const ASString& tprop, Namespace& tns)
                        {
                            XMLList* p = new (t.Alloc()) XMLList(t);
                            p->TargetObject.SetPtr(&tobj);
                            p->SetTargetProperty(tprop);
                            p->TargetNamespace.SetPtr(&tns);
                            return Pickable<XMLList>(p);
                        }

                        static Pickable<XMLList> MakeInstance(InstanceTraits::Traits& t)
                        {
                            return Pickable<XMLList>(new (t.Alloc()) XMLList(t));
                        }


                        // base of the callbacks ForEachChild calls; the derived ones store their vftable by hand
                        class CallBack
                        {
                        public:
                            CallBack(const void* const* vt) : vfptr(vt) {}

                            const void* const* vfptr;
                        };

                        unsigned long ForEachChild(const Multiname& prop_name, CallBack& cb);
                        void AS3children(SPtr<XMLList>& result);
                        Pickable<XMLList> MakeListX(InstanceTraits::Traits& itr)
                        {
                            if (TargetNamespace.GetPtr() && TargetObject.GetPtr() && TargetProperty)
                                return MakeInstance(itr, *TargetObject.GetPtr(), ASString(TargetProperty), *TargetNamespace.GetPtr());
                            return MakeInstance(itr);
                        }

                        SPtr<Object> TargetObject;
                        ASStringNode* TargetProperty;
                        SPtr<Namespace> TargetNamespace;
                        ArrayLH<SPtr<XML> > List;
                    };

                    // collects the children matching a name into a list
                    class ChildrenCallBack : public XMLList::CallBack
                    {
                    public:
                        ChildrenCallBack(XMLList& owner, XMLList* list) : CallBack(DAT_142ec2a58), Owner(owner), List(list) {}

                        XMLList& Owner;
                        XMLList* List;
                    };

                    // src: PC_PDB_2019 0x142172620
                    void XMLList::AS3children(SPtr<XMLList>& result)
                    {
                        result = MakeListX(GetInstanceTraits());

                        Multiname prop_name(GetVM());
                        XMLList* list = result.GetPtr();
                        if (prop_name.IsAttr())
                        {
                            const UPInt size = List.GetSize();
                            for (UPInt i = 0; i < size; ++i)
                                List[i]->GetChildren(prop_name, list);
                        }
                        else
                        {
                            ChildrenCallBack cb(*this, list);
                            ForEachChild(prop_name, cb);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142172620

// @f4 0x1421729e0
// Scaleform::GFx::AS3::Instances::fl::XMLList::AS3comments   as3_obj_xmllist.cpp:300
namespace f4m_1421729f0 {
// Scaleform::GFx::AS3::Instances::fl::XMLList vftable (unnamed in the symbol map)
extern const void* const DAT_142ec25a0[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }

        T* pV;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASStringNode* GetNode() const { return pNode; }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASString CreateEmptyString() { return ASString(&EmptyStringNode); }
            ASString GetNullString() { return ASString(&NullStringNode); }

            void* unk00[8];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };
    }

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        ArrayData() : ArrayDataBase<T, Allocator, SizePolicy>() {}

        void Append(const T* const other, UPInt count);
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        const T& operator[](UPInt index) const { return Data.Data[index]; }
        const T* GetDataPtr() const { return Data.Data; }
        void Append(const T* other, UPInt count) { Data.Append(other, count); }

        ArrayLH() : Data() {}

        ArrayData<T, AllocatorLH<T, SID>, SizePolicy> Data;
    };

    namespace GFx
    {
        namespace AS3
        {
            // GC ref-counted base: the count shares its dword with GC flag bits
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF
                };

                void Release()
                {
                    if ((RefCount & Mask_RefCount) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;

            public:
                const void* const* vfptr;
                void* unk08[3];
                unsigned RefCount;
            };

            // AS3 smart pointer: a set low bit marks a pointer that holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }

                SPtr& SetPtr(T* p);
                SPtr& operator=(const Pickable<T>& v)
                {
                    if (v.GetPtr() != pObject)
                    {
                        Release();
                        pObject = v.GetPtr();
                    }
                    return *this;
                }
                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            class StringManager
            {
            public:
                ASStringManager* GetStringManager() const { return pStringManager; }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace : public RefCountBaseGC<328>
                    {
                    };
                }
            }

            namespace InstanceTraits
            {
                class Traits;
            }

            class XMLSupport
            {
            public:
                virtual void vf00();
                virtual void vf08();
                virtual void vf10();
                virtual void vf18();
                virtual void vf20();
                virtual void vf28();
                virtual void vf30();
                virtual void vf38();
                virtual void vf40();
                virtual void vf48();
                virtual void vf50();
                virtual void vf58();
                virtual InstanceTraits::Traits& GetITraitsXMLList() const;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.pObject; }
                XMLSupport& GetXMLSupport() const { return *pXMLSupport; }

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[4];
                XMLSupport* pXMLSupport;
                void* unk40[45];
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            // stand-in: traits keep the VM pointer at 0x80
            class Traits
            {
            public:
                void* Alloc() const;
                VM& GetVM() const { return *pVM; }

                void* unk00[16];
                VM* pVM;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            // stand-in: the instance base; its constructor is out of line and the
            // derived constructor stores its own vftable by hand
            class Instance : public RefCountBaseGC<328>
            {
            public:
                Instance(InstanceTraits::Traits& t);

                InstanceTraits::Traits& GetInstanceTraits() const { return *pTraits; }
                VM& GetVM() const { return pTraits->GetVM(); }

                InstanceTraits::Traits* pTraits;
                void* unk30[2];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    public:
                        Object(InstanceTraits::Traits& t) : Instance(t) {}
                        // the derived class passes its vftable (unnamed in the symbol map)
                        Object(InstanceTraits::Traits& t, const void* const* vt) : Instance(t) { vfptr = vt; }
                    };

                    class XMLList;

                    // stand-in: vtable slot 26 returns the node kind
                    class XML
                    {
                    public:
                        enum Kind
                        {
                            kElement = 1
                        };

                        virtual void vf000();
                        virtual void vf008();
                        virtual void vf010();
                        virtual void vf018();
                        virtual void vf020();
                        virtual void vf028();
                        virtual void vf030();
                        virtual void vf038();
                        virtual void vf040();
                        virtual void vf048();
                        virtual void vf050();
                        virtual void vf058();
                        virtual void vf060();
                        virtual void vf068();
                        virtual void vf070();
                        virtual void vf078();
                        virtual void vf080();
                        virtual void vf088();
                        virtual void vf090();
                        virtual void vf098();
                        virtual void vf0a0();
                        virtual void vf0a8();
                        virtual void vf0b0();
                        virtual void vf0b8();
                        virtual void vf0c0();
                        virtual void vf0c8();
                        virtual Kind GetKind() const;
                        virtual void vf0d8();
                        virtual void vf0e0();
                        virtual void vf0e8();
                        virtual void vf0f0();
                        virtual void vf0f8();
                        virtual void vf100();
                        virtual void vf108();
                        virtual void vf110();
                        virtual void vf118();
                        virtual void CollectChildren(XMLList* list, int kind, const ASString* name);

                        VM& GetVM() const { return pTraits->GetVM(); }

                        void* unk08[4];
                        Traits* pTraits;

                        void AS3comments(SPtr<XMLList>& result);
                    };

                    class XMLList : public Object
                    {
                    public:
                        XMLList(InstanceTraits::Traits& t) : Object(t, DAT_142ec25a0), TargetProperty(0)
                        {
                        }

                        void SetTargetProperty(const ASString& tprop)
                        {
                            if (TargetProperty)
                                TargetProperty->Release();
                            TargetProperty = tprop.GetNode();
                            TargetProperty->AddRef();
                        }

                        static Pickable<XMLList> MakeInstance(InstanceTraits::Traits& t, Object& tobj, const ASString& tprop, Namespace& tns)
                        {
                            XMLList* p = new (t.Alloc()) XMLList(t);
                            p->TargetObject.SetPtr(&tobj);
                            p->SetTargetProperty(tprop);
                            p->TargetNamespace.SetPtr(&tns);
                            return Pickable<XMLList>(p);
                        }

                        void AS3comments(SPtr<XMLList>& result);

                        SPtr<Object> TargetObject;
                        ASStringNode* TargetProperty;
                        SPtr<Namespace> TargetNamespace;
                        ArrayLH<SPtr<XML> > List;
                    };

                    inline void XML::AS3comments(SPtr<XMLList>& result)
                    {
                        InstanceTraits::Traits& itr = GetVM().GetXMLSupport().GetITraitsXMLList();
                        result = XMLList::MakeInstance(itr, *reinterpret_cast<Object*>(this), GetVM().GetStringManager().GetStringManager()->GetNullString(), GetVM().GetPublicNamespace());
                        CollectChildren(result.GetPtr(), 3, 0);
                    }

                    // src: PC_PDB_2019 0x1421729f0
                    void XMLList::AS3comments(SPtr<XMLList>& result)
                    {
                        result = MakeInstance(GetInstanceTraits(), *this, GetVM().GetStringManager().GetStringManager()->GetNullString(), GetVM().GetPublicNamespace());

                        const UPInt size = List.GetSize();
                        for (UPInt i = 0; i < size; ++i)
                        {
                            XML* x = List[i].GetPtr();
                            if (x->GetKind() == XML::kElement)
                            {
                                SPtr<XMLList> r;
                                x->AS3comments(r);
                                if (r->List.GetSize() != 0)
                                    result->List.Append(r->List.GetDataPtr(), r->List.GetSize());
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421729f0

// @f4 0x142172c60
// Scaleform::GFx::AS3::InstanceTraits::fl::String::AS3concat   as3_obj_string.cpp:353
namespace f4m_142172c70 {
namespace Scaleform {
namespace GFx {

    class ASStringNode {
    public:
        void ReleaseNode();

        void AddRef() { ++RefCount; }
        void Release()
        {
            if (--RefCount == 0)
                ReleaseNode();
        }

        const char* pData;
        void* pManager;
        ASStringNode* pNextAlloc;
        uint32_t RefCount;
    };

    class ASString {
    public:
        explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
        ~ASString() { pNode->Release(); }

        void Append(const ASString& str);

        ASStringNode* pNode;
    };

    // The string table; its empty-string node sits at +0x40.
    class ASStringManager {
    public:
        ASStringNode* GetEmptyStringNode() { return reinterpret_cast<ASStringNode*>(reinterpret_cast<char*>(this) + 0x40); }
    };

    namespace AS3 {

        class StringManager {
        public:
            ASStringManager* GetStringManager() const { return *reinterpret_cast<ASStringManager* const*>(reinterpret_cast<const char*>(this) + 0x208); }
        };

        class CheckResult {
        public:
            CheckResult(bool result) : Result(result) {}
            operator bool() const { return Result; }

            bool Result;
        };

        class Value {
        public:
            CheckResult Convert2String(ASString& result) const;
            void Assign(const ASString& value);

            uint32_t Flags;
            uint32_t Bonus;
            void* value[3];
        };

        class VM {
        public:
            virtual ~VM();

            bool Initialized;
            bool InDestructor;
            bool LoadingAbcFile;
            StringManager& StringManagerRef;

            StringManager& GetStringManager() const { return StringManagerRef; }
        };

        struct ThunkInfo;

        namespace InstanceTraits {
        namespace fl {

            class String {
            public:
                static void AS3concat(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv);
            };

            // src: PC_PDB_2019 0x142172c70
            void String::AS3concat(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv)
            {
                StringManager& sm = vm.GetStringManager();
                ASString str(sm.GetStringManager()->GetEmptyStringNode());
                if (!_this.Convert2String(str))
                    return;
                ASString arg(sm.GetStringManager()->GetEmptyStringNode());
                for (unsigned int i = 0; i < argc; ++i) {
                    if (!argv[i].Convert2String(arg))
                        return;
                    str.Append(arg);
                }
                result.Assign(str);
            }

        }  // namespace fl
        }  // namespace InstanceTraits

    }  // namespace AS3

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142172c70

// @f4 0x142172f30
// Scaleform::GFx::AS3::Classes::fl::XML::AS3defaultSettings   as3_obj_xml.cpp:4874
namespace f4m_142172f40 {
extern void AS3_Value_ReleaseInternal(void *self);
extern void AS3_Value_ReleaseWeakRef(void *self);
extern void GFx_ASStringNode_ReleaseNode(void *self);

namespace Scaleform {
template<class T> class Pickable {
public:
    T *pV;
    explicit Pickable(T *p) : pV(p) {}
};
namespace GFx {
struct ASStringNode {
    const char *pData;
    void *pManager;
    ASStringNode *pLower;
    unsigned long RefCount;
};
class ASStringManager {
public:
    ASStringNode *CreateConstStringNode(const char *, unsigned __int64, unsigned long);
};
class ASString {
    ASStringNode *pNode;
public:
    template<size_t N> ASString(ASStringManager *manager, const char (&name)[N])
        : pNode(manager->CreateConstStringNode(name, N - 1, 0)) { ++pNode->RefCount; }
    ~ASString() {
        ASStringNode *node = pNode;
        if (!--node->RefCount)
            GFx_ASStringNode_ReleaseNode(node);
    }
};
namespace AS3 {
struct SlotInfo { enum Attribute { None }; };
class Value {
    unsigned long Flags;
    void *Bonus;
    union { bool boolean; int number; void *object[2]; } value;
public:
    Value(bool b) : Flags(1), Bonus(0) { value.boolean = b; }
    Value(int n) : Flags(2), Bonus(0) { value.number = n; }
    ~Value() {
        if (static_cast<int>(Flags & 31) > 9) {
            if (static_cast<unsigned char>(Flags >> 9) & 1)
                AS3_Value_ReleaseWeakRef(this);
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
};
template<int Stat> class RefCountBaseGC {
protected:
    virtual ~RefCountBaseGC();
private:
    uintptr_t pRCCRaw;
    const RefCountBaseGC *pNext, *pPrev;
    mutable unsigned long RefCount;
    void ReleaseInternal() const;
public:
    void Release() const {
        if (RefCount & 0x3fffff) {
            --RefCount;
            ReleaseInternal();
        }
    }
};
class Object : public RefCountBaseGC<328> {
public:
    void AddDynamicSlotValuePair(const ASString&, const Value&, SlotInfo::Attribute);
};
namespace Instances { namespace fl { class Object : public AS3::Object {}; } }
template<class T> class SPtr {
    T *pObject;
public:
    SPtr& operator=(Pickable<T> other) {
        if (other.pV != pObject) {
            if (pObject) {
                if (reinterpret_cast<uintptr_t>(pObject) & 1)
                    pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
                else
                    pObject->Release();
            }
            pObject = other.pV;
        }
        return *this;
    }
};
class StringManager {
public:
    ASStringNode *builtins[65];
    ASStringManager *pStringManager;
};
class VM {
public:
    void *header[2];
    StringManager& StringManagerRef;
    Pickable<Instances::fl::Object> MakeObject() const;
};
struct Traits { char state[128]; VM *pVM; };
namespace Classes { namespace fl {
class XML {
    char objectState[40];
    Traits *pTraits;
public:
    void AS3defaultSettings(SPtr<Instances::fl::Object>&);
};

// src: PC_PDB_2019 0x142172f40
void XML::AS3defaultSettings(SPtr<Instances::fl::Object>& result)
{
    VM& vm = *pTraits->pVM;
    StringManager& sm = vm.StringManagerRef;
    Pickable<Instances::fl::Object> obj = vm.MakeObject();
    result = obj;
    obj.pV->AddDynamicSlotValuePair(ASString(sm.pStringManager, "ignoreComments"), Value(true), SlotInfo::None);
    obj.pV->AddDynamicSlotValuePair(ASString(sm.pStringManager, "ignoreProcessingInstructions"), Value(true), SlotInfo::None);
    obj.pV->AddDynamicSlotValuePair(ASString(sm.pStringManager, "ignoreWhitespace"), Value(true), SlotInfo::None);
    obj.pV->AddDynamicSlotValuePair(ASString(sm.pStringManager, "prettyPrinting"), Value(true), SlotInfo::None);
    obj.pV->AddDynamicSlotValuePair(ASString(sm.pStringManager, "prettyIndent"), Value(2), SlotInfo::None);
}
} } } } }
}   // namespace f4m_142172f40

// @f4 0x142173440
// Scaleform::GFx::AS3::Instances::fl::XMLList::AS3descendants   as3_obj_xmllist.cpp:344
namespace f4m_142173450 {
// Scaleform::GFx::AS3::Instances::fl::XMLList vftable (unnamed in the symbol map)
extern const void* const DAT_142ec25a0[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }

        T* pV;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASStringNode* GetNode() const { return pNode; }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASString CreateEmptyString() { return ASString(&EmptyStringNode); }
            ASString GetNullString() { return ASString(&NullStringNode); }
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0) { return ASString(CreateConstStringNode(pstr, length, stringFlags)); }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }

            void* unk00[8];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };
    }

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        ArrayData() : ArrayDataBase<T, Allocator, SizePolicy>() {}

        void Append(const T* const other, UPInt count);
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        const T& operator[](UPInt index) const { return Data.Data[index]; }
        const T* GetDataPtr() const { return Data.Data; }
        void Append(const T* other, UPInt count) { Data.Append(other, count); }

        ArrayLH() : Data() {}

        ArrayData<T, AllocatorLH<T, SID>, SizePolicy> Data;
    };

    namespace GFx
    {
        namespace AS3
        {
            // GC ref-counted base: the count shares its dword with GC flag bits
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF
                };

                void Release()
                {
                    if ((RefCount & Mask_RefCount) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;

            public:
                const void* const* vfptr;
                void* unk08[3];
                unsigned RefCount;
            };

            // AS3 smart pointer: a set low bit marks a pointer that holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }

                SPtr& SetPtr(T* p);
                SPtr& operator=(const Pickable<T>& v)
                {
                    if (v.GetPtr() != pObject)
                    {
                        Release();
                        pObject = v.GetPtr();
                    }
                    return *this;
                }
                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            class Object;

            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kString = 10
                };

                Value(const ASString& v);
                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), p1(other.p1), p2(other.p2)
                {
                    if (other.IsRefCounted())
                    {
                        if (other.IsWeakRef())
                            other.AddRefWeakRef();
                        else
                            other.AddRefInternal();
                    }
                }
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsString() const { return GetKind() == kString; }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                const ASString& AsString() const { return reinterpret_cast<const ASString&>(p1); }
                void Pick(Object* v);
                CheckResult Convert2String(ASString& result) const;

            private:
                void AddRefInternal() const;
                void AddRefWeakRef() const;
                void ReleaseInternal();
                void ReleaseWeakRef();

            public:
                unsigned Flags;
                void* Bonus;
                void* p1;
                void* p2;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            class Multiname
            {
            public:
                const Value& GetName() const { return Name; }
                int GetNsKind() const { return Kind & 3; }
                enum NsType { NS_Qualified = 0, NS_Runtime = 1, NS_Multi = 2, NS_Mask = 3 };
                NsType GetNsType() const { return static_cast<NsType>(Kind & NS_Mask); }
                bool IsQName() const
                {
                    switch (GetNsType())
                    {
                    case NS_Qualified:
                    case NS_Runtime:
                        return true;
                    default:
                        return false;
                    }
                }
                // GetNamespace: out of line and unnamed in the symbol map
                Instances::fl::Namespace& AS3_Multiname_GetNamespace() const;
                Multiname(Instances::fl::Namespace& ns, const Value& name);

                int Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateEmptyString() { return pStringManager->CreateEmptyString(); }
                ASStringManager* GetStringManager() const { return pStringManager; }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            namespace Instances
            {
                namespace fl
                {
                    // stand-in: only the URI and the prefix are reached here
                    class Namespace : public RefCountBaseGC<328>
                    {
                    public:
                        const ASString& GetUri() const { return Uri; }
                        const Value& GetPrefix() const { return Prefix; }

                        void* unk28[2];
                        ASString Uri;
                        void* unk40;
                        Value Prefix;
                    };
                }
            }

            namespace InstanceTraits
            {
                class Traits;
            }

            // stand-in: class traits keep the instance traits at 0xc8
            class ClassTraitsXMLList
            {
            public:
                InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                void* unk00[25];
                InstanceTraits::Traits* ITraits;
            };

            class XMLSupport
            {
            public:
                virtual void vf00();
                virtual void vf08();
                virtual void vf10();
                virtual void vf18();
                virtual void vf20();
                virtual void vf28();
                virtual void vf30();
                virtual void vf38();
                virtual void vf40();
                virtual void vf48();
                virtual void vf50();
                virtual void vf58();
                virtual ClassTraitsXMLList& GetClassTraitsXMLList() const;
                InstanceTraits::Traits& GetITraitsXMLList() const { return GetClassTraitsXMLList().GetInstanceTraits(); }
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.pObject; }
                XMLSupport& GetXMLSupport() const { return *pXMLSupport; }
                Instances::fl::Namespace* GetDefXMLNamespace() const { return DefXMLNamespace.pObject; }

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[4];
                XMLSupport* pXMLSupport;
                void* unk40[45];
                SPtr<Instances::fl::Namespace> PublicNamespace;
                void* unk1b0[26];
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
            };

            // stand-in: traits keep the VM pointer at 0x80
            class Traits
            {
            public:
                void* Alloc() const;
                VM& GetVM() const { return *pVM; }

                void* unk00[16];
                VM* pVM;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            // stand-in: the instance base; its constructor is out of line and the
            // derived constructor stores its own vftable by hand
            class Instance : public RefCountBaseGC<328>
            {
            public:
                Instance(InstanceTraits::Traits& t);

                InstanceTraits::Traits& GetInstanceTraits() const { return *pTraits; }
                VM& GetVM() const { return pTraits->GetVM(); }

                InstanceTraits::Traits* pTraits;
                void* unk30[2];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    public:
                        Object(InstanceTraits::Traits& t) : Instance(t) {}
                        // the derived class passes its vftable (unnamed in the symbol map)
                        Object(InstanceTraits::Traits& t, const void* const* vt) : Instance(t) { vfptr = vt; }
                    };

                    class XMLList;

                    // stand-in: vtable slot 26 returns the node kind
                    class XML
                    {
                    public:
                        enum Kind
                        {
                            kElement = 1
                        };

                        virtual void vf000();
                        virtual void vf008();
                        virtual void vf010();
                        virtual void vf018();
                        virtual void vf020();
                        virtual void vf028();
                        virtual void vf030();
                        virtual void vf038();
                        virtual void vf040();
                        virtual void vf048();
                        virtual void vf050();
                        virtual void vf058();
                        virtual void vf060();
                        virtual void vf068();
                        virtual void vf070();
                        virtual void vf078();
                        virtual void vf080();
                        virtual void vf088();
                        virtual void vf090();
                        virtual void vf098();
                        virtual void vf0a0();
                        virtual void vf0a8();
                        virtual void vf0b0();
                        virtual void vf0b8();
                        virtual void vf0c0();
                        virtual void vf0c8();
                        virtual Kind GetKind() const;
                        virtual void vf0d8();
                        virtual void vf0e0();
                        virtual void vf0e8();
                        virtual void vf0f0();
                        virtual void vf0f8();
                        virtual void vf100();
                        virtual void vf108();
                        virtual void vf110();
                        virtual void vf118();
                        virtual void CollectChildren(XMLList* list, int kind, const ASString* name);
                        virtual void GetElements(XMLList* list, const Multiname& mn);
                        virtual void vf130();
                        virtual void vf138();
                        virtual void vf140();
                        virtual void vf148();
                        virtual void vf150();
                        virtual void vf158();
                        virtual void CollectAttributes(XMLList* list);
                        virtual void vf168();
                        virtual void vf170();
                        virtual void vf178();
                        virtual Namespace* FindNamespaceByURI(const ASString& uri, XML* stop);

                        VM& GetVM() const { return pTraits->GetVM(); }


                        void* unk08[4];
                        Traits* pTraits;

                    };

                    // stand-in: vtable slot 7 of an object collects its descendants matching a name
                    class DescendantsView
                    {
                    public:
                        virtual void vf00();
                        virtual void vf08();
                        virtual void vf10();
                        virtual void vf18();
                        virtual void vf20();
                        virtual void vf28();
                        virtual void vf30();
                        virtual void GetDescendants(XMLList* list, const Multiname& mn);
                    };

                    class XMLList : public Object
                    {
                    public:
                        XMLList(InstanceTraits::Traits& t) : Object(t, DAT_142ec25a0), TargetProperty(0)
                        {
                        }

                        void SetTargetProperty(const ASString& tprop)
                        {
                            if (TargetProperty)
                                TargetProperty->Release();
                            TargetProperty = tprop.GetNode();
                            TargetProperty->AddRef();
                        }

                        static Pickable<XMLList> MakeInstance(InstanceTraits::Traits& t, Object& tobj, const ASString& tprop, Namespace& tns)
                        {
                            XMLList* p = new (t.Alloc()) XMLList(t);
                            p->TargetObject.SetPtr(&tobj);
                            p->SetTargetProperty(tprop);
                            p->TargetNamespace.SetPtr(&tns);
                            return Pickable<XMLList>(p);
                        }

                        static Pickable<XMLList> MakeInstance(InstanceTraits::Traits& t)
                        {
                            return Pickable<XMLList>(new (t.Alloc()) XMLList(t));
                        }


                        void AS3descendants(Value& result, unsigned argc, const Value* const argv);
                        Pickable<XMLList> MakeListX(InstanceTraits::Traits& itr)
                        {
                            if (TargetNamespace.GetPtr() && TargetObject.GetPtr() && TargetProperty)
                                return MakeInstance(itr, *TargetObject.GetPtr(), ASString(TargetProperty), *TargetNamespace.GetPtr());
                            return MakeInstance(itr);
                        }

                        SPtr<Object> TargetObject;
                        ASStringNode* TargetProperty;
                        SPtr<Namespace> TargetNamespace;
                        ArrayLH<SPtr<XML> > List;
                    };

                    // src: PC_PDB_2019 0x142173450
                    void XMLList::AS3descendants(Value& result, unsigned argc, const Value* const argv)
                    {
                        Multiname mn(GetVM().GetPublicNamespace(), argc == 0 ? Value(GetVM().GetStringManager().CreateConstString("*")) : argv[0]);
                        XMLList* list = MakeListX(GetInstanceTraits()).GetPtr();
                        result.Pick(reinterpret_cast<AS3::Object*>(list));
                        reinterpret_cast<DescendantsView*>(this)->GetDescendants(list, mn);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142173450

// @f4 0x1421739a0
// Scaleform::GFx::AS3::Instances::fl::XMLList::AS3elements   as3_obj_xmllist.cpp:354
namespace f4m_1421739b0 {
// Scaleform::GFx::AS3::Instances::fl::XMLList vftable (unnamed in the symbol map)
extern const void* const DAT_142ec25a0[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }

        T* pV;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASStringNode* GetNode() const { return pNode; }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASString CreateEmptyString() { return ASString(&EmptyStringNode); }
            ASString GetNullString() { return ASString(&NullStringNode); }
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0) { return ASString(CreateConstStringNode(pstr, length, stringFlags)); }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }

            void* unk00[8];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };
    }

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        ArrayData() : ArrayDataBase<T, Allocator, SizePolicy>() {}

        void Append(const T* const other, UPInt count);
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        const T& operator[](UPInt index) const { return Data.Data[index]; }
        const T* GetDataPtr() const { return Data.Data; }
        void Append(const T* other, UPInt count) { Data.Append(other, count); }

        ArrayLH() : Data() {}

        ArrayData<T, AllocatorLH<T, SID>, SizePolicy> Data;
    };

    namespace GFx
    {
        namespace AS3
        {
            // GC ref-counted base: the count shares its dword with GC flag bits
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF
                };

                void Release()
                {
                    if ((RefCount & Mask_RefCount) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;

            public:
                const void* const* vfptr;
                void* unk08[3];
                unsigned RefCount;
            };

            // AS3 smart pointer: a set low bit marks a pointer that holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }

                SPtr& SetPtr(T* p);
                SPtr& operator=(const Pickable<T>& v)
                {
                    if (v.GetPtr() != pObject)
                    {
                        Release();
                        pObject = v.GetPtr();
                    }
                    return *this;
                }
                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            class Object;

            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kString = 10
                };

                Value(const ASString& v);
                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), p1(other.p1), p2(other.p2)
                {
                    if (other.IsRefCounted())
                    {
                        if (other.IsWeakRef())
                            other.AddRefWeakRef();
                        else
                            other.AddRefInternal();
                    }
                }
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsString() const { return GetKind() == kString; }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                const ASString& AsString() const { return reinterpret_cast<const ASString&>(p1); }
                void Pick(Object* v);
                CheckResult Convert2String(ASString& result) const;

            private:
                void AddRefInternal() const;
                void AddRefWeakRef() const;
                void ReleaseInternal();
                void ReleaseWeakRef();

            public:
                unsigned Flags;
                void* Bonus;
                void* p1;
                void* p2;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            class Multiname
            {
            public:
                const Value& GetName() const { return Name; }
                int GetNsKind() const { return Kind & 3; }
                enum NsType { NS_Qualified = 0, NS_Runtime = 1, NS_Multi = 2, NS_Mask = 3 };
                NsType GetNsType() const { return static_cast<NsType>(Kind & NS_Mask); }
                bool IsQName() const
                {
                    switch (GetNsType())
                    {
                    case NS_Qualified:
                    case NS_Runtime:
                        return true;
                    default:
                        return false;
                    }
                }
                // GetNamespace: out of line and unnamed in the symbol map
                Instances::fl::Namespace& AS3_Multiname_GetNamespace() const;
                Multiname(Instances::fl::Namespace& ns, const Value& name);

                int Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateEmptyString() { return pStringManager->CreateEmptyString(); }
                ASStringManager* GetStringManager() const { return pStringManager; }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            namespace Instances
            {
                namespace fl
                {
                    // stand-in: only the URI and the prefix are reached here
                    class Namespace : public RefCountBaseGC<328>
                    {
                    public:
                        const ASString& GetUri() const { return Uri; }
                        const Value& GetPrefix() const { return Prefix; }

                        void* unk28[2];
                        ASString Uri;
                        void* unk40;
                        Value Prefix;
                    };
                }
            }

            namespace InstanceTraits
            {
                class Traits;
            }

            // stand-in: class traits keep the instance traits at 0xc8
            class ClassTraitsXMLList
            {
            public:
                InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                void* unk00[25];
                InstanceTraits::Traits* ITraits;
            };

            class XMLSupport
            {
            public:
                virtual void vf00();
                virtual void vf08();
                virtual void vf10();
                virtual void vf18();
                virtual void vf20();
                virtual void vf28();
                virtual void vf30();
                virtual void vf38();
                virtual void vf40();
                virtual void vf48();
                virtual void vf50();
                virtual void vf58();
                virtual ClassTraitsXMLList& GetClassTraitsXMLList() const;
                InstanceTraits::Traits& GetITraitsXMLList() const { return GetClassTraitsXMLList().GetInstanceTraits(); }
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.pObject; }
                XMLSupport& GetXMLSupport() const { return *pXMLSupport; }
                Instances::fl::Namespace* GetDefXMLNamespace() const { return DefXMLNamespace.pObject; }

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[4];
                XMLSupport* pXMLSupport;
                void* unk40[45];
                SPtr<Instances::fl::Namespace> PublicNamespace;
                void* unk1b0[26];
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
            };

            // stand-in: traits keep the VM pointer at 0x80
            class Traits
            {
            public:
                void* Alloc() const;
                VM& GetVM() const { return *pVM; }

                void* unk00[16];
                VM* pVM;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            // stand-in: the instance base; its constructor is out of line and the
            // derived constructor stores its own vftable by hand
            class Instance : public RefCountBaseGC<328>
            {
            public:
                Instance(InstanceTraits::Traits& t);

                InstanceTraits::Traits& GetInstanceTraits() const { return *pTraits; }
                VM& GetVM() const { return pTraits->GetVM(); }

                InstanceTraits::Traits* pTraits;
                void* unk30[2];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    public:
                        Object(InstanceTraits::Traits& t) : Instance(t) {}
                        // the derived class passes its vftable (unnamed in the symbol map)
                        Object(InstanceTraits::Traits& t, const void* const* vt) : Instance(t) { vfptr = vt; }
                    };

                    class XMLList;

                    // stand-in: vtable slot 26 returns the node kind
                    class XML
                    {
                    public:
                        enum Kind
                        {
                            kElement = 1
                        };

                        virtual void vf000();
                        virtual void vf008();
                        virtual void vf010();
                        virtual void vf018();
                        virtual void vf020();
                        virtual void vf028();
                        virtual void vf030();
                        virtual void vf038();
                        virtual void vf040();
                        virtual void vf048();
                        virtual void vf050();
                        virtual void vf058();
                        virtual void vf060();
                        virtual void vf068();
                        virtual void vf070();
                        virtual void vf078();
                        virtual void vf080();
                        virtual void vf088();
                        virtual void vf090();
                        virtual void vf098();
                        virtual void vf0a0();
                        virtual void vf0a8();
                        virtual void vf0b0();
                        virtual void vf0b8();
                        virtual void vf0c0();
                        virtual void vf0c8();
                        virtual Kind GetKind() const;
                        virtual void vf0d8();
                        virtual void vf0e0();
                        virtual void vf0e8();
                        virtual void vf0f0();
                        virtual void vf0f8();
                        virtual void vf100();
                        virtual void vf108();
                        virtual void vf110();
                        virtual void vf118();
                        virtual void CollectChildren(XMLList* list, int kind, const ASString* name);
                        virtual void GetElements(XMLList* list, const Multiname& mn);
                        virtual void vf130();
                        virtual void vf138();
                        virtual void vf140();
                        virtual void vf148();
                        virtual void vf150();
                        virtual void vf158();
                        virtual void CollectAttributes(XMLList* list);
                        virtual void vf168();
                        virtual void vf170();
                        virtual void vf178();
                        virtual Namespace* FindNamespaceByURI(const ASString& uri, XML* stop);

                        VM& GetVM() const { return pTraits->GetVM(); }


                        void* unk08[4];
                        Traits* pTraits;

                    };

                    class XMLList : public Object
                    {
                    public:
                        XMLList(InstanceTraits::Traits& t) : Object(t, DAT_142ec25a0), TargetProperty(0)
                        {
                        }

                        void SetTargetProperty(const ASString& tprop)
                        {
                            if (TargetProperty)
                                TargetProperty->Release();
                            TargetProperty = tprop.GetNode();
                            TargetProperty->AddRef();
                        }

                        static Pickable<XMLList> MakeInstance(InstanceTraits::Traits& t, Object& tobj, const ASString& tprop, Namespace& tns)
                        {
                            XMLList* p = new (t.Alloc()) XMLList(t);
                            p->TargetObject.SetPtr(&tobj);
                            p->SetTargetProperty(tprop);
                            p->TargetNamespace.SetPtr(&tns);
                            return Pickable<XMLList>(p);
                        }

                        static Pickable<XMLList> MakeInstance(InstanceTraits::Traits& t)
                        {
                            return Pickable<XMLList>(new (t.Alloc()) XMLList(t));
                        }


                        void AS3elements(Value& result, unsigned argc, const Value* const argv);
                        Pickable<XMLList> MakeListX(InstanceTraits::Traits& itr)
                        {
                            if (TargetNamespace.GetPtr() && TargetObject.GetPtr() && TargetProperty)
                                return MakeInstance(itr, *TargetObject.GetPtr(), ASString(TargetProperty), *TargetNamespace.GetPtr());
                            return MakeInstance(itr);
                        }

                        SPtr<Object> TargetObject;
                        ASStringNode* TargetProperty;
                        SPtr<Namespace> TargetNamespace;
                        ArrayLH<SPtr<XML> > List;
                    };

                    // src: PC_PDB_2019 0x1421739b0
                    void XMLList::AS3elements(Value& result, unsigned argc, const Value* const argv)
                    {
                        XMLList* list = MakeListX(GetInstanceTraits()).GetPtr();
                        result.Pick(reinterpret_cast<AS3::Object*>(list));

                        Multiname mn(GetVM().GetPublicNamespace(), argc == 0 ? Value(GetVM().GetStringManager().CreateConstString("*")) : argv[0]);
                        const UPInt size = List.GetSize();
                        for (UPInt i = 0; i < size; ++i)
                            List[i]->GetElements(list, mn);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421739b0

// @f4 0x142175c20
// Scaleform::GFx::AS3::Instances::fl::XML::AS3inScopeNamespaces   as3_obj_xml.cpp:3679
namespace f4m_142175c30 {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Alloc();
    virtual void AllocAligned();
    virtual void Realloc();
    virtual void AllocAutoHeap();
    virtual void AllocAutoHeapAligned();
    virtual void AllocSysDirect();
    virtual void FreeSysDirect();
    virtual void Free(void*);
};

namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Array;
class Namespace;
class XML;
}
}

template <class T>
struct Pickable {
    T* pV;

    explicit Pickable(T* object) : pV(object) {}
};

template <class T>
class SPtr {
public:
    T* pObject;
    void Pick(Pickable<T> source);
};

class Value;
class VM;
struct ArrayData;
struct SparseValueMap;
struct IndexValueRef;
struct PrefixSet;
struct HashFunctor;
}
}
}

using namespace Scaleform::GFx::AS3;
namespace fl = Scaleform::GFx::AS3::Instances::fl;

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern void AS3_RefCountBaseGC_ReleaseInternal(fl::Array*);
extern void AS3_Value_AddRefInternal(const Value*);
extern void AS3_Value_AddRefWeakRef(const Value*);
extern void AS3_Value_ReleaseInternal(Value*);
extern void AS3_Value_ReleaseWeakRef(Value*);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct(ArrayData*, void*, size_t);
extern void Scaleform_HashSetBase_Set(SparseValueMap*, void*, const IndexValueRef&);
extern size_t Value_HashFunctor_op_call(const HashFunctor*, const Value&);
extern bool GFx_AS3_StrictEqual(const Value&, const Value&);
extern void Scaleform_HashSetBase_add(PrefixSet*, const PrefixSet*, const Value&, size_t);

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct HashFunctor {
    size_t operator()(const Value& value) const { return Value_HashFunctor_op_call(this, value); }
};

class Value {
public:
    unsigned Flags;
    void* WeakProxy;
    fl::Namespace* Object;
    uintptr_t Closure;

    Value(fl::Namespace* object);
    Value(fl::Namespace& object);
    Value(const Value& source)
        : Flags(source.Flags), WeakProxy(source.WeakProxy), Object(source.Object), Closure(source.Closure) {
        source.AddRef();
    }

    ~Value() { Release(); }

    void AddRef() const {
        const unsigned flags = Flags;
        if ((static_cast<int>(flags) & 0x1f) > 9) {
            if (static_cast<unsigned char>(flags >> 9) & 1)
                AS3_Value_AddRefWeakRef(this);
            else
                AS3_Value_AddRefInternal(this);
        }
    }

    void Release() {
        const unsigned flags = Flags;
        if ((static_cast<int>(flags) & 0x1f) > 9) {
            if (static_cast<unsigned char>(flags >> 9) & 1)
                AS3_Value_ReleaseWeakRef(this);
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
};

struct Traits {
    char traitsState[0x80];
    VM* pVM;
};

class VM {
public:
    Pickable<fl::Array> AS3_VM_MakeArray();
    char vmState[0x1a8];
    SPtr<fl::Namespace> PublicNamespace;
};

struct RefCountState {
    char collectorState[0x20];
    unsigned RefCount;
};

struct NamespaceArray {
    SPtr<fl::Namespace>* Data;
    size_t Size;
};

struct IndexValueRef {
    const size_t* pFirst;
    const Value* pSecond;

    IndexValueRef(const size_t& index, const Value& value) : pFirst(&index), pSecond(&value) {}
};

struct ArrayData {
    Value* Data;
    size_t Size;
    size_t Capacity;
    void* pHeap;

    __forceinline void PushBack(const Value& value) {
        Scaleform_ArrayDataBase_ResizeNoConstruct(this, pHeap, Size + 1);
        new (Data + Size - 1) Value(value);
    }
};

struct SparseValueMap {
    void* pTable;
    void* pHeap;

    void Set(const size_t& index, const Value& value) {
        Scaleform_HashSetBase_Set(this, pHeap, IndexValueRef(index, value));
    }
};

struct SparseArray {
    size_t Length;
    size_t ValueHLowInd;
    size_t ValueHHighInd;
    Value DefaultValue;
    ArrayData ValueA;
    SparseValueMap ValueH;

    __forceinline void PushBack(const Value& value) {
        if (Length == ValueA.Size) {
            ValueA.PushBack(value);
        } else {
            ValueHHighInd = Length;
            ValueH.Set(ValueHHighInd, value);
        }
        ++Length;
    }
};

namespace Instances {
namespace fl {

class Namespace : public RefCountState {
public:
    uintptr_t KindAndFlags;
    VM* VMRef;
    void* Uri;
    void* pFactory;
    Value Prefix;
};

class Array : public RefCountState {
public:
    SPtr<Traits> pTraits;
    char dynamicSlots[0x10];
    SparseArray SA;
};

class XML {
public:
    virtual void ForEachChild_GC();
    virtual ~XML();
    virtual void Finalize_GC();
    virtual void SetProperty();
    virtual void GetProperty();
    virtual void GetDynamicProperty();
    virtual void HasProperty();
    virtual void GetDescendants();
    virtual void DeleteProperty();
    virtual void Call();
    virtual void ExecutePropertyUnsafe();
    virtual void AS3Constructor();
    virtual void Construct();
    virtual void InitInstance();
    virtual void AddDynamicSlotValuePair();
    virtual void GetNextPropertyName();
    virtual void GetNextDynPropIndex();
    virtual void GetNextPropertyValue();
    virtual void FindDynamicSlot();
    virtual void InitializeOnDemand();
    virtual const NamespaceArray* GetInScopeNamespaces();

    char collectorState[0x20];
    SPtr<Traits> pTraits;
    char dynamicSlots[0x10];
    void* Text;
    SPtr<XML> Parent;

    void AS3inScopeNamespaces(SPtr<Array>& result);
};

}
}

inline Value::Value(fl::Namespace* object) : Flags(11), WeakProxy(0), Object(object) {
    if (object)
        object->RefCount = (object->RefCount + 1) & 0x8fbfffff;
}

inline Value::Value(fl::Namespace& object) : Flags(11), WeakProxy(0), Object(&object) {
    object.RefCount = (object.RefCount + 1) & 0x8fbfffff;
}

template <class T>
void SPtr<T>::Pick(Pickable<T> source) {
    T* old = pObject;
    if (source.pV != old) {
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(old) - 1);
            else if (old->RefCount & 0x3fffff) {
                --old->RefCount;
                AS3_RefCountBaseGC_ReleaseInternal(old);
            }
        }
        pObject = source.pV;
    }
}

struct PrefixSet {
    struct Entry {
        ptrdiff_t NextInChain;
        size_t HashValue;
        Value Data;

        void Clear() {
            Data.~Value();
            NextInChain = -2;
        }
    };

    struct Table {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    Table* pTable;

    PrefixSet() : pTable(0) {}

    ~PrefixSet() {
        if (pTable) {
            size_t remaining = pTable->SizeMask + 1;
            size_t index = 0;
            do {
                Entry* entries = pTable->Entries();
                if (entries[index].NextInChain != -2)
                    entries[index].Clear();
                ++index;
            } while (--remaining);
            if (pTable)
                Scaleform_Memory_pGlobalHeap->Free(pTable);
        }
    }

    ptrdiff_t FindIndex(const Value& prefix) {
        if (!pTable)
            return -1;
        size_t bucket = HashFunctor()(prefix);
        bucket &= pTable->SizeMask;
        ptrdiff_t index = bucket;
        Entry* entry = &pTable->Entries()[index];
        if (entry->NextInChain == -2 || entry->HashValue != bucket)
            return -1;
        for (;;) {
            if (entry->HashValue == bucket && GFx_AS3_StrictEqual(entry->Data, prefix))
                return index;
            index = entry->NextInChain;
            if (index == -1)
                return -1;
            entry = &pTable->Entries()[index];
        }
    }

    const Value* Get(const Value& prefix) {
        const ptrdiff_t index = FindIndex(prefix);
        return index < 0 ? 0 : &pTable->Entries()[index].Data;
    }

    void Add(const Value& prefix) {
        Scaleform_HashSetBase_add(this, this, prefix, HashFunctor()(prefix));
    }
};

}
}
}

// src: PC_PDB_2019 0x142175c30
void fl::XML::AS3inScopeNamespaces(SPtr<Array>& result) {
    const Pickable<Array> a = pTraits.pObject->pVM->AS3_VM_MakeArray();
    result.Pick(a);

    PrefixSet dupeCheck;
    XML* node = this;
    do {
        const NamespaceArray* namespaces = node->GetInScopeNamespaces();
        if (namespaces) {
            const size_t count = namespaces->Size;
            for (size_t index = 0; index < count; ++index) {
                Namespace* ns = namespaces->Data[index].pObject;
                const Value prefix(ns->Prefix);
                if (!dupeCheck.Get(prefix)) {
                    a.pV->SA.PushBack(Value(*ns));
                    dupeCheck.Add(prefix);
                }
            }
        }
        node = node->Parent.pObject;
    } while (node);

    if (!a.pV->SA.Length)
        a.pV->SA.PushBack(Value(pTraits.pObject->pVM->PublicNamespace.pObject));
}
}   // namespace f4m_142175c30

// @f4 0x142177b30
// Scaleform::GFx::AS3::Instances::fl::XML::AS3namespace_   as3_obj_xml.cpp:3752
namespace f4m_142177b40 {
namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char pad00[0x18];
    int32_t refCount;                   // 0x18
    void ReleaseNode() throw();
};

class ASString
{
public:
    ASString(ASStringNode* node) throw() : pNode(node) { ++pNode->refCount; }
    ~ASString() throw()
    {
        ASStringNode* node = pNode;
        if (--node->refCount == 0)
            node->ReleaseNode();
    }
    ASStringNode* pNode;
};

namespace AS3 {

class CheckResult { public: bool Result; };

namespace Instances { namespace fl { class Namespace; } }

class Value
{
public:
    CheckResult Convert2String(ASString& result) const;
    Value& operator=(Instances::fl::Namespace* ns);
    void ReleaseInternal_FUN_1420c6890();
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    int GetKind() const { return (int)(Flags & 0x1f); }

    void Release()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal_FUN_1420c6890();
        }
    }

    void SetUndefined()
    {
        Release();
        Flags &= ~0x1fu;
    }

private:
    void ReleaseWeakRef();
public:
    unsigned long Flags;
    char pad[0x1c];
};

struct StringBuiltins
{
    char pad00[0x40];
    ASStringNode emptyNode;             // 0x40
};

struct StringTable
{
    char pad00[0x10];
    char* pBuiltinsBase;                // 0x10
};

struct VMServices
{
    char pad00[0x80];
    StringTable* pStrings;              // 0x80
};

namespace Instances { namespace fl {

class Namespace;

class Object
{
public:
    virtual ~Object();
    char pad08[0x20];
    VMServices* pServices;              // 0x28
    char pad30[0x10];
};

class XML : public Object
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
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
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual Namespace* GetDefaultNamespace();
    virtual void w35();
    virtual void w36();
    virtual void w37();
    virtual void w38();
    virtual void w39();
    virtual void w40();
    virtual void w41();
    virtual void w42();
    virtual void w43();
    virtual void w44();
    virtual void w45();
    virtual void w46();
    virtual Namespace* GetNamespaceForPrefix(const ASString& prefix, bool flag);

    void AS3namespace_(Value& result, unsigned int argc, const Value* const argv);
};

// src: PC_PDB_2019 0x142177b40
void XML::AS3namespace_(Value& result, unsigned int argc, const Value* const argv)
{
    if (argc == 0)
    {
        result = GetDefaultNamespace();
    }
    else
    {
        StringBuiltins* builtins = *(StringBuiltins**)(pServices->pStrings->pBuiltinsBase + 0x208 - 0x10 + 0x10);
        ASString pref(&builtins->emptyNode);
        if (argv->Convert2String(pref).Result)
        {
            Namespace* ns = GetNamespaceForPrefix(pref, false);
            if (ns)
                result = ns;
            else
                result.SetUndefined();
        }
    }
}

}}}}}
}   // namespace f4m_142177b40

// @f4 0x1421780e0
// Scaleform::GFx::AS3::Instances::fl::XML::AS3processingInstructions   as3_obj_xml.cpp:3879
namespace f4m_1421780f0 {
namespace Scaleform
{

template <typename T>
class Pickable
{
public:
    explicit Pickable(T* p) : pV(p) {}
    T* GetPtr() const { return pV; }
    T& operator*() const { return *pV; }
    T* operator->() const { return pV; }
    operator bool() const { return pV != 0; }

private:
    T* pV;
};

namespace GFx
{

class ASStringManager;

class ASStringNode
{
public:
    char*            pData;
    ASStringManager* pManager;
    ASStringNode*    pLower;
    int              RefCount;
    unsigned int     Flags;
    unsigned int     Size;

    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();
};

class ASString
{
public:
    ASStringNode* pNode;

    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ASString(const ASString& s) : pNode(s.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
};

class ASStringManager
{
public:
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    ASStringNode     EmptyStringNode;

    ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
    ASString CreateEmptyString() { return ASString(GetEmptyStringNode()); }
};

namespace AS3
{

class VM;
class Object;

template <typename T>
class SPtr
{
public:
    T* pObject;

    SPtr() : pObject(0) {}
    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }
};

class CheckResult
{
public:
    explicit CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& o) : Result(o.Result) {}
    operator bool() const { return Result; }
    void DoNotCheck() const {}

private:
    bool Result;
};

class Value
{
public:
    unsigned long    Flags;
    void*            Bonus;
    unsigned __int64 ValueLo;
    unsigned __int64 ValueHi;

    void Pick(Object* v);
    template <typename T>
    void Pick(Pickable<T> v) { Pick(static_cast<Object*>(v.GetPtr())); }
    CheckResult Convert2String(ASString& str) const;
};

class Traits
{
public:
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    VM*              pVM;

    void* Alloc() const;
    VM& GetVM() const { return *pVM; }
};

namespace InstanceTraits
{
class Traits : public AS3::Traits
{
};
}

namespace ClassTraits
{
class Traits
{
public:
    unsigned __int64             unk00;
    unsigned __int64             unk08;
    unsigned __int64             unk10;
    unsigned __int64             unk18;
    unsigned __int64             unk20;
    unsigned __int64             unk28;
    unsigned __int64             unk30;
    unsigned __int64             unk38;
    unsigned __int64             unk40;
    unsigned __int64             unk48;
    unsigned __int64             unk50;
    unsigned __int64             unk58;
    unsigned __int64             unk60;
    unsigned __int64             unk68;
    unsigned __int64             unk70;
    unsigned __int64             unk78;
    unsigned __int64             unk80;
    unsigned __int64             unk88;
    unsigned __int64             unk90;
    unsigned __int64             unk98;
    unsigned __int64             unkA0;
    unsigned __int64             unkA8;
    unsigned __int64             unkB0;
    unsigned __int64             unkB8;
    unsigned __int64             unkC0;
    SPtr<InstanceTraits::Traits> ITraits;

    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits.GetPtr(); }
};
}

class StringManager
{
public:
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unkA0;
    unsigned __int64 unkA8;
    unsigned __int64 unkB0;
    unsigned __int64 unkB8;
    unsigned __int64 unkC0;
    unsigned __int64 unkC8;
    unsigned __int64 unkD0;
    unsigned __int64 unkD8;
    unsigned __int64 unkE0;
    unsigned __int64 unkE8;
    unsigned __int64 unkF0;
    unsigned __int64 unkF8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1A0;
    unsigned __int64 unk1A8;
    unsigned __int64 unk1B0;
    unsigned __int64 unk1B8;
    unsigned __int64 unk1C0;
    unsigned __int64 unk1C8;
    unsigned __int64 unk1D0;
    unsigned __int64 unk1D8;
    unsigned __int64 unk1E0;
    unsigned __int64 unk1E8;
    unsigned __int64 unk1F0;
    unsigned __int64 unk1F8;
    unsigned __int64 unk200;
    ASStringManager* pStringManager;

    ASString CreateEmptyString() { return pStringManager->CreateEmptyString(); }
};

class XMLSupport
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void slot08();
    virtual void slot09();
    virtual void slot10();
    virtual void slot11();
    virtual const ClassTraits::Traits* GetClassTraitsXMLList() const;
};

class VM
{
public:
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    StringManager*   StringManagerRef;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    SPtr<XMLSupport> XMLSupport_;

    StringManager& GetStringManager() const { return *StringManagerRef; }
    const XMLSupport& GetXMLSupport() const { return *XMLSupport_.GetPtr(); }
};

class Object
{
public:
    virtual ~Object();
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned int     RefCount;
    unsigned int     unk24;
    SPtr<Traits>     pTraits;
    unsigned __int64 unk30;
    unsigned __int64 unk38;

    Traits& GetTraits() const { return *pTraits.GetPtr(); }
    VM& GetVM() const { return GetTraits().GetVM(); }
    StringManager& GetStringManager() const { return GetVM().GetStringManager(); }
};

class Instance : public Object
{
public:
    explicit Instance(InstanceTraits::Traits& t);
};

namespace Instances
{
namespace fl
{

class XMLList : public Instance
{
public:
    explicit XMLList(InstanceTraits::Traits& t)
        : Instance(t)
        , TargetObject(0)
        , TargetProperty(0)
        , TargetNamespace(0)
        , ListData(0)
        , ListSize(0)
        , ListCapacity(0)
    {}
    virtual ~XMLList();

    void*            TargetObject;
    ASStringNode*    TargetProperty;
    void*            TargetNamespace;
    void*            ListData;
    unsigned __int64 ListSize;
    unsigned __int64 ListCapacity;
};

class XML : public Instance
{
public:
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void slot08();
    virtual void slot09();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();

    enum Kind
    {
        kNone        = 0,
        kElement     = 1,
        kText        = 2,
        kComment     = 3,
        kInstruction = 4,
        kAttr        = 5
    };

    virtual void GetChildren(XMLList& list, Kind k, const ASString* name = 0);

    Pickable<XMLList> MakeXMLListInstance()
    {
        InstanceTraits::Traits& itr =
            GetVM().GetXMLSupport().GetClassTraitsXMLList()->GetInstanceTraits();
        return Pickable<XMLList>(new (itr.Alloc()) XMLList(itr));
    }

    void AS3processingInstructions(Value& result, unsigned int argc, const Value* const argv);
};

// src: PC_PDB_2019 0x1421780f0
void XML::AS3processingInstructions(Value& result, unsigned int argc, const Value* const argv)
{
    Pickable<XMLList> r = MakeXMLListInstance();
    result.Pick(r);

    ASString name = GetStringManager().CreateEmptyString();
    if (argc > 0)
    {
        // Q14: identical branch arms are tail-merged away, keeping argv in rsi and listTraits in rbp.
        if (r)
            argv[0].Convert2String(name).DoNotCheck();
        else
            argv[0].Convert2String(name).DoNotCheck();
    }

    GetChildren(*r, kInstruction, &name);
}

}
}
}
}
}
}   // namespace f4m_1421780f0

// @f4 0x1421781e0
// Scaleform::GFx::AS3::Instances::fl::XMLList::AS3processingInstructions   as3_obj_xmllist.cpp:444
namespace f4m_1421781f0 {
// Scaleform::GFx::AS3::Instances::fl::XMLList vftable (unnamed in the symbol map)
extern const void* const DAT_142ec25a0[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }

        T* pV;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASStringNode* GetNode() const { return pNode; }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASString CreateEmptyString() { return ASString(&EmptyStringNode); }
            ASString GetNullString() { return ASString(&NullStringNode); }
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned stringFlags = 0) { return ASString(CreateConstStringNode(pstr, length, stringFlags)); }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }

            void* unk00[8];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };
    }

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        ArrayData() : ArrayDataBase<T, Allocator, SizePolicy>() {}

        void Append(const T* const other, UPInt count);
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        const T& operator[](UPInt index) const { return Data.Data[index]; }
        const T* GetDataPtr() const { return Data.Data; }
        void Append(const T* other, UPInt count) { Data.Append(other, count); }

        ArrayLH() : Data() {}

        ArrayData<T, AllocatorLH<T, SID>, SizePolicy> Data;
    };

    namespace GFx
    {
        namespace AS3
        {
            // GC ref-counted base: the count shares its dword with GC flag bits
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF
                };

                void Release()
                {
                    if ((RefCount & Mask_RefCount) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;

            public:
                const void* const* vfptr;
                void* unk08[3];
                unsigned RefCount;
            };

            // AS3 smart pointer: a set low bit marks a pointer that holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }

                SPtr& SetPtr(T* p);
                SPtr& operator=(const Pickable<T>& v)
                {
                    if (v.GetPtr() != pObject)
                    {
                        Release();
                        pObject = v.GetPtr();
                    }
                    return *this;
                }
                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            class Object;

            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kString = 10
                };

                Value(const ASString& v);
                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), p1(other.p1), p2(other.p2)
                {
                    if (other.IsRefCounted())
                    {
                        if (other.IsWeakRef())
                            other.AddRefWeakRef();
                        else
                            other.AddRefInternal();
                    }
                }
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsString() const { return GetKind() == kString; }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                const ASString& AsString() const { return reinterpret_cast<const ASString&>(p1); }
                void Pick(Object* v);
                CheckResult Convert2String(ASString& result) const;

            private:
                void AddRefInternal() const;
                void AddRefWeakRef() const;
                void ReleaseInternal();
                void ReleaseWeakRef();

            public:
                unsigned Flags;
                void* Bonus;
                void* p1;
                void* p2;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            class Multiname
            {
            public:
                const Value& GetName() const { return Name; }
                int GetNsKind() const { return Kind & 3; }
                enum NsType { NS_Qualified = 0, NS_Runtime = 1, NS_Multi = 2, NS_Mask = 3 };
                NsType GetNsType() const { return static_cast<NsType>(Kind & NS_Mask); }
                bool IsQName() const
                {
                    switch (GetNsType())
                    {
                    case NS_Qualified:
                    case NS_Runtime:
                        return true;
                    default:
                        return false;
                    }
                }
                // GetNamespace: out of line and unnamed in the symbol map
                Instances::fl::Namespace& AS3_Multiname_GetNamespace() const;
                Multiname(Instances::fl::Namespace& ns, const Value& name);

                int Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateEmptyString() { return pStringManager->CreateEmptyString(); }
                ASStringManager* GetStringManager() const { return pStringManager; }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            namespace Instances
            {
                namespace fl
                {
                    // stand-in: only the URI and the prefix are reached here
                    class Namespace : public RefCountBaseGC<328>
                    {
                    public:
                        const ASString& GetUri() const { return Uri; }
                        const Value& GetPrefix() const { return Prefix; }

                        void* unk28[2];
                        ASString Uri;
                        void* unk40;
                        Value Prefix;
                    };
                }
            }

            namespace InstanceTraits
            {
                class Traits;
            }

            // stand-in: class traits keep the instance traits at 0xc8
            class ClassTraitsXMLList
            {
            public:
                InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                void* unk00[25];
                InstanceTraits::Traits* ITraits;
            };

            class XMLSupport
            {
            public:
                virtual void vf00();
                virtual void vf08();
                virtual void vf10();
                virtual void vf18();
                virtual void vf20();
                virtual void vf28();
                virtual void vf30();
                virtual void vf38();
                virtual void vf40();
                virtual void vf48();
                virtual void vf50();
                virtual void vf58();
                virtual ClassTraitsXMLList& GetClassTraitsXMLList() const;
                InstanceTraits::Traits& GetITraitsXMLList() const { return GetClassTraitsXMLList().GetInstanceTraits(); }
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.pObject; }
                XMLSupport& GetXMLSupport() const { return *pXMLSupport; }
                Instances::fl::Namespace* GetDefXMLNamespace() const { return DefXMLNamespace.pObject; }

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[4];
                XMLSupport* pXMLSupport;
                void* unk40[45];
                SPtr<Instances::fl::Namespace> PublicNamespace;
                void* unk1b0[26];
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
            };

            // stand-in: traits keep the VM pointer at 0x80
            class Traits
            {
            public:
                void* Alloc() const;
                VM& GetVM() const { return *pVM; }

                void* unk00[16];
                VM* pVM;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            // stand-in: the instance base; its constructor is out of line and the
            // derived constructor stores its own vftable by hand
            class Instance : public RefCountBaseGC<328>
            {
            public:
                Instance(InstanceTraits::Traits& t);

                InstanceTraits::Traits& GetInstanceTraits() const { return *pTraits; }
                VM& GetVM() const { return pTraits->GetVM(); }

                InstanceTraits::Traits* pTraits;
                void* unk30[2];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    public:
                        Object(InstanceTraits::Traits& t) : Instance(t) {}
                        // the derived class passes its vftable (unnamed in the symbol map)
                        Object(InstanceTraits::Traits& t, const void* const* vt) : Instance(t) { vfptr = vt; }
                    };

                    class XMLList;

                    // stand-in: vtable slot 26 returns the node kind
                    class XML
                    {
                    public:
                        enum Kind
                        {
                            kElement = 1
                        };

                        virtual void vf000();
                        virtual void vf008();
                        virtual void vf010();
                        virtual void vf018();
                        virtual void vf020();
                        virtual void vf028();
                        virtual void vf030();
                        virtual void vf038();
                        virtual void vf040();
                        virtual void vf048();
                        virtual void vf050();
                        virtual void vf058();
                        virtual void vf060();
                        virtual void vf068();
                        virtual void vf070();
                        virtual void vf078();
                        virtual void vf080();
                        virtual void vf088();
                        virtual void vf090();
                        virtual void vf098();
                        virtual void vf0a0();
                        virtual void vf0a8();
                        virtual void vf0b0();
                        virtual void vf0b8();
                        virtual void vf0c0();
                        virtual void vf0c8();
                        virtual Kind GetKind() const;
                        virtual void vf0d8();
                        virtual void vf0e0();
                        virtual void vf0e8();
                        virtual void vf0f0();
                        virtual void vf0f8();
                        virtual void vf100();
                        virtual void vf108();
                        virtual void vf110();
                        virtual void vf118();
                        virtual void CollectChildren(XMLList* list, int kind, const ASString* name);
                        virtual void GetElements(XMLList* list, const Multiname& mn);
                        virtual void vf130();
                        virtual void vf138();
                        virtual void vf140();
                        virtual void vf148();
                        virtual void vf150();
                        virtual void vf158();
                        virtual void CollectAttributes(XMLList* list);
                        virtual void vf168();
                        virtual void vf170();
                        virtual void vf178();
                        virtual Namespace* FindNamespaceByURI(const ASString& uri, XML* stop);

                        VM& GetVM() const { return pTraits->GetVM(); }


                        void* unk08[4];
                        Traits* pTraits;

                    };

                    class XMLList : public Object
                    {
                    public:
                        XMLList(InstanceTraits::Traits& t) : Object(t, DAT_142ec25a0), TargetProperty(0)
                        {
                        }

                        void SetTargetProperty(const ASString& tprop)
                        {
                            if (TargetProperty)
                                TargetProperty->Release();
                            TargetProperty = tprop.GetNode();
                            TargetProperty->AddRef();
                        }

                        static Pickable<XMLList> MakeInstance(InstanceTraits::Traits& t, Object& tobj, const ASString& tprop, Namespace& tns)
                        {
                            XMLList* p = new (t.Alloc()) XMLList(t);
                            p->TargetObject.SetPtr(&tobj);
                            p->SetTargetProperty(tprop);
                            p->TargetNamespace.SetPtr(&tns);
                            return Pickable<XMLList>(p);
                        }

                        static Pickable<XMLList> MakeInstance(InstanceTraits::Traits& t)
                        {
                            return Pickable<XMLList>(new (t.Alloc()) XMLList(t));
                        }


                        void AS3processingInstructions(Value& result, unsigned argc, const Value* const argv);
                        Pickable<XMLList> MakeListX(InstanceTraits::Traits& itr)
                        {
                            if (TargetNamespace.GetPtr() && TargetObject.GetPtr() && TargetProperty)
                                return MakeInstance(itr, *TargetObject.GetPtr(), ASString(TargetProperty), *TargetNamespace.GetPtr());
                            return MakeInstance(itr);
                        }

                        SPtr<Object> TargetObject;
                        ASStringNode* TargetProperty;
                        SPtr<Namespace> TargetNamespace;
                        ArrayLH<SPtr<XML> > List;
                    };

                    // src: PC_PDB_2019 0x1421781f0
                    void XMLList::AS3processingInstructions(Value& result, unsigned argc, const Value* const argv)
                    {
                        XMLList* list = MakeListX(GetInstanceTraits()).GetPtr();
                        result.Pick(reinterpret_cast<AS3::Object*>(list));

                        if (argc == 0)
                        {
                            const UPInt size = List.GetSize();
                            for (UPInt i = 0; i < size; ++i)
                                List[i]->CollectChildren(list, 4, 0);
                        }
                        else
                        {
                            ASString name = GetVM().GetStringManager().CreateEmptyString();
                            if (argv[0].Convert2String(name))
                            {
                                const UPInt size = List.GetSize();
                                for (UPInt i = 0; i < size; ++i)
                                    List[i]->CollectChildren(list, 4, &name);
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421781f0

// @f4 0x1421788d0
// Scaleform::GFx::AS3::Instances::fl::XMLList::AS3propertyIsEnumerable   as3_obj_xmllist.cpp:208
namespace f4m_1421788e0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned long UInt32;

    typedef __int64 SPInt;

    namespace Alg
    {
        template <class T>
        inline T Min(T a, T b) { return (a < b) ? a : b; }
    }

    class StringDataPtr
    {
    public:
        StringDataPtr(const char* pstr, UPInt sz) : pStr(pstr), Size(sz) {}

        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }
        SPInt FindLastChar(char c, UPInt initialPos = ~UPInt(0)) const;
        StringDataPtr GetTrimLeft(UPInt size) const
        {
            const UPInt lsize = Alg::Min(Size, size);
            return StringDataPtr(pStr + lsize, Size - lsize);
        }

        const char* pStr;
        UPInt Size;
    };

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        enum AddRefType { AddRef };
        Pickable(T* p, AddRefType) : pV(p)
        {
            if (pV)
                pV->AddRef();
        }
        T* GetPtr() const { return pV; }

        T* pV;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASConstString
        {
        public:
            ASConstString(ASStringNode* pnode) : pNode(pnode) {}

            UPInt GetSize() const { return pNode->Size; }
            bool IsEmpty() const { return GetSize() == 0; }
            const char* ToCStr() const { return pNode->pData; }
            ASStringNode* SubstringNode(int start, int end) const;

            ASStringNode* pNode;
        };

        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* pnode) : ASConstString(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : ASConstString(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASString Substring(int start, int end) const { return ASString(SubstringNode(start, end)); }
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, UInt32 stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, UInt32 stringFlags = 0) { return ASString(CreateConstStringNode(pstr, length, stringFlags)); }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
        };

        namespace AS3
        {
            // GC ref-counted base: the count shares its dword with GC flag bits
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF,
                    Mask_Flags = 0x70400000
                };

                void AddRef()
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }
                void Release()
                {
                    if ((RefCount & Mask_RefCount) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;

            public:
                void* unk00[4];
                unsigned RefCount;
            };

            // AS3 smart pointer: a set low bit marks a pointer that holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }

                SPtr& operator=(Pickable<T> v);
                // SPtr<T>::SetPtr: the symbol map only names the identical-code-folded SPtr<GASRefCountBase> copy
                SPtr& AS3_SPtr_SetPtr_2(T* p);
                SPtr& operator=(T* p) { return AS3_SPtr_SetPtr_2(p); }
                SPtr& SetPtr(T* p);
                SPtr& Pick(T* p)
                {
                    if (p != pObject)
                    {
                        Release();
                        pObject = p;
                    }
                    return *this;
                }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            class NamespaceSet : public GASRefCountBase
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace : public GASRefCountBase
                    {
                    };
                }
            }

            class Traits
            {
            public:
                // Traits flag bit 5 clear: an instance (not a class) traits
                bool IsInstanceTraits() const { return ((unsigned char)~(unsigned char)((unsigned __int64)Flags >> 5) & 1) != 0; }
                enum { Traits_QName = 12 };
                int GetTraitsType() const { return TraitsType; }

                void* unk00[14];
                __int64 Flags;
                int TraitsType;
            };

            // stand-in: only the traits pointer is reached here
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }

                void* unk00[5];
                Traits* pTraits;
            };

            struct WeakProxy
            {
                int RefCount;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kString = 10,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15
                };

                Value() : Flags(kUndefined), Bonus() {}

                static const Value& GetUndefined();

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsString() const { return GetKind() == kString; }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsObject() const { return GetKind() >= kObject && GetKind() <= kThunkFunction; }
                bool IsNull() const { return (IsObject() || IsString()) && value.VS.p1 == 0; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                // object-kind test written as a switch (compiles to add eax,-0xc)
                bool IsObjectKind() const
                {
                    switch (GetKind())
                    {
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        return true;
                    default:
                        return false;
                    }
                }
                Object* GetObject() const { return (Object*)value.VS.p1; }
                void AssignUnsafe(const Value& other);
                // copies other without an AddRef; other is left as is
                void PickUnsafe(const Value& other)
                {
                    Flags = other.Flags;
                    Bonus = other.Bonus;
                    value = other.value;
                }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                void Release()
                {
                    if (IsWeakRef())
                    {
                        WeakProxy* p = Bonus.pWeakProxy;
                        if (--p->RefCount == 0)
                            Scaleform_Memory_pGlobalHeap->Free(p);
                        Flags &= ~(0x1Fu | 0x200u);
                        Bonus.pWeakProxy = 0;
                        value.VS.p1 = 0;
                        value.VS.p2 = 0;
                    }
                    else
                        ReleaseInternal();
                }
                ~Value() { ReleaseRef(); }
                void ReleaseRef()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }
                void SetKind(KindType k) { Flags = (Flags & ~0x1Fu) | k; }
                void SetBool(bool v)
                {
                    ReleaseRef();
                    SetKind(kBoolean);
                    VU tmp;
                    tmp.VBool = v;
                    value = tmp;
                }
                void ReleaseIfRefCounted()
                {
                    if (IsRefCounted())
                        Release();
                }

            private:
                void ReleaseInternal();
                void ReleaseWeakRef();

            public:
                const ASString& AsString() const { return reinterpret_cast<const ASString&>(value.VS.p1); }
                __declspec(noalias) void Assign(const ASString& v);
                Value& operator=(const ASString& v)
                {
                    Assign(v);
                    return *this;
                }

                unsigned Flags;
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                    void* pPtr;
                } Bonus;
                union VU
                {
                    bool VBool;
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                } value;
            };
        }
    }
}

// Value::GetUndefined()::v, its init guard and its atexit destructor thunk (unnamed in the symbol map)
extern Scaleform::GFx::AS3::Value v_f;
extern unsigned int DAT_146577d28;
void __cdecl GetUndefined_2_destroy_v();

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            inline const Value& Value::GetUndefined()
            {
                if (!(DAT_146577d28 & 1))
                {
                    DAT_146577d28 |= 1;
                    ::new (&v_f) Value();
                    atexit(GetUndefined_2_destroy_v);
                }
                return v_f;
            }

            namespace Abc
            {
                enum NamespaceKind
                {
                    NS_Public = 0
                };

                enum MultinameKind
                {
                    MN_QName = 0,
                    MN_RTNS = 2,
                    MN_RTName = 4,
                    // set when the name was written with a leading '@'
                    MN_Attr = 8
                };
            }

            namespace InstanceTraits
            {
                namespace fl
                {
                    class Namespace
                    {
                    public:
                        Pickable<Instances::fl::Namespace> MakeInternedInstance(Abc::NamespaceKind kind, const ASString& uri, const Value& prefix);
                    };
                }
            }

            namespace ClassTraits
            {
                namespace fl
                {
                    // stand-in: only the instance traits pointer is reached here
                    class Namespace
                    {
                    public:
                        InstanceTraits::fl::Namespace& GetInstanceTraits() const { return *ITraits; }

                        void* unk00[25];
                        InstanceTraits::fl::Namespace* ITraits;
                    };
                }
            }

            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            struct TypeInfo
            {
                void* unk00[2];
                const char* Name;
                const char* PkgName;
            };

            class VMAppDomain;
            class Multiname;

            namespace ClassTraits
            {
                class Traits;
            }

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.pObject; }
                ClassTraits::fl::Namespace& GetClassTraitsNamespace() const { return *TraitsNamespace.pObject; }
                Pickable<Instances::fl::Namespace> MakeInternedNamespace(Abc::NamespaceKind kind, const ASString& uri) const;
                const ClassTraits::Traits* Resolve2ClassTraits(const Multiname& mn, VMAppDomain& appDomain);
                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

                enum ErrorID
                {
                    eInvalidArgumentError = 1508
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                bool IsException() const { return HandleException; }
                // ThrowRangeError and friends are folded into this name in the symbol map
                void ThrowUninitializedError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[18];
                bool HandleException;
                void* unkb0[30];
                VMAppDomain* CurrentDomain;
                SPtr<Instances::fl::Namespace> PublicNamespace;
                void* unk1b0[6];
                SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
            };

            inline Pickable<Instances::fl::Namespace> MakePickable(Instances::fl::Namespace* p)
            {
                if (p)
                    p->AddRef();
                return Pickable<Instances::fl::Namespace>(p);
            }

            inline Pickable<Instances::fl::Namespace> VM::MakeInternedNamespace(Abc::NamespaceKind kind, const ASString& uri) const
            {
                if (uri.IsEmpty())
                    return Pickable<Instances::fl::Namespace>(&GetPublicNamespace(), Pickable<Instances::fl::Namespace>::AddRef);
                InstanceTraits::fl::Namespace& itr = GetClassTraitsNamespace().GetInstanceTraits();
                return itr.MakeInternedInstance(kind, uri, Value::GetUndefined());
            }

            namespace Abc
            {
                class Multiname
                {
                public:
                    int GetKind() const { return Kind; }
                    int GetNameInd() const { return NameIndex; }
                    int GetNamespaceInd() const { return NamespaceIndex; }
                    bool IsAnyType() const { return Kind == MN_QName && NameIndex == 0 && NamespaceIndex == 0; }

                    int NamespaceIndex;
                    int NamespaceSetIndex;
                    int NameIndex;
                    int Kind;
                };
            }

            // stand-in: the value stack keeps a pointer to its top value
            class VSBase
            {
            public:
                Value& Top() const { return *pCurrent; }
                __forceinline void PopBack()
                {
                    Top().ReleaseIfRefCounted();
                    --pCurrent;
                }
                // drops the top without releasing it (its reference was picked)
                __forceinline void Drop() { --pCurrent; }

                Value* pCurrent;
            };

            namespace Instances
            {
                namespace fl
                {
                    // stand-in: only the local name and the namespace are reached here
                    class QName : public AS3::Object
                    {
                    public:
                        const ASString& GetLocalName() const { return LocalName; }
                        Namespace* GetNamespace() const { return pNamespace; }

                        void* unk30[2];
                        ASString LocalName;
                        Namespace* pNamespace;
                    };
                }
            }

            class VMFile
            {
            public:
                ASString GetInternedString(UPInt ind);
                Instances::fl::Namespace& GetInternedNamespace(UPInt ind);
                NamespaceSet& GetInternedNamespaceSet(UPInt ind);
            };

            class Multiname
            {
            public:
                Multiname(VM& vm, const Value& v);
                void PickRTNameUnsafe(VSBase& vs);

                __forceinline void PostProcessName()
                {
                    if (Name.IsString())
                    {
                        const ASString str = Name.AsString();
                        if (!str.IsEmpty() && str.ToCStr()[0] == '@')
                        {
                            Kind |= Abc::MN_Attr;
                            ASStringNode* node = str.SubstringNode(1, (int)str.GetSize());
                            node->AddRef();
                            {
                                ASStringNode* view = node;
                                Name.Assign(reinterpret_cast<const ASString&>(view));
                            }
                            node->Release();
                        }
                    }
                }

                int Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            inline bool IsQNameObject(const Value& v)
            {
                return v.IsObjectKind() && v.GetObject() && v.GetObject()->GetTraits().GetTraitsType() == Traits::Traits_QName &&
                       v.GetObject()->GetTraits().IsInstanceTraits();
            }


            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            // stand-in: traits keep the VM pointer at 0x80
            class TraitsVM
            {
            public:
                VM& GetVM() const { return *pVM; }

                void* unk00[16];
                VM* pVM;
            };

            CheckResult GetVectorInd(const Multiname& m, UInt32& ind);

            namespace Instances
            {
                namespace fl
                {
                    // stand-in: only the traits and the list of XML items are reached here
                    class XMLList
                    {
                    public:
                        VM& GetVM() const { return pTraits->GetVM(); }
                        void AS3propertyIsEnumerable(Value& result, unsigned argc, const Value* const argv);

                        void* vptr;
                        void* unk08[4];
                        TraitsVM* pTraits;
                        void* unk30[5];
                        void** ListData;
                        UPInt ListSize;
                    };
                }
            }

            // src: PC_PDB_2019 0x1421788e0
            void Instances::fl::XMLList::AS3propertyIsEnumerable(Value& result, unsigned argc, const Value* const argv)
            {
                if (argc > 0 && !argv[0].IsNullOrUndefined())
                {
                    Multiname prop_name(GetVM(), argv[0]);
                    UInt32 ind;
                    if (GetVectorInd(prop_name, ind))
                    {
                        if (ind < ListSize)
                            return result.SetBool(true);
                    }
                }
                result.SetBool(false);
            }
        }
    }
}
}   // namespace f4m_1421788e0

// @f4 0x142179b50
// Scaleform::GFx::AS3::Instances::fl::XML::AS3setName   as3_obj_xml.cpp:3967
namespace f4m_142179b60 {
// src: PC_PDB_2019 0x142179b60 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, virtual slots, enum values)
namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            uint8_t unknown000[0x18];
            unsigned long RefCount;
            uint8_t unknown01c[0x8];
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (base, constructor, destructor, operator=)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node)
            {
                pNode = node;
                pNode->AddRef();
            }
            ~ASString() { pNode->Release(); }

            // the new node gains a reference before the old one loses its own
            void operator=(const ASString& other)
            {
                ASStringNode* node = other.pNode;
                node->AddRef();
                pNode->Release();
                pNode = node;
            }
        };

        // src: PDB 1.10.155 (member, GetEmptyStringNode)
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }

            uint8_t unknown000[0x40];
            ASStringNode EmptyStringNode;
        };

        // src: PDB 1.10.155 (members, CreateEmptyString)
        template <class Kind, int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateEmptyString() const { return ASString(pStringManager->GetEmptyStringNode()); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            enum BuiltinType
            {
            };

            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (member, constructor, destructor, conversion)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}

                operator bool() const { return Result; }

                bool Result;
            };

            class Object;

            // src: PDB 1.10.155 (members, KindType, IsUndefined, GetObject, Convert2String)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0
                };

                union V1U
                {
                    Object* VObj;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    V1U _1;
                    uint8_t unknown008[0x8];
                };

                union VU
                {
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                Object* GetObject() const { return value.VS._1.VObj; }

                CheckResult Convert2String(ASString& result) const;

                unsigned long Flags;
                uint8_t unknown004[0xc];
                VU value;
            };

            bool IsQNameObject(const Value& v);
            CheckResult IsValidName(const ASString& name);

            // src: PDB 1.10.155 (slots, layout)
            class GASRefCountBase
            {
            public:
                virtual void unknownVirtual000();
                virtual ~GASRefCountBase();
                virtual void unknownVirtual010();

                uint8_t unknown008[0x20];
            };

            template <class T> class SPtr;

            namespace Instances
            {
                namespace fl
                {
                    class Namespace : public GASRefCountBase
                    {
                    };

                    class XML;
                }
            }

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<Instances::fl::Namespace>
            {
            public:
                Instances::fl::Namespace& operator*() const { return *pObject; }
                Instances::fl::Namespace* GetPtr() const { return pObject; }

                Instances::fl::Namespace* pObject;
            };

            // src: PDB 1.10.155 (member, GetPtr)
            template <>
            class SPtr<Instances::fl::XML>
            {
            public:
                Instances::fl::XML* GetPtr() const { return pObject; }

                Instances::fl::XML* pObject;
            };

            // src: PDB 1.10.155 (members, ErrorID, Error, GetStringManager, GetPublicNamespace)
            class VM
            {
            public:
                enum ErrorID
                {
                    eXMLInvalidName = 0x45d
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }
                void AS3_VM_ThrowTypeError(const Error& e);   // VM::ThrowTypeError (src: PDB 1.10.155)

                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
                uint8_t unknown018[0x190];
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<Traits>
            {
            public:
                Traits& operator*() const { return *pObject; }

                Traits* pObject;
            };

            // src: PDB 1.10.155 (base, slots, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                virtual void unknownVirtual018();
                virtual void unknownVirtual020();
                virtual void unknownVirtual028();
                virtual void unknownVirtual030();
                virtual void unknownVirtual038();
                virtual void unknownVirtual040();
                virtual void unknownVirtual048();
                virtual void unknownVirtual050();
                virtual void unknownVirtual058();
                virtual void unknownVirtual060();
                virtual void unknownVirtual068();
                virtual void unknownVirtual070();
                virtual void unknownVirtual078();
                virtual void unknownVirtual080();
                virtual void unknownVirtual088();
                virtual void unknownVirtual090();
                virtual void unknownVirtual098();

                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    };

                    // src: PDB 1.10.155 (base, members, GetNamespace, GetLocalName)
                    class QName : public Object
                    {
                    public:
                        Namespace* GetNamespace() const { return Ns.GetPtr(); }
                        const ASString& GetLocalName() const { return LocalName; }

                        ASString LocalName;
                        SPtr<Namespace> Ns;
                    };

                    // src: PDB 1.10.155 (base, members, Kind, slots, GetParent, AS3setName)
                    class XML : public Object
                    {
                    public:
                        enum Kind
                        {
                            kNone = 0,
                            kElement = 1,
                            kText = 2,
                            kComment = 3,
                            kInstruction = 4,
                            kAttr = 5
                        };

                        virtual void unknownVirtual0a0();
                        virtual void AddInScopeNamespace(const Namespace& ns);
                        virtual void unknownVirtual0b0();
                        virtual void unknownVirtual0b8();
                        virtual void unknownVirtual0c0();
                        virtual void unknownVirtual0c8();
                        virtual Kind GetKind() const;
                        virtual void unknownVirtual0d8();
                        virtual void unknownVirtual0e0();
                        virtual void unknownVirtual0e8();
                        virtual void unknownVirtual0f0();
                        virtual void unknownVirtual0f8();
                        virtual void SetNamespace(Namespace& ns);

                        XML* GetParent() const { return Parent.GetPtr(); }

                        void AS3setName(const Value& result, const Value& name);

                        ASString Text;
                        SPtr<XML> Parent;
                    };

                    void XML::AS3setName(const Value& result, const Value& name)
                    {
                        // text and comment nodes have no name to set
                        const Kind nodeKind = GetKind();
                        if (nodeKind == kText || nodeKind == kComment)
                        {
                            return;
                        }

                        VM& machine = GetVM();
                        ASString localName = machine.GetStringManager().CreateEmptyString();
                        Namespace* space = 0;

                        if (IsQNameObject(name))
                        {
                            // a QName brings its namespace along with the local name
                            QName* qualified = static_cast<QName*>(name.GetObject());
                            if (qualified->GetNamespace() != 0)
                            {
                                SetNamespace(*qualified->GetNamespace());
                            }
                            localName = qualified->GetLocalName();
                            space = qualified->GetNamespace();
                        }
                        else if (!name.IsUndefined())
                        {
                            if (!name.Convert2String(localName))
                            {
                                return machine.AS3_VM_ThrowTypeError(VM::Error(VM::eXMLInvalidName, machine));
                            }
                        }

                        if (!IsValidName(localName))
                        {
                            return machine.AS3_VM_ThrowTypeError(VM::Error(VM::eXMLInvalidName, machine));
                        }

                        Text = localName;

                        if (space != 0)
                        {
                            // an attribute's namespace is declared on its parent element
                            if (nodeKind == kAttr)
                            {
                                if (GetParent() != 0)
                                {
                                    GetParent()->AddInScopeNamespace(*space);
                                }
                            }
                            else if (nodeKind == kElement)
                            {
                                AddInScopeNamespace(*space);
                            }
                        }
                        SetNamespace(space ? *space : machine.GetPublicNamespace());
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142179b60

// @f4 0x142179db0
// Scaleform::GFx::AS3::Instances::fl::XML::AS3setNamespace   as3_obj_xml.cpp:4011
namespace f4m_142179dc0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint64_t pad00[3];
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release();
};

extern void GFx_ASStringNode_ReleaseNode(ASStringNode* node);

inline void ASStringNode::Release() {
    if (--RefCount == 0) {
        GFx_ASStringNode_ReleaseNode(this);
    }
}

struct ASString {
    ASStringNode* pNode;

    explicit ASString(ASStringNode* node) : pNode(node) {
        pNode->AddRef();
    }
    ~ASString() {
        pNode->Release();
    }
};

struct ASStringManager {
    uint8_t pad00[0x40];
    ASStringNode EmptyStringNode;
};

struct StringManagerWrapper {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

namespace AS3 {

class Value {
public:
    unsigned long Flags;
    uint32_t Pad04;
    uint64_t Bonus;
    uint64_t ValueData[2];
};

extern const Value& AS3_Value_GetUndefined();

namespace Instances {
namespace fl {

class Namespace {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void AS3Constructor(unsigned int argc, const Value* argv);

    uint8_t pad08[0x18];
    uint32_t RefCount;
};

} // namespace fl
} // namespace Instances

extern void AS3_RefCountBaseGC_ReleaseInternal(const Instances::fl::Namespace* obj);

struct PickableNamespace {
    Instances::fl::Namespace* pV;

    explicit PickableNamespace(Instances::fl::Namespace* p) : pV(p) {}
};

template <class T>
class SPtr {
public:
    T* pObject;

    SPtr(PickableNamespace pick) : pObject(pick.pV) {}
    ~SPtr() {
        if ((reinterpret_cast<uintptr_t>(pObject) & 1) == 0) {
            if ((pObject->RefCount & 0x3fffff) != 0) {
                --pObject->RefCount;
                AS3_RefCountBaseGC_ReleaseInternal(pObject);
            }
        }
    }

    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }
};

class VM {
public:
    uint64_t pad00[2];
    StringManagerWrapper* StringManagerRef;

    PickableNamespace AS3_VM_MakeNamespace(int kind, const ASString& uri, const Value& prefix) const;
};

struct Traits {
    uint8_t pad00[0x80];
    VM* pVM;
};

namespace Instances {
namespace fl {

class XML {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void AddInScopeNamespace(const Namespace& ns);
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual int GetKind() const;
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void SetNamespace(Namespace& ns);

    uint64_t pad08[4];
    Traits* pTraits;
    uint64_t pad30[3];
    XML* Parent;

    void AS3setNamespace(const Value& result, const Value& ns);
};

// src: PC_PDB_2019 0x142179dc0
void XML::AS3setNamespace(const Value& result, const Value& ns) {
    (void)result;
    int kind = GetKind();
    if (kind == 2 || kind == 3 || kind == 4) {
        return;
    }

    VM* vm = pTraits->pVM;
    PickableNamespace pick = vm->AS3_VM_MakeNamespace(
        0,
        ASString(&vm->StringManagerRef->pManager->EmptyStringNode),
        AS3_Value_GetUndefined());
    SPtr<Namespace> qns(pick);
    qns->AS3Constructor(1, &ns);

    if (kind == 5) {
        if (!Parent) {
            return;
        }
        Parent->AddInScopeNamespace(*qns);
    } else if (kind == 1) {
        AddInScopeNamespace(*qns);
    }
    SetNamespace(*qns);
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142179dc0

// @f4 0x142179f80
// Scaleform::GFx::AS3::Classes::fl::XML::AS3setSettings   as3_obj_xml.cpp:4832
namespace f4m_142179f90 {
namespace Scaleform { namespace GFx {
struct ASStringNode {
    void* header[3]; unsigned refs, hash;
    void ReleaseNode();
};
class ASStringManager {public: ASStringNode* CreateConstStringNode(const char*,size_t,unsigned long);};
class ASString {public:
    ASStringNode* node;
    explicit ASString(ASStringNode* n):node(n){++node->refs;}
    ASString(const ASString& s):node(s.node){++node->refs;}
    ~ASString(){if(!--node->refs) node->ReleaseNode();}
};
namespace AS3 {
struct Object;
class Value {public:
    unsigned long flags;
    void* bonus;
    union {Object* object; bool boolean; long integer;} data;
    void* closure;
    enum Kind {Undefined,Boolean,Int,UInt,String=10,ObjectKind=12,LastObject=15};
    Kind kind() const {return static_cast<Kind>(flags & 31);}
    bool isObject() const {return kind()>=ObjectKind && kind()<=LastObject;}
    bool isNull() const {return (isObject() || kind()==String) && !data.object;}
};
struct Property { void* attributes; ASStringNode* key; Value value; };
struct Entry { intptr_t next; size_t hash; Property property; };
struct Table {size_t count,mask; Entry entries[1];};
struct Object {void* header[6]; Table* properties;};
struct Strings {char prefix[520]; ASStringManager* manager;};
struct VM {void* prefix[2]; Strings* strings;};
struct Traits {void* prefix[16]; VM* vm;};

static inline intptr_t lookup(Table* t, ASStringNode* key) {
    if (!t) return -1;
    size_t hash=(key->hash & 0xffffff) & t->mask;
    intptr_t i=hash;
    const Entry* e=t->entries+i;
    if(e->next==-2 || e->hash!=hash) return -1;
    for(;;){
        if(e->hash==hash && e->property.key==key) return i;
        i=e->next;
        if(i==-1) return -1;
        e=t->entries+i;
    }
}
static __forceinline const Value* setting(ASStringManager* sm,Object* obj,const char* name,size_t len) {
    ASString nameString(sm->CreateConstStringNode(name,len,0));
    ASString key(nameString);
    Table* t=obj->properties;
    intptr_t i=lookup(t,key.node);
    const Property* p=i<0 ? 0 : &t->entries[i].property;
    return p ? &p->value : 0;
}
namespace Classes {namespace fl {
class XML {
    void* header[5]; Traits* traits; void* rest[4];
    bool ignoreComments,ignoreProcessingInstructions,ignoreWhitespace,prettyPrinting;
    long prettyIndent;
public:
    void AS3setSettings(const Value&,const Value&);
};
// src: PC_PDB_2019 0x142179f90
void XML::AS3setSettings(const Value&,const Value& o){
    if(o.kind()==Value::Undefined || o.isNull()) {
        ignoreComments=ignoreProcessingInstructions=ignoreWhitespace=prettyPrinting=true;
        prettyIndent=2;
        return;
    }
    if(!o.isObject()) return;
    Object* obj=o.data.object;
    Strings* strings=traits->vm->strings;
    const Value* v=setting(strings->manager,obj,"ignoreComments",14);
    if(v && v->kind()==1) ignoreComments=v->data.boolean;
    v=setting(strings->manager,obj,"ignoreProcessingInstructions",28);
    if(v && v->kind()==1) ignoreProcessingInstructions=v->data.boolean;
    v=setting(strings->manager,obj,"ignoreWhitespace",16);
    if(v && v->kind()==1) ignoreWhitespace=v->data.boolean;
    v=setting(strings->manager,obj,"prettyPrinting",14);
    if(v && v->kind()==1) prettyPrinting=v->data.boolean;
    v=setting(strings->manager,obj,"prettyIndent",12);
    if(v) switch(v->kind()) {
        case Value::Int: case Value::UInt: prettyIndent=v->data.integer; break;
    }
}
}}}}}
}   // namespace f4m_142179f90

// @f4 0x14217a590
// Scaleform::GFx::AS3::Classes::fl::XML::AS3settings   as3_obj_xml.cpp:4811
namespace f4m_14217a5a0 {
namespace Scaleform
{
    template <typename T>
    class Pickable
    {
    public:
        Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }
    private:
        T* pV;
    };

    namespace GFx
    {
        struct ASStringNode
        {
            char pad0[0x18];
            unsigned int RefCount;

            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();
        };

        class ASString
        {
        public:
            ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        private:
            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, size_t len, unsigned long stringFlags);
        };

        namespace AS3
        {
            class Value;
        }
    }
}

extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value*);

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class StringManager
            {
            public:
                ASStringNode* CreateConstStringNode(const char* pstr, size_t len)
                {
                    return pStringManager->CreateConstStringNode(pstr, len, 0);
                }

                char pad0[0x208];
                ASStringManager* pStringManager;
            };

            class SlotInfo
            {
            public:
                enum Attribute
                {
                    aNone = 0
                };
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kThunk = 9
                };

                Value(bool v) : Flags(kBoolean), Bonus(0)
                {
                    value.VBool = v;
                }

                Value(long v) : Flags(kInt), Bonus(0)
                {
                    value.VInt = v;
                }

                bool IsWeakRef() const
                {
                    return ((Flags >> 9) & 1) != 0;
                }

                ~Value()
                {
                    if (static_cast<KindType>(Flags & 0x1f) > kThunk)
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            AS3_Value_ReleaseInternal(this);
                    }
                }

            private:
                void ReleaseWeakRef();

                unsigned int Flags;
                void* Bonus;
                union
                {
                    bool VBool;
                    long VInt;
                    double VNumber;
                } value;
            };

            template <int STAT>
            class RefCountBaseGC
            {
            public:
                void Release() const
                {
                    if ((RefCount & 0x3fffff) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;

                char pad0[0x20];
                mutable unsigned int RefCount;
            };

            template <typename T>
            class SPtr
            {
            public:
                SPtr<T>& operator=(Pickable<T> v)
                {
                    if (v.GetPtr() != pObject)
                    {
                        if (pObject)
                        {
                            if ((reinterpret_cast<uintptr_t>(pObject) & 1) != 0)
                                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
                            else
                                pObject->Release();
                        }
                        pObject = v.GetPtr();
                    }
                    return *this;
                }

                T* pObject;
            };

            class VM;

            class Traits
            {
            public:
                char pad0[0x80];
                VM* pVM;
            };

            class Object : public RefCountBaseGC<328>
            {
            public:
                void AddDynamicSlotValuePair(const ASString& prop_name, const Value& v, SlotInfo::Attribute a = SlotInfo::aNone);

                char pad24[4];
                Traits* pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }
            }

            class VM
            {
            public:
                Pickable<Instances::fl::Object> MakeObject() const;

                char pad0[0x10];
                StringManager* StringManagerRef;
            };

            class Class : public Object
            {
            public:
                char pad30[0x20];
            };

            namespace Classes
            {
                namespace fl
                {
                    class XML : public Class
                    {
                    public:
                        void AS3settings(SPtr<Instances::fl::Object>& result);

                        bool ignoreComments;
                        bool ignoreProcessingInstructions;
                        bool ignoreWhitespace;
                        bool prettyPrinting;
                        long prettyIndent;
                    };
                }
            }
        }
    }
}

// src: PC_PDB_2019 0x14217a5a0
void Scaleform::GFx::AS3::Classes::fl::XML::AS3settings(SPtr<Instances::fl::Object>& result)
{
    VM& vm = *pTraits->pVM;
    StringManager& sm = *vm.StringManagerRef;
    Pickable<Instances::fl::Object> obj = vm.MakeObject();
    result = obj;

    obj->AddDynamicSlotValuePair(ASString(sm.CreateConstStringNode("ignoreComments", 14)), Value(ignoreComments));
    obj->AddDynamicSlotValuePair(ASString(sm.CreateConstStringNode("ignoreProcessingInstructions", 28)), Value(ignoreProcessingInstructions));
    obj->AddDynamicSlotValuePair(ASString(sm.CreateConstStringNode("ignoreWhitespace", 16)), Value(ignoreWhitespace));
    obj->AddDynamicSlotValuePair(ASString(sm.CreateConstStringNode("prettyPrinting", 14)), Value(prettyPrinting));
    obj->AddDynamicSlotValuePair(ASString(sm.CreateConstStringNode("prettyIndent", 12)), Value(prettyIndent));
}
}   // namespace f4m_14217a5a0

// @f4 0x14217ab00
// Scaleform::GFx::AS3::InstanceTraits::fl::String::AS3slice   as3_obj_string.cpp:578
namespace f4m_14217ab10 {
// src: PC_PDB_2019 0x14217ab10 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            uint8_t unknown000[0x18];
            unsigned long RefCount;
            uint8_t unknown01c[0x8];
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, GetLength, SubstringNode)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            unsigned int GetLength() const;
            ASStringNode* SubstringNode(int start, int end) const;
        };

        // src: PDB 1.10.155 (base, constructor, destructor, Substring)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node)
            {
                pNode = node;
                pNode->AddRef();
            }
            ~ASString() { pNode->Release(); }

            ASString Substring(int start, int end) const { return ASString(SubstringNode(start, end)); }
        };

        // src: PDB 1.10.155 (member, GetEmptyStringNode)
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }

            uint8_t unknown000[0x40];
            ASStringNode EmptyStringNode;
        };

        // src: PDB 1.10.155 (members, CreateEmptyString)
        template <class Kind, int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateEmptyString() const { return ASString(pStringManager->GetEmptyStringNode()); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            enum BuiltinType
            {
            };

            // src: PDB 1.10.155 (base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            struct ThunkInfo;

            // src: PDB 1.10.155 (member, constructor, destructor, conversion)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}

                operator bool() const { return Result; }

                bool Result;
            };

            // src: PDB 1.10.155 (Number, conversions, Assign, operator=, layout)
            class Value
            {
            public:
                typedef double Number;

                CheckResult Convert2String(ASString& result) const;
                CheckResult Convert2Number(Number& result) const;

                void Assign(const ASString& v);
                Value& operator=(const ASString& v)
                {
                    Assign(v);
                    return *this;
                }

                uint8_t unknown000[0x20];
            };

            // src: PDB 1.10.155 (member, GetStringManager)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }

                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
            };

            namespace InstanceTraits
            {
                namespace fl
                {
                    class Object
                    {
                    };

                    // src: PDB 1.10.155 (base, AS3slice)
                    class String : public Object
                    {
                    public:
                        static void AS3slice(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                                             const Value* argv);
                    };

                    void String::AS3slice(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                                          const Value* argv)
                    {
                        // the method is generic: any value converted to a string will do
                        StringManager& strings = vm.GetStringManager();
                        ASString thisStr = strings.CreateEmptyString();
                        if (!_this.Convert2String(thisStr))
                        {
                            return;
                        }

                        if (argc == 0)
                        {
                            result = thisStr;
                            return;
                        }

                        Value::Number startNumber;
                        Value::Number endNumber;
                        int length = static_cast<int>(thisStr.GetLength());
                        int start = 0;
                        int end = 0x7fffffff;

                        // an index past the end means the end, a negative one counts back from the end
                        if (argc >= 1)
                        {
                            if (!argv[0].Convert2Number(startNumber))
                            {
                                return;
                            }
                            start = (startNumber > length) ? length : static_cast<int>(startNumber);
                            if (start < 0)
                            {
                                start += length;
                            }
                        }
                        if (argc >= 2)
                        {
                            if (!argv[1].Convert2Number(endNumber))
                            {
                                return;
                            }
                            end = (endNumber > length) ? length : static_cast<int>(endNumber);
                            if (end < 0)
                            {
                                end += length;
                            }
                            if (end < start)
                            {
                                result = strings.CreateEmptyString();
                                return;
                            }
                        }

                        result = thisStr.Substring(start, end);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14217ab10

// @f4 0x14217b040
// Scaleform::GFx::AS3::Instances::fl::Array::AS3sort   as3_obj_array.cpp:1266
namespace f4m_14217b050 {
namespace Scaleform {
typedef unsigned long UInt32;
typedef size_t UPInt;
struct MemoryHeap {
    struct VTable {
        void *slots[12];
        void (*Free)(MemoryHeap *, void *);
    } *vfptr;
};
extern MemoryHeap *Scaleform_Memory_pGlobalHeap;
template <class T> class Pickable {
  public:
    T *pObject;
    explicit Pickable(T *obj) : pObject(obj) {}
};

namespace GFx {
struct ASStringManager;
struct ASStringNode {
    const char *pData;
    ASStringManager *pManager;
    ASStringNode *pLower;
    unsigned RefCount, HashFlags;
    UPInt Size;
    void ReleaseNode();
};
class ASString {
    ASStringNode *pNode;

  public:
    __forceinline ~ASString() {
        ASStringNode *node = pNode;
        if (!--node->RefCount)
            node->ReleaseNode();
    }
};
namespace AS3 {
class CheckResult {
    bool Result;

  public:
    explicit CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }
};
class Object;
class Value {
    UInt32 Flags;
    struct Extra {
        void *pWeakProxy;
    } Bonus;
    union V1U {
        Object *VObj;
        UInt32 VUInt;
    };
    union V2U {
        Object *VObj;
    };
    struct VStruct {
        V1U _1;
        V2U _2;
    };
    union VU {
        double VNumber;
        VStruct VS;
    } value;
    enum Kind { kUndefined, kUInt = 3, kLastNotRefCounted = 9, kString = 10, kObject = 12, kLastObjectKind = 15 };
    Kind GetKind() const { return Kind(Flags & 31); }
    bool IsWeakRef() const { return (Flags & 512) != 0; }
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();
    void ReleaseInternal();

  public:
    Value() : Flags(kUndefined) { Bonus.pWeakProxy = 0; }
    Value(UInt32 n) : Flags(kUInt) {
        Bonus.pWeakProxy = 0;
        value.VS._1.VUInt = n;
    }
    __forceinline Value(const Value &v) : Flags(v.Flags), Bonus(v.Bonus), value(v.value) {
        if (v.GetKind() > kLastNotRefCounted) {
            if (v.IsWeakRef())
                v.AddRefWeakRef();
            else
                v.AddRefInternal();
        }
    }
    __forceinline ~Value() { Release(); }
    bool IsNullOrUndefined() const {
        unsigned kind = Flags & 31;
        return kind == kUndefined ||
               (((kind >= kObject && kind <= kLastObjectKind) || kind == kString) && !value.VS._1.VObj);
    }
    bool IsCallable() const {
        int kind = Flags & 31;
        return kind >= kObject || (kind >= 5 && kind <= 7);
    }
    CheckResult Convert2Int32(long &result) const;
    void Assign(const Value &other);
    void Assign(Object *v);
    void Pick(Object *v);
    __forceinline void Release() {
        if (GetKind() > kLastNotRefCounted) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }
    __forceinline void SetObject(Object *obj) {
        Release();
        UInt32 &flags = Flags;
        flags = (flags & ~31u) | kObject;
        SetPayload(obj);
    }
    __forceinline void SetNull() {
        Release();
        Flags = (Flags & ~31u) | kObject;
        SetPayload(0);
    }
    __forceinline void SetPayload(Object *obj) {
        VU payload;
        payload.VS._1.VObj = obj;
        value = payload;
    }
};
namespace Instances {
namespace fl {
class Array;
}
}
class VM;
class Traits {
    char slots[112];
    int64_t Flags;
    int TraitsType;

  public:
    VM *pVM;
};
class VM {
    char state[16];

  public:
    void *StringManagerRef;
    void *GC, *UI;
    bool InInitializer;
    MemoryHeap *MHeap;
    Pickable<Instances::fl::Array> MakeArray() const;
};
template <int Stat> class RefCountBaseGC {
    void *vfptr, *pRCC;
    RefCountBaseGC *pNext, *pPrev;
    UInt32 RefCount;
};
class Object : public RefCountBaseGC<328> {
    Traits *pTraits;
    void *DynAttrs, *pUserDataHolder;

  public:
    VM &GetVM() const { return *pTraits->pVM; }
};
}
}

// Array storage starts with the data pointer, size and capacity. These calls take that base subobject.
template <class T> struct ArrayDH;
extern void Scaleform_ArrayDataBase_ResizeNoConstruct(ArrayDH<GFx::AS3::Value> *self, const void *pheapAddr, UPInt newSize);
extern void Scaleform_ArrayDataDH_PushBack(ArrayDH<GFx::AS3::Value> *self, const GFx::AS3::Value &val);
extern void Scaleform_ArrayBase_Resize(ArrayDH<GFx::AS3::Value> *self, UPInt newSize);
extern const ArrayDH<GFx::AS3::Value> &Scaleform_ArrayBase_op_assign(ArrayDH<GFx::AS3::Value> *self,
                                                     const ArrayDH<GFx::AS3::Value> &a);
template <class T> struct ArrayDH {
    T *Data;
    UPInt Size, Capacity;
    MemoryHeap *pHeap;
    explicit ArrayDH(MemoryHeap *heap) : Data(0), Size(0), Capacity(0), pHeap(heap) {}
    __forceinline ~ArrayDH() {
        // Keep the reverse cursor unsigned so an empty array never forms a pointer before Data.
        UPInt cursor = reinterpret_cast<UPInt>(Data) - sizeof(T) + Size * sizeof(T);
        for (UPInt count = Size; count; --count, cursor -= sizeof(T))
            reinterpret_cast<T *>(cursor)->~T();
        Scaleform_Memory_pGlobalHeap->vfptr->Free(Scaleform_Memory_pGlobalHeap, Data);
    }
    __forceinline void PushBack(const T &v) {
        Scaleform_ArrayDataBase_ResizeNoConstruct(this, pHeap, Size + 1);
        new (Data + Size - 1) T(v);
    }
    T &operator[](UPInt i) { return Data[i]; }
};
template <class A, class B> struct Pair {
    A First;
    B Second;
};

namespace GFx {
namespace AS3 {
namespace Impl {
// The hash operations take the table at the start of ValueH. The heap travels separately.
struct ValueHash;
extern void Scaleform_HashSetBase_dtor(ValueHash *self);
extern void Scaleform_HashSetBase_Set(ValueHash *self, const void *pmemAddr, const void *key);
extern void Scaleform_HashSetBase_Clear(ValueHash *self);
extern void Scaleform_HashSetBase_Assign(ValueHash *self, const void *pmemAddr, const ValueHash &src);
struct ValueHash {
    struct NodeRef {
        const UPInt &Key;
        const Value &Data;
        NodeRef(const UPInt &key, const Value &v) : Key(key), Data(v) {}
    };
    void *pTable;
    MemoryHeap *pHeap;
    explicit ValueHash(MemoryHeap *heap) : pTable(0), pHeap(heap) {}
    void operator=(const ValueHash &src) {
        Scaleform_HashSetBase_Assign(this, src.pHeap, src);
        pHeap = src.pHeap;
    }
    __forceinline ~ValueHash() { Scaleform_HashSetBase_dtor(this); }
    void Set(const UPInt &key, const Value &v) {
        NodeRef ref(key, v);
        Scaleform_HashSetBase_Set(this, pHeap, &ref);
    }
};
extern const void *DAT_142ebf8a8[];
extern const void *DAT_142ebf8b8[];
class ArrayFunc {
  public:
    const void **vfptr;
    // Destruction restores the base dispatch table before the pair storage is freed.
    explicit ArrayFunc(const void **vtable) : vfptr(vtable) {}
};
typedef ArrayDH<Pair<const Value *, UInt32>> ValuePairs;
struct ValuePtrCollector : ArrayFunc {
    ValuePairs &Pairs;
    ~ValuePtrCollector() { vfptr = DAT_142ebf8a8; }
    explicit ValuePtrCollector(ValuePairs &pairs) : ArrayFunc(DAT_142ebf8b8), Pairs(pairs) {}
};
template <class A, class B, class C> struct Triple {
    A First;
    B Second;
    C Third;
};
typedef ArrayDH<Triple<double, const Value *, UInt32>> NumberPairs;
// The string array has separate cleanup paths for an abandoned sort and a completed sort.
struct StringPairs {
    typedef Triple<ASString, const Value *, UInt32> Entry;
    Entry *Data;
    UPInt Size, Capacity;
    MemoryHeap *pHeap;
    explicit StringPairs(MemoryHeap *heap) : Data(0), Size(0), Capacity(0), pHeap(heap) {}
    Entry &operator[](UPInt i) { return Data[i]; }
    __forceinline void Destroy() {
        // Keep the reverse cursor unsigned so an empty array never forms a pointer before Data.
        UPInt cursor = reinterpret_cast<UPInt>(Data) - sizeof(Entry) + Size * sizeof(Entry);
        for (UPInt count = Size; count; --count, cursor -= sizeof(Entry))
            reinterpret_cast<Entry *>(cursor)->~Entry();
        Scaleform_Memory_pGlobalHeap->vfptr->Free(Scaleform_Memory_pGlobalHeap, Data);
    }
};
// The array data base begins at the array address.
extern void Scaleform_ArrayDataBase_dtor(StringPairs *self);
extern const void *DAT_142ebf8d8[];
extern const void *DAT_142ebf8c8[];
struct NumberCollector : ArrayFunc {
    NumberPairs &Pairs;
    ~NumberCollector() { vfptr = DAT_142ebf8a8; }
    explicit NumberCollector(NumberPairs &pairs) : ArrayFunc(DAT_142ebf8d8), Pairs(pairs) {}
};
struct StringCollector : ArrayFunc {
    VM &Vm;
    StringPairs &Pairs;
    StringCollector(VM &vm, StringPairs &pairs) : ArrayFunc(DAT_142ebf8c8), Vm(vm), Pairs(pairs) {}
};
class CompareValuePtr {
    const bool Desc;
    VM &Vm;
    const Value &Func;
    int Compare(const Value &a, const Value &b) const;
  public:
    CompareValuePtr(long flags, const Object &obj, const Value &func)
        : Desc((flags & 2) != 0), Vm(obj.GetVM()), Func(func) {}
    bool Equal(const Pair<const Value *, UInt32> &a, const Pair<const Value *, UInt32> &b) const {
        return Compare(*a.First, *b.First) == 0;
    }
};
struct CompareAsNumber {
    const bool Desc;
    explicit CompareAsNumber(long flags) : Desc((flags & 2) != 0) {}
    bool Equal(const Triple<double, const Value *, UInt32> &a,
               const Triple<double, const Value *, UInt32> &b) const {
        return a.First == b.First;
    }
};
class CompareAsString {
    const bool Desc, CaseInsensitive, UseLocale;
    int Compare(const ASString &a, const ASString &b) const;
  public:
    explicit CompareAsString(long flags)
        : Desc((flags & 2) != 0), CaseInsensitive((flags & 1) != 0), UseLocale((flags & 1024) != 0) {}
    bool Equal(const Triple<ASString, const Value *, UInt32> &a,
               const Triple<ASString, const Value *, UInt32> &b) const {
        return Compare(a.First, b.First) == 0;
    }
};
// Each sort takes the array by reference and a copy of its comparator.
extern bool Scaleform_Alg_QuickSortSlicedSafe(ValuePairs &arr, UPInt start, UPInt end, CompareValuePtr less);
extern bool Scaleform_Alg_QuickSortSlicedSafe_2(NumberPairs &arr, UPInt start, UPInt end, CompareAsNumber less);
extern bool Scaleform_Alg_QuickSortSlicedSafe_3(StringPairs &arr, UPInt start, UPInt end, CompareAsString less);
class SparseArray {
    UPInt Length, ValueHLowInd, ValueHHighInd;
    const Value DefaultValue;
    ArrayDH<Value> ValueA;
    ValueHash ValueH;
    void CutHash(UPInt pos, UPInt del_num, SparseArray *deleted);
    __forceinline void ClearHash() {
        Scaleform_HashSetBase_Clear(&ValueH);
        ValueHLowInd = 0;
        ValueHHighInd = 0;
    }

  public:
    explicit SparseArray(MemoryHeap *heap)
        : Length(0), ValueHLowInd(0), ValueHHighInd(0), DefaultValue(), ValueA(heap), ValueH(heap) {}
    const Value &At(UPInt ind) const;
    void ForEach(ArrayFunc &f) const;
    UPInt GetSize() const { return Length; }
    __forceinline void AppendIndex(const Value &v) {
        if (Length == ValueA.Size)
            ValueA.PushBack(v);
        else {
            ValueHHighInd = Length;
            ValueH.Set(ValueHHighInd, v);
        }
        ++Length;
    }
    __forceinline void Append(const Value &v) {
        if (Length == ValueA.Size)
            Scaleform_ArrayDataDH_PushBack(&ValueA, v);
        else {
            ValueHHighInd = Length;
            ValueH.Set(ValueHHighInd, v);
        }
        ++Length;
    }
    __forceinline void Resize(UPInt size) {
        if (!size) {
            Scaleform_ArrayDataBase_ResizeNoConstruct(&ValueA, ValueA.pHeap, 0);
            ClearHash();
        } else if (size <= ValueA.Size && ValueA.Size) {
            Scaleform_ArrayBase_Resize(&ValueA, size);
            ClearHash();
        } else if (size < ValueHLowInd)
            ClearHash();
        else if (size < ValueHHighInd)
            CutHash(size, ValueHHighInd - size + 1, 0);
        Length = size;
    }
    __forceinline void operator=(const SparseArray &other) {
        if (this != &other) {
            Length = other.Length;
            ValueHLowInd = other.ValueHLowInd;
            ValueHHighInd = other.ValueHHighInd;
            ValueH = other.ValueH;
            Scaleform_ArrayBase_op_assign(&ValueA, other.ValueA);
        }
    }
};
}
namespace Instances {
namespace fl {
class Array : public Object {
    Impl::SparseArray SA;
    enum { UNIQUESORT = 4, RETURNINDEXEDARRAY = 8, NUMERIC = 16 };

  public:
    void AS3sort(Value &result, unsigned argc, const Value *const argv);
};

// src: PC_PDB_2019 0x14217b050
void Array::AS3sort(Value &result, unsigned argc, const Value *const argv) {
    Value compareFunction;
    long flags = 0;
    if (argc) {
        if (argv[0].IsCallable())
            compareFunction.Assign(argv[0]);
        else if (!argv[0].Convert2Int32(flags))
            return;
    }
    if (argc > 1 && !argv[1].Convert2Int32(flags))
        return;

    Impl::SparseArray newSA(GetVM().MHeap);
    if (!compareFunction.IsNullOrUndefined()) {
        Impl::ValuePairs pairs(GetVM().MHeap);
        Impl::ValuePtrCollector vc(pairs);
        SA.ForEach(vc);
        UPInt size;
        {
            Impl::CompareValuePtr functor(flags, *this, compareFunction);
            Impl::Scaleform_Alg_QuickSortSlicedSafe(pairs, 0, pairs.Size, functor);
            size = pairs.Size;
            if (flags & UNIQUESORT) {
                for (UInt32 i = 1; i < size; ++i) {
                    if (functor.Equal(pairs[i - 1], pairs[i])) {
                        result.SetObject(0);
                        return;
                    }
                }
            }
        }
        if (flags & RETURNINDEXEDARRAY) {
            for (UPInt i = 0; i < size; ++i)
                newSA.AppendIndex(pairs[i].Second);
        } else {
            for (UPInt i = 0; i < size; ++i)
                newSA.Append(*pairs[i].First);
        }
        if (size < SA.GetSize())
            newSA.Resize(SA.GetSize());
    } else if (flags & NUMERIC) {
        Impl::NumberPairs pairs(GetVM().MHeap);
        Impl::NumberCollector vc(pairs);
        SA.ForEach(vc);
        UPInt size;
        {
            Impl::CompareAsNumber functor(flags);
            Impl::Scaleform_Alg_QuickSortSlicedSafe_2(pairs, 0, pairs.Size, functor);
            size = pairs.Size;
            if (flags & UNIQUESORT) {
                for (UInt32 i = 1; i < size; ++i) {
                    if (functor.Equal(pairs[i - 1], pairs[i])) {
                        result.SetObject(0);
                        return;
                    }
                }
            }
        }
        if (flags & RETURNINDEXEDARRAY) {
            for (UPInt i = 0; i < size; ++i) {
                newSA.AppendIndex(pairs.Data[i].Third);
            }
        } else {
            for (UPInt i = 0; i < size; ++i) {
                newSA.Append(*pairs.Data[i].Second);
            }
        }
        if (size < SA.GetSize())
            newSA.Resize(SA.GetSize());
    } else {
        Impl::StringPairs pairs(GetVM().MHeap);
        Impl::StringCollector vc(GetVM(), pairs);
        SA.ForEach(vc);
        UPInt size;
        {
            Impl::CompareAsString functor(flags);
            Impl::Scaleform_Alg_QuickSortSlicedSafe_3(pairs, 0, pairs.Size, functor);
            size = pairs.Size;
            if (flags & UNIQUESORT) {
                for (UInt32 i = 1; i < size; ++i) {
                    if (functor.Equal(pairs[i - 1], pairs[i])) {
                        result.SetNull();
                        vc.vfptr = Impl::DAT_142ebf8a8;
                        Impl::Scaleform_ArrayDataBase_dtor(&pairs);
                        return;
                    }
                }
            }
        }
        if (flags & RETURNINDEXEDARRAY) {
            for (UPInt i = 0; i < size; ++i)
                newSA.AppendIndex(pairs[i].Third);
        } else {
            for (UPInt i = 0; i < size; ++i)
                newSA.Append(*pairs[i].Second);
        }
        if (size < SA.GetSize())
            newSA.Resize(SA.GetSize());
        vc.vfptr = Impl::DAT_142ebf8a8;
        pairs.Destroy();
    }

    if (flags & RETURNINDEXEDARRAY) {
        Pickable<Array> newArr = GetVM().MakeArray();
        result.Pick(newArr.pObject);
        newArr.pObject->SA = newSA;
    } else {
        SA = newSA;
        result.Assign(this);
    }
}
}
}
}
}
}
}   // namespace f4m_14217b050

// @f4 0x14217bc80
// Scaleform::GFx::AS3::Instances::fl::Array::AS3sortOn   as3_obj_array.cpp:1462
namespace f4m_14217bc90 {
namespace Scaleform {
typedef unsigned long UInt32;
typedef size_t UPInt;
struct MemoryHeap {
    struct VTable {
        void *slots[12];
        void (*Free)(MemoryHeap *, void *);
    } *vfptr;
};
extern MemoryHeap *Scaleform_Memory_pGlobalHeap;
template <class T> class Pickable {
  public:
    T *pObject;
    explicit Pickable(T *obj) : pObject(obj) {}
};

namespace GFx {
struct ASStringManager;
struct ASStringNode {
    const char *pData;
    ASStringManager *pManager;
    ASStringNode *pLower;
    unsigned RefCount, HashFlags;
    UPInt Size;
    void ReleaseNode();
};
struct ASStringManager {
    char storage[64];
    ASStringNode EmptyStringNode;
};
class ASString {
    ASStringNode *pNode;

  public:
    explicit ASString(ASStringManager &m) : pNode(&m.EmptyStringNode) { ++pNode->RefCount; }
    __forceinline ~ASString() {
        ASStringNode *node = pNode;
        if (!--node->RefCount)
            node->ReleaseNode();
    }
};
namespace AS3 {
class CheckResult {
    bool Result;

  public:
    explicit CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }
};
class Object;
class Value {
    UInt32 Flags;
    struct Extra {
        void *pWeakProxy;
    } Bonus;
    union VU {
        struct {
            Object *pObject;
            void *pClosure;
        } VS;
        UInt32 VUInt;
        double VNumber;
    } value;
    enum Kind { kUndefined, kUInt = 3, kLastNotRefCounted = 9, kString = 10, kObject = 12, kLastObjectKind = 15 };
    Kind GetKind() const { return Kind(Flags & 31); }
    bool IsWeakRef() const { return (Flags & 512) != 0; }
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();
    void ReleaseInternal();

  public:
    Value() : Flags(kUndefined) { Bonus.pWeakProxy = 0; }
    Value(UInt32 n) : Flags(kUInt) {
        Bonus.pWeakProxy = 0;
        value.VUInt = n;
    }
    Value(const ASString &s);
    __forceinline Value(const Value &v) : Flags(v.Flags), Bonus(v.Bonus), value(v.value) {
        if (v.GetKind() > kLastNotRefCounted) {
            if (v.IsWeakRef())
                v.AddRefWeakRef();
            else
                v.AddRefInternal();
        }
    }
    __forceinline ~Value() {
        if (GetKind() > kLastNotRefCounted) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }
    bool IsNullOrUndefined() const {
        unsigned kind = Flags & 31;
        return kind == kUndefined ||
               (((kind >= kObject && kind <= kLastObjectKind) || kind == kString) && !value.VS.pObject);
    }
    Object *GetObject() const { return value.VS.pObject; }
    CheckResult Convert2String(ASString &result) const;
    CheckResult Convert2UInt32(UInt32 &result) const;
};
namespace Instances {
namespace fl {
class Array;
}
}
class VM;
class Traits {
    char slots[112];
    int64_t Flags;
    int TraitsType;

  public:
    VM *pVM;
    bool IsClassTraits() const { return (Flags & 32) != 0; }
    bool IsInstanceTraits() const { return !IsClassTraits(); }
    bool IsArray() const { return TraitsType == 7 && IsInstanceTraits(); }
};
struct StringManager {
    ASStringNode *Builtins[65];
    ASStringManager *pManager;
};
class VM {
    char state[16];

  public:
    StringManager &StringManagerRef;
    void *GC, *UI;
    bool InInitializer;
    MemoryHeap *MHeap;
    Traits &GetValueTraits(const Value &v) const;
    Pickable<Instances::fl::Array> MakeArray() const;
};
template <int Stat> class RefCountBaseGC {
    void *vfptr, *pRCC;
    RefCountBaseGC *pNext, *pPrev;
    mutable UInt32 RefCount;
    void ReleaseInternal() const;

  public:
    void AddRef() const { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release() const {
        if (RefCount & 0x3fffff) {
            --RefCount;
            ReleaseInternal();
        }
    }
};
class Object : public RefCountBaseGC<328> {
    Traits *pTraits;
    void *DynAttrs, *pUserDataHolder;

  public:
    VM &GetVM() const { return *pTraits->pVM; }
};
template <class T> class SPtr {
    T *pObject;
    void Release() {
        if (pObject) {
            UPInt ptr = reinterpret_cast<UPInt>(pObject);
            if (ptr & 1)
                pObject = reinterpret_cast<T *>(ptr - 1);
            else
                pObject->Release();
        }
    }

  public:
    void Clear() {
        if (pObject) {
            Release();
            pObject = 0;
        }
    }
    void operator=(T *p) {
        if (p != pObject) {
            if (p)
                p->AddRef();
            Release();
            pObject = p;
        }
    }
    void operator=(Pickable<T> p) {
        if (p.pObject != pObject) {
            Release();
            pObject = p.pObject;
        }
    }
};
}
}

// Array storage starts with the data pointer, size and capacity. These calls take that base subobject.
template <class T> struct ArrayDH;
extern void Scaleform_ArrayDataBase_ResizeNoConstruct(ArrayDH<GFx::AS3::Value> *self, const void *pheapAddr, UPInt newSize);
extern void Scaleform_ArrayDataBase_Reserve(ArrayDH<UInt32> *self, const void *pheapAddr, UPInt newCapacity);
extern const ArrayDH<GFx::AS3::Value> &Scaleform_ArrayBase_op_assign(ArrayDH<GFx::AS3::Value> *self,
                                                     const ArrayDH<GFx::AS3::Value> &a);
template <class T> struct ArrayDH {
    T *Data;
    UPInt Size, Capacity;
    MemoryHeap *pHeap;
    explicit ArrayDH(MemoryHeap *heap) : Data(0), Size(0), Capacity(0), pHeap(heap) {}
    __forceinline ~ArrayDH() {
        T *p = Data + Size - 1;
        for (UPInt count = Size; count; --count, --p)
            p->~T();
        Scaleform_Memory_pGlobalHeap->vfptr->Free(Scaleform_Memory_pGlobalHeap, Data);
    }
    __forceinline void PushBack(const T &v) {
        Scaleform_ArrayDataBase_ResizeNoConstruct(this, pHeap, Size + 1);
        new (Data + Size - 1) T(v);
    }
    __forceinline void Resize(UPInt size) {
        UPInt old = Size;
        Scaleform_ArrayDataBase_ResizeNoConstruct(this, pHeap, size);
        if (size > old) {
            T *p = Data + old;
            for (UPInt count = size - old; count; --count, ++p)
                new (p) T;
        }
    }
    T &operator[](UPInt i) { return Data[i]; }
};
template <> __forceinline void ArrayDH<UInt32>::Resize(UPInt size) {
    if (size < Size) {
        if (size < Capacity / 2)
            Scaleform_ArrayDataBase_Reserve(this, pHeap, size);
    } else if (size > Capacity) {
        Scaleform_ArrayDataBase_Reserve(this, pHeap, size + size / 4);
    }
    Size = size;
}
template <class A, class B> struct Pair {
    A First;
    B Second;
};

namespace GFx {
namespace AS3 {
namespace Impl {
// The hash operations take the table at the start of ValueH. The heap travels separately.
struct ValueHash;
extern void Scaleform_HashSetBase_dtor(ValueHash *self);
extern void Scaleform_HashSetBase_Set(ValueHash *self, const void *pmemAddr, const void *key);
extern void Scaleform_HashSetBase_Clear(ValueHash *self);
extern void Scaleform_HashSetBase_Assign(ValueHash *self, const void *pmemAddr, const ValueHash &src);
struct ValueHash {
    struct NodeRef {
        const UPInt &Key;
        const Value &Data;
        NodeRef(const UPInt &key, const Value &v) : Key(key), Data(v) {}
    };
    void *pTable;
    MemoryHeap *pHeap;
    explicit ValueHash(MemoryHeap *heap) : pTable(0), pHeap(heap) {}
    void operator=(const ValueHash &src) {
        Scaleform_HashSetBase_Assign(this, src.pHeap, src);
        pHeap = src.pHeap;
    }
    __forceinline ~ValueHash() { Scaleform_HashSetBase_dtor(this); }
    void Set(const UPInt &key, const Value &v) {
        NodeRef ref(key, v);
        Scaleform_HashSetBase_Set(this, pHeap, &ref);
    }
};
extern const void *DAT_142ebf8a8[];
extern const void *DAT_142ebf8b8[];
class ArrayFunc {
  public:
    const void **vfptr;
    // Destruction restores the base dispatch table before the pair storage is freed.
    explicit ArrayFunc(const void **vtable) : vfptr(vtable) {}
    __forceinline ~ArrayFunc() { vfptr = DAT_142ebf8a8; }
};
typedef ArrayDH<Pair<const Value *, UInt32>> ValuePairs;
struct ValuePtrCollector : ArrayFunc {
    ValuePairs &Pairs;
    explicit ValuePtrCollector(ValuePairs &pairs) : ArrayFunc(DAT_142ebf8b8), Pairs(pairs) {}
};
class CompareOn {
    VM &Vm;
    const ArrayDH<Value> &Fields;
    const ArrayDH<UInt32> &Flags;
    double Compare(const Value &a, const Value &b) const;

  public:
    CompareOn(VM &vm, const ArrayDH<Value> &fields, const ArrayDH<UInt32> &flags)
        : Vm(vm), Fields(fields), Flags(flags) {}
    bool Equal(const Pair<const Value *, UInt32> &a, const Pair<const Value *, UInt32> &b) const {
        return Compare(*a.First, *b.First) == 0;
    }
};
// The sort receives the pair array by address and a separate copy of the comparator.
extern bool Scaleform_Alg_QuickSortSlicedSafe_4(ValuePairs &arr, UPInt start, UPInt end, CompareOn less);
class SparseArray {
    UPInt Length, ValueHLowInd, ValueHHighInd;
    const Value DefaultValue;
    ArrayDH<Value> ValueA;
    ValueHash ValueH;
    void CutHash(UPInt pos, UPInt del_num, SparseArray *deleted);
    __forceinline void ClearHash() {
        Scaleform_HashSetBase_Clear(&ValueH);
        ValueHLowInd = 0;
        ValueHHighInd = 0;
    }

  public:
    explicit SparseArray(MemoryHeap *heap)
        : Length(0), ValueHLowInd(0), ValueHHighInd(0), DefaultValue(), ValueA(heap), ValueH(heap) {}
    const Value &At(UPInt ind) const;
    void ForEach(ArrayFunc &f) const;
    UPInt GetSize() const { return Length; }
    __forceinline void Append(const Value &v) {
        if (Length == ValueA.Size)
            ValueA.PushBack(v);
        else {
            ValueHHighInd = Length;
            ValueH.Set(ValueHHighInd, v);
        }
        ++Length;
    }
    __forceinline void Resize(UPInt size) {
        if (!size) {
            Scaleform_ArrayDataBase_ResizeNoConstruct(&ValueA, ValueA.pHeap, 0);
            ClearHash();
        } else if (size <= ValueA.Size && ValueA.Size) {
            ValueA.Resize(size);
            ClearHash();
        } else if (size < ValueHLowInd)
            ClearHash();
        else if (size < ValueHHighInd)
            CutHash(size, ValueHHighInd - size + 1, 0);
        Length = size;
    }
    __forceinline void operator=(const SparseArray &other) {
        if (this != &other) {
            Length = other.Length;
            ValueHLowInd = other.ValueHLowInd;
            ValueHHighInd = other.ValueHHighInd;
            ValueH = other.ValueH;
            Scaleform_ArrayBase_op_assign(&ValueA, other.ValueA);
        }
    }
};
}
namespace Instances {
namespace fl {
class Array : public Object {
    Impl::SparseArray SA;
    enum { UNIQUESORT = 4, RETURNINDEXEDARRAY = 8 };

  public:
    void AS3sortOn(SPtr<Array> &result, const Value &fieldName, const Value &options);
};

// src: PC_PDB_2019 0x14217bc90
void Array::AS3sortOn(SPtr<Array> &result, const Value &fieldName, const Value &options) {
    MemoryHeap *heap = GetVM().MHeap;
    ASString tmp(*GetVM().StringManagerRef.pManager);
    ArrayDH<Value> fields(heap);
    ArrayDH<UInt32> flags(heap);

    if (GetVM().GetValueTraits(fieldName).IsArray()) {
        const Array *names = static_cast<Array *>(fieldName.GetObject());
        for (UPInt i = 0; i < names->SA.GetSize(); ++i) {
            if (!names->SA.At(i).Convert2String(tmp))
                return;
            fields.PushBack(tmp);
        }
    } else {
        if (!fieldName.Convert2String(tmp))
            return;
        fields.PushBack(tmp);
    }

    flags.Resize(fields.Size);
    for (UPInt i = 0; i < flags.Size; ++i)
        flags[i] = 0;
    if (!options.IsNullOrUndefined()) {
        UInt32 num;
        if (GetVM().GetValueTraits(options).IsArray()) {
            const Array *opts = static_cast<Array *>(options.GetObject());
            if (opts->SA.GetSize() == fields.Size) {
                for (UPInt i = 0; i < opts->SA.GetSize() && i < flags.Size; ++i) {
                    if (!opts->SA.At(i).Convert2UInt32(num))
                        return;
                    flags[i] = num;
                }
            }
        } else {
            if (!options.Convert2UInt32(num))
                return;
            for (UPInt i = 0; i < flags.Size; ++i)
                flags[i] = num;
        }
    }

    {
        Impl::SparseArray newSA(heap);
        Impl::ValuePairs pairs(GetVM().MHeap);
        Impl::ValuePtrCollector vc(pairs);
        SA.ForEach(vc);
        UPInt size;
        UInt32 flag_set;
        {
            Impl::CompareOn functor(GetVM(), fields, flags);
            Impl::Scaleform_Alg_QuickSortSlicedSafe_4(pairs, 0, pairs.Size, functor);
            flag_set = flags[0];
            size = pairs.Size;
            if (flag_set & UNIQUESORT) {
                for (UInt32 i = 1; i < size; ++i) {
                    if (functor.Equal(pairs[i - 1], pairs[i])) {
                        result.Clear();
                        return;
                    }
                }
            }
        }

        if (flag_set & RETURNINDEXEDARRAY) {
            for (UPInt i = 0; i < size; ++i) {
                newSA.Append(pairs[i].Second);
            }
        } else {
            for (UPInt i = 0; i < size; ++i) {
                const auto *data = pairs.Data;
                newSA.Append(*data[i].First);
            }
        }
        if (size < SA.GetSize())
            newSA.Resize(SA.GetSize());

        if (flag_set & RETURNINDEXEDARRAY) {
            Pickable<Array> newArr = GetVM().MakeArray();
            result = newArr;
            newArr.pObject->SA = newSA;
        } else {
            SA = newSA;
            result = this;
        }
    }
}
}
}
}
}
}
}   // namespace f4m_14217bc90

// @f4 0x14217cfe0
// Scaleform::GFx::AS3::InstanceTraits::fl::String::AS3substr   as3_obj_string.cpp:706
namespace f4m_14217cff0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint64_t unk00[3];
    uint32_t RefCount;

    void ReleaseNode();

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASStringManager {
public:
    uint64_t unk00[8];
    ASStringNode EmptyStringNode;
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }

    unsigned int GetLength() const;
    ASStringNode* SubstringNode(int start, int end) const;
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool v) : Result(v) {}
    operator bool() const { return Result; }
};

class StringManager {
public:
    uint64_t unk00[65];
    ASStringManager* pStringManager;

    ASString CreateEmptyString() {
        return ASString(&pStringManager->EmptyStringNode);
    }
};

struct ThunkInfo {
    uint64_t unk00[6];
};

class VM {
public:
    virtual ~VM();
    uint8_t unk08[8];
    StringManager& StringManagerRef;

    StringManager& GetStringManager() const { return StringManagerRef; }
};

class Value {
public:
    uint64_t unk00[4];

    CheckResult Convert2String(ASString& result) const;
    CheckResult Convert2Number(double& result) const;
    void Assign(const ASString& s);
};

namespace InstanceTraits {
namespace fl {

class Object {
public:
    uint64_t unk00[30];
};

class String : public Object {
public:
    static void AS3substr(
        const ThunkInfo& ti,
        VM& vm,
        const Value& _this,
        Value& result,
        unsigned int argc,
        const Value* argv);
};

static inline ASString SubstrHelper(StringManager& sm, const ASString& str, int start, int length) {
    if (length == 0) {
        return sm.CreateEmptyString();
    }
    if (start < 0) {
        start = 0;
    }
    const int curLen = static_cast<int>(str.GetLength());
    if (start >= curLen) {
        return sm.CreateEmptyString();
    }
    if (length < 0 || start + length > curLen) {
        length = curLen - start;
    }
    return ASString(str.SubstringNode(start, start + length));
}

// src: PC_PDB_2019 0x14217cff0
void String::AS3substr(
    const ThunkInfo& ti,
    VM& vm,
    const Value& _this,
    Value& result,
    unsigned int argc,
    const Value* argv)
{
    (void)ti;
    StringManager& sm = vm.GetStringManager();
    ASString thisStr = sm.CreateEmptyString();
    if (!_this.Convert2String(thisStr)) {
        return;
    }

    int length = -1;
    int start = 0;
    const unsigned int strLen = thisStr.GetLength();
    double startNumber;
    double lengthNumber;

    if (argc >= 1) {
        if (!argv[0].Convert2Number(startNumber)) {
            return;
        }
        start = (startNumber > static_cast<double>(strLen)) ? static_cast<int>(strLen) : static_cast<int>(startNumber);
        if (start < 0) {
            start += static_cast<int>(strLen);
        }
    }

    if (argc >= 2) {
        if (!argv[1].Convert2Number(lengthNumber)) {
            return;
        }
        length = (lengthNumber > static_cast<double>(strLen)) ? static_cast<int>(strLen) : static_cast<int>(lengthNumber);
        length = (length < 0) ? 0 : length;
    }

    result.Assign(SubstrHelper(sm, thisStr, start, length));
}

} // namespace fl
} // namespace InstanceTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14217cff0

// @f4 0x14217d1a0
// Scaleform::GFx::AS3::InstanceTraits::fl::String::AS3substring   as3_obj_string.cpp:755
namespace f4m_14217d1b0 {
extern void AS3_Value_ReleaseInternal(void *);
extern double GFx_NumberUtil_NEGATIVE_INFINITY();
namespace Scaleform { namespace GFx {
struct ASStringNode {
    const char *pData;
    void *pManager;
    ASStringNode *pLower;
    unsigned long RefCount, HashFlags, Size;
    void ReleaseNode();
};
class ASConstString {
public:
    ASStringNode *pNode;
    unsigned GetLength() const;
    ASStringNode *SubstringNode(int, int) const;
};
class ASString : public ASConstString {
public:
    explicit ASString(ASStringNode *p) { pNode = p; ++pNode->RefCount; }
    ASString(const ASString &rhs) { pNode = rhs.pNode; ++pNode->RefCount; }
    ASString Substring(int start, int end) const { return ASString(SubstringNode(start, end)); }
    ~ASString() { ASStringNode *node = pNode; if (!--node->RefCount) node->ReleaseNode(); }
};
namespace AS3 {
struct ThunkInfo;
class CheckResult {
public:
    bool Result;
    ~CheckResult() {}
};
class Value {
public:
    unsigned long Flags;
    void *Bonus;
    union Payload { double number; void *pointers[2]; } value;
    explicit Value(double n) : Flags(4), Bonus(0) { value.number = n; }
    ~Value() {
        if (static_cast<int>(Flags & 31) > 9) {
            if (static_cast<unsigned char>(Flags >> 9) & 1) ReleaseWeakRef();
            else AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef();
public:
    CheckResult Convert2String(ASString &) const;
    CheckResult Convert2Number(double &) const;
    void Assign(const ASString &);
    bool IsNaN() const {
        union Bits { double num; uint64_t bits; } b;
        b.num = value.number;
        return (b.bits & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL &&
               (b.bits & 0xfffffffffffffULL) != 0;
    }
};
class StringManager {
public:
    ASStringNode *Builtins[65];
    struct Manager { char pool[64]; ASStringNode EmptyStringNode; } *pStringManager;
    ASStringNode *empty() const { return &pStringManager->EmptyStringNode; }
};
class VM {
public:
    void *vt;
    bool Initialized, InDestructor, LoadingAbcFile;
    StringManager &StringManagerRef;
};
namespace InstanceTraits { namespace fl {
class String {
public:
    static ASString StringSubstring(StringManager &sm, const ASString &self, int start, int length) {
        if (length == 0) return ASString(sm.empty());
        if (start < 0) start = 0;
        int len = self.GetLength();
        if (start >= len) return ASString(sm.empty());
        if (length < 0 || start + length > len) length = len - start;
        return self.Substring(start, start + length);
    }
    static void AS3substring(const ThunkInfo &, VM &, const Value &, Value &, unsigned, const Value *);
};
// src: PC_PDB_2019 0x14217d1b0
void String::AS3substring(const ThunkInfo &ti, VM &vm, const Value &_this, Value &result,
                          unsigned argc, const Value *argv) {
    StringManager &strings = vm.StringManagerRef;
    ASString str(strings.empty());
    if (!_this.Convert2String(str).Result) return;
    unsigned length = str.GetLength();
    double start = 0.0, end = 2147483647.0;
    if (argc >= 1 && !argv[0].Convert2Number(start).Result) return;
    if (argc >= 2 && !argv[1].Convert2Number(end).Result) return;
    Value startValue(start);
    if (startValue.IsNaN()) start = GFx_NumberUtil_NEGATIVE_INFINITY();
    Value endValue(end);
    if (endValue.IsNaN()) end = GFx_NumberUtil_NEGATIVE_INFINITY();
    if (end == start) {
        result.Assign(ASString(strings.empty()));
    } else {
        int first = start > length ? static_cast<int>(length) : static_cast<int>(start);
        int last = end > length ? static_cast<int>(length) : static_cast<int>(end);
        if (last < first) { int tmp = first; first = last; last = tmp; }
        if (first < 0) first = 0;
        result.Assign(StringSubstring(strings, str, first, last - first));
    }
}
}}}}}
}   // namespace f4m_14217d1b0

// @f4 0x14217d5b0
// Scaleform::GFx::AS3::Instances::fl::XMLList::AS3text   as3_obj_xmllist.cpp:477
namespace f4m_14217d5c0 {
// Scaleform::GFx::AS3::Instances::fl::XMLList vftable (unnamed in the symbol map)
extern const void* const DAT_142ec25a0[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }

        T* pV;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASStringNode* GetNode() const { return pNode; }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASString CreateEmptyString() { return ASString(&EmptyStringNode); }
            ASString GetNullString() { return ASString(&NullStringNode); }

            void* unk00[8];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };
    }

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        ArrayData() : ArrayDataBase<T, Allocator, SizePolicy>() {}

        void Append(const T* const other, UPInt count);
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        const T& operator[](UPInt index) const { return Data.Data[index]; }
        const T* GetDataPtr() const { return Data.Data; }
        void Append(const T* other, UPInt count) { Data.Append(other, count); }

        ArrayLH() : Data() {}

        ArrayData<T, AllocatorLH<T, SID>, SizePolicy> Data;
    };

    namespace GFx
    {
        namespace AS3
        {
            // GC ref-counted base: the count shares its dword with GC flag bits
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF
                };

                void Release()
                {
                    if ((RefCount & Mask_RefCount) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;

            public:
                const void* const* vfptr;
                void* unk08[3];
                unsigned RefCount;
            };

            // AS3 smart pointer: a set low bit marks a pointer that holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }

                SPtr& SetPtr(T* p);
                SPtr& operator=(const Pickable<T>& v)
                {
                    if (v.GetPtr() != pObject)
                    {
                        Release();
                        pObject = v.GetPtr();
                    }
                    return *this;
                }
                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            class StringManager
            {
            public:
                ASStringManager* GetStringManager() const { return pStringManager; }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace : public RefCountBaseGC<328>
                    {
                    };
                }
            }

            namespace InstanceTraits
            {
                class Traits;
            }

            class XMLSupport
            {
            public:
                virtual void vf00();
                virtual void vf08();
                virtual void vf10();
                virtual void vf18();
                virtual void vf20();
                virtual void vf28();
                virtual void vf30();
                virtual void vf38();
                virtual void vf40();
                virtual void vf48();
                virtual void vf50();
                virtual void vf58();
                virtual InstanceTraits::Traits& GetITraitsXMLList() const;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.pObject; }
                XMLSupport& GetXMLSupport() const { return *pXMLSupport; }

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[4];
                XMLSupport* pXMLSupport;
                void* unk40[45];
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            // stand-in: traits keep the VM pointer at 0x80
            class Traits
            {
            public:
                void* Alloc() const;
                VM& GetVM() const { return *pVM; }

                void* unk00[16];
                VM* pVM;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            // stand-in: the instance base; its constructor is out of line and the
            // derived constructor stores its own vftable by hand
            class Instance : public RefCountBaseGC<328>
            {
            public:
                Instance(InstanceTraits::Traits& t);

                InstanceTraits::Traits& GetInstanceTraits() const { return *pTraits; }
                VM& GetVM() const { return pTraits->GetVM(); }

                InstanceTraits::Traits* pTraits;
                void* unk30[2];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    public:
                        Object(InstanceTraits::Traits& t) : Instance(t) {}
                        // the derived class passes its vftable (unnamed in the symbol map)
                        Object(InstanceTraits::Traits& t, const void* const* vt) : Instance(t) { vfptr = vt; }
                    };

                    class XMLList;

                    // stand-in: vtable slot 26 returns the node kind
                    class XML
                    {
                    public:
                        enum Kind
                        {
                            kElement = 1
                        };

                        virtual void vf000();
                        virtual void vf008();
                        virtual void vf010();
                        virtual void vf018();
                        virtual void vf020();
                        virtual void vf028();
                        virtual void vf030();
                        virtual void vf038();
                        virtual void vf040();
                        virtual void vf048();
                        virtual void vf050();
                        virtual void vf058();
                        virtual void vf060();
                        virtual void vf068();
                        virtual void vf070();
                        virtual void vf078();
                        virtual void vf080();
                        virtual void vf088();
                        virtual void vf090();
                        virtual void vf098();
                        virtual void vf0a0();
                        virtual void vf0a8();
                        virtual void vf0b0();
                        virtual void vf0b8();
                        virtual void vf0c0();
                        virtual void vf0c8();
                        virtual Kind GetKind() const;
                        virtual void vf0d8();
                        virtual void vf0e0();
                        virtual void vf0e8();
                        virtual void vf0f0();
                        virtual void vf0f8();
                        virtual void vf100();
                        virtual void vf108();
                        virtual void vf110();
                        virtual void vf118();
                        virtual void CollectChildren(XMLList* list, int kind, const ASString* name);
                        virtual void vf128();
                        virtual void vf130();
                        virtual void vf138();
                        virtual void vf140();
                        virtual void vf148();
                        virtual void vf150();
                        virtual void vf158();
                        virtual void CollectAttributes(XMLList* list);

                        VM& GetVM() const { return pTraits->GetVM(); }

                        void* unk08[4];
                        Traits* pTraits;

                    };

                    class XMLList : public Object
                    {
                    public:
                        XMLList(InstanceTraits::Traits& t) : Object(t, DAT_142ec25a0), TargetProperty(0)
                        {
                        }

                        void SetTargetProperty(const ASString& tprop)
                        {
                            if (TargetProperty)
                                TargetProperty->Release();
                            TargetProperty = tprop.GetNode();
                            TargetProperty->AddRef();
                        }

                        static Pickable<XMLList> MakeInstance(InstanceTraits::Traits& t, Object& tobj, const ASString& tprop, Namespace& tns)
                        {
                            XMLList* p = new (t.Alloc()) XMLList(t);
                            p->TargetObject.SetPtr(&tobj);
                            p->SetTargetProperty(tprop);
                            p->TargetNamespace.SetPtr(&tns);
                            return Pickable<XMLList>(p);
                        }

                        static Pickable<XMLList> MakeInstance(InstanceTraits::Traits& t)
                        {
                            return Pickable<XMLList>(new (t.Alloc()) XMLList(t));
                        }

                        void AS3text(SPtr<XMLList>& result);

                        Pickable<XMLList> MakeList(InstanceTraits::Traits& itr)
                        {
                            if (TargetNamespace.GetPtr() && TargetObject.GetPtr() && TargetProperty)
                                return MakeInstance(itr, *TargetObject.GetPtr(), ASString(TargetProperty), *TargetNamespace.GetPtr());
                            return MakeInstance(itr);
                        }

                        SPtr<Object> TargetObject;
                        ASStringNode* TargetProperty;
                        SPtr<Namespace> TargetNamespace;
                        ArrayLH<SPtr<XML> > List;
                    };

                    // src: PC_PDB_2019 0x14217d5c0
                    void XMLList::AS3text(SPtr<XMLList>& result)
                    {
                        InstanceTraits::Traits& itr = GetInstanceTraits();
                        Pickable<XMLList> list = MakeList(itr);
                        result = list;

                        const UPInt size = List.GetSize();
                        for (UPInt i = 0; i < size; ++i)
                            List[i]->CollectChildren(list.GetPtr(), 2, 0);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14217d5c0

// @f4 0x14217dc40
// Scaleform::GFx::AS3::InstanceTraits::fl::String::AS3toLocaleLowerCase   as3_obj_string.cpp:822
namespace f4m_14217dc50 {
namespace Scaleform
{
	namespace GFx
	{
		struct ASStringNode
		{
		public:
			void ReleaseNode();
			void AddRef() { ++RefCount; }
			void Release()
			{
				if (--RefCount == 0)
					ReleaseNode();
			}
			uint8_t unk00[0x18];
			int RefCount;  // 18
		};

		class ASConstString
		{
		public:
			ASStringNode* ToLowerNode() const;
			ASStringNode* pNode;
		};

		class ASString : public ASConstString
		{
		public:
			explicit ASString(ASStringNode* node) { pNode = node; pNode->AddRef(); }
			~ASString() { pNode->Release(); }
		};

		struct ASStringManager
		{
			uint8_t unk00[0x40];
			ASStringNode EmptyStringNode;  // 40
		};

		namespace AS3
		{
			struct ThunkInfo;

			class CheckResult
			{
			public:
				CheckResult(bool r) : Result(r) {}
				operator bool() const { return Result; }
				bool Result;
			};

			struct StringManager
			{
				uint8_t unk00[0x208];
				ASStringManager* pStringManager;  // 208
				ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }
			};

			class VM
			{
			public:
				StringManager& GetStringManager() const { return *pStringManager; }
				uint8_t unk00[0x10];
				StringManager* pStringManager;  // 10
			};

			class Value
			{
			public:
				CheckResult Convert2String(ASString& result) const;
				void Assign(const ASString& v);
			};

			namespace InstanceTraits
			{
				namespace fl
				{
					class String
					{
					public:
						static void AS3toLocaleLowerCase(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
					};

					// src: PC_PDB_2019 0x14217dc50
					void String::AS3toLocaleLowerCase(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned, const Value*)
					{
						ASString thisStr = vm.GetStringManager().CreateEmptyString();
						if (_this.Convert2String(thisStr))
							result.Assign(ASString(thisStr.ToLowerNode()));
					}
				}
			}
		}
	}
}
}   // namespace f4m_14217dc50

// @f4 0x14217dcf0
// Scaleform::GFx::AS3::InstanceTraits::fl::String::AS3toLocaleUpperCase   as3_obj_string.cpp:842
namespace f4m_14217dd00 {
namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char pad00[0x18];
    int32_t refCount;                   // 0x18
    void ReleaseNode() throw();
};

class ASConstString
{
public:
    ASStringNode* ToUpperNode() const;
    ASStringNode* pNode;
};

class ASString : public ASConstString
{
public:
    ASString(ASStringNode* node) throw() { pNode = node; ++pNode->refCount; }
    ~ASString() throw()
    {
        ASStringNode* node = pNode;
        if (--node->refCount == 0)
            node->ReleaseNode();
    }
    ASString ToUpper() const { return ASString(ToUpperNode()); }
};

namespace AS3 {

struct ThunkInfo;

class CheckResult
{
public:
    ~CheckResult() throw() {}
    operator bool() const { return Result; }
    bool Result;
};

class Value
{
public:
    CheckResult Convert2String(ASString& result) const;
    void Assign(const ASString& value);
    char pad[0x20];
};

struct StringBuiltins
{
    char pad00[0x40];
    ASStringNode EmptyString;           // 0x40
};

struct StringManager
{
    char pad00[0x208];
    StringBuiltins* pBuiltins;          // 0x208
};

class VM
{
public:
    char pad00[0x10];
    StringManager& StringManagerRef;    // 0x10
};

namespace InstanceTraits { namespace fl {

class String
{
public:
    static void AS3toLocaleUpperCase(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x14217dd00
void String::AS3toLocaleUpperCase(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv)
{
    ASString thisStr(&vm.StringManagerRef.pBuiltins->EmptyString);
    if (_this.Convert2String(thisStr))
        result.Assign(thisStr.ToUpper());
}

}}

}}}
}   // namespace f4m_14217dd00

// @f4 0x14217e6d0
// Scaleform::GFx::AS3::InstanceTraits::fl::String::AS3toString   as3_obj_string.cpp:902
namespace f4m_14217e6e0 {
namespace Scaleform
{
	struct ArrayDefaultPolicy {};
	template <class T, int SID> struct AllocatorDH {};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataDH
	{
		void Resize(size_t newSize);
		T* Data;
		size_t Size;
		size_t Policy;
	};

	namespace GFx
	{
		class ASStringNode
		{
		public:
			void ReleaseNode();
			void Release()
			{
				if (--RefCount == 0)
					ReleaseNode();
			}
			uint8_t unk00[0x18];
			int RefCount;  // 18
		};

		class ASString
		{
		public:
			~ASString() { pNode->Release(); }
			ASStringNode* pNode;
		};

		namespace AS3
		{
			class VM
			{
			public:
				enum ErrorID { eVectorFixedError = 1126, eInvokeOnIncompatibleObjectError = 1058 };

				class Error
				{
				public:
					Error(ErrorID id, VM& vm);
					ErrorID ID;
					ASString Message;
				};

				void ThrowSecurityError(const Error& e);
				void ThrowUninitializedError(const Error& e);
			};

			struct ThunkInfo;

			class Value
			{
			public:
				int8_t GetKind() const { return static_cast<int8_t>(Flags & 0x1F); }
				bool IsString() const { return (Flags & 0x1F) == 10; }
				void Assign(const Value& other);
				uint32_t Flags;
			};

			namespace InstanceTraits
			{
				namespace fl
				{
					class String
					{
					public:
						static void AS3toString(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
					};

					// src: PC_PDB_2019 0x14217e6e0
					void String::AS3toString(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned, const Value*)
					{
						if (!_this.IsString())
							vm.ThrowUninitializedError(VM::Error(VM::eInvokeOnIncompatibleObjectError, vm));
						else
							result.Assign(_this);
					}
				}
			}
		}
	}
}
}   // namespace f4m_14217e6e0

// @f4 0x14217e7e0
// Scaleform::GFx::AS3::Instances::fl::XMLList::AS3toString   as3_obj_xmllist.cpp:147
namespace f4m_14217e7f0 {
namespace Scaleform
{
class MemoryHeap;

typedef size_t UPInt;

// A growable character buffer allocated from a memory heap.
class StringBuffer
{
public:
    explicit StringBuffer(MemoryHeap* apHeap);
    ~StringBuffer();

    const char* ToCStr() const;
    UPInt GetSize() const { return Size; }

    char* pData;
    UPInt Size;
    UPInt BufferSize;
    UPInt GrowSize;
    bool LengthIsSize;
    MemoryHeap* pHeap;
};

namespace GFx
{
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release();
};

class ASStringManager
{
public:
    ASStringNode* CreateStringNode(const char* apString, UPInt auiLength);
};

void GFx_ASStringNode_ReleaseNode(ASStringNode* apNode);

inline void ASStringNode::Release()
{
    if (--RefCount == 0)
        GFx_ASStringNode_ReleaseNode(this);
}

class ASString
{
public:
    explicit ASString(ASStringNode* apNode) : pNode(apNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASString& operator=(const ASString& arOther)
    {
        arOther.pNode->AddRef();
        pNode->Release();
        pNode = arOther.pNode;
        return *this;
    }

    ASStringNode* pNode;
};

struct StringManagerHolder
{
    ASString CreateString(const char* apString, UPInt auiLength)
    {
        return ASString(pStringManager->CreateStringNode(apString, auiLength));
    }

    uint8_t aHeader[0x208];
    ASStringManager* pStringManager;
};

namespace AS3
{
struct VM
{
    void* pVTable;
    void* pReserved;
    StringManagerHolder* pStringManagerRef;
    void* aReserved[3];
    MemoryHeap* pMemoryHeap;
};

struct Traits
{
    uint8_t aHeader[0x80];
    VM* pVM;
};

namespace Instances
{
namespace fl
{
class XML
{
public:
    enum Kind { kNone, kElement, kText, kComment, kInstruction, kAttr };

    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void ToString(StringBuffer& arBuf, int32_t aiIdent);
    virtual void Slot25();
    virtual Kind GetKind() const;
    virtual void Slot27();
    virtual bool HasSimpleContent() const;
};

class XMLList
{
public:
    void AS3toString(ASString& result);
    bool HasSimpleContent() const;
    VM& GetVM() const { return *pTraits->pVM; }

    void* pVTable;
    void* aGCHeader[4];
    Traits* pTraits;
    void* aObjectFields[2];
    void* TargetObject;
    ASStringNode* TargetProperty;
    void* TargetNamespace;
    XML** pListData;
    UPInt uiListSize;
    UPInt uiListPolicy;
};

void fl_XMLList_AS3toXMLString(XMLList* apList, ASString& result);

inline bool XMLList::HasSimpleContent() const
{
    const UPInt uiSize = uiListSize;
    if (uiSize == 0)
        return true;
    if (uiSize == 1)
        return pListData[0]->HasSimpleContent();
    for (UPInt i = 0; i < uiSize; ++i)
    {
        if (pListData[i]->GetKind() == XML::kElement)
            return false;
    }
    return true;
}
}
}
}
}

extern const char DAT_142c4bb83[];

inline const char* StringBuffer::ToCStr() const
{
    return pData ? pData : DAT_142c4bb83;
}

}

using namespace Scaleform;
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3::Instances::fl;

// src: PC_PDB_2019 0x14217e7f0
void XMLList::AS3toString(ASString& result)
{
    bool bSimpleContent = true;
    const UPInt uiSize = uiListSize;
    switch (uiSize)
    {
    case 0:
        break;
    case 1:
        bSimpleContent = pListData[0]->HasSimpleContent();
        break;
    default:
        for (UPInt i = 0; i < uiSize; ++i)
        {
            if (pListData[i]->GetKind() == XML::kElement)
            {
                bSimpleContent = false;
                break;
            }
        }
        break;
    }

    if (!bSimpleContent)
    {
        fl_XMLList_AS3toXMLString(this, result);
        return;
    }

    AS3::VM& vm = GetVM();
    StringBuffer buf(vm.pMemoryHeap);
    const UPInt uiCount = uiListSize;
    for (UPInt i = 0; i < uiCount; ++i)
    {
        XML* pXml = pListData[i];
        XML::Kind eKind = pXml->GetKind();
        if (eKind != XML::kComment && eKind != XML::kInstruction)
            pXml->ToString(buf, 0);
    }
    const char* pString = buf.ToCStr();
    const UPInt uiLength = buf.GetSize();
    ASStringManager* pManager = vm.pStringManagerRef->pStringManager;
    result = ASString(pManager->CreateStringNode(pString, uiLength));
}
}   // namespace f4m_14217e7f0

// @f4 0x14217ee20
// Scaleform::GFx::AS3::Instances::fl::XML::AS3toXMLString   as3_obj_xml.cpp:4064
namespace f4m_14217ee30 {
namespace Scaleform
{
    class MemoryHeap;

    // Growable text buffer on a memory heap.
    class StringBuffer
    {
    public:
        StringBuffer(MemoryHeap* pheap);
        ~StringBuffer();

        const char* ToCStr() const { return pData ? pData : ""; }
        size_t GetSize() const { return Size; }

        char* pData;            // 0x00
        size_t Size;            // 0x08
        size_t BufferSize;      // 0x10
        size_t GrowSize;        // 0x18
        bool LengthIsSize;      // 0x20
        MemoryHeap* pHeap;      // 0x28
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;           // 0x00
            ASStringManager* pManager;   // 0x08
            ASStringNode* pNextAlloc;    // 0x10
            uint32_t RefCount;           // 0x18
        };

        class ASConstString
        {
        protected:
            ASStringNode* pNode;   // 0x00
        };

        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* pnode)
            {
                pNode = pnode;
                pNode->AddRef();
            }
            ~ASString() { pNode->Release(); }

            ASString& operator=(const ASString& src)
            {
                src.pNode->AddRef();
                pNode->Release();
                pNode = src.pNode;
                return *this;
            }
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateStringNode(const char* pstr, size_t length);

            ASString CreateString(const char* pstr, size_t length) { return ASString(CreateStringNode(pstr, length)); }
        };

        namespace AS3
        {
            class StringManagerOwner
            {
            public:
                // The movie's string manager, at +0x208.
                ASStringManager& GetStringManager() { return **reinterpret_cast<ASStringManager**>(reinterpret_cast<uint8_t*>(this) + 0x208); }
            };

            class VM
            {
            public:
                ASStringManager& GetStringManager() const { return pStringOwner->GetStringManager(); }
                MemoryHeap* GetMemoryHeap() const { return MHeap; }

                void* unk00;                        // 0x00
                void* unk08;                        // 0x08
                StringManagerOwner* pStringOwner;   // 0x10
                void* unk18;                        // 0x18
                void* unk20;                        // 0x20
                void* unk28;                        // 0x28
                MemoryHeap* MHeap;                  // 0x30
            };

            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                void* unk00;   // 0x00
                void* unk08;   // 0x08
                void* unk10;   // 0x10
                void* unk18;   // 0x18
                void* unk20;   // 0x20
                void* unk28;   // 0x28
                void* unk30;   // 0x30
                void* unk38;   // 0x38
                void* unk40;   // 0x40
                void* unk48;   // 0x48
                void* unk50;   // 0x50
                void* unk58;   // 0x58
                void* unk60;   // 0x60
                void* unk68;   // 0x68
                void* unk70;   // 0x70
                void* unk78;   // 0x78
                VM* pVM;         // 0x80
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object
                    {
                    public:
                        virtual ~Object();

                        VM& GetVM() const { return pTraits->GetVM(); }

                        void* unk08;       // 0x08
                        void* unk10;       // 0x10
                        void* unk18;       // 0x18
                        void* unk20;       // 0x20
                        Traits* pTraits;   // 0x28
                        void* unk30;       // 0x30
                        void* unk38;       // 0x38
                    };

                    class XML : public Object
                    {
                    public:
                        virtual void Slot01();
                        virtual void Slot02();
                        virtual void Slot03();
                        virtual void Slot04();
                        virtual void Slot05();
                        virtual void Slot06();
                        virtual void Slot07();
                        virtual void Slot08();
                        virtual void Slot09();
                        virtual void Slot10();
                        virtual void Slot11();
                        virtual void Slot12();
                        virtual void Slot13();
                        virtual void Slot14();
                        virtual void Slot15();
                        virtual void Slot16();
                        virtual void Slot17();
                        virtual void Slot18();
                        virtual void Slot19();
                        virtual void Slot20();
                        virtual void Slot21();
                        virtual void Slot22();
                        virtual void Slot23();
                        virtual void Slot24();
                        virtual void ToXMLString(StringBuffer& buf, int ident, const void* ns, const void* parentNs);

                        void AS3toXMLString(ASString& result);

                        ASString Text;      // 0x40
                        void* Parent;       // 0x48
                    };

                    // Serialises this node into an XML string.
                    // src: PC_PDB_2019 0x14217ee30
                    void XML::AS3toXMLString(ASString& result)
                    {
                        VM& vm = GetVM();
                        StringBuffer buf(vm.GetMemoryHeap());
                        ToXMLString(buf, 0, 0, 0);
                        result = vm.GetStringManager().CreateString(buf.ToCStr(), buf.GetSize());
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14217ee30

// @f4 0x14217f940
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::AddFixedSlot   as3_obj_global.h:188
namespace f4m_14217f950 {
namespace Scaleform {

template <class T>
class Pickable {
public:
    T* pV;
    Pickable(T* p) : pV(p) {}
};

namespace GFx {

struct ASStringNode {
    char pad00[0x18];
    unsigned int RefCount;

    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;

    ~ASString() {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0)
            p->ReleaseNode();
    }
};

namespace AS3 {

class SlotInfo;

class Value {
public:
    enum KindType {
        kUndefined = 0
    };

    unsigned int Flags;
    unsigned int pad04;
    void* VWeak;
    void* VObj1;
    void* VObj2;

    Value() {}

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

private:
    void ReleaseWeakRef();
    void ReleaseInternal();

public:
    ~Value() {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }
};

namespace ClassTraits {

class Traits {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual ASString GetName() const; // +0x20
};

}

class Class {
public:
    char pad00[0x28];
    ClassTraits::Traits* pTraits;
};

namespace Instances {
namespace fl {

class Namespace;

class GlobalObjectCPP {
public:
    const SlotInfo& AddFixedSlotValuePair(
        const ASString& prop_name,
        Pickable<const Namespace> ns,
        const ClassTraits::Traits* ctr,
        const Value& v,
        unsigned __int64& index);

    const SlotInfo& AddFixedSlot(Class& cl, Pickable<const Namespace> ns, unsigned __int64& index);
};

}
}
}
}
}

extern "C" Scaleform::GFx::AS3::Value* AS3_Value_ctor_2(Scaleform::GFx::AS3::Value* dst, Scaleform::GFx::AS3::Class* cl);

const Scaleform::GFx::AS3::SlotInfo& Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::AddFixedSlot(
    Scaleform::GFx::AS3::Class& cl,
    Scaleform::Pickable<const Scaleform::GFx::AS3::Instances::fl::Namespace> ns,
    unsigned __int64& index) {
    const ClassTraits::Traits* ct = cl.pTraits;
    Value v;
    ASString name = ct->GetName();
    const Value* pv = AS3_Value_ctor_2(&v, &cl);
    return AddFixedSlotValuePair(name, ns, ct, *pv, index);
}
}   // namespace f4m_14217f950

// @f4 0x14217fa00
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::AddFixedSlot   as3_obj_global.cpp:1076
namespace f4m_14217fa10 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned long UInt32;

    template <class T>
    class Pickable
    {
    public:
        Pickable() : pV(0) {}
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }
        T& operator*() const { return *pV; }

        T* pV;
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData
    {
        void PushBack(const T& val);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class AllocatorType, class ArrayDataType>
    class ArrayBase
    {
    public:
        void PushBack(const T& val) { Data.PushBack(val); }

        ArrayDataType Data;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH : public ArrayBase<T, AllocatorLH<T, SID>, ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
    {
    };

    namespace GFx
    {
        struct ASStringNode
        {
            void ReleaseNode();
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }

            const char* pData;
            void* pManager;
            ASStringNode* pNextAlloc;
            unsigned RefCount;
            unsigned HashFlags;
        };

        class ASString
        {
        public:
            ASString(const ASString& s);
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class Class;

            class Value
            {
            public:
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }
                enum KindType { kUndefined = 0 };
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                Value& AS3_Value_ctor_2(Class* v);

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:
                UInt32 Flags;
                void* Bonus;
                void* value[2];
            };

            class GASRefCountBase
            {
            public:
                virtual ~GASRefCountBase();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= ~0x70400000;
                }

                void* unk08[3];
                mutable unsigned RefCount;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace : public GASRefCountBase
                    {
                    };
                    class GlobalObjectCPP;
                }
            }

            namespace ClassTraits
            {
                class Traits;
            }

            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(SPInt ind) : Index(ind) {}

            private:
                SPInt Index;
            };

            class SlotInfo
            {
            public:
                enum BindingType
                {
                    BT_Unknown,
                    BT_Value
                };
            };

            class Slots
            {
            public:
                UPInt FirstOwnSlotNum;
                const Slots* Parent;
                void* VArray;
                UPInt VArraySize;
                UPInt VArrayPolicy;
                void* Set;
            };

            class VM;

            class Traits : public GASRefCountBase, public Slots
            {
                friend class Instances::fl::GlobalObjectCPP;

            public:
                virtual void vf08();
                virtual void vf10();
                virtual void vf18();
                virtual ASString GetName() const;

                VM& GetVM() const { return *pVM; }

            protected:
                void AddSlotCPP(const ASString& name, Pickable<const Instances::fl::Namespace> ns, const ClassTraits::Traits* ctr, SlotInfo::BindingType dt, AbsoluteIndex offset, bool const_ = false);

            public:
                AbsoluteIndex FirstOwnSlotInd;
                UPInt FixedValueSlotNumber;
                unsigned MemSize;
                __int64 Flags;
                int TraitsType;
                VM* pVM;
            };

            namespace ClassTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            class VMAppDomain
            {
            public:
                void AddClassTrait(const ASString& name, const Instances::fl::Namespace& ns, ClassTraits::Traits* tr);
            };

            class VM
            {
            public:
                VMAppDomain& GetFrameAppDomain() const { return *CurrentDomain; }
                const Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }
                Pickable<const Instances::fl::Namespace> GetPublicNamespacePickable() const
                {
                    if (PublicNamespace)
                        PublicNamespace->AddRef();
                    return Pickable<const Instances::fl::Namespace>(PublicNamespace);
                }

                char pad00[0x1a0];
                VMAppDomain* CurrentDomain;
                Instances::fl::Namespace* PublicNamespace;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public GASRefCountBase
                    {
                    public:
                        Traits& GetTraits() const { return *pTraits; }
                        VM& GetVM() const { return GetTraits().GetVM(); }

                        Traits* pTraits;
                        void* unk30[2];
                    };
                }
            }

            class Class : public Instances::fl::Object
            {
            public:
                ClassTraits::Traits& GetClassTraits() const { return static_cast<ClassTraits::Traits&>(GetTraits()); }
            };
        }
    }
}

// Scaleform::GFx::AS3::Value::Value(Class*)
Scaleform::GFx::AS3::Value AS3_Value_ctor_2(Scaleform::GFx::AS3::Class* v);

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl
                {
                    class GlobalObjectCPP : public Object
                    {
                    public:
                        void AddFixedSlot(Class& cl);

                        char pad40[0xb0 - 0x40];
                        ArrayLH<Value> Values;
                    };

                    // src: PC_PDB_2019 0x14217fa10
                    void GlobalObjectCPP::AddFixedSlot(Class& cl)
                    {
                        const ASString name = cl.GetClassTraits().GetName();
                        const ClassTraits::Traits* ctr = &cl.GetClassTraits();
                        Pickable<const Namespace> pns(GetVM().PublicNamespace);
                        if (pns.GetPtr())
                            pns->AddRef();
                        Value v;
                        Values.PushBack(v.AS3_Value_ctor_2(&cl));
                        Traits& tr = GetTraits();
                        tr.AddSlotCPP(name, pns, ctr, SlotInfo::BT_Value, AbsoluteIndex(tr.FixedValueSlotNumber++));
                        GetVM().GetFrameAppDomain().AddClassTrait(name, *pns, const_cast<ClassTraits::Traits*>(ctr));
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14217fa10

// @f4 0x14217fc00
// Scaleform::GFx::AS3::Instances::fl::XMLElement::AddInScopeNamespace   as3_obj_xml.cpp:954
namespace f4m_14217fc10 {
namespace Scaleform {
template <class T> class Pickable {
  T *ptr;

public:
  Pickable(T *p) : ptr(p) {}
  Pickable(const Pickable &p) : ptr(p.ptr) {}
  T *GetPtr() const { return ptr; }
};
namespace GFx {
struct ASStringNode {
  char links[24];
  unsigned refs, hash, size;
  void ReleaseNode();
};
class ASString {
public:
  ASStringNode *node;
  explicit ASString(ASStringNode *value) : node(value) { ++node->refs; }
  ASString(const ASString &other) : node(other.node) { ++node->refs; }
  ~ASString() {
    ASStringNode *value = node;
    unsigned remaining = --value->refs;
    if (remaining == 0)
      value->ReleaseNode();
  }
};
class ASStringManager {
public:
  char state[64];
  ASStringNode empty;
};
namespace AS3 {
class StringManager {
public:
  char builtins[0x208];
  ASStringManager *manager;
};
class VM;
class Traits {
public:
  char state[0x70];
  unsigned char flags;
  char attributes[7];
  unsigned type;
  VM *vm;
  VM &GetVM() const { return *vm; }
};
class Object {
public:
  virtual ~Object();
  char instanceData[24];
  unsigned refs;
  Traits *traits;
  Traits &GetTraits() const { return *traits; }
  VM &GetVM() const { return GetTraits().GetVM(); }
};
class Value {
public:
  unsigned flags;
  char typeData[12];
  union {
    ASStringNode *str;
    Object *obj;
  };
  unsigned kind() const { return flags & 31; }
  void Assign(const Value &);
  static const Value &GetUndefined();
};
namespace Instances {
namespace fl {
class Namespace;
}
} // namespace Instances
namespace Abc {
enum NamespaceKind { NS_Public = 0 };
}
class VM {
public:
  Pickable<Instances::fl::Namespace>
  MakeNamespace(Abc::NamespaceKind, const ASString &, const Value &) const;
  char system[16];
  StringManager *strings;
};

bool StrictEqual(const Value &, const Value &);
void AS3_RefCountBaseGC_ReleaseInternal(Object *);
namespace Instances {
namespace fl {
class Namespace : public Object {
public:
  char gcData[8];
  ASString uri;
  char namespaceKind[8];
  Value prefix;
  void AddRef() { refs = (refs + 1) & 0x8fbfffff; }
  void Release() {
    if (!(reinterpret_cast<size_t>(this) & 1) && (refs & 0x3fffff)) {
      --refs;
      AS3_RefCountBaseGC_ReleaseInternal(this);
    }
  }
};
template <class T> struct SPtr {
  T *ptr;
  explicit SPtr(Pickable<T> value) : ptr(value.GetPtr()) {}
  ~SPtr() {
    if (ptr)
      ptr->Release();
  }
  T *operator->() const { return ptr; }
  operator T *() const { return ptr; }
};
class XMLNode {
public:
  struct Operations {
    void *base[34];
    Namespace *(*getNamespace)(XMLNode *);
  } *operations;
};
template <class T> struct Array {
  T *data;
  size_t size, capacity;
};
extern void Scaleform_ArrayBase_RemoveAt(Array<Namespace *> *, size_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_2(Array<Namespace *> *, const void *, size_t);
class XMLElement : public Object {
public:
  char xmlState[0x20];
  Namespace *name;
  Array<Namespace *> namespaces;
  Array<XMLNode *> attributes;
  virtual void AddInScopeNamespace(const Namespace &ns);
};

// src: PC_PDB_2019 0x14217fc10
void XMLElement::AddInScopeNamespace(const Namespace &ns) {
  const Value &prefix = ns.prefix;
  if (prefix.kind() == 0)
    return;
  ASString text(prefix.kind() == 10
                    ? ASString(prefix.str)
                    : ASString(&GetVM().strings->manager->empty));
  if (!text.node->size && !name->uri.node->size)
    return;
  size_t existing = size_t(-1);
  const size_t count = namespaces.size;
  for (size_t i = 0; i < count; ++i) {
    if (StrictEqual(prefix, namespaces.data[i]->prefix)) {
      existing = i;
      break;
    }
  }
  SPtr<Namespace> copy(GetVM().MakeNamespace(Abc::NS_Public, ns.uri, prefix));
  if (existing != size_t(-1) &&
      namespaces.data[existing]->uri.node != ns.uri.node)
    Scaleform_ArrayBase_RemoveAt(&namespaces, existing);
  Scaleform_ArrayDataBase_ResizeNoConstruct_2(&namespaces, &namespaces, namespaces.size + 1);
  Namespace **slot = namespaces.data + namespaces.size - 1;
  if (slot) {
    *slot = copy;
    if (copy)
      copy->AddRef();
  }
  if (StrictEqual(name->prefix, prefix)) {
    Namespace *current = name;
    current->prefix.Assign(Value::GetUndefined());
  }
  const size_t attributeCount = attributes.size;
  for (size_t i = 0; i < attributeCount; ++i) {
    XMLNode *attr = attributes.data[i];
    Namespace *space = attr->operations->getNamespace(attr);
    if (StrictEqual(space->prefix, prefix))
      space->prefix.Assign(Value::GetUndefined());
  }
}
} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14217fc10

// @f4 0x1421811a0
// Scaleform::GFx::AS3::Instances::fl::AttrGet::Call   as3_obj_xml.cpp:898
namespace f4m_1421811b0 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

template <class T, int Stat>
struct AllocatorLH {};

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    T* Data;
    UPInt Size;
    SizePolicy Policy;
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
    void PushBack(const T& val)
    {
        ResizeNoConstruct(this, Size + 1);
        T* p = &Data[Size - 1];
        if (p)
            ::new (p) T(val);
    }
};

namespace GFx { namespace AS3 {

template <int N>
class RefCountBaseGC
{
    template <class T> friend class SPtr;
    void ReleaseInternal() const throw();
    char pad[0x20];
public:
    uint32_t RefCount;
};

template <class T>
class SPtr
{
public:
    SPtr(T* p) throw() : pObject(p)
    {
        if (p)
            p->RefCount = (p->RefCount + 1) & 0x8FBFFFFF;
    }
    SPtr(const SPtr& o) throw() : pObject(o.pObject)
    {
        if (pObject)
            pObject->RefCount = (pObject->RefCount + 1) & 0x8FBFFFFF;
    }
    template <class R>
    SPtr(const SPtr<R>& o) throw() : pObject(o.pObject)
    {
        if (pObject)
            pObject->RefCount = (pObject->RefCount + 1) & 0x8FBFFFFF;
    }
    ~SPtr() throw()
    {
        T* p = pObject;
        if (p)
        {
            if ((uintptr_t)p & 1)
                pObject = (T*)((uintptr_t)p - 1);
            else if (p->RefCount & 0x3FFFFF)
            {
                p->RefCount = p->RefCount - 1;
                p->ReleaseInternal();
            }
        }
    }
    T* pObject;
};

namespace Instances { namespace fl {

class XML : public RefCountBaseGC<328> {};
class XMLAttr : public XML {};

class XMLElement
{
public:
    class CallBack
    {
    public:
        virtual bool Call(UPInt ind) = 0;
        XMLElement* pElem;
    };
    char pad[0x70];
    SPtr<XMLAttr>* Attrs;       // 0x70
};

class XMLList
{
public:
    char pad[0x58];
    ArrayDataBase<SPtr<XML>, AllocatorLH<SPtr<XML>, 2>, ArrayDefaultPolicy> Array;   // 0x58
};

class AttrGet : public XMLElement::CallBack
{
public:
    virtual bool Call(UPInt ind);
    XMLList& List;
};

// src: PC_PDB_2019 0x1421811b0
bool AttrGet::Call(UPInt ind)
{
    List.Array.PushBack(pElem->Attrs[ind]);
    return true;
}
}}}}}
}   // namespace f4m_1421811b0

// @f4 0x142181480
// Scaleform::GFx::AS3::Instances::FunctionBase::Call   as3_obj_function.cpp:194
namespace f4m_142181490 {
// src: PC_PDB_2019 0x142181490 (Scaleform/GFx/AS3/Obj/AS3_Obj_All.cpp)

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;
void AS3_Value_ReleaseInternal(Value* apValue) throw();   // Value::ReleaseInternal

// src: Scaleform SDK (AS3::Value: kind in the low 5 bits of Flags, weak-reference bit 9)
class Value
{
public:
    Value(const Value& other) throw()
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }

    static const Value& GetUndefined() throw();

    void Swap(Value& other) throw();

    bool IsRefCounted() const { return (int)Kind > 9; }
    bool IsWeakRef() const { return WeakRef != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal(this);
    }

private:
    void AddRefWeakRef() const throw();
    void AddRefInternal() const throw();
    void ReleaseWeakRef() throw();

public:
    union
    {
        unsigned long Flags;   // 00
        struct
        {
            unsigned long Kind : 5;
            unsigned long Unused : 4;
            unsigned long WeakRef : 1;
        };
    };

    struct Extra
    {
        void* pWeakProxy;
    };

    struct VU
    {
        void* pData;
        void* pData2;
    };

    Extra Bonus;   // 08
    VU value;      // 10
};

namespace Instances {

// src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::FunctionBase, reduced to the virtual calls used here)
class FunctionBase
{
public:
    virtual ~FunctionBase();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Call(const Value& _this, Value& result, unsigned int argc, const Value* const argv);
    virtual void Execute(const Value& _this, Value& result, unsigned int argc, const Value* const argv) throw();
};

void FunctionBase::Call(const Value& _this, Value& result, unsigned int argc, const Value* const argv)
{
    Value r(Value::GetUndefined());
    Execute(_this, r, argc, argv);
    r.Swap(result);
}

} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142181490

// @f4 0x1421815b0
// Scaleform::GFx::AS3::Instances::fl::ListGet::Call   as3_obj_xmllist.cpp:1643
namespace f4m_1421815c0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;
struct ArrayDefaultPolicy { UPInt Capacity; };
template <class T, int SID> struct AllocatorLH {};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    T* Data;
    UPInt Size;
    SizePolicy Policy;
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
    void PushBack(const T& val)
    {
        ResizeNoConstruct(this, Size + 1);
        ::new (&Data[Size - 1]) T(val);
    }
};
namespace GFx { namespace AS3 {
template <int Stat> class RefCountBaseGC {
public:
    virtual ~RefCountBaseGC();
    void* pRCCollector08;
    void* pNext10;
    void* pPrev18;
    unsigned RefCount;
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release()
    {
        if ((reinterpret_cast<UPInt>(this) & 1) != 0) return;
        if ((RefCount & 0x3fffff) == 0) return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
};
template <class T> class SPtr {
public:
    T* pObject;
    SPtr(T* p) : pObject(p) { if (pObject) pObject->AddRef(); }
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() { if (pObject) pObject->Release(); }
};
namespace Instances { namespace fl {
class XML : public RefCountBaseGC<328> {};
// Element node: child list lives at +0x88.
class XMLElement : public XML {
public:
    void* pUnknown28; void* pUnknown30; void* pUnknown38; void* pUnknown40;
    void* pUnknown48; void* pUnknown50; void* pUnknown58; void* pUnknown60;
    void* pUnknown68; void* pUnknown70; void* pUnknown78; void* pUnknown80;
    XML** Children;
};
class XMLList {
public:
    void* pUnknown00; void* pUnknown08; void* pUnknown10; void* pUnknown18;
    void* pUnknown20; void* pUnknown28; void* pUnknown30; void* pUnknown38;
    void* pUnknown40; void* pUnknown48; void* pUnknown50;
    ArrayDataBase<SPtr<XML>, AllocatorLH<SPtr<XML>, 2>, ArrayDefaultPolicy> List;
    struct CallBack {
        virtual void Call(UPInt li, UPInt ii) = 0;
        XMLList& List;
    };
};
class ListGet : public XMLList::CallBack {
public:
    XMLList& NewList;
    virtual void Call(UPInt li, UPInt ii);
};

// src: PC_PDB_2019 0x1421815c0
void ListGet::Call(UPInt li, UPInt ii)
{
    SPtr<XML> node(static_cast<XMLElement*>(List.List.Data[li].pObject)->Children[ii]);
    NewList.List.PushBack(node);
}
}}}}}
}   // namespace f4m_1421815c0

// @f4 0x142181880
// Scaleform::GFx::AS3::Classes::UserDefined::CallStaticConstructor   as3_obj_userdefined.cpp:47
namespace f4m_142181890 {
namespace Scaleform {

typedef uint64_t UPInt;
typedef int64_t SPInt;

class MemoryHeap;

template <class T, int SID>
struct AllocatorPagedCC {
};

template <class T, int PageShift, int PtrPoolInc, class Allocator>
class ArrayPagedBase {
public:
    static const UPInt PageSize = static_cast<UPInt>(1) << PageShift;
    static const UPInt PageMask = PageSize - 1;

    UPInt GetSize() const { return Size; }

    void PushBack(const T& val) {
        UPInt nb = Size >> PageShift;
        if (nb >= NumPages) {
            allocatePage(nb);
        }
        T* dst = &Pages[nb][Size & PageMask];
        ::new (dst) T(val);
        ++Size;
    }

private:
    void allocatePage(UPInt nb);

    MemoryHeap* pHeap;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;
};

namespace GFx {

struct ASStringNode {
    void ReleaseNode();

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    uint32_t RefCount;
    uint32_t Size;
    uint32_t HashFlags;
};

class ASString {
public:
    ~ASString() {
        pNode->Release();
    }

    ASStringNode* pNode;
};

namespace AS3 {

class VM;
class VMFile;
class Traits;
class Class;
class Value;
class CallFrame;

namespace Classes {
class UserDefined;
}

namespace Instances {
namespace fl {
class Namespace;
}
}

namespace Abc {

struct MbiInd { int32_t Ind; explicit MbiInd(int32_t i) : Ind(i) {} SPInt Get() const { return Ind; } };

class MethodInfo {
public:
    MbiInd GetMethodBodyInfoInd() const { return MbiInd(MethodBodyInfoInd); }

    uint64_t MethodHeader;
    int32_t MethodBodyInfoInd;
};

class MethodBodyInfo {
public:
    uint64_t BodyHeader0;
    uint64_t BodyHeader1;
    uint64_t BodyHeader2;
    int32_t method_info_ind;
    uint16_t max_stack;
    uint16_t init_scope_depth;
    uint16_t local_count;
};

class ClassInfo {
public:
    int32_t GetStaticInitInd() const { return StaticInitInd; }

    uint64_t ClassInfoData[12];
    int32_t StaticInitInd;
};

class File {
public:
    const MethodInfo& GetMethodInfo(SPInt ind) const { return *Methods[ind]; }
    const MethodBodyInfo& GetMethodBodyInfo(UPInt ind) const { return *MethodBodies[ind]; }

    uint64_t FileHeader[28];
    MethodInfo** Methods;
    uint64_t FileMid[14];
    MethodBodyInfo** MethodBodies;
};

}  // namespace Abc

template <int STAT>
class RefCountBaseGC {
public:
    void Release() const {
        if ((RefCount & 0x3FFFFFu) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

    uint64_t GCData0;
    uint64_t GCData1;
    uint64_t GCData2;
    uint64_t GCData3;
    mutable uint32_t RefCount;
};

namespace Instances {
namespace fl {

class Namespace : public RefCountBaseGC<328> {
};

}  // namespace fl
}  // namespace Instances

template <typename T>
class SPtr {
public:
    SPtr() : pObject(NULL) {}
    explicit SPtr(T* p) : pObject(p) {}

    T* GetPtr() const { return pObject; }

    SPtr& SetPtr(T* p);

    SPtr& operator=(const SPtr& other) {
        if (&other != this) {
            if (pObject != NULL) {
                if ((reinterpret_cast<UPInt>(pObject) & 1) != 0) {
                    pObject = reinterpret_cast<T*>(reinterpret_cast<UPInt>(pObject) - 1);
                } else {
                    pObject->Release();
                }
            }
            pObject = other.pObject;
        }
        return *this;
    }

private:
    T* pObject;
};

extern "C" {
Value* AS3_Value_ctor_2(Value* self, Class* v);
void AS3_VM_ThrowError(VM* vm, const void* e);
}

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kVTableIndClosure = 9
    };

    union Extra {
        void* pWeakProxy;
    };

    union VU {
        struct {
            uint64_t First;
            uint64_t Second;
        } Raw;
    };

    Value() {}
    Value(Class* v) {
        AS3_Value_ctor_2(this, v);
    }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        other.AddRef();
    }

    ~Value() {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                ReleaseInternal();
            }
        }
    }

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1Fu);
    }

    bool IsWeakRef() const {
        return (Flags & 0x200u) != 0;
    }

    void AddRef() const {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                AddRefWeakRef();
            } else {
                AddRefInternal();
            }
        }
    }

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void ReleaseWeakRef();
    void ReleaseInternal();

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

class ValueStack {
public:
    void Reserve(uint16_t n);

    Value* pCurrent;
    Value* pStack;
    uint64_t Reserved0;
    uint64_t Reserved1;
};

class ValueRegisterFile {
public:
    void Reserve(uint16_t n);

    uint64_t RegData[5];
};

struct ScopeStackType {
    UPInt GetSize() const { return Size; }

    Value* Data;
    UPInt Size;
    UPInt PolicyCapacity;
    MemoryHeap* pHeap;
};

class VMFile {
public:
    VM& GetVM() const { return *pVM; }
    const Abc::File& GetAbcFile() const { return *pAbcFile; }

    uint64_t FileBase[5];
    VM* pVM;
    uint64_t FileMid[13];
    Abc::File* pAbcFile;
};

class Traits {
public:
    VM& GetVM() const { return *pVM; }
    const ScopeStackType& GetSavedScope() const { return SavedScope; }

    uint64_t TraitsData[16];
    VM* pVM;
    uint64_t TraitsMid[4];
    ScopeStackType SavedScope;
    uint64_t TraitsPost;
};

namespace ClassTraits {

class UserDefined : public Traits {
public:
    VMFile& GetFile() const { return *pFile; }
    const Abc::ClassInfo& GetClassInfo() const { return *pClassInfo; }

    VMFile* pFile;
    const Abc::ClassInfo* pClassInfo;
};

}  // namespace ClassTraits

class VM {
public:
    enum ErrorID {
        eStackOverflowError = 1023
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);

        ErrorID ID;
        ASString Message;
    };

    bool IsException() const { return HandleException; }

    void ThrowError(const Error& e) {
        AS3_VM_ThrowError(this, &e);
    }

    uint64_t VMHeader[6];
    MemoryHeap* MHeap;
    uint64_t VMMid0;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ScopeStackType ScopeStack;
    bool HandleException;
    uint8_t VMStateFlags[7];
    uint64_t VMMid1[7];
    ArrayPagedBase<CallFrame, 6, 64, AllocatorPagedCC<CallFrame, 329> > CallStack;
    uint64_t VMPost[46];
    SPtr<Instances::fl::Namespace> DefXMLNamespace;
};

class CallFrame {
public:
    CallFrame(const CallFrame& other);
    ~CallFrame();

    CallFrame(
        const Value& invoker,
        VM& vm,
        VMFile& file,
        Abc::MbiInd mbi_ind,
        bool discard_result,
        const ScopeStackType& saved_scope,
        const Traits* ot)
        : DiscardResult(discard_result)
        , ACopy(false)
        , ScopeStackBaseInd(vm.ScopeStack.GetSize())
        , CP(NULL)
        , pRegisterFile(&vm.RegisterFile)
        , pHeap(vm.MHeap)
        , pFile(&file)
        , MBIInd(mbi_ind.Ind)
        , pSavedScope(&saved_scope)
        , OriginationTraits(ot)
        , pScopeStack(&vm.ScopeStack)
        , DefXMLNamespace()
        , Invoker(invoker) {
    }

    void InitStackAndNamespace(VM& vm) {
        ValueStack& opStack = vm.OpStack;
        PrevFirstStackPos = opStack.pCurrent;
        PrevInitialStackPos = opStack.pStack;

        const Abc::MethodBodyInfo& mbi = pFile->GetAbcFile().GetMethodBodyInfo(static_cast<SPInt>(MBIInd));
        opStack.Reserve(static_cast<uint16_t>(mbi.max_stack + 1));
        pRegisterFile->Reserve(mbi.local_count);

        SPtr<Instances::fl::Namespace>& vm_ns = pFile->GetVM().DefXMLNamespace;
        if (vm_ns.GetPtr() != NULL) {
            DefXMLNamespace.SetPtr(vm_ns.GetPtr());
            vm_ns = SPtr<Instances::fl::Namespace>(NULL);
        }
    }

    void SetACopy() { ACopy = true; }

private:
    friend class Classes::UserDefined;

    void SetupRegisters(
        const Abc::MethodInfo& mi,
        const Value& _this,
        unsigned int argc,
        const Value* argv);

    bool DiscardResult;
    bool ACopy;
    UPInt ScopeStackBaseInd;
    const uint8_t* CP;
    ValueRegisterFile* pRegisterFile;
    MemoryHeap* pHeap;
    VMFile* pFile;
    int32_t MBIInd;
    const ScopeStackType* pSavedScope;
    const Traits* OriginationTraits;
    ScopeStackType* pScopeStack;
    Value* PrevFirstStackPos;
    SPtr<Instances::fl::Namespace> DefXMLNamespace;
    Value* PrevInitialStackPos;
    Value Invoker;
};

class GASRefCountBase {
public:
    virtual ~GASRefCountBase();

    uint64_t RefCountAndFlags;
    void* pRCC;
    uint64_t AllocNode;
    uint64_t AllocNode2;
};

class Object : public GASRefCountBase {
public:
    Traits& GetTraits() const { return *pTraits; }

    Traits* pTraits;
    uint64_t DynAttrs0;
    uint64_t DynAttrs1;
};

class Class : public Object {
public:
    uint64_t ClassData[2];
};

namespace Classes {

class UDBase : public Class {
};

class UserDefined : public UDBase {
private:
    void CallStaticConstructor();
};

}  // namespace Classes
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 0x142181890
void Scaleform::GFx::AS3::Classes::UserDefined::CallStaticConstructor() {
    ClassTraits::UserDefined& tr = static_cast<ClassTraits::UserDefined&>(GetTraits());
    VM& vm = tr.GetVM();
    const int32_t mi_ind = tr.GetClassInfo().GetStaticInitInd();
    VMFile& file = tr.GetFile();
    const Abc::MbiInd mbi_ind = file.GetAbcFile().GetMethodInfo(mi_ind).GetMethodBodyInfoInd();

    Value _this_val;
    const Value& _this = *AS3_Value_ctor_2(&_this_val, this);
    Value invoker_val;
    const Value& invoker = *AS3_Value_ctor_2(&invoker_val, this);

    if (vm.CallStack.GetSize() == 128) {
        vm.ThrowError(VM::Error(VM::eStackOverflowError, vm));
    } else {
        CallFrame cf(invoker, file.GetVM(), file, mbi_ind, true, tr.GetSavedScope(), &tr);
        cf.InitStackAndNamespace(file.GetVM());
        const Abc::File& abc = file.GetAbcFile();
        const Abc::MethodBodyInfo& mbi = abc.GetMethodBodyInfo(mbi_ind.Get());
        cf.SetupRegisters(abc.GetMethodInfo(mbi.method_info_ind), _this, 0, NULL);

        if (vm.IsException()) {
            cf.SetACopy();
        } else {
            vm.CallStack.PushBack(cf);
        }
    }
}
}   // namespace f4m_142181890

// @f4 0x142182240
// Scaleform::GFx::AS3::ClassTraits::fl::String::Coerce   as3_obj_string.cpp:1252
namespace f4m_142182250 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    char pad00[0x18];
    unsigned int RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();
};

class ASStringManager {
public:
    char pad00[0x40];
    ASStringNode EmptyStringNode;
};

class ASString {
public:
    ASStringNode* pNode;

    ASString(ASStringNode* p) : pNode(p) {
        pNode->AddRef();
    }
    ~ASString() {
        pNode->Release();
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kString = 10,
        kObject = 12
    };

    unsigned int Flags;
    unsigned int pad04;
    void* VWeak;
    void* VObj1;
    void* VObj2;

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1F);
    }

    bool IsNullOrUndefined() const {
        KindType k = GetKind();
        if (k == kUndefined)
            return true;
        if ((static_cast<unsigned int>(k - kObject) <= 3 || k == kString) && VObj1 == 0)
            return true;
        return false;
    }

    CheckResult Convert2String(ASString& result) const;
    void Assign(const ASString& s);
    void Assign(ASStringNode* n);
};

struct VMSub {
    char pad00[0x208];
    ASStringManager* pStringManager;
};

struct VM {
    char pad00[0x10];
    VMSub* pSub;
};

struct StringTraits {
    char pad00[0x80];
    VM* pVM;

    bool CoerceValue(const Value& value, Value& result) const;
};

bool StringTraits::CoerceValue(const Value& value, Value& result) const {
    if (!value.IsNullOrUndefined()) {
        ASString s(&pVM->pSub->pStringManager->EmptyStringNode);
        if (!value.Convert2String(s))
            return false;
        result.Assign(s);
    } else {
        result.Assign(static_cast<ASStringNode*>(0));
    }
    return true;
}

}
}
}
}   // namespace f4m_142182250

// @f4 0x142182580
// Scaleform::GFx::AS3::XMLParser::CommentExpatCallback   as3_obj_xml.cpp:665
namespace f4m_142182590 {
// Scaleform::GFx::AS3::Instances::fl::XML and XMLComment vftables (unnamed in the symbol map)
extern const void* const DAT_142ec1950[];
extern const void* const DAT_142ec23d0[];

struct XML_ParserStruct;

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, unsigned flags);
    };

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }

        T* pV;
    };

    template <class T, int SID>
    struct AllocatorDH
    {
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T>
    inline T* Construct(void* p, const T& source)
    {
        return ::new (p) T(source);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            Construct(this->Data + this->Size - 1, val);
        }

        MemoryHeap* pHeap;
    };

    template <class T>
    class ArrayDH
    {
    public:
        void PushBack(const T& val) { Data.PushBack(val); }

        ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateStringNode(const char* pstr);
            ASString CreateString(const char* pstr) { return ASString(CreateStringNode(pstr)); }
        };

        namespace AS3
        {
            // GC ref-counted base: the count shares its dword with GC flag bits
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF,
                    Mask_Flags = 0x70400000
                };

                void AddRef()
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }
                void Release()
                {
                    if ((RefCount & Mask_RefCount) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;

            public:
                const void* const* vfptr;
                void* unk08[3];
                unsigned RefCount;
            };

            // AS3 smart pointer: a set low bit marks a pointer that holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr(T* p) : pObject(p)
                {
                    if (p)
                        p->AddRef();
                }
                SPtr(const Pickable<T>& p) : pObject(p.GetPtr()) {}
                SPtr(const SPtr& other) : pObject(other.pObject)
                {
                    if (other.pObject)
                        other.pObject->AddRef();
                }
                ~SPtr() { Release(); }

                SPtr& operator=(const SPtr& other)
                {
                    if (&other != this)
                    {
                        if (other.pObject)
                            other.pObject->AddRef();
                        Release();
                        pObject = other.pObject;
                    }
                    return *this;
                }
                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }
                operator bool() const { return pObject != 0; }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            class StringManager
            {
            public:
                ASString CreateString(const char* pstr) { return pStringManager->CreateString(pstr); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                MemoryHeap* GetMemoryHeap() const { return pHeap; }

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[3];
                MemoryHeap* pHeap;
            };

            namespace InstanceTraits
            {
                // stand-in: traits keep the VM pointer at 0x80
                class Traits
                {
                public:
                    VM& GetVM() const { return *pVM; }

                    void* unk00[16];
                    VM* pVM;
                };

                namespace fl
                {
                    class XML : public Traits
                    {
                    };
                }
            }

            // stand-in: the instance base; its constructor is out of line
            class Instance : public RefCountBaseGC<328>
            {
            public:
                Instance(InstanceTraits::Traits& t);

                InstanceTraits::Traits* pTraits;
                void* unk30[2];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    public:
                        // the derived class passes its vftable (unnamed in the symbol map)
                        Object(InstanceTraits::Traits& t, const void* const* vt) : Instance(t) { vfptr = vt; }
                    };

                    class XML;

                    // stand-in: virtual calls through the real vftable (slots 23 and 26)
                    class XMLView
                    {
                    public:
                        enum Kind
                        {
                            kElement = 1
                        };

                        virtual void vf00();
                        virtual void vf08();
                        virtual void vf10();
                        virtual void vf18();
                        virtual void vf20();
                        virtual void vf28();
                        virtual void vf30();
                        virtual void vf38();
                        virtual void vf40();
                        virtual void vf48();
                        virtual void vf50();
                        virtual void vf58();
                        virtual void vf60();
                        virtual void vf68();
                        virtual void vf70();
                        virtual void vf78();
                        virtual void vf80();
                        virtual void vf88();
                        virtual void vf90();
                        virtual void vf98();
                        virtual void vfa0();
                        virtual void vfa8();
                        virtual void vfb0();
                        virtual void AppendChild(const SPtr<XML>& child);
                        virtual void vfc0();
                        virtual void vfc8();
                        virtual Kind GetKind() const;
                    };

                    class XML : public Object
                    {
                    public:
                        XML(InstanceTraits::Traits& t, const void* const* vt, const ASString& text, XML* parent) : Object(t, vt), Text(text), Parent(parent) {}

                        XMLView::Kind GetKind() const { return reinterpret_cast<const XMLView*>(this)->GetKind(); }
                        void AppendChild(const SPtr<XML>& child) { reinterpret_cast<XMLView*>(this)->AppendChild(child); }

                        ASString Text;
                        SPtr<XML> Parent;
                    };

                    class XMLComment : public XML
                    {
                    public:
                        XMLComment(InstanceTraits::fl::XML& t, const ASString& text, XML* parent) : XML(t, DAT_142ec1950, text, parent)
                        {
                            vfptr = DAT_142ec23d0;
                        }

                        static void* operator new(size_t size, MemoryHeap* heap) { return heap->Alloc(size, 0); }
                        static void operator delete(void*, MemoryHeap*) {}

                        static Pickable<XML> MakeInstance(InstanceTraits::fl::XML& t, const ASString& text, XML* parent)
                        {
                            return Pickable<XML>(new (t.GetVM().GetMemoryHeap()) XMLComment(t, text, parent));
                        }
                    };
                }
            }

            class XMLParser
            {
            public:
                enum Kind
                {
                    kNone = 0,
                    kComment = 3
                };

                static void CommentExpatCallback(void* userData, const char* data);

            private:
                void SetNodeKind(Kind k);

            public:
                char NsSep;
                Kind NodeKind;
                InstanceTraits::fl::XML& ITr;
                XML_ParserStruct* Parser;
                SPtr<Instances::fl::XML> pCurrElem;
                ArrayDH<SPtr<Instances::fl::XML> > RootElements;
                ASString Text;
            };

            // src: PC_PDB_2019 0x142182590
            void XMLParser::CommentExpatCallback(void* userData, const char* data)
            {
                XMLParser& parser = *static_cast<XMLParser*>(userData);
                InstanceTraits::fl::XML& itr = parser.ITr;
                StringManager& sm = itr.GetVM().GetStringManager();
                parser.SetNodeKind(kComment);

                Pickable<Instances::fl::XML> p = Instances::fl::XMLComment::MakeInstance(itr, sm.CreateString(data), parser.pCurrElem.GetPtr());
                SPtr<Instances::fl::XML> ptr_el = p;
                if (parser.pCurrElem && parser.pCurrElem->GetKind() == Instances::fl::XMLView::kElement)
                    parser.pCurrElem->AppendChild(ptr_el);
                else
                {
                    parser.pCurrElem = ptr_el;
                    parser.RootElements.PushBack(ptr_el);
                }
            }
        }
    }
}
}   // namespace f4m_142182590

// @f4 0x142183680
// Scaleform::GFx::AS3::Classes::fl::Object::Construct   as3_obj_object.cpp:446
namespace f4m_142183690 {
// Scaleform::GFx::AS3::Instances::ThunkFunction vftable (unnamed in the symbol map)
extern const void* const DAT_142ebef70[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    namespace GFx
    {
        namespace AS3
        {
            struct ThunkInfo;
            class Class;

            namespace Instances
            {
                class FunctionBase;
            }

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kThunk = 5,
                    kString = 10,
                    kObject = 12,
                    kThunkFunction = 15
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsThunk() const { return GetKind() == kThunk; }
                bool IsString() const { return GetKind() == kString; }
                bool IsObject() const { return GetKind() >= 12 && GetKind() <= 15; }
                bool IsNull() const { return (IsObject() || IsString()) && value.VObj == 0; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                const ThunkInfo& AsThunk() const { return *value.VThunk; }

                void Assign(const Value& other);
                void ReleaseRef()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }
                void SetKind(KindType k) { Flags = (Flags & ~0x1Fu) | k; }
                void Pick(Instances::FunctionBase* v)
                {
                    ReleaseRef();
                    SetKind(kThunkFunction);
                    VU tmp;
                    tmp.VObj = v;
                    value = tmp;
                }

            private:
                void ReleaseInternal();
                void ReleaseWeakRef();

            public:
                unsigned Flags;
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    void* pWeakProxy;
                    void* pPtr;
                } Bonus;
                union VU
                {
                    const ThunkInfo* VThunk;
                    Instances::FunctionBase* VObj;
                    void* VPtr[2];
                } value;
            };

            namespace InstanceTraits
            {
                class Traits;
            }

            class VM;

            // stand-in: traits keep the VM at 0x80 and the constructor at 0x88
            class Traits
            {
            public:
                virtual void vf00();
                virtual void vf08();
                virtual void vf10();
                virtual void vf18();
                virtual void vf20();
                virtual void vf28();
                virtual void vf30();
                virtual void vf38();
                virtual void vf40();
                virtual void vf48();
                virtual void vf50();
                virtual void MakeObject(Value& result, Traits& t);

                void* Alloc() const;
                // GetConstructor: unnamed in the symbol map
                Class& AS3_Traits_GetConstructor() const;
                Class& GetConstructor() const { return AS3_Traits_GetConstructor(); }
                VM& GetVM() const { return *pVM; }

                void* unk08[15];
                VM* pVM;
                Class* pConstructor;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            namespace ClassTraits
            {
                // stand-in: the instance traits are at 0xc8
                class Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }
                    VM& GetVM() const { return *pVM; }

                    void* unk00[16];
                    VM* pVM;
                    void* unk88[8];
                    InstanceTraits::Traits* ITraits;
                };

                // stand-in: the traits of thunk functions are at 0xd8
                class Function : public Traits
                {
                public:
                    InstanceTraits::Traits& GetThunkTraits() const { return *ThunkTraits; }

                    void* unkd0;
                    InstanceTraits::Traits* ThunkTraits;
                };
            }

            class VM
            {
            public:
                ClassTraits::Traits& GetClassTraitsFunction() const { return *TraitsFunction; }

                void* unk00[61];
                ClassTraits::Traits* TraitsFunction;
            };

            // stand-in: the class keeps its traits at 0x28
            class Class
            {
            public:
                ClassTraits::Traits& GetClassTraits() const { return *pTraits; }
                InstanceTraits::Traits& GetInstanceTraits() const { return pTraits->GetInstanceTraits(); }
                VM& GetVM() const { return pTraits->GetVM(); }

                virtual void vf00();

                void* unk08[4];
                ClassTraits::Traits* pTraits;
            };

            namespace Instances
            {
                class FunctionBase
                {
                protected:
                    FunctionBase(InstanceTraits::Traits& t);

                public:
                    const void* const* vfptr;
                    void* unk08[8];
                };

                class ThunkFunction : public FunctionBase
                {
                public:
                    ThunkFunction(InstanceTraits::Traits& t, const ThunkInfo& thunk) : FunctionBase(t), Thunk(thunk) { vfptr = DAT_142ebef70; }

                    static ThunkFunction* Make(InstanceTraits::Traits& t, const ThunkInfo& thunk) { return new (t.Alloc()) ThunkFunction(t, thunk); }

                    const ThunkInfo& Thunk;
                };
            }

            namespace Classes
            {
                namespace fl
                {
                    class Object : public Class
                    {
                    public:
                        virtual void Construct(Value& result, unsigned argc, const Value* argv, bool extCall);
                    };

                    // src: PC_PDB_2019 0x142183690
                    void Object::Construct(Value& result, unsigned argc, const Value* argv, bool extCall)
                    {
                        InstanceTraits::Traits& itr = GetInstanceTraits();
                        if (argc > 0)
                        {
                            if (argv[0].IsThunk())
                            {
                                const ThunkInfo& thunk = argv[0].AsThunk();
                                InstanceTraits::Traits& tr = static_cast<ClassTraits::Function&>(GetVM().GetClassTraitsFunction().GetInstanceTraits().GetConstructor().GetClassTraits()).GetThunkTraits();
                                result.Pick(new (tr.Alloc()) Instances::ThunkFunction(tr, thunk));
                                return;
                            }
                            if (!argv[0].IsNullOrUndefined())
                                return result.Assign(argv[0]);
                        }
                        itr.MakeObject(result, itr);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142183690

// @f4 0x142183830
// Scaleform::GFx::AS3::Classes::fl::String::Construct   as3_obj_string.cpp:1167
namespace f4m_142183840 {
// src: PC_PDB_2019 0x142183840
namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void AddRef() { ++RefCount; }
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount; // 0x18
    unsigned int HashFlags;
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};

namespace AS3 {

class StringManager
{
public:
    ASString GetBuiltin(int i) const { return ASString(&Builtins[i]); }
    char pad[0x208];
    ASStringNode* Builtins; // 0x208
};

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};

class Value
{
public:
    CheckResult Convert2String(ASString& result) const;
    void Assign(const ASString& v);
    CheckResult ToStringValue(StringManager& sm);
    char data[0x20];
};

class VM
{
public:
    StringManager& GetStringManager() const { return *pStringManager; }
    char pad[0x10];
    StringManager* pStringManager; // 0x10
};

class Traits
{
public:
    char pad[0x80];
    VM* pVM; // 0x80
};

namespace Classes { namespace fl {
class String
{
public:
    virtual void Construct(Value& result, unsigned int argc, const Value* argv, bool extCall);
    VM& GetVM() const { return *pTraits->pVM; }
    char pad[0x20];
    Traits* pTraits; // 0x28
};

void String::Construct(Value& result, unsigned int argc, const Value* argv, bool extCall)
{
    ASString r = GetVM().GetStringManager().GetBuiltin(2);
    if (argc == 0 || argv[0].Convert2String(r))
        result.Assign(r);
}
} }

} } }
}   // namespace f4m_142183840

// @f4 0x1421838a0
// Scaleform::GFx::AS3::Classes::fl::XML::Construct   as3_obj_xml.cpp:4896
namespace f4m_1421838b0 {
namespace Scaleform {
class StringDataPtr {
  public:
    const char *pStr;
    size_t Size;
};
struct MemoryHeap {
    struct Interface {
        void (*heapMethods[10])();
        void *(*Alloc)(MemoryHeap *, size_t, const void *);
    } *methods;
};
namespace GFx {
struct ASStringNode {
    const char *pData;
    void *pManager;
    ASStringNode *pNext;
    unsigned RefCount, HashFlags, Size;
    void ReleaseNode();
    void Release() {
        if (--RefCount == 0)
            ReleaseNode();
    }
};
class ASConstString {
  public:
    ASStringNode *pNode;
    ASStringNode *TruncateWhitespaceNode() const;
};
class ASString : public ASConstString {
  public:
    explicit ASString(ASStringNode *node) {
        pNode = node;
        ++pNode->RefCount;
    }
    ASString(const ASString &other) {
        pNode = other.pNode;
        ++pNode->RefCount;
    }
    ~ASString() { pNode->Release(); }
    void operator=(const ASString &other) {
        ++other.pNode->RefCount;
        pNode->Release();
        pNode = other.pNode;
    }
};
struct StringManager {
    struct Builtins {
        char managerState[0x40];
        ASStringNode EmptyString;
    };
    char builtins[0x208];
    Builtins *strings;
};
namespace ASUtils {
const char *SkipWhiteSpace(const char *, size_t);
}
namespace AS3 {
class Object {
  public:
    virtual ~Object();
};
template <class T> class Pickable {
    T *ptr;

  public:
    Pickable() {}
    Pickable(T *object) : ptr(object) {}
    T *GetPtr() const { return ptr; }
};
class XMLCopyable;
class Traits;
class CheckResult {
  public:
    bool Result;
    CheckResult(bool result) : Result(result) {}
};
class Value {
  public:
    unsigned Flags;
    void *Bonus;
    union {
        Object *pObject;
        ASStringNode *pString;
        XMLCopyable *pXML;
    } value;
    void *closure;
    void Assign(Object *);
    void Pick(Object *);
    void Pick(Pickable<Object> value) { Pick(value.GetPtr()); }
    CheckResult Convert2String(ASString &) const;
    unsigned GetKind() const { return Flags & 31; }
    bool IsNull() const {
        unsigned kind = GetKind();
        return (kind >= 12 && kind <= 15 || kind == 10) && !value.pObject;
    }
};
class VSBase {
  public:
    void PopBack(unsigned count);
};
class VM {
  public:
    char initState[16];
    StringManager *StringManagerRef;
    char gcAndUI[24];
    MemoryHeap *MHeap;
    void *XMLSupport_;
    VSBase OpStack;
    enum ErrorID { InvalidXML = 1004 };
    class Error {
        ErrorID ID;
        ASString Message;

      public:
        Error(ErrorID, VM &);
    };
    Traits &GetValueTraits(const Value &) const;
    void ThrowUninitializedError(const Error &);
    ASStringNode *EmptyNode() const { return &StringManagerRef->strings->EmptyString; }
};
class Traits {
  public:
    char slots[0x70];
    size_t Flags;
    int TraitsType;
    VM *pVM;
    bool IsClassTraits() const { return (Flags & (size_t(1) << 5)) != 0; }
    bool IsInstanceTraits() const { return (Flags & (size_t(1) << 5)) == 0; }
};
namespace InstanceTraits {
class Traits : public AS3::Traits {};
namespace fl {
class XML : public Traits {};
} // namespace fl
} // namespace InstanceTraits
class Instance : public Object {
    char objectState[0x38];

  public:
    Instance(InstanceTraits::Traits &);
    virtual ~Instance();
};
class XMLCopyable {
  public:
    struct Interface {
        void (*objectMethods[35])();
        // DeepCopy returns its object pointer through a caller-owned result slot.
        void (*DeepCopy)(Object *, Pickable<Object> *, Object *);
    } *methods;
};
namespace Instances {
namespace fl {
struct XMLList : Object {
    char instanceFields[0x50];
    Object **nodes;
    size_t count;
};
class XML : public Instance {
  public:
    ASString Name;
    Object *Parent;
    XML(InstanceTraits::Traits &traits, const ASString &name)
        : Instance(traits), Name(name), Parent(0) {}
    virtual ~XML();
};
class XMLText : public XML {
  public:
    XMLText(InstanceTraits::Traits &traits, const ASString &text) : XML(traits, text) {}
    virtual ~XMLText();
};
} // namespace fl
} // namespace Instances
static __forceinline Pickable<Object> MakeText(InstanceTraits::fl::XML *traits,
                                               const ASString &text) {
    typedef Instances::fl::XMLText Text;
    MemoryHeap *heap = traits->pVM->MHeap;
    void *memory = heap->methods->Alloc(heap, sizeof(Text), 0);
    return Pickable<Object>(new (memory) Text(*traits, text));
}
class XMLParser {
  public:
    char NsSep;
    int NodeKind;
    InstanceTraits::fl::XML &ITr;
    void *Parser;
    Object *pCurrElem;
    char RootElements[32];
    void *Text;
    struct {
        int *Data;
        size_t Size, Capacity;
        MemoryHeap *heap;
    } KindStack;
    XMLParser(InstanceTraits::fl::XML &);
    ~XMLParser();
    CheckResult Parse(const StringDataPtr &str, size_t &pos, bool isList);
};
namespace Classes {
namespace fl {
class XML {
    struct ClassTraits : Traits {
        char vtableAndScope[0x40];
        InstanceTraits::fl::XML *ITraits;
    };
    char objectHeader[0x20];
    ClassTraits *pTraits;
    char settings[0x22];
    bool IgnoreWhitespace;
    virtual void Construct(Value &result, unsigned argc, const Value *argv, bool extCall);
};

// src: shared symbol map, 0x1421838b0
void XML::Construct(Value &result, unsigned argc, const Value *argv, bool extCall) {
    VM &vm = *pTraits->pVM;
    InstanceTraits::fl::XML *itraits = pTraits->ITraits;
    if (argc) {
        const Traits &traits = vm.GetValueTraits(*argv);
        int traitType = traits.TraitsType;
        if (traits.IsClassTraits()) {
            if (!extCall)
                vm.OpStack.PopBack(argc);
            vm.ThrowUninitializedError(VM::Error(VM::InvalidXML, vm));
            return;
        }
        if (argv->GetKind() && !argv->IsNull() && traits.IsInstanceTraits()) {
            switch (traitType) {
            case 1:
            case 2:
            case 3:
            case 4: {
                ASString str(vm.EmptyNode());
                argv->Convert2String(str);
                result.Pick(MakeText(itraits, str));
                break;
            }
            case 5: {
                ASString str(argv->value.pString);
                const StringDataPtr text = {str.pNode->pData, str.pNode->Size};
                if (*ASUtils::SkipWhiteSpace(text.pStr, text.Size) != '<') {
                    if (IgnoreWhitespace)
                        str = ASString(str.TruncateWhitespaceNode());
                    result.Pick(MakeText(pTraits->ITraits, str));
                } else {
                    XMLParser parser(*itraits);
                    StringDataPtr data = {str.pNode->pData, str.pNode->Size};
                    size_t pos = 0;
                    if (parser.Parse(data, pos, false).Result)
                        result.Assign(parser.pCurrElem);
                    else {
                        Object *node;
                        {
                            InstanceTraits::fl::XML *traits = pTraits->ITraits;
                            node = MakeText(traits, ASString(vm.EmptyNode())).GetPtr();
                        }
                        result.Pick(node);
                    }
                }
                break;
            }
            case 13: {
                Pickable<Object> copy;
                argv->value.pXML->methods->DeepCopy(argv->value.pObject, &copy, 0);
                result.Pick(copy.GetPtr());
                break;
            }
            case 14: {
                Instances::fl::XMLList *list =
                    static_cast<Instances::fl::XMLList *>(argv->value.pObject);
                if (list->count == 1)
                    result.Assign(list->nodes[0]);
                else {
                    if (!extCall)
                        vm.OpStack.PopBack(argc);
                    vm.ThrowUninitializedError(VM::Error(VM::InvalidXML, vm));
                }
                break;
            }
            default:
                result.Pick(MakeText(itraits, ASString(vm.EmptyNode())));
                break;
            }
            return;
        }
    }
    result.Pick(MakeText(itraits, ASString(vm.EmptyNode())));
}
} // namespace fl
} // namespace Classes
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421838b0

// @f4 0x1421857b0
// Scaleform::GFx::AS3::Instances::fl::XMLList::Equals   as3_obj_xmllist.cpp:953
namespace f4m_1421857c0 {
// src: PC_PDB_2019 0x1421857c0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, IsEmpty, operator[])
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        bool IsEmpty() const { return GetSize() == 0; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            class WeakProxy;

            // src: PDB 1.10.155 (layout)
            class Object
            {
                uint8_t unknown000[0x40];
            };

            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    };

                    class XML : public Object
                    {
                    };
                }
            }

            template <class T> class SPtr;

            // src: PDB 1.10.155 (member, GetPtr)
            template <>
            class SPtr<Instances::fl::XML>
            {
            public:
                Instances::fl::XML* GetPtr() const { return pObject; }

                Instances::fl::XML* pObject;
            };

            // src: PDB 1.10.155 (member, constructor, destructor, operator!)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}

                bool operator!() const { return !Result; }

                bool Result;
            };

            // src: PDB 1.10.155 (members, KindType, constructor, kind tests, AssignUnsafe, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kClassTraits = 9,
                    kNamespace = 11,
                    kThunkClosure = 0x10
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    Object* VObj;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    V1U _1;
                    uint8_t unknown008[0x8];
                };

                union VU
                {
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                template <class T>
                explicit Value(const SPtr<T>& v) : Flags(kUndefined), Bonus()
                {
                    AssignUnsafe(v);
                }
                ~Value() { Release(); }

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsObject() const { return GetKind() > kNamespace && GetKind() < kThunkClosure; }

                Object* GetObject() const { return value.VS._1.VObj; }

                void AssignUnsafe(Object* v);

                template <class T>
                void AssignUnsafe(const SPtr<T>& v)
                {
                    AssignUnsafe(v.GetPtr());
                }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            AS3_Value_ReleaseInternal();
                        }
                    }
                }

                void AS3_Value_ReleaseInternal();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                VU value;

            private:
                void ReleaseWeakRef();
            };

            CheckResult AbstractEqual(bool& result, const Value& left, const Value& right);

            bool IsXMLListObject(Object* obj);

            inline bool IsXMLListObject(const Value& v)
            {
                return v.IsObject() && IsXMLListObject(v.GetObject());
            }

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base, member, GetSize)
                    class XMLList : public Object
                    {
                    public:
                        CheckResult Equals(bool& result, const Value& v);

                        unsigned __int64 GetSize() const { return List.GetSize(); }

                        uint8_t unknown040[0x18];
                        ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> List;
                    };

                    CheckResult XMLList::Equals(bool& result, const Value& v)
                    {
                        if (v.IsUndefined() && List.IsEmpty())
                        {
                            result = true;
                            return true;
                        }

                        if (IsXMLListObject(v))
                        {
                            XMLList* other = static_cast<XMLList*>(v.GetObject());

                            if (other->GetSize() == GetSize())
                            {
                                const unsigned __int64 count = GetSize();
                                for (unsigned __int64 i = 0; i < count; ++i)
                                {
                                    if (!AbstractEqual(result, Value(List[i]), Value(other->List[i])))
                                    {
                                        return false;
                                    }

                                    if (!result)
                                    {
                                        break;
                                    }
                                }

                                return true;
                            }
                        }
                        else if (List.GetSize() == 1)
                        {
                            return AbstractEqual(result, Value(List[0]), v);
                        }

                        result = false;
                        return true;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421857c0

// @f4 0x142185fd0
// Scaleform::GFx::AS3::Instances::Function::Execute   as3_obj_function.cpp:389
namespace f4m_142185fe0 {
namespace Scaleform {

typedef uint64_t UPInt;
typedef int64_t SPInt;

class MemoryHeap;

template <class T, int SID>
struct AllocatorPagedCC {
};

template <class T, int PageShift, int PtrPoolInc, class Allocator>
class ArrayPagedBase {
public:
    static const UPInt PageSize = static_cast<UPInt>(1) << PageShift;
    static const UPInt PageMask = PageSize - 1;

    UPInt GetSize() const { return Size; }

    void PushBack(const T& val) {
        UPInt nb = Size >> PageShift;
        if (nb >= NumPages) {
            allocatePage(nb);
        }
        T* dst = &Pages[nb][Size & PageMask];
        ::new (dst) T(val);
        ++Size;
    }

private:
    void allocatePage(UPInt nb);

    MemoryHeap* pHeap;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;
};

namespace GFx {

struct ASStringNode {
    void ReleaseNode();

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    uint32_t RefCount;
    uint32_t Size;
    uint32_t HashFlags;
};

class ASString {
public:
    ~ASString() {
        pNode->Release();
    }

    ASStringNode* pNode;
};

namespace AS3 {

class VM;
class VMAbcFile;
class Traits;
class Class;
class Value;
class CallFrame;
class Object;
namespace Instances { class Function; }

namespace Classes {
class UserDefined;
}

namespace Instances {
namespace fl {
class Namespace;
class GlobalObjectScript;
}
}

namespace Abc {

struct MbiInd { int32_t Ind; explicit MbiInd(int32_t i) : Ind(i) {} SPInt Get() const { return Ind; } };

class MethodInfo {
public:
    MbiInd GetMethodBodyInfoInd() const { return MbiInd(MethodBodyInfoInd); }

    uint64_t MethodHeader;
    int32_t MethodBodyInfoInd;
};

class MethodBodyInfo {
public:
    uint64_t BodyHeader0;
    uint64_t BodyHeader1;
    uint64_t BodyHeader2;
    int32_t method_info_ind;
    uint16_t max_stack;
    uint16_t init_scope_depth;
    uint16_t local_count;
};

class ClassInfo {
public:
    int32_t GetStaticInitInd() const { return StaticInitInd; }

    uint64_t ClassInfoData[12];
    int32_t StaticInitInd;
};

class File {
public:
    const MethodInfo& GetMethodInfo(SPInt ind) const { return *Methods[ind]; }
    const MethodBodyInfo& GetMethodBodyInfo(UPInt ind) const { return *MethodBodies[ind]; }

    uint64_t FileHeader[28];
    MethodInfo** Methods;
    uint64_t FileMid[14];
    MethodBodyInfo** MethodBodies;
};

}  // namespace Abc

template <int STAT>
class RefCountBaseGC {
public:
    void Release() const {
        if ((RefCount & 0x3FFFFFu) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

    uint64_t GCData0;
    uint64_t GCData1;
    uint64_t GCData2;
    uint64_t GCData3;
    mutable uint32_t RefCount;
};

namespace Instances {
namespace fl {

class Namespace : public RefCountBaseGC<328> {
};

}  // namespace fl
}  // namespace Instances

template <typename T>
class SPtr {
public:
    SPtr() : pObject(NULL) {}
    explicit SPtr(T* p) : pObject(p) {}

    T* GetPtr() const { return pObject; }

    SPtr& SetPtr(T* p);

    SPtr& operator=(const SPtr& other) {
        if (&other != this) {
            if (pObject != NULL) {
                if ((reinterpret_cast<UPInt>(pObject) & 1) != 0) {
                    pObject = reinterpret_cast<T*>(reinterpret_cast<UPInt>(pObject) - 1);
                } else {
                    pObject->Release();
                }
            }
            pObject = other.pObject;
        }
        return *this;
    }

private:
    T* pObject;
};

extern "C" {
Value* AS3_Value_ctor(Value* self, Object* v);
void AS3_VM_ThrowError(VM* vm, const void* e);
}

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kVTableIndClosure = 9,
        kString = 10,
        kObject = 12,
        kFunction = 14,
        kThunkFunction = 15
    };

    union Extra {
        void* pWeakProxy;
    };

    union VU {
        struct {
            uint64_t First;
            uint64_t Second;
        } Raw;
    };

    Value() {}
    Value(Object* v) {
        AS3_Value_ctor(this, v);
    }
    Value(Instances::Function* v);

    bool IsUndefined() const { return GetKind() == kUndefined; }
    bool IsNull() const {
        const KindType k = GetKind();
        return ((k >= kObject && k <= kThunkFunction) || k == kString) && value.Raw.First == 0;
    }
    bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        other.AddRef();
    }

    ~Value() {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                ReleaseInternal();
            }
        }
    }

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1Fu);
    }

    bool IsWeakRef() const {
        return (Flags & 0x200u) != 0;
    }

    void AddRef() const {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                AddRefWeakRef();
            } else {
                AddRefInternal();
            }
        }
    }

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void ReleaseWeakRef();
    void ReleaseInternal();

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

class ValueStack {
public:
    void Reserve(uint16_t n);

    Value* pCurrent;
    Value* pStack;
    uint64_t Reserved0;
    uint64_t Reserved1;
};

class ValueRegisterFile {
public:
    void Reserve(uint16_t n);

    uint64_t RegData[5];
};

struct ScopeStackType {
    UPInt GetSize() const { return Size; }

    Value* Data;
    UPInt Size;
    UPInt PolicyCapacity;
    MemoryHeap* pHeap;
};

class VMAbcFile {
public:
    VM& GetVM() const { return *pVM; }
    const Abc::File& GetAbcFile() const { return *pAbcFile; }

    uint64_t FileBase[5];
    VM* pVM;
    uint64_t FileMid[13];
    Abc::File* pAbcFile;
};

class CheckResult {
public:
    operator bool() const { return Result; }
    bool Result;
};

namespace Abc { class HasTraits; class ScriptInfo; }

class Traits {
    friend class Instances::fl::GlobalObjectScript;
    friend class Instances::Function;
protected:
    CheckResult SetupSlotValues(VMAbcFile& file, const Abc::HasTraits& t, Object& obj) const;
public:
    VM& GetVM() const { return *pVM; }
    const ScopeStackType& GetSavedScope() const { return SavedScope; }

    uint64_t TraitsData[16];
    VM* pVM;
    uint64_t TraitsMid[4];
    ScopeStackType SavedScope;
    uint64_t TraitsPost;
};

namespace ClassTraits {

class UserDefined : public Traits {
public:
    VMAbcFile& GetFile() const { return *pFile; }
    const Abc::ClassInfo& GetClassInfo() const { return *pClassInfo; }

    VMAbcFile* pFile;
    const Abc::ClassInfo* pClassInfo;
};

}  // namespace ClassTraits

class VM {
public:
    enum ErrorID {
        eStackOverflowError = 1023
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);

        ErrorID ID;
        ASString Message;
    };

    bool IsException() const { return HandleException; }
    void AddFrame(const Value& invoker, VMAbcFile& file, Abc::MbiInd mbi_ind, const Value& _this, unsigned argc,
                  const Value* argv, bool discard_result, const ScopeStackType& saved_scope, const Traits& ot);

    void ThrowError(const Error& e) {
        AS3_VM_ThrowError(this, &e);
    }

    uint64_t VMHeader[6];
    MemoryHeap* MHeap;
    uint64_t VMMid0;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ScopeStackType ScopeStack;
    bool HandleException;
    uint8_t VMStateFlags[7];
    uint64_t VMMid1[7];
    ArrayPagedBase<CallFrame, 6, 64, AllocatorPagedCC<CallFrame, 329> > CallStack;
    uint64_t VMPost[46];
    SPtr<Instances::fl::Namespace> DefXMLNamespace;
};

class CallFrame {
public:
    CallFrame(const CallFrame& other);
    ~CallFrame();

    __forceinline CallFrame(
        const Value& invoker,
        VM& vm,
        VMAbcFile& file,
        Abc::MbiInd mbi_ind,
        bool discard_result,
        const ScopeStackType& saved_scope,
        const Traits* ot)
        : DiscardResult(discard_result)
        , ACopy(false)
        , ScopeStackBaseInd(vm.ScopeStack.GetSize())
        , CP(NULL)
        , pRegisterFile(&vm.RegisterFile)
        , pHeap(vm.MHeap)
        , pFile(&file)
        , MBIInd(mbi_ind.Ind)
        , pSavedScope(&saved_scope)
        , OriginationTraits(ot)
        , pScopeStack(&vm.ScopeStack)
        , DefXMLNamespace()
        , Invoker(invoker) {
    }

    __forceinline void InitStackAndNamespace(VM& vm) {
        ValueStack& opStack = vm.OpStack;
        PrevFirstStackPos = opStack.pCurrent;
        PrevInitialStackPos = opStack.pStack;

        const Abc::MethodBodyInfo& mbi = pFile->GetAbcFile().GetMethodBodyInfo(static_cast<SPInt>(MBIInd));
        opStack.Reserve(static_cast<uint16_t>(mbi.max_stack + 1));
        pRegisterFile->Reserve(mbi.local_count);

        SPtr<Instances::fl::Namespace>& vm_ns = pFile->GetVM().DefXMLNamespace;
        if (vm_ns.GetPtr() != NULL) {
            DefXMLNamespace.SetPtr(vm_ns.GetPtr());
            vm_ns = SPtr<Instances::fl::Namespace>(NULL);
        }
    }

    void SetACopy() { ACopy = true; }

private:
    friend class VM;

    void SetupRegisters(
        const Abc::MethodInfo& mi,
        const Value& _this,
        unsigned int argc,
        const Value* argv);

    bool DiscardResult;
    bool ACopy;
    UPInt ScopeStackBaseInd;
    const uint8_t* CP;
    ValueRegisterFile* pRegisterFile;
    MemoryHeap* pHeap;
    VMAbcFile* pFile;
    int32_t MBIInd;
    const ScopeStackType* pSavedScope;
    const Traits* OriginationTraits;
    ScopeStackType* pScopeStack;
    Value* PrevFirstStackPos;
    SPtr<Instances::fl::Namespace> DefXMLNamespace;
    Value* PrevInitialStackPos;
    Value Invoker;
};

class GASRefCountBase {
public:
    virtual ~GASRefCountBase();

    uint64_t RefCountAndFlags;
    void* pRCC;
    uint64_t AllocNode;
    mutable uint32_t RefCount;
    uint32_t RefCountExtra;

    void AddRef() const { RefCount = (RefCount + 1) & 0x8fbfffffu; }
};

class Object : public GASRefCountBase {
public:
    Traits& GetTraits() const { return *pTraits; }

    Traits* pTraits;
    uint64_t DynAttrs0;
    uint64_t DynAttrs1;
};

class Class : public Object {
public:
    uint64_t ClassData[2];
};

namespace Abc {
class HasTraits {
public:
    uint64_t HasTraitsData[3];
};
class ScriptInfo : public HasTraits {
public:
    int32_t GetMethodInfoInd() const { return MethodInfoInd; }
    int32_t MethodInfoInd;
};
}  // namespace Abc

namespace InstanceTraits {
class CTraits : public Traits {
public:
    uint64_t CTraitsData[4];
};
class Function : public CTraits {
public:
    int32_t GetMethodInfoInd() const { return MethodInfoInd; }
    VMAbcFile& GetFile() const { return *pFile; }
    const Traits& GetOriginationTraits() const { return pOrigination->GetTraits(); }

    int32_t MethodInfoInd;
    VMAbcFile* pFile;
    Object* pOrigination;
};
}  // namespace InstanceTraits

namespace Instances {
class FunctionBase : public Object {
public:
    uint64_t FunctionBaseData;
    virtual void Execute(const Value& _this, unsigned argc, const Value* argv, bool discard_result);
};
class Function : public FunctionBase {
public:
    virtual void Execute(const Value& _this, unsigned argc, const Value* argv, bool discard_result);
    InstanceTraits::Function& GetFunctionTraits() const { return static_cast<InstanceTraits::Function&>(GetTraits()); }

    ScopeStackType StoredScopeStack;
};
}  // namespace Instances

inline Value::Value(Instances::Function* v) : Flags(kFunction) {
    Bonus.pWeakProxy = NULL;
    value.Raw.First = reinterpret_cast<uint64_t>(v);
    v->AddRef();
}

__forceinline void VM::AddFrame(const Value& invoker, VMAbcFile& file, Abc::MbiInd mbi_ind, const Value& _this, unsigned argc,
                                const Value* argv, bool discard_result, const ScopeStackType& saved_scope, const Traits& ot) {
    if (CallStack.GetSize() == 128) {
        ThrowError(VM::Error(VM::eStackOverflowError, *this));
    } else {
        CallFrame cf(invoker, file.GetVM(), file, mbi_ind, discard_result, saved_scope, &ot);
        cf.InitStackAndNamespace(file.GetVM());
        const Abc::File& abc = file.GetAbcFile();
        const Abc::MethodBodyInfo& mbi = abc.GetMethodBodyInfo(mbi_ind.Get());
        cf.SetupRegisters(abc.GetMethodInfo(mbi.method_info_ind), _this, argc, argv);

        if (IsException()) {
            cf.SetACopy();
        } else {
            CallStack.PushBack(cf);
        }
    }
}
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 0x142185fe0
void Scaleform::GFx::AS3::Instances::Function::Execute(const Value& _this, unsigned argc, const Value* argv, bool discard_result) {
    VM& vm = GetTraits().GetVM();
    const Value* real_this = &_this;
    if (_this.IsNullOrUndefined() && GetTraits().GetSavedScope().GetSize() != 0)
        real_this = &GetTraits().GetSavedScope().Data[0];
    InstanceTraits::Function& tr = GetFunctionTraits();
    VMAbcFile& file = tr.GetFile();
    const Abc::MbiInd mbi_ind = file.GetAbcFile().GetMethodInfo(tr.GetMethodInfoInd()).GetMethodBodyInfoInd();
    const Traits& ot = tr.GetOriginationTraits();
    vm.AddFrame(Value(this), file, mbi_ind, *real_this, argc, argv,
                discard_result, StoredScopeStack, ot);
}
}   // namespace f4m_142185fe0

// @f4 0x142186320
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript::Execute   as3_obj_global.cpp:152
namespace f4m_142186330 {
namespace Scaleform {

typedef uint64_t UPInt;
typedef int64_t SPInt;

class MemoryHeap;

template <class T, int SID>
struct AllocatorPagedCC {
};

template <class T, int PageShift, int PtrPoolInc, class Allocator>
class ArrayPagedBase {
public:
    static const UPInt PageSize = static_cast<UPInt>(1) << PageShift;
    static const UPInt PageMask = PageSize - 1;

    UPInt GetSize() const { return Size; }

    void PushBack(const T& val) {
        UPInt nb = Size >> PageShift;
        if (nb >= NumPages) {
            allocatePage(nb);
        }
        T* dst = &Pages[nb][Size & PageMask];
        ::new (dst) T(val);
        ++Size;
    }

private:
    void allocatePage(UPInt nb);

    MemoryHeap* pHeap;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;
};

namespace GFx {

struct ASStringNode {
    void ReleaseNode();

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    uint32_t RefCount;
    uint32_t Size;
    uint32_t HashFlags;
};

class ASString {
public:
    ~ASString() {
        pNode->Release();
    }

    ASStringNode* pNode;
};

namespace AS3 {

class VM;
class VMAbcFile;
class Traits;
class Class;
class Value;
class CallFrame;
class Object;

namespace Classes {
class UserDefined;
}

namespace Instances {
namespace fl {
class Namespace;
class GlobalObjectScript;
}
}

namespace Abc {

struct MbiInd { int32_t Ind; explicit MbiInd(int32_t i) : Ind(i) {} SPInt Get() const { return Ind; } };

class MethodInfo {
public:
    MbiInd GetMethodBodyInfoInd() const { return MbiInd(MethodBodyInfoInd); }

    uint64_t MethodHeader;
    int32_t MethodBodyInfoInd;
};

class MethodBodyInfo {
public:
    uint64_t BodyHeader0;
    uint64_t BodyHeader1;
    uint64_t BodyHeader2;
    int32_t method_info_ind;
    uint16_t max_stack;
    uint16_t init_scope_depth;
    uint16_t local_count;
};

class ClassInfo {
public:
    int32_t GetStaticInitInd() const { return StaticInitInd; }

    uint64_t ClassInfoData[12];
    int32_t StaticInitInd;
};

class File {
public:
    const MethodInfo& GetMethodInfo(SPInt ind) const { return *Methods[ind]; }
    const MethodBodyInfo& GetMethodBodyInfo(UPInt ind) const { return *MethodBodies[ind]; }

    uint64_t FileHeader[28];
    MethodInfo** Methods;
    uint64_t FileMid[14];
    MethodBodyInfo** MethodBodies;
};

}  // namespace Abc

template <int STAT>
class RefCountBaseGC {
public:
    void Release() const {
        if ((RefCount & 0x3FFFFFu) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

    uint64_t GCData0;
    uint64_t GCData1;
    uint64_t GCData2;
    uint64_t GCData3;
    mutable uint32_t RefCount;
};

namespace Instances {
namespace fl {

class Namespace : public RefCountBaseGC<328> {
};

}  // namespace fl
}  // namespace Instances

template <typename T>
class SPtr {
public:
    SPtr() : pObject(NULL) {}
    explicit SPtr(T* p) : pObject(p) {}

    T* GetPtr() const { return pObject; }

    SPtr& SetPtr(T* p);

    SPtr& operator=(const SPtr& other) {
        if (&other != this) {
            if (pObject != NULL) {
                if ((reinterpret_cast<UPInt>(pObject) & 1) != 0) {
                    pObject = reinterpret_cast<T*>(reinterpret_cast<UPInt>(pObject) - 1);
                } else {
                    pObject->Release();
                }
            }
            pObject = other.pObject;
        }
        return *this;
    }

private:
    T* pObject;
};

extern "C" {
Value* AS3_Value_ctor(Value* self, Object* v);
void AS3_VM_ThrowError(VM* vm, const void* e);
}

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kVTableIndClosure = 9
    };

    union Extra {
        void* pWeakProxy;
    };

    union VU {
        struct {
            uint64_t First;
            uint64_t Second;
        } Raw;
    };

    Value() {}
    Value(Object* v) {
        AS3_Value_ctor(this, v);
    }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        other.AddRef();
    }

    ~Value() {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                ReleaseInternal();
            }
        }
    }

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1Fu);
    }

    bool IsWeakRef() const {
        return (Flags & 0x200u) != 0;
    }

    void AddRef() const {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                AddRefWeakRef();
            } else {
                AddRefInternal();
            }
        }
    }

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void ReleaseWeakRef();
    void ReleaseInternal();

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

class ValueStack {
public:
    void Reserve(uint16_t n);

    Value* pCurrent;
    Value* pStack;
    uint64_t Reserved0;
    uint64_t Reserved1;
};

class ValueRegisterFile {
public:
    void Reserve(uint16_t n);

    uint64_t RegData[5];
};

struct ScopeStackType {
    UPInt GetSize() const { return Size; }

    Value* Data;
    UPInt Size;
    UPInt PolicyCapacity;
    MemoryHeap* pHeap;
};

class VMAbcFile {
public:
    VM& GetVM() const { return *pVM; }
    const Abc::File& GetAbcFile() const { return *pAbcFile; }

    uint64_t FileBase[5];
    VM* pVM;
    uint64_t FileMid[13];
    Abc::File* pAbcFile;
};

class CheckResult {
public:
    operator bool() const { return Result; }
    bool Result;
};

namespace Abc { class HasTraits; class ScriptInfo; }

class Traits {
    friend class Instances::fl::GlobalObjectScript;
protected:
    CheckResult SetupSlotValues(VMAbcFile& file, const Abc::HasTraits& t, Object& obj) const;
public:
    VM& GetVM() const { return *pVM; }
    const ScopeStackType& GetSavedScope() const { return SavedScope; }

    uint64_t TraitsData[16];
    VM* pVM;
    uint64_t TraitsMid[4];
    ScopeStackType SavedScope;
    uint64_t TraitsPost;
};

namespace ClassTraits {

class UserDefined : public Traits {
public:
    VMAbcFile& GetFile() const { return *pFile; }
    const Abc::ClassInfo& GetClassInfo() const { return *pClassInfo; }

    VMAbcFile* pFile;
    const Abc::ClassInfo* pClassInfo;
};

}  // namespace ClassTraits

class VM {
public:
    enum ErrorID {
        eStackOverflowError = 1023
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);

        ErrorID ID;
        ASString Message;
    };

    bool IsException() const { return HandleException; }

    void ThrowError(const Error& e) {
        AS3_VM_ThrowError(this, &e);
    }

    uint64_t VMHeader[6];
    MemoryHeap* MHeap;
    uint64_t VMMid0;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ScopeStackType ScopeStack;
    bool HandleException;
    uint8_t VMStateFlags[7];
    uint64_t VMMid1[7];
    ArrayPagedBase<CallFrame, 6, 64, AllocatorPagedCC<CallFrame, 329> > CallStack;
    uint64_t VMPost[46];
    SPtr<Instances::fl::Namespace> DefXMLNamespace;
};

class CallFrame {
public:
    CallFrame(const CallFrame& other);
    ~CallFrame();

    __forceinline CallFrame(
        const Value& invoker,
        VM& vm,
        VMAbcFile& file,
        Abc::MbiInd mbi_ind,
        bool discard_result,
        const ScopeStackType& saved_scope,
        const Traits* ot)
        : DiscardResult(discard_result)
        , ACopy(false)
        , ScopeStackBaseInd(vm.ScopeStack.GetSize())
        , CP(NULL)
        , pRegisterFile(&vm.RegisterFile)
        , pHeap(vm.MHeap)
        , pFile(&file)
        , MBIInd(mbi_ind.Ind)
        , pSavedScope(&saved_scope)
        , OriginationTraits(ot)
        , pScopeStack(&vm.ScopeStack)
        , DefXMLNamespace()
        , Invoker(invoker) {
    }

    __forceinline void InitStackAndNamespace(VM& vm) {
        ValueStack& opStack = vm.OpStack;
        PrevFirstStackPos = opStack.pCurrent;
        PrevInitialStackPos = opStack.pStack;

        const Abc::MethodBodyInfo& mbi = pFile->GetAbcFile().GetMethodBodyInfo(static_cast<SPInt>(MBIInd));
        opStack.Reserve(static_cast<uint16_t>(mbi.max_stack + 1));
        pRegisterFile->Reserve(mbi.local_count);

        SPtr<Instances::fl::Namespace>& vm_ns = pFile->GetVM().DefXMLNamespace;
        if (vm_ns.GetPtr() != NULL) {
            DefXMLNamespace.SetPtr(vm_ns.GetPtr());
            vm_ns = SPtr<Instances::fl::Namespace>(NULL);
        }
    }

    void SetACopy() { ACopy = true; }

private:
    friend class Instances::fl::GlobalObjectScript;

    void SetupRegisters(
        const Abc::MethodInfo& mi,
        const Value& _this,
        unsigned int argc,
        const Value* argv);

    bool DiscardResult;
    bool ACopy;
    UPInt ScopeStackBaseInd;
    const uint8_t* CP;
    ValueRegisterFile* pRegisterFile;
    MemoryHeap* pHeap;
    VMAbcFile* pFile;
    int32_t MBIInd;
    const ScopeStackType* pSavedScope;
    const Traits* OriginationTraits;
    ScopeStackType* pScopeStack;
    Value* PrevFirstStackPos;
    SPtr<Instances::fl::Namespace> DefXMLNamespace;
    Value* PrevInitialStackPos;
    Value Invoker;
};

class GASRefCountBase {
public:
    virtual ~GASRefCountBase();

    uint64_t RefCountAndFlags;
    void* pRCC;
    uint64_t AllocNode;
    uint64_t AllocNode2;
};

class Object : public GASRefCountBase {
public:
    Traits& GetTraits() const { return *pTraits; }

    Traits* pTraits;
    uint64_t DynAttrs0;
    uint64_t DynAttrs1;
};

class Class : public Object {
public:
    uint64_t ClassData[2];
};

namespace Abc {
class HasTraits {
public:
    uint64_t HasTraitsData[3];
};
class ScriptInfo : public HasTraits {
public:
    int32_t GetMethodInfoInd() const { return MethodInfoInd; }
    int32_t MethodInfoInd;
};
}  // namespace Abc

namespace InstanceTraits {
class CTraits : public Traits {
public:
    uint64_t CTraitsData[4];
};
namespace fl {
class GlobalObjectScript : public CTraits {
public:
    VMAbcFile& GetFile() const { return *pFile; }
    const Abc::ScriptInfo& GetScript() const { return *pScript; }
    CheckResult SetupSlots(Object& obj) const { return SetupSlotValues(*pFile, *pScript, obj); }

    VMAbcFile* pFile;
    const Abc::ScriptInfo* pScript;
};
}  // namespace fl
}  // namespace InstanceTraits

namespace Instances {
namespace fl {
class GlobalObject : public Object {
};
class GlobalObjectScript : public GlobalObject {
public:
    virtual void Execute();

    bool Initialized;
};
}  // namespace fl
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 0x142186330
void Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript::Execute() {
    if (Initialized)
        return;
    InstanceTraits::fl::GlobalObjectScript& itr = static_cast<InstanceTraits::fl::GlobalObjectScript&>(GetTraits());
    if (!itr.SetupSlotValues(itr.GetFile(), itr.GetScript(), *this))
        return;
    InstanceTraits::fl::GlobalObjectScript& tr = static_cast<InstanceTraits::fl::GlobalObjectScript&>(GetTraits());
    VM& vm = tr.GetVM();
    VMAbcFile& file = tr.GetFile();
    const Abc::MbiInd mbi_ind = file.GetAbcFile().GetMethodInfo(tr.GetScript().GetMethodInfoInd()).GetMethodBodyInfoInd();

    {
    Value _this_val;
    const Value& _this = *AS3_Value_ctor(&_this_val, this);
    Value invoker_val;
    const Value& invoker = *AS3_Value_ctor(&invoker_val, this);

    if (vm.CallStack.GetSize() == 128) {
        vm.ThrowError(VM::Error(VM::eStackOverflowError, vm));
    } else {
        CallFrame cf(invoker, file.GetVM(), file, mbi_ind, true, tr.GetSavedScope(), &tr);
        cf.InitStackAndNamespace(file.GetVM());
        const Abc::File& abc = file.GetAbcFile();
        const Abc::MethodBodyInfo& mbi = abc.GetMethodBodyInfo(mbi_ind.Get());
        cf.SetupRegisters(abc.GetMethodInfo(mbi.method_info_ind), _this, 0, NULL);

        if (vm.IsException()) {
            cf.SetACopy();
        } else {
            vm.CallStack.PushBack(cf);
        }
    }
    }
    if (!GetTraits().GetVM().IsException())
        Initialized = true;
}
}   // namespace f4m_142186330

// @f4 0x142186c10
// Scaleform::GFx::AS3::Instances::fl::XMLElement::FindChild   as3_obj_xml.cpp:2149
namespace f4m_142186c20 {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    void ReleaseNode() throw();
    char pad00[0x18];
    int RefCount;           // 0x18
};

class ASString
{
public:
    ASString(ASStringNode* node) throw() : pNode(node) { ++pNode->RefCount; }
    ~ASString() throw()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
    ASStringNode* pNode;
};

namespace AS3 {

class Multiname;

namespace Instances {
namespace fl {

class XML
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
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
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual int GetKind() const;                          // slot 26 (0xd0)
    bool Matches(const Multiname& prop_name) const;
};

class XMLElement;
}
}

class Value
{
public:
    unsigned long Flags;
    void* Bonus;
    ASStringNode* pStringNode;       // 0x20 in Multiname
};

class Multiname
{
public:
    int Kind;                         // 0x00
    char pad04[4];
    void* Obj;                        // 0x08
    Value Name;                       // 0x10
};

namespace Instances {
namespace fl {

class XMLElement : public XML
{
public:
    bool FindChild(const Multiname& prop_name, unsigned __int64& i) const;

    char pad08[0x88 - 8];
    XML** ChildrenData;               // 0x88
    unsigned __int64 ChildrenSize;    // 0x90
};

// src: PC_PDB_2019 0x142186c20
bool XMLElement::FindChild(const Multiname& prop_name, unsigned __int64& i) const
{
    if ((prop_name.Name.Flags & 0x1f) == 10)
    {
        ASString name(prop_name.Name.pStringNode);
        unsigned __int64 size = ChildrenSize;
        for (i = 0; i < size; ++i)
        {
            XML* child = ChildrenData[i];
            if (child->GetKind() == 1 && child->Matches(prop_name))
                return true;
        }
    }
    return false;
}

}
}
}
}
}
}   // namespace f4m_142186c20

// @f4 0x142186d80
// Scaleform::GFx::AS3::Instances::fl::XMLElement::FindDynamicSlot   as3_obj_xml.cpp:2053
namespace f4m_142186d90 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class XMLElement;
}
} // namespace Instances

class Object {
public:
  virtual ~Object();
  char gcHeader[0x18];
  unsigned RefCount;
};
extern void AS3_RefCountBaseGC_ReleaseInternal(Object *);
class Value {
public:
  unsigned Flags;
  void *pWeakProxy;
  void *payload[2];
  Value() : Flags(0), pWeakProxy(0) {}
  explicit Value(Object *);
};
extern void AS3_Value_ctor(Value *, Object *);
inline Value::Value(Object *object) { AS3_Value_ctor(this, object); }
class PropRef {
  size_t taggedSlot;
  size_t index;
  Value receiver;

public:
  PropRef() : taggedSlot(0), index(0) {}
  PropRef(Object *owner, Object *slot)
      : taggedSlot(reinterpret_cast<size_t>(slot) | 2), receiver(owner) {}
};
class Multiname {
public:
  unsigned Kind;
  char namespaceState[12];
  Value Name;
  bool IsAttr() const { return static_cast<unsigned char>(Kind >> 3) & 1; }
};

namespace Instances {
namespace fl {
class XML : public Object {
public:
  bool Matches(const Multiname &) const;
};
class XMLElement : public XML {
public:
  class CallBack {
  public:
    virtual ~CallBack() {}
    virtual bool Call(size_t index) = 0;
    XMLElement *element;
    XML *first;
    void release() {
      XML *object = first;
      if (object && !(reinterpret_cast<size_t>(object) & 1) &&
          (object->RefCount & 0x3fffff)) {
        --object->RefCount;
        AS3_RefCountBaseGC_ReleaseInternal(object);
      }
    }
  };
  char xmlState[0x70 - sizeof(XML)];
  struct AttributePtr {
    XML *pObject;
    XML *operator->() const { return pObject; }
  };
  AttributePtr *attributes;
  size_t attributeCount;

  unsigned long ForEachChild(const Multiname &, CallBack &);
  unsigned long ForEachAttr(const Multiname &name, CallBack &cb) {
    unsigned long count = 0;
    if ((name.Name.Flags & 31) == 10) {
      size_t limit = attributeCount;
      for (size_t i = 0; i < limit; ++i) {
        if (attributes[i]->Matches(name)) {
          ++count;
          if (!cb.Call(i))
            break;
        }
      }
    }
    return count;
  }

protected:
  virtual PropRef FindDynamicSlot(const Multiname &);
};
class AttrGetFirst : public XMLElement::CallBack {
public:
  explicit AttrGetFirst(XMLElement *owner) {
    element = owner;
    first = 0;
  }
  virtual ~AttrGetFirst() { release(); }
  virtual bool Call(size_t);
};
class ChildGetFirst : public XMLElement::CallBack {
public:
  explicit ChildGetFirst(XMLElement *owner) {
    element = owner;
    first = 0;
  }
  virtual ~ChildGetFirst() { release(); }
  virtual bool Call(size_t);
};
// src: community symbol map 0x142186d90
PropRef XMLElement::FindDynamicSlot(const Multiname &name) {
  if (name.IsAttr()) {
    AttrGetFirst attr(this);
    if (ForEachAttr(name, attr))
      return PropRef(this, attr.first);
    return PropRef();
  }
  ChildGetFirst child(this);
  if (ForEachChild(name, child))
    return PropRef(this, child.first);
  return PropRef();
}
} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142186d90

// @f4 0x142187430
// Scaleform::GFx::AS3::Instances::fl::XMLElement::ForEachChild   as3_obj_xml.cpp:2204
namespace f4m_142187440 {
namespace Scaleform {
struct ArrayDefaultPolicy;
template <class T, int Stat, class Policy> class ArrayLH {
public:
  T *Data;
  size_t Size;
  size_t GetSize() const { return Size; }
  const T &operator[](size_t i) const { return Data[i]; }
};
namespace GFx {
class ASStringNode {
  void *links[3];

public:
  unsigned RefCount, HashFlags, Size;
  void ReleaseNode();
};
class ASString {
public:
  ASStringNode *pNode;
  ASString(const ASString &other) : pNode(other.pNode) { ++pNode->RefCount; }
  ~ASString() {
    if (!--pNode->RefCount)
      pNode->ReleaseNode();
  }
};
namespace AS3 {
namespace Instances {
namespace fl {
class Namespace {
  char objectState[40];

public:
  __int64 TypeAndFlags;
  int GetKind() const {
    return int(static_cast<__int64>(static_cast<unsigned __int64>(TypeAndFlags)
                                    << 60) >>
               60);
  }
  void *prefix;
  ASString URI;
  bool operator==(const Namespace &other) const {
    return URI.pNode == other.URI.pNode &&
           (TypeAndFlags & 15) == (other.TypeAndFlags & 15);
  }
};
} // namespace fl
} // namespace Instances
using Instances::fl::Namespace;
template <class T> class SPtr {
  T *pObject;

public:
  T *GetPtr() const { return pObject; }
  operator T *() const { return pObject; }
  T &operator*() const { return *pObject; }
};
class NamespaceSet {
public:
  char objectState[40];
  ArrayLH<SPtr<Namespace>, 2, ArrayDefaultPolicy> Namespaces;
  const ArrayLH<SPtr<Namespace>, 2, ArrayDefaultPolicy> &GetNamespaces() const {
    return Namespaces;
  }
};
struct VM {
  char core[424];
  Namespace *PublicNamespace;
  char traits[208];
  Namespace *DefaultXMLNamespace;
};
struct Traits {
  char core[128];
  VM *pVM;
};
class Multiname {
public:
  unsigned Kind;
  NamespaceSet *Ns;
  unsigned Flags;
  void *proxy;
  ASString Name;
  bool IsAttr() const { return (Kind >> 3) & 1; }
  bool IsQName() const {
    switch (Kind & 3) {
    case 0:
    case 1:
      return true;
    default:
      return false;
    }
  }
  NamespaceSet &GetNamespaceSet() const { return *Ns; }
  bool IsAnyType() const;
  bool ContainsNamespace(const Namespace &) const;
};
extern Namespace *AS3_Multiname_GetNamespace(const Multiname *);
namespace Instances {
namespace fl {
struct XML;
struct XMLOps {
  void *inherited[30];
  const ASString &(*GetName)(const XML *);
  Namespace &(*GetNamespace)(const XML *);
};
struct XML {
  const XMLOps *dispatch;
  char state[32];
  Traits *pTraits;
  __forceinline bool Matches(const Multiname &prop_name) const {
    bool found = false;
    if ((prop_name.Flags & 31) == 10) {
      ASString name(prop_name.Name);
      if (dispatch->GetName(this).pNode == name.pNode ||
          prop_name.IsAnyType()) {
        if (prop_name.IsQName()) {
          if (!prop_name.Ns)
            found = true;
          else {
            Namespace *ns = AS3_Multiname_GetNamespace(&prop_name);
            VM *vm = pTraits->pVM;

            const ASString *uri;
            if (vm->DefaultXMLNamespace)
              uri = &vm->DefaultXMLNamespace->URI;
            else
              uri = &vm->PublicNamespace->URI;
            if (ns->GetKind() == 0 &&
                (prop_name.IsAttr() || ns->URI.pNode->Size))
              uri = &ns->URI;
            if (uri->pNode == dispatch->GetNamespace(this).URI.pNode)
              found = true;
          }
        } else if (prop_name.IsAnyType())
          found = true;
        else {
          VM *vm = pTraits->pVM;
          Namespace &ns = dispatch->GetNamespace(this);
          Namespace *def = !prop_name.IsAttr() && vm->DefaultXMLNamespace
                               ? vm->DefaultXMLNamespace
                               : vm->PublicNamespace;
          if (prop_name.ContainsNamespace(*vm->PublicNamespace)) {
            const ArrayLH<SPtr<Namespace>, 2, ArrayDefaultPolicy> &namespaces =
                prop_name.GetNamespaceSet().GetNamespaces();
            for (size_t j = 0, n = namespaces.GetSize(); j < n; ++j) {
              Namespace *entry = (namespaces[j]).GetPtr();
              if (entry->GetKind() == 0) {
                if (entry->URI.pNode->Size == 0) {
                  if (def->URI.pNode == ns.URI.pNode) {
                    found = true;
                    break;
                  }
                } else if (entry->URI.pNode == ns.URI.pNode) {
                  found = true;
                  break;
                }
              }
            }
          } else if (*def == ns)
            found = true;
        }
      }
    }
    return found;
  }
};
class XMLElement : public XML {
  char elementState[88];
  XML **Children;
  size_t Size;

public:
  class CallBack {
  public:
    virtual ~CallBack();
    virtual bool Process(size_t i) = 0;
  };
  unsigned long ForEachChild(const Multiname &, CallBack &);
};
// src: PC_PDB_2019 0x142187440
unsigned long XMLElement::ForEachChild(const Multiname &prop_name,
                                       CallBack &cb) {
  unsigned long count = 0;
  size_t size = Size;
  for (size_t i = 0; i < size; ++i) {
    XML *child = Children[i];
    if (child->Matches(prop_name)) {
      ++count;
      if (!cb.Process(i))
        break;
    }
  }
  return count;
}
} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142187440

// @f4 0x142187df0
// Scaleform::GFx::AS3::Instances::fl::XMLAttr::ForEachChild_GC   as3_obj_xml.cpp:2948
namespace f4m_142187e00 {
namespace Scaleform {
namespace GFx {

class ASStringNode;

class ASString
{
public:
    ASStringNode* pNode;
};

namespace AS3 {

template <int N> class RefCountBaseGC {};
template <int N> class RefCountCollector {};

typedef void (*ForEachChildOp)(RefCountCollector<328>*, const RefCountBaseGC<328>**);

class Value
{
public:
    Value(const ASString& str) throw();

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    void* value;
    void* pad18;

    void AS3_Value_ReleaseInternal() throw();      // Release
    bool IsWeakRef() const throw() { return (Flags >> 9) & 1; }

    ~Value() throw()
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal();
        }
    }

private:
    void ReleaseWeakRef() throw();
};

void ForEachChild_GC_Internal(RefCountCollector<328>* prcc, const Value& v, ForEachChildOp op);

class Object
{
public:
    virtual void ForEachChild_GC(RefCountCollector<328>* prcc, ForEachChildOp op) const;
    char pad08[0x40 - 8];
};

namespace Instances {
namespace fl {

class XML : public Object
{
public:
    ASString Text;      // 0x40
    XML* Parent;        // 0x48
};

class XMLAttr : public XML
{
public:
    virtual void ForEachChild_GC(RefCountCollector<328>* prcc, ForEachChildOp op) const;

    void* Ns;           // 0x50
    ASString Data;      // 0x58
};

// src: PC_PDB_2019 0x142187e00
void XMLAttr::ForEachChild_GC(RefCountCollector<328>* prcc, ForEachChildOp op) const
{
    XML::ForEachChild_GC(prcc, op);
    if (Parent)
        op(prcc, (const RefCountBaseGC<328>**)&Parent);
    if (Ns)
        op(prcc, (const RefCountBaseGC<328>**)&Ns);
    Value v(Data);
    if ((int)(v.Flags & 0x1f) > 10 && !v.IsWeakRef())
        ForEachChild_GC_Internal(prcc, v, op);
}

}
}
}
}
}
}   // namespace f4m_142187e00

// @f4 0x14218bf80
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP,74,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Class>,Scaleform::GFx::ASString const &>::Func   as3_marshalling.h:2636
namespace f4m_14218bf90 {
struct ASStringNode_14218bf90;
extern void GFx_ASStringNode_ReleaseNode(ASStringNode_14218bf90* node);
struct CheckResult_14218bf90 { bool result; };
struct Value_14218bf90;
struct ASString_14218bf90;
extern CheckResult_14218bf90* AS3_Value_Convert2String(const Value_14218bf90* val, CheckResult_14218bf90* cr, ASString_14218bf90& out);
extern void AS3_UnboxArgV1_dtor_2(void* unbox);

struct ASStringManager_14218bf90;
struct ASStringNode_14218bf90 {
    uint64_t unk00;
    ASStringManager_14218bf90* pManager;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManager_14218bf90 {
    uint8_t unk00[0x40];
    ASStringNode_14218bf90 emptyNode;
    uint8_t unk60[0x08];
    ASStringNode_14218bf90 nullNode;
};

struct ASString_14218bf90 {
    ASStringNode_14218bf90* pNode;

    __forceinline ASString_14218bf90(ASStringNode_14218bf90* n) : pNode(n) {
        if (++pNode->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(pNode);
        }
    }
    __forceinline ASString_14218bf90(const ASString_14218bf90& o) : pNode(o.pNode) {
        ++pNode->refCount;
    }
    __forceinline ~ASString_14218bf90() {
        ASStringNode_14218bf90* n = pNode;
        if (--n->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(n);
        }
    }
    __forceinline void SetNull() {
        ASStringNode_14218bf90* nn = &pNode->pManager->nullNode;
        ++nn->refCount;
        ASStringNode_14218bf90* old = pNode;
        if (--old->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(old);
        }
        pNode = nn;
    }
};

struct RefObj_14218bf90 {
    uint8_t unk00[0x20];
    uint32_t refCount;
};

struct SPtr_14218bf90 {
    RefObj_14218bf90* pObject;

    __forceinline SPtr_14218bf90(RefObj_14218bf90* p = 0) : pObject(p) {
        if (pObject) {
            ++pObject->refCount;
            pObject->refCount &= 0x8FBFFFFFu;
        }
    }
    __forceinline SPtr_14218bf90(const SPtr_14218bf90& o) : pObject(o.pObject) {
        if (pObject) {
            ++pObject->refCount;
            pObject->refCount &= 0x8FBFFFFFu;
        }
    }
    __forceinline ~SPtr_14218bf90() {
        if (pObject && !(((uintptr_t)pObject) & 1u)) {
            RefObj_14218bf90* p = pObject;
            uint32_t rc = p->refCount;
            if (rc & 0x3FFFFFu) {
                p->refCount = rc - 1;
                
            }
        }
    }
};

struct VU_14218bf90 {
    union {
        bool vbool;
        int32_t vint;
        uint32_t vuint;
        double vnumber;
        struct {
            void* p1;
            void* p2;
        } vptr;
    };
    
};

struct Value_14218bf90 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_14218bf90 value;

};

struct StringMgrHolder_14218bf90 {
    uint8_t unk00[0x208];
    ASStringManager_14218bf90* stringMgr;
};
struct VM_14218bf90 {
    uint8_t unk00[0x10];
    struct StringMgrHolder_14218bf90* strHolder;
    uint8_t unk18[0x90];
    bool handleException;
};

struct BaseA_14218bf90 { uint64_t a; };
struct BaseB_14218bf90 { uint64_t b; };
struct Target_14218bf90 : BaseA_14218bf90, BaseB_14218bf90 {};

typedef void (Target_14218bf90::*MethodPtr_14218bf90)(SPtr_14218bf90&, const ASString_14218bf90&);
extern MethodPtr_14218bf90 AS3_ThunkFunc1_Method_30;

struct UnboxBase_14218bf90 {
    VM_14218bf90* vm;
    Value_14218bf90* result;
    void* r;

    __forceinline UnboxBase_14218bf90(VM_14218bf90& v, Value_14218bf90& res)
        : vm(&v), result(&res), r(0) {}
};
struct UnboxArgV1_14218bf90 : UnboxBase_14218bf90 {
    ASStringNode_14218bf90* a1Node;

    __forceinline UnboxArgV1_14218bf90(VM_14218bf90& v, Value_14218bf90& res, uint32_t argc, const Value_14218bf90* argv, const ASString_14218bf90& d1)
        : UnboxBase_14218bf90(v, res), a1Node(d1.pNode) {
        ++a1Node->refCount;
        if (argc > 0) {
            uint32_t kind = argv[0].flags & 0x1Fu;
            if ((((kind - 0xCu) <= 3u) || kind == 0xAu) && argv[0].value.vptr.p1 == 0) {
                ASStringNode_14218bf90* nn = &a1Node->pManager->nullNode;
                ++nn->refCount;
                ASStringNode_14218bf90* old = a1Node;
                if (--old->refCount == 0) {
                    GFx_ASStringNode_ReleaseNode(old);
                }
                a1Node = nn;
            } else {
                CheckResult_14218bf90 cr;
                AS3_Value_Convert2String(&argv[0], &cr, *(ASString_14218bf90*)&a1Node);
            }
        }
    }
    __forceinline ~UnboxArgV1_14218bf90() {
        AS3_UnboxArgV1_dtor_2(this);
    }
};

struct ThunkInfo_14218bf90 {};

struct ThunkFunc1_14218bf90 {
    static void Func(const ThunkInfo_14218bf90& ti, VM_14218bf90& vm, const Value_14218bf90& _this, Value_14218bf90& result, uint32_t argc, const Value_14218bf90* argv);
};

// src: PC_PDB_2019 0x14218bf90
void ThunkFunc1_14218bf90::Func(const ThunkInfo_14218bf90& ti, VM_14218bf90& vm, const Value_14218bf90& _this, Value_14218bf90& result, uint32_t argc, const Value_14218bf90* argv) {
    Target_14218bf90* obj = (Target_14218bf90*)_this.value.vptr.p1;
    ASString_14218bf90 def1(&vm.strHolder->stringMgr->emptyNode);
    UnboxArgV1_14218bf90 args(vm, result, argc, argv, def1);
    if (!vm.handleException) {
        (obj->*AS3_ThunkFunc1_Method_30)(*(SPtr_14218bf90*)&args.r, *(const ASString_14218bf90*)&args.a1Node);
    }
}
}   // namespace f4m_14218bf90

// @f4 0x142192100
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::GetClassTraits   as3_obj_global.cpp:520
namespace f4m_142192110 {
// src: PC_PDB_2019 0x142192110 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (BernsteinHashFunction)
    class String
    {
    public:
        static unsigned __int64 BernsteinHashFunction(const void* data, unsigned __int64 size, unsigned __int64 seed = 5381);
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (Construct)
    template <class T>
    struct ConstructorMov
    {
        static void Construct(void* place, const T& source) { ::new (place) T(source); }
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorLH : public ConstructorMov<T>
    {
    };

    template <class T, int Id>
    struct AllocatorGH
    {
    };

    // src: PDB 1.10.155 (members, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* heapAddr, unsigned __int64 newSize);

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, PushBack)
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, value);
        }
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayData<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (member, constructor, GetPtr)
    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}

        T* GetPtr() const { return pV; }

    private:
        T* pV;
    };

    // src: PDB 1.10.155 (members, NodeHashF, NodeAltHashF, CalcHash, operator==)
    template <class Key, class Item, class Hashing>
    struct HashNode
    {
        struct NodeHashF
        {
        };

        struct NodeAltHashF
        {
            template <class Arg>
            unsigned __int64 operator()(const Arg& data) const { return CalcHash(data); }
        };

        template <class Arg>
        static unsigned __int64 CalcHash(const Arg& data) { return Hashing()(data); }

        template <class Arg>
        bool operator==(const Arg& other) const { return First == other; }

        Key First;
        Item Second;
    };

    // src: PDB 1.10.155 (members, IsEmpty, GetCachedHash)
    template <class Node, class Hashing>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        Node Value;
    };

    // src: PDB 1.10.155 (member, TableType, GetAlt, E, findIndexAlt, findIndexCore)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        template <class Arg>
        const T* GetAlt(const Arg& key) const
        {
            const __int64 index = findIndexAlt(key);
            if (index >= 0)
            {
                return &E(index).Value;
            }
            return 0;
        }

        TableType* pTable;

    private:
        // the entries follow the table's header
        const EntryType& E(unsigned __int64 index) const { return reinterpret_cast<const EntryType*>(pTable + 1)[index]; }

        template <class Arg>
        __int64 findIndexAlt(const Arg& key) const
        {
            if (pTable == 0)
            {
                return -1;
            }
            const unsigned __int64 hashValue = AltHasher()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        template <class Arg>
        __int64 findIndexCore(const Arg& key, unsigned __int64 hashValue) const
        {
            unsigned __int64 index = hashValue;
            const EntryType* entry = &E(index);

            // an empty slot, or one taken by another chain, means the key is not there
            if (entry->IsEmpty() || entry->GetCachedHash(pTable->SizeMask) != index)
            {
                return -1;
            }

            for (;;)
            {
                if (entry->GetCachedHash(pTable->SizeMask) == hashValue && entry->Value == key)
                {
                    return index;
                }

                index = entry->NextInChain;
                if (index == (unsigned __int64)-1)
                {
                    break;
                }

                entry = &E(index);
            }
            return -1;
        }
    };

    // src: PDB 1.10.155 (base)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSet : public HashSetBase<T, Hasher, AltHasher, Allocation, EntryType>
    {
    };

    // src: PDB 1.10.155 (member, Get)
    template <class Key, class Item, class Hashing, class Allocation, class Node, class EntryType, class SetType>
    class Hash
    {
    public:
        bool Get(const Key& key, Item* out) const
        {
            const Node* found = mHash.GetAlt(key);
            if (found)
            {
                if (out)
                {
                    *out = found->Second;
                }
                return true;
            }
            return false;
        }

        SetType mHash;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members)
        struct ASStringNode
        {
            const char* pData;
            uint8_t unknown008[0x10];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, ToCStr, operator==)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            const char* ToCStr() const { return pNode->pData; }
            bool operator==(const char* str) const { return strcmp(ToCStr(), str) == 0; }
        };

        // src: PDB 1.10.155 (base)
        class ASString : public ASConstString
        {
        };

        namespace AS3
        {
            namespace Abc
            {
                // src: PDB 1.10.155 (enum values)
                enum NamespaceKind
                {
                    NS_Undefined = -1,
                    NS_Public = 0
                };
            }

            class VM;

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, AddRef, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                void AddRef() const { RefCount = (RefCount + 1) & 0x8fbfffff; }
                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, constructors, destructor, operator*, Release)
            template <class T>
            class SPtr
            {
            public:
                SPtr(Pickable<T> v) : pObject(v.GetPtr()) {}
                SPtr(const SPtr& other) : pObject(other.pObject)
                {
                    if (pObject)
                    {
                        pObject->AddRef();
                    }
                }
                ~SPtr() { Release(); }

                T& operator*() const { return *pObject; }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                T* pObject;
            };

            // src: PDB 1.10.155 (base, members, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (base)
                class Traits : public AS3::Traits
                {
                };
            }

            // src: PDB 1.10.155 (members, GetPkgName)
            struct TypeInfo
            {
                const char* GetPkgName() const { return PkgName; }

                uint8_t unknown000[0x18];
                const char* PkgName;
            };

            // src: PDB 1.10.155 (members, GetPkgName)
            struct ClassInfo
            {
                const char* GetPkgName() const { return Type->GetPkgName(); }

                const TypeInfo* Type;
                Pickable<ClassTraits::Traits> (*Factory)(VM& vm);
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };

                    // src: PDB 1.10.155 (base, members, GetKind, GetUri)
                    class Namespace : public GASRefCountBase
                    {
                    public:
                        Abc::NamespaceKind GetKind() const { return static_cast<Abc::NamespaceKind>(Kind); }
                        const ASString& GetUri() const { return Uri; }

                        __int64 Kind : 4;
                        unsigned __int64 IsInterface : 1;
                        VM& VMRef;
                        ASString Uri;
                    };

                    // src: PDB 1.10.155 (member, constructor, operator==)
                    struct ConstStringKey
                    {
                        ConstStringKey(const char* pc) : pChar(pc) {}
                        bool operator==(const ConstStringKey& other) const { return strcmp(pChar, other.pChar) == 0; }

                        const char* pChar;
                    };

                    // src: PDB 1.10.155 (operator())
                    class ConstStringHashFn
                    {
                    public:
                        unsigned __int64 operator()(const ConstStringKey& data) const
                        {
                            return String::BernsteinHashFunction(data.pChar, strlen(data.pChar));
                        }
                    };

                    // src: PDB 1.10.155 (base and its template arguments)
                    template <class Item>
                    class ConstStringHash
                        : public Hash<ConstStringKey, Item, ConstStringHashFn, AllocatorGH<ConstStringKey, 328>,
                                      HashNode<ConstStringKey, Item, ConstStringHashFn>,
                                      HashsetCachedNodeEntry<HashNode<ConstStringKey, Item, ConstStringHashFn>,
                                                             typename HashNode<ConstStringKey, Item, ConstStringHashFn>::NodeHashF>,
                                      HashSet<HashNode<ConstStringKey, Item, ConstStringHashFn>,
                                              typename HashNode<ConstStringKey, Item, ConstStringHashFn>::NodeHashF,
                                              typename HashNode<ConstStringKey, Item, ConstStringHashFn>::NodeAltHashF,
                                              AllocatorGH<ConstStringKey, 328>,
                                              HashsetCachedNodeEntry<HashNode<ConstStringKey, Item, ConstStringHashFn>,
                                                                     typename HashNode<ConstStringKey, Item, ConstStringHashFn>::NodeHashF> > >
                    {
                    };

                    class GlobalObject : public fl::Object
                    {
                    public:
                        uint8_t unknown030[0x10];
                    };

                    // src: PDB 1.10.155 (base, members, GetClassTraits)
                    class GlobalObjectCPP : public GlobalObject
                    {
                    public:
                        ClassTraits::Traits* GetClassTraits(const ASString& name, const Namespace& ns);

                        ConstStringHash<const ClassInfo*> CIRegistrationHash;
                        uint8_t unknown048[0x80];
                        ArrayLH<SPtr<ClassTraits::Traits>, 2, ArrayDefaultPolicy> CTraits;
                    };

                    ClassTraits::Traits* GlobalObjectCPP::GetClassTraits(const ASString& name, const Namespace& ns)
                    {
                        // only public names are registered
                        if (ns.GetKind() != Abc::NS_Public)
                        {
                            return 0;
                        }

                        const ClassInfo* info = 0;
                        if (!CIRegistrationHash.Get(name.ToCStr(), &info) || !info || !(ns.GetUri() == info->GetPkgName()))
                        {
                            // not registered, or registered under another package
                            return 0;
                        }

                        // make the class traits and keep a reference to them here
                        Pickable<ClassTraits::Traits> made = (*info->Factory)(GetVM());
                        CTraits.PushBack(made);
                        return made.GetPtr();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142192110

// @f4 0x142194840
// Scaleform::GFx::AS3::Instances::fl::XMLElement::HasOwnProperty   as3_obj_xml.cpp:1706
namespace f4m_142194850 {
// src: PC_PDB_2019 0x142194850 (Scaleform/GFx/AS3/Obj/AS3_Obj_All.cpp)
// XMLElement::HasOwnProperty: true when a child (or, for an attribute name, an attribute) matches the public name p.

extern const void* const DAT_142ec27e8[];   // vtable of the HasOwnProperty match counter (no symbol)

namespace Scaleform
{
    typedef size_t UPInt;
    typedef unsigned long UInt32;

    // src: Scaleform SDK (ArrayLH<T>: data, size, policy)
    template <class T>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Size; }
        const T& operator[](UPInt i) const { return Data[i]; }

        T* Data;        // 00
        UPInt Size;     // 08
        UPInt Policy;   // 10
    };

namespace GFx
{
    // src: Scaleform SDK (ASStringNode)
    class ASStringNode
    {
    public:
        const char* pData;          // 00
        void* pManager;             // 08
        ASStringNode* pNextAlloc;   // 10
        UInt32 RefCount;            // 18
        UInt32 HashFlags;           // 1c
        UInt32 Size;                // 20
    };

    // src: Scaleform SDK (ASString)
    class ASString
    {
    public:
        bool IsEmpty() const { return pNode->Size == 0; }

        ASStringNode* pNode;   // 00
    };

namespace AS3
{
    // src: Scaleform SDK (RefCountBaseGC<Stat>)
    template <int Stat>
    class RefCountBaseGC
    {
    public:
        virtual ~RefCountBaseGC();

        void Release()
        {
            if ((RefCount & 0x3FFFFF) == 0)
                return;
            --RefCount;
            ReleaseInternal();
        }

    private:
        void ReleaseInternal() const;

    public:
        UPInt pRCC;                 // 08
        RefCountBaseGC* pNext;      // 10
        RefCountBaseGC* pPrev;      // 18
        UInt32 RefCount;            // 20
    };

    // src: Scaleform SDK (AS3::SPtr<T>: low bit set = not owned)
    template <class T>
    class SPtr
    {
    public:
        ~SPtr()
        {
            if (pObject && ((UPInt)pObject & 1) == 0)
                pObject->Release();
        }

        T& operator*() const { return *pObject; }
        T* operator->() const { return pObject; }

        T* pObject;   // 00
    };

    // src: Scaleform SDK (AS3::Value: kind in the low 5 bits of the flags, weak-reference flag in bit 9)
    class Value
    {
    public:
        enum KindType { kString = 10 };

        Value(const ASString& v);
        ~Value()
        {
            if ((int)Kind > 9)
            {
                if (IsWeakRef())
                    ReleaseWeakRef();
                else
                    AS3_Value_ReleaseInternal();
            }
        }

        KindType GetKind() const { return (KindType)Kind; }
        bool IsString() const { return GetKind() == kString; }
        bool IsWeakRef() const { return WeakRef != 0; }

    private:
        void ReleaseWeakRef();
        void AS3_Value_ReleaseInternal();   // ReleaseInternal

        union
        {
            UInt32 Flags;   // 00
            struct
            {
                UInt32 Kind : 5;
                UInt32 Reserved : 4;
                UInt32 WeakRef : 1;
            };
        };

    public:
        void* pWeakProxy;   // 08
        void* pValue;       // 10
        void* pValue2;      // 18
    };

namespace Instances
{
namespace fl
{
    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl::Namespace)
    class Namespace : public RefCountBaseGC<328>
    {
    };
}
}

    // src: Scaleform SDK (AS3::Multiname: kind flags, namespace, name)
    class Multiname
    {
    public:
        enum { MN_Attr = 8 };

        Multiname(Instances::fl::Namespace& ns, const Value& name);

        bool IsAttr() const { return (Kind & MN_Attr) != 0; }
        const Value& GetName() const { return Name; }

        UInt32 Kind;                          // 00
        SPtr<Instances::fl::Namespace> Obj;   // 08
        Value Name;                           // 10
    };

    // src: Scaleform SDK (AS3::VM, reduced)
    class VM
    {
    public:
        // PublicNamespace at 0x1a8
        Instances::fl::Namespace& GetPublicNamespace() const
        {
            return **(Instances::fl::Namespace* const*)((const char*)this + 0x1A8);
        }
    };

    // src: Scaleform SDK (AS3::Traits, reduced)
    class Traits
    {
    public:
        // pVM at 0x80
        VM& GetVM() const { return **(VM* const*)((const char*)this + 0x80); }
    };

    // src: Scaleform SDK (AS3::Object)
    class Object : public RefCountBaseGC<328>
    {
    public:
        VM& GetVM() const { return pTraits->GetVM(); }

        Traits* pTraits;    // 28
        void* pDynAttrs;    // 30
    };

namespace Instances
{
namespace fl
{
    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl::XML)
    class XML : public Object
    {
    public:
        bool Matches(const Multiname& prop_name) const;

        XML* Parent;                 // 38
        void* pText;                 // 40
        ASString Name;               // 48
    };

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl::XMLAttr)
    class XMLAttr : public XML
    {
    };

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl::XMLElement)
    class XMLElement : public XML
    {
    public:
        // src: Scaleform SDK (XMLElement::CallBack: called with the index of each match; false stops)
        class __declspec(novtable) CallBack
        {
        public:
            virtual ~CallBack() {}
            virtual bool Call(UPInt ind) = 0;
        };

        virtual bool HasOwnProperty(const ASString& p);

        UInt32 ForEachChild(const Multiname& prop_name, CallBack& cb);

        // src: Scaleform SDK (XMLElement::ForEachAttr: calls cb for each attribute matching the name)
        UInt32 ForEachAttr(const Multiname& prop_name, CallBack& cb)
        {
            UInt32 count = 0;
            if (prop_name.GetName().IsString())
            {
                const UPInt size = Attrs.GetSize();
                for (UPInt i = 0; i < size; ++i)
                {
                    if (Attrs[i]->Matches(prop_name))
                    {
                        ++count;
                        if (!cb.Call(i))
                            break;
                    }
                }
            }
            return count;
        }

        SPtr<Namespace> Ns;                       // 50
        ArrayLH<SPtr<Namespace> > Namespaces;     // 58
        ArrayLH<SPtr<XMLAttr> > Attrs;            // 70
        ArrayLH<SPtr<XML> > Children;             // 88
    };

    // src: Scaleform SDK (the HasOwnProperty match counter; its vtable is DAT_142ec27e8)
    class __declspec(novtable) HasOwnPropertyCallBack : public XMLElement::CallBack
    {
    public:
        HasOwnPropertyCallBack(XMLElement& e) : Elem(e)
        {
            *reinterpret_cast<const void* const**>(this) = DAT_142ec27e8;
        }

        virtual bool Call(UPInt ind);

        XMLElement& Elem;   // 08
    };

    // src: PC_PDB_2019 0x142194850
    bool XMLElement::HasOwnProperty(const ASString& p)
    {
        if (p.IsEmpty())
            return false;

        HasOwnPropertyCallBack cb(*this);
        Multiname prop_name(GetVM().GetPublicNamespace(), p);
        if (prop_name.IsAttr())
            return ForEachAttr(prop_name, cb) != 0;
        return ForEachChild(prop_name, cb) != 0;
    }
}
}
}
}
}
}   // namespace f4m_142194850

// @f4 0x142194dc0
// Scaleform::GFx::AS3::Classes::fl::Array::InitPrototype   as3_obj_array.cpp:2137
namespace f4m_142194dd0 {
namespace Scaleform {
class MemoryHeap {
public:
    struct Methods {
        void (*heapOperations[10])();
        void* (*Alloc)(MemoryHeap*, size_t, const void*);
    } *methods;
};
namespace GFx {
struct ASStringNode {
    const char* pData;
    void* pManager;
    ASStringNode* pNext;
    unsigned RefCount;
    void ReleaseNode();
};
class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char*, size_t, unsigned long);
};
class ASString {
    ASStringNode* pNode;
public:
    explicit ASString(ASStringNode* node) : pNode(node) { ++node->RefCount; }
    ~ASString() {
        ASStringNode* node = pNode;
        if (!--node->RefCount)
            node->ReleaseNode();
    }
};
namespace AS3 {
class Class;
class Value;
class Object;
struct SlotInfo { enum Attribute { DontEnum = 2 }; };
class StringManager {
public:
    ASStringNode* Builtins[65];
    ASStringManager* pStringManager;
};
namespace ClassTraits { class Function; }
template<class T> class SPtr {
    T* pObject;
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
};
class VM {
public:
    char initialization[16];
    StringManager& StringManagerRef;
    char executionState[24];
    MemoryHeap* MHeap;
    char stackAndTraits[432];
    SPtr<ClassTraits::Function> TraitsFunction;
};
class Traits {
public:
    char slotsAndFlags[128];
    VM* pVM;
    char constructorAndScope[64];
};
namespace InstanceTraits { class Traits : public AS3::Traits {}; }
namespace ClassTraits {
class Function : public AS3::Traits {
public:
    SPtr<InstanceTraits::Traits> ITraits;
    InstanceTraits::Traits* ThunkTraits;
    InstanceTraits::Traits* ThunkFunctionTraits;
};
}
// The instance traits supply the implicit object for GetConstructor.
extern const Class& AS3_Traits_GetConstructor(const Traits*);
class Object {
public:
    virtual ~Object();
    char gcState[32];
    Traits* pTraits;
    void* DynAttrs;
    void* pUserDataHolder;
    void AddDynamicSlotValuePair(const ASString&, const Value&, SlotInfo::Attribute);
};
class Class : public Object {
public:
    struct PrototypeMethods {
        void (*objectOperations[23])();
        void (*InitPrototype)(const Class*, Object&);
    };
    // The parent dispatches InitPrototype through slot 23.
    void InitParentPrototype(Object& obj) const {
        const PrototypeMethods* table = *reinterpret_cast<const PrototypeMethods* const*>(this);
        table->InitPrototype(this, obj);
    }
    Class* ParentClass;
    Object* pPrototype;
    void InitPrototypeFromVTableCheckType(Object&) const;
protected:
    void AddConstructor(Object&) const;
};

struct ThunkInfo {
    void (*Method)();
    const void* ArgType;
    const char* Name;
    const char* NamespaceName;
    size_t callFlags;
    const void* DefArgValue;
};
extern const ThunkInfo fl_Array_ti[];

namespace Instances {
class FunctionBase {
public:
    virtual void Execute(const Value&, unsigned, const Value*, bool);
    char instanceState[56];
    Object* Prototype;
protected:
    FunctionBase(InstanceTraits::Traits&);
};
class ThunkFunction : public FunctionBase {
    const ThunkInfo& Thunk;
protected:
    ThunkFunction(InstanceTraits::Traits& traits, const ThunkInfo& thunk)
        : FunctionBase(traits), Thunk(thunk) {}
};
class CheckTypeTF : public ThunkFunction {
    const Class& DataTypeClass;
public:
    virtual void Execute(const Value&, unsigned, const Value*, bool);
    CheckTypeTF(InstanceTraits::Traits& traits, const ThunkInfo& thunk, const Class& type)
        : ThunkFunction(traits, thunk), DataTypeClass(type) {}
};
}

template<class T> class Pickable {
    T* pV;
public:
    Pickable(T* object) : pV(object) {}
    T* GetPtr() const { return pV; }
};

namespace Classes {
class Function : public Class {
public:
    Pickable<Instances::CheckTypeTF> MakeCheckTypeInstance(const Class& type, const ThunkInfo& info) const {
        const ClassTraits::Function* traits = static_cast<const ClassTraits::Function*>(pTraits);
        InstanceTraits::Traits* thunkTraits = traits->ThunkFunctionTraits;
        MemoryHeap* heap = traits->pVM->MHeap;
        void* storage = heap->methods->Alloc(heap, sizeof(Instances::CheckTypeTF), 0);
        return storage ? new (storage) Instances::CheckTypeTF(*thunkTraits, info, type) : 0;
    }
};
}
class Value {
    unsigned long Flags;
    void* Bonus;
    union VU {
        double VNumber;
        struct { Instances::CheckTypeTF* VObj; void* secondary; } VS;
        explicit VU(Instances::CheckTypeTF* p) { VS.VObj = p; }
        VU() {}
    } value;
    void ReleaseWeakRef();
    void ReleaseInternal();
public:
    explicit Value(Pickable<Instances::CheckTypeTF> picked) : Bonus(0) {
        Flags = 15;
        VU payload(picked.GetPtr());
        memcpy(&value, &payload, sizeof(value));
    }
    ~Value() {
        if (static_cast<int>(Flags & 31) > 9) {
            if (static_cast<unsigned char>(Flags >> 9) & 1)
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }
};

namespace Classes { namespace fl {
class Array : public Class {
    virtual void InitPrototype(Object&) const;
};

// src: PC_PDB_2019 0x142194dd0
void Array::InitPrototype(Object& obj) const {
    if (ParentClass)
        ParentClass->InitParentPrototype(obj);
    InitPrototypeFromVTableCheckType(obj);
    const Function& functionClass = static_cast<const Function&>(AS3_Traits_GetConstructor(pTraits->pVM->TraitsFunction->ITraits));
    for (unsigned i = 0; i < 2; ++i) {
        Value value(functionClass.MakeCheckTypeInstance(*this, fl_Array_ti[i]));
        const char* name = fl_Array_ti[i].Name;
        ASStringManager* manager = pTraits->pVM->StringManagerRef.pStringManager;
        ASString key(manager->CreateConstStringNode(name, strlen(name), 0));
        obj.AddDynamicSlotValuePair(key, value, SlotInfo::DontEnum);
    }
    AddConstructor(obj);
}
}}
}
}
}
}   // namespace f4m_142194dd0

// @f4 0x142195590
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript::InitUserDefinedClassTraits   as3_obj_global.cpp:197
namespace f4m_1421955a0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    void ReleaseNode();
    void Release() { if (--RefCount == 0) ReleaseNode(); }

    const char*            pData;      // guessed names: Scaleform ASStringNode
    class ASStringManager* pManager;
    ASStringNode*          pLower;
    int                    RefCount;   // at 0x18
};

class ASConstString
{
public:
    ~ASConstString() { pNode->Release(); }

    ASStringNode* pNode;
};

class ASString : public ASConstString
{
};

namespace AS3 {

class VM;
class VMFile;
class VMAbcFile;
class VMAppDomain;

// Reduced ABC file layouts: only the fields this function reads (names guessed).
namespace Abc {

class Multiname
{
public:
    int GetNamespaceInd() const { return NamespaceInd; }
    int GetNameInd() const { return NameInd; }

    int NamespaceInd;
    int uiUnknown04;   // meaning unknown
    int NameInd;       // at 0x08
    int uiUnknown0C;   // meaning unknown
};

class ClassInfo
{
public:
    unsigned __int64 uiUnknown00;   // meaning unknown
    unsigned __int64 uiUnknown08;
    unsigned __int64 uiUnknown10;
    unsigned __int64 uiUnknown18;
    int              uiUnknown20;
    int              NameInd;       // multiname of the class name, at 0x24
};

class File;

class TraitInfo
{
public:
    enum Type { tSlot = 0, tMethod = 1, tGetter = 2, tSetter = 3, tClass = 4, tFunction = 5, tConst = 6 };

    Type GetType() const { return static_cast<Type>(Kind & 0x0F); }
    const Multiname& GetTypeName(const File& file) const;

    unsigned char  Kind;
    unsigned char  uiUnknown01;   // meaning unknown
    unsigned short uiUnknown02;
    int            uiUnknown04;
    int            uiUnknown08;
    int            Ind;           // slot type multiname or class index, at 0x0C
};

class TraitTable
{
public:
    const TraitInfo& Get(int ind) const { return *Data[ind]; }

    TraitInfo** Data;
};

class File
{
public:
    const TraitTable& GetTraits() const { return Traits; }

    unsigned __int64 uiUnknown00;   // meaning unknown
    unsigned __int64 uiUnknown08;
    unsigned __int64 uiUnknown10;
    unsigned __int64 uiUnknown18;
    unsigned __int64 uiUnknown20;
    unsigned __int64 uiUnknown28;
    unsigned __int64 uiUnknown30;
    unsigned __int64 uiUnknown38;
    unsigned __int64 uiUnknown40;
    unsigned __int64 uiUnknown48;
    unsigned __int64 uiUnknown50;
    unsigned __int64 uiUnknown58;
    unsigned __int64 uiUnknown60;
    unsigned __int64 uiUnknown68;
    unsigned __int64 uiUnknown70;
    unsigned __int64 uiUnknown78;
    unsigned __int64 uiUnknown80;
    unsigned __int64 uiUnknown88;
    unsigned __int64 uiUnknown90;
    unsigned __int64 uiUnknown98;
    unsigned __int64 uiUnknownA0;
    unsigned __int64 uiUnknownA8;
    Multiname*       Multinames;    // at 0xB0
    unsigned __int64 uiUnknownB8;
    unsigned __int64 uiUnknownC0;
    unsigned __int64 uiUnknownC8;
    unsigned __int64 uiUnknownD0;
    unsigned __int64 uiUnknownD8;
    unsigned __int64 uiUnknownE0;
    unsigned __int64 uiUnknownE8;
    unsigned __int64 uiUnknownF0;
    unsigned __int64 uiUnknownF8;
    unsigned __int64 uiUnknown100;
    unsigned __int64 uiUnknown108;
    TraitTable       Traits;        // at 0x110
    unsigned __int64 uiUnknown118;
    unsigned __int64 uiUnknown120;
    ClassInfo**      Classes;       // at 0x128
};

inline const Multiname& TraitInfo::GetTypeName(const File& file) const
{
    switch (GetType())
    {
    case tSlot:
    case tConst:
        return file.Multinames[Ind];
    default:
        break;
    }
    return file.Multinames[file.Classes[Ind]->NameInd];
}

class ScriptInfo
{
public:
    unsigned __int64 GetTraitsCount() const { return TraitsCount; }
    const TraitInfo& GetTraitInfo(const TraitTable& tt, unsigned ind) const { return tt.Get(TraitInd[ind]); }

    int*             TraitInd;
    unsigned __int64 TraitsCount;   // at 0x08
};

}

namespace Instances {
namespace fl {

class Namespace;
class GlobalObjectScript;

}
}

template <class T>
class SPtr
{
public:
    SPtr& SetPtr(T* p);

    T* pObject;
};

class VMFile
{
public:
    Instances::fl::Namespace& GetInternedNamespace(unsigned __int64 nsIndex);
    ASString GetInternedString(unsigned __int64 strIndex);
    VMAppDomain& GetAppDomain() const { return *AppDomain; }

    unsigned __int64 uiUnknown00;   // meaning unknown (vtable, GC links)
    unsigned __int64 uiUnknown08;
    unsigned __int64 uiUnknown10;
    unsigned __int64 uiUnknown18;
    unsigned __int64 uiUnknown20;
    VM*              pVMRef;          // a reference in the real class, at 0x28
    VMAppDomain*     AppDomain;       // SPtr in the real class, at 0x30
    unsigned __int64 uiUnknown38;
    unsigned __int64 uiUnknown40;
    unsigned __int64 uiUnknown48;
    unsigned __int64 uiUnknown50;
    unsigned __int64 uiUnknown58;
    unsigned __int64 uiUnknown60;
    unsigned __int64 uiUnknown68;
    unsigned __int64 uiUnknown70;
    unsigned __int64 uiUnknown78;
    unsigned __int64 uiUnknown80;
    unsigned __int64 uiUnknown88;
    unsigned __int64 uiUnknown90;
};

class VMAbcFile : public VMFile
{
public:
    const Abc::File& GetAbcFile() const { return *File; }

    Abc::File* File;                  // Ptr in the real class, at 0x98
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    unsigned __int64 uiUnknown00;   // meaning unknown (vtable, GC links)
    unsigned __int64 uiUnknown08;
    unsigned __int64 uiUnknown10;
    unsigned __int64 uiUnknown18;
    unsigned __int64 uiUnknown20;
    unsigned __int64 uiUnknown28;
    unsigned __int64 uiUnknown30;
    unsigned __int64 uiUnknown38;
    unsigned __int64 uiUnknown40;
    unsigned __int64 uiUnknown48;
    unsigned __int64 uiUnknown50;
    unsigned __int64 FirstOwnSlotInd;        // AbsoluteIndex in the real class, at 0x58
    unsigned __int64 FixedValueSlotNumber;
    unsigned int     MemSize;
    __int64          Flags;
    int              TraitsType;             // BuiltinTraitsType in the real class
    VM*              pVM;                    // at 0x80
    class Class*     pConstructor;           // SPtr in the real class
    const Traits*    pParent;                // SPtr in the real class
    class VTable*    pVTable;                // AutoPtr in the real class
    unsigned __int64 uiUnknownA0;            // meaning unknown
    struct ValueArrayDH
    {
        class Value*       Data;
        unsigned __int64   Size;
        unsigned __int64   Capacity;
        void*              pHeap;     // MemoryHeap* in the real class
    } InitScope;                             // at 0xA8
};

namespace InstanceTraits {

class Traits : public AS3::Traits
{
public:
    unsigned __int64 uiUnknownC8;   // meaning unknown
    unsigned __int64 uiUnknownD0;
    SPtr<Instances::fl::GlobalObjectScript> pScript;   // at 0xD8
};

namespace fl {

// Traits of the script global object: its file and script info.
class GlobalObjectScript : public Traits
{
public:
    VMAbcFile& GetFile() const { return *File; }
    const Abc::ScriptInfo& GetScript() const { return *Script; }

    unsigned __int64       uiUnknownE0;   // meaning unknown
    unsigned __int64       uiUnknownE8;
    VMAbcFile*             File;          // a reference in the real class, at 0xF0
    const Abc::ScriptInfo* Script;        // a reference in the real class, at 0xF8
};

}

}

namespace ClassTraits {

class Traits : public AS3::Traits
{
public:
    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

    InstanceTraits::Traits* ITraits;   // SPtr in the real class, at 0xC8
};

// Class traits of a class defined in an ABC file.
class UserDefined : public Traits
{
public:
    VMAbcFile& GetFile() const { return *File; }

    VMAbcFile* File;                   // a reference in the real class, at 0xD0
};

}

class VM
{
public:
    const ClassTraits::Traits* GetRegisteredClassTraits(const ASString& name, const Instances::fl::Namespace& ns, VMAppDomain& appDomain);
};

bool IsScaleformGFx(const Instances::fl::Namespace& ns);

namespace Instances {
namespace fl {

class Object
{
public:
    unsigned __int64 uiUnknown00;   // meaning unknown (vtable, GC links)
    unsigned __int64 uiUnknown08;
    unsigned __int64 uiUnknown10;
    unsigned __int64 uiUnknown18;
    unsigned __int64 uiUnknown20;
    AS3::Traits*     pTraits;       // at 0x28
    unsigned __int64 uiUnknown30;
    unsigned __int64 uiUnknown38;
};

class GlobalObject : public Object
{
};

class GlobalObjectScript : public GlobalObject
{
public:
    void InitUserDefinedClassTraits();

    InstanceTraits::fl::GlobalObjectScript& GetTraits() const { return static_cast<InstanceTraits::fl::GlobalObjectScript&>(*pTraits); }
    VM& GetVM() const { return pTraits->GetVM(); }

    bool Initialized;
};

// src: PC_PDB_2019 0x1421955a0
void GlobalObjectScript::InitUserDefinedClassTraits()
{
    VMAbcFile& file = GetTraits().GetFile();
    const Abc::ScriptInfo& script = GetTraits().GetScript();
    const Abc::TraitTable& tt = file.GetAbcFile().GetTraits();

    for (unsigned __int64 i = 0; i < script.GetTraitsCount(); ++i)
    {
        const Abc::TraitInfo& ti = script.GetTraitInfo(tt, static_cast<unsigned>(i));
        if (ti.GetType() != Abc::TraitInfo::tClass)
            continue;

        const Abc::Multiname& mn = ti.GetTypeName(file.GetAbcFile());
        const Namespace& ns = file.GetInternedNamespace(mn.GetNamespaceInd());
        ASString str_name = file.GetInternedString(mn.GetNameInd());
        if (IsScaleformGFx(ns))
            continue;

        const ClassTraits::Traits* ctr = GetVM().GetRegisteredClassTraits(str_name, ns, file.GetAppDomain());
        // Only user-defined class traits can come from this file.
        if (ctr && &static_cast<const ClassTraits::UserDefined*>(ctr)->GetFile() == &file)
        {
            SPtr<GlobalObjectScript>& sp = ctr->GetInstanceTraits().pScript;
            if (sp.pObject == NULL)
                sp.SetPtr(this);
        }
    }
}

}
}
}
}
}
}   // namespace f4m_1421955a0

// @f4 0x142196c20
// Scaleform::GFx::AS3::ClassTraits::UserDefined::MakeClass   as3_obj_userdefined.cpp:241
namespace f4m_142196c30 {
// src: PC_PDB_2019 0x142196c30 (Scaleform GFx, AS3_Obj_All.cpp). The stand-ins below carry only what this function
// reads; every offset comes from the image (Traits::Alloc 0x142080150, Classes::UserDefined::UserDefined 0x142167bf0,
// Traits::StoreScopeStack 0x1420d61f0, VM::GetCurrCallFrame 0x1420a3cd0, VM::aot_newclass 0x1420dc210) and the 2019
// PDB layouts in the pack.

// The standard placement new; no library header is needed for it.
inline void* operator new(unsigned __int64, void* ptr) { return ptr; }
inline void operator delete(void*, void*) {}

namespace Scaleform
{
typedef unsigned __int64 UPInt;

struct ArrayDefaultPolicy {};

// Scaleform::ArrayDH<T, HeapSize, Policy>: the array base of ArrayDH<Value, 2, ArrayDefaultPolicy> (Traits +0xa8,
// VM +0x88): data, size, capacity, heap.
template <class T, unsigned HeapSize, class Policy>
class ArrayDH
{
public:
    T*     Data;
    UPInt  Size;
    UPInt  Capacity;
    void*  Heap;
};

// Scaleform::Pickable<T>: a plain pointer wrapper (non-POD, so it travels through a hidden return buffer).
template <class T>
class Pickable
{
public:
    Pickable() : pV(0) {}
    Pickable(T* pv) : pV(pv) {}
    Pickable(const Pickable<T>& src) : pV(src.pV) {}
    Pickable<T>& operator=(const Pickable<T>& src) { pV = src.pV; return *this; }
    T*   operator->() const { return pV; }
    T*   GetPtr() const { return pV; }
    T* pV;
};

namespace GFx { namespace AS3 {

class Object;
class VM;
namespace Classes { class UserDefined; }
namespace ClassTraits { class UserDefined; }

// Scaleform::GFx::AS3::Value (32 bytes): Flags (value type in bits 0-4, a weak-reference bit at bit 9), the value.
class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0,
        VT_Null      = 1,
        VT_Boolean   = 2,
        VT_Int       = 3,
        VT_UInt      = 4,
        VT_Number    = 5,
        VT_String    = 10,
        VT_Object    = 13
    };

    ValueType GetType() const { return (ValueType)(Flags & 0x1f); }

    unsigned int Flags;
    unsigned int Bonus;
    void*        value;        // +0x10: the object, namespace, class...
    void*        valueWeak;    // +0x18

    ~Value()
    {
        // Only the reference types (string and above) own something.
        if (GetType() > 9)
        {
            // Q14: the weak bit is read through a byte, as the SDK's flag accessor does.
            if ((unsigned char)(Flags >> 9) & 1)
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

private:
    void ReleaseWeakRef();
    void ReleaseInternal();
};

// Value::Value(Object*) is not in the shared map: the constructor body at 0x142065d20.
Value* AS3_Value_ctor_2(Value* result, Object* object);

// Scaleform::GFx::AS3::Object: refcount at +0x20.
class Object
{
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }

private:
    void* vtable;
    uint8_t unk08[0x18];
    long RefCount;             // +0x20
};

namespace Classes {

// Scaleform::GFx::AS3::Classes::UserDefined: the class object of a user-defined class.
class UserDefined : public Object
{
public:
    UserDefined(ClassTraits::UserDefined& classTraits);

private:
    void CallStaticConstructor();
    friend class ClassTraits::UserDefined;
};

} // namespace Classes

// Scaleform::GFx::AS3::Traits: pVM at +0x80, the linked traits (class <-> instance) at +0xc8.
class Traits
{
public:
    void* Alloc() const;

private:
    void StoreScopeStack(UPInt offset, const ArrayDH<Value, 2, ArrayDefaultPolicy>& scopeStack);
    friend class ClassTraits::UserDefined;

protected:
    void* vtable;
    uint8_t unk08[0x78];
    VM* pVM;                   // +0x80
    uint8_t unk88[0x40];
    Traits* pLinkedTraits;     // +0xc8
};

// Traits::Add2StoredScopeStack is not in the shared map: 0x1420795e0.
void AS3_Traits_Add2StoredScopeStack(Traits* self, const Value& v);

namespace ClassTraits {

class UserDefined : public Traits
{
public:
    Pickable<Classes::UserDefined> MakeClass();
};

} // namespace ClassTraits

// One call frame in the VM's paged frame stack: 0x88 bytes, 64 frames to a page; +8 is where the frame's scope stack
// begins in the VM's scope stack value array.
class CallFrame
{
public:
    UPInt unk00;
    UPInt ScopeStackOffset;    // +0x08
    uint8_t unk10[0x78];
};

// The paged frame stack itself (VM +0xf0): frame count at +0, the page pointers at +0x18.
class CallFrameTable
{
public:
    UPInt Size;                // +0x00
    UPInt unk08;
    UPInt unk10;
    CallFrame** Pages;         // +0x18

    bool IsEmpty() const { return Size == 0; }
    const CallFrame& operator[](UPInt index) const { return Pages[index >> 6][index & 63]; }
    const CallFrame& Back() const { return (*this)[Size - 1]; }
};

// Scaleform::GFx::AS3::VM: the scope stack value array at +0x88, the call frames at +0xf0.
class VM
{
public:
    uint8_t unk00[0x88];
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStackValues;    // +0x88
    uint8_t unka8[0x48];
    CallFrameTable CallFrames;                                 // +0xf0
};

}}} // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits {

// src: PC_PDB_2019 0x142196c30
Pickable<Classes::UserDefined> UserDefined::MakeClass()
{
    void* pmem = Alloc();
    Classes::UserDefined* pClass = pmem ? new (pmem) Classes::UserDefined(*this) : 0;
    pClass->AddRef();
    Pickable<Classes::UserDefined> result(pClass);

    Traits* pLinked = pLinkedTraits;
    // The scope stack to store starts where the innermost call frame's scope stack starts.
    UPInt scopeOffset = pVM->CallFrames.IsEmpty() ? 0 : pVM->CallFrames.Back().ScopeStackOffset;
    pLinked->StoreScopeStack(scopeOffset, pVM->ScopeStackValues);

    {
        // Q14: the class as a Value is a temporary of the Add2StoredScopeStack call; its destructor runs at the end
        // of that statement, before the static constructor is called.
        Value classValue;
        AS3_Traits_Add2StoredScopeStack(pLinked, *AS3_Value_ctor_2(&classValue, result.GetPtr()));
    }

    result->CallStaticConstructor();
    return result;
}

}}}} // namespace Scaleform::GFx::AS3::ClassTraits
}   // namespace f4m_142196c30

// @f4 0x142197830
// Scaleform::GFx::AS3::Instances::fl::XMLList::MakeInstance   as3_obj_xmllist.cpp:901
namespace f4m_142197840 {
// Scaleform::GFx::AS3::Instances::fl::XMLList vftable (unnamed in the symbol map)
extern const void* const DAT_142ec25a0[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }

        T* pV;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASStringNode* GetNode() const { return pNode; }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASString CreateEmptyString() { return ASString(&EmptyStringNode); }
            ASString GetNullString() { return ASString(&NullStringNode); }

            void* unk00[8];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };
    }

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        ArrayData() : ArrayDataBase<T, Allocator, SizePolicy>() {}

        void Append(const T* const other, UPInt count);
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        const T& operator[](UPInt index) const { return Data.Data[index]; }
        const T* GetDataPtr() const { return Data.Data; }
        void Append(const T* other, UPInt count) { Data.Append(other, count); }

        ArrayLH() : Data() {}

        ArrayData<T, AllocatorLH<T, SID>, SizePolicy> Data;
    };

    namespace GFx
    {
        namespace AS3
        {
            // GC ref-counted base: the count shares its dword with GC flag bits
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF
                };

                void Release()
                {
                    if ((RefCount & Mask_RefCount) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;

            public:
                const void* const* vfptr;
                void* unk08[3];
                unsigned RefCount;
            };

            // AS3 smart pointer: a set low bit marks a pointer that holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }

                SPtr& SetPtr(T* p);
                SPtr& operator=(const Pickable<T>& v)
                {
                    if (v.GetPtr() != pObject)
                    {
                        Release();
                        pObject = v.GetPtr();
                    }
                    return *this;
                }
                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            class Value
            {
            public:
                unsigned GetKind() const { return Flags & 0x1F; }
                bool IsUndefined() const { return GetKind() == 0; }
                bool IsString() const { return GetKind() == 10; }
                const ASString& AsString() const { return reinterpret_cast<const ASString&>(p1); }

                unsigned Flags;
                void* Bonus;
                void* p1;
                void* p2;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            class Multiname
            {
            public:
                const Value& GetName() const { return Name; }
                int GetNsKind() const { return Kind & 3; }
                enum NsType { NS_Qualified = 0, NS_Runtime = 1, NS_Multi = 2, NS_Mask = 3 };
                NsType GetNsType() const { return static_cast<NsType>(Kind & NS_Mask); }
                bool IsQName() const
                {
                    switch (GetNsType())
                    {
                    case NS_Qualified:
                    case NS_Runtime:
                        return true;
                    default:
                        return false;
                    }
                }
                // GetNamespace: out of line and unnamed in the symbol map
                Instances::fl::Namespace& AS3_Multiname_GetNamespace() const;

                int Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            class StringManager
            {
            public:
                ASStringManager* GetStringManager() const { return pStringManager; }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            namespace Instances
            {
                namespace fl
                {
                    // stand-in: only the URI and the prefix are reached here
                    class Namespace : public RefCountBaseGC<328>
                    {
                    public:
                        const ASString& GetUri() const { return Uri; }
                        const Value& GetPrefix() const { return Prefix; }

                        void* unk28[2];
                        ASString Uri;
                        void* unk40;
                        Value Prefix;
                    };
                }
            }

            namespace InstanceTraits
            {
                class Traits;
            }

            // stand-in: class traits keep the instance traits at 0xc8
            class ClassTraitsXMLList
            {
            public:
                InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                void* unk00[25];
                InstanceTraits::Traits* ITraits;
            };

            class XMLSupport
            {
            public:
                virtual void vf00();
                virtual void vf08();
                virtual void vf10();
                virtual void vf18();
                virtual void vf20();
                virtual void vf28();
                virtual void vf30();
                virtual void vf38();
                virtual void vf40();
                virtual void vf48();
                virtual void vf50();
                virtual void vf58();
                virtual ClassTraitsXMLList& GetClassTraitsXMLList() const;
                InstanceTraits::Traits& GetITraitsXMLList() const { return GetClassTraitsXMLList().GetInstanceTraits(); }
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.pObject; }
                XMLSupport& GetXMLSupport() const { return *pXMLSupport; }
                Instances::fl::Namespace* GetDefXMLNamespace() const { return DefXMLNamespace.pObject; }

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[4];
                XMLSupport* pXMLSupport;
                void* unk40[45];
                SPtr<Instances::fl::Namespace> PublicNamespace;
                void* unk1b0[26];
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
            };

            // stand-in: traits keep the VM pointer at 0x80
            class Traits
            {
            public:
                void* Alloc() const;
                VM& GetVM() const { return *pVM; }

                void* unk00[16];
                VM* pVM;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            // stand-in: the instance base; its constructor is out of line and the
            // derived constructor stores its own vftable by hand
            class Instance : public RefCountBaseGC<328>
            {
            public:
                Instance(InstanceTraits::Traits& t);

                InstanceTraits::Traits& GetInstanceTraits() const { return *pTraits; }
                VM& GetVM() const { return pTraits->GetVM(); }

                InstanceTraits::Traits* pTraits;
                void* unk30[2];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    public:
                        Object(InstanceTraits::Traits& t) : Instance(t) {}
                        // the derived class passes its vftable (unnamed in the symbol map)
                        Object(InstanceTraits::Traits& t, const void* const* vt) : Instance(t) { vfptr = vt; }
                    };

                    class XMLList;

                    // stand-in: vtable slot 26 returns the node kind
                    class XML
                    {
                    public:
                        enum Kind
                        {
                            kElement = 1
                        };

                        virtual void vf000();
                        virtual void vf008();
                        virtual void vf010();
                        virtual void vf018();
                        virtual void vf020();
                        virtual void vf028();
                        virtual void vf030();
                        virtual void vf038();
                        virtual void vf040();
                        virtual void vf048();
                        virtual void vf050();
                        virtual void vf058();
                        virtual void vf060();
                        virtual void vf068();
                        virtual void vf070();
                        virtual void vf078();
                        virtual void vf080();
                        virtual void vf088();
                        virtual void vf090();
                        virtual void vf098();
                        virtual void vf0a0();
                        virtual void vf0a8();
                        virtual void vf0b0();
                        virtual void vf0b8();
                        virtual void vf0c0();
                        virtual void vf0c8();
                        virtual Kind GetKind() const;
                        virtual void vf0d8();
                        virtual void vf0e0();
                        virtual void vf0e8();
                        virtual void vf0f0();
                        virtual void vf0f8();
                        virtual void vf100();
                        virtual void vf108();
                        virtual void vf110();
                        virtual void vf118();
                        virtual void CollectChildren(XMLList* list, int kind, const ASString* name);
                        virtual void vf128();
                        virtual void vf130();
                        virtual void vf138();
                        virtual void vf140();
                        virtual void vf148();
                        virtual void vf150();
                        virtual void vf158();
                        virtual void CollectAttributes(XMLList* list);
                        virtual void vf168();
                        virtual void vf170();
                        virtual void vf178();
                        virtual Namespace* FindNamespaceByURI(const ASString& uri, XML* stop);

                        VM& GetVM() const { return pTraits->GetVM(); }


                        void* unk08[4];
                        Traits* pTraits;

                    };

                    class XMLList : public Object
                    {
                    public:
                        XMLList(InstanceTraits::Traits& t) : Object(t, DAT_142ec25a0), TargetProperty(0)
                        {
                        }

                        void SetTargetProperty(const ASString& tprop)
                        {
                            if (TargetProperty)
                                TargetProperty->Release();
                            TargetProperty = tprop.GetNode();
                            TargetProperty->AddRef();
                        }

                        static Pickable<XMLList> MakeInstance(InstanceTraits::Traits& t, Object& tobj, const ASString& tprop, Namespace& tns)
                        {
                            XMLList* p = new (t.Alloc()) XMLList(t);
                            p->TargetObject.SetPtr(&tobj);
                            p->SetTargetProperty(tprop);
                            p->TargetNamespace.SetPtr(&tns);
                            return Pickable<XMLList>(p);
                        }

                        static Pickable<XMLList> MakeInstance(InstanceTraits::Traits& t)
                        {
                            return Pickable<XMLList>(new (t.Alloc()) XMLList(t));
                        }


                        Pickable<XMLList> MakeInstance(const Multiname& mn);
                        Namespace* FindNamespaceByURI(const ASString& uri) const;

                        Pickable<XMLList> MakeListX(InstanceTraits::Traits& itr)
                        {
                            if (TargetNamespace.GetPtr() && TargetObject.GetPtr() && TargetProperty)
                                return MakeInstance(itr, *TargetObject.GetPtr(), ASString(TargetProperty), *TargetNamespace.GetPtr());
                            return MakeInstance(itr);
                        }

                        SPtr<Object> TargetObject;
                        ASStringNode* TargetProperty;
                        SPtr<Namespace> TargetNamespace;
                        ArrayLH<SPtr<XML> > List;
                    };

                    // src: PC_PDB_2019 0x142197840
                    Pickable<XMLList> XMLList::MakeInstance(const Multiname& mn)
                    {
                        Pickable<XMLList> result(0);
                        if (mn.GetName().IsString())
                        {
                            Namespace* ns;
                            if (mn.IsQName() && mn.Obj.GetPtr())
                            {
                                ns = &mn.AS3_Multiname_GetNamespace();
                                if (ns->GetPrefix().IsUndefined())
                                {
                                    Namespace* found = FindNamespaceByURI(ns->GetUri());
                                    if (found)
                                        ns = found;
                                }
                            }
                            else
                            {
                                ns = GetVM().GetDefXMLNamespace();
                                if (ns == 0)
                                    ns = &GetVM().GetPublicNamespace();
                                else
                                {
                                    if (ns->GetPrefix().IsUndefined())
                                    {
                                        Namespace* found = FindNamespaceByURI(ns->GetUri());
                                        if (found)
                                            ns = found;
                                    }
                                }
                            }
                            result = MakeInstance(GetInstanceTraits(), *this, ASString(mn.GetName().AsString()), *ns);
                        }
                        else
                            result = MakeListX(GetInstanceTraits());
                        return result;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142197840

// @f4 0x142198d80
// Scaleform::GFx::AS3::Instances::fl::XML::MakeXMLListInstance   as3_obj_xml.cpp:4179
namespace f4m_142198d90 {
// Scaleform::GFx::AS3::Instances::fl::XMLList vftable (unnamed in the symbol map)
extern const void* const DAT_142ec25a0[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }

        T* pV;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASStringNode* GetNode() const { return pNode; }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASString CreateEmptyString() { return ASString(&EmptyStringNode); }
            ASString GetNullString() { return ASString(&NullStringNode); }

            void* unk00[8];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };
    }

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        ArrayData() : ArrayDataBase<T, Allocator, SizePolicy>() {}

        void Append(const T* const other, UPInt count);
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        const T& operator[](UPInt index) const { return Data.Data[index]; }
        const T* GetDataPtr() const { return Data.Data; }
        void Append(const T* other, UPInt count) { Data.Append(other, count); }

        ArrayLH() : Data() {}

        ArrayData<T, AllocatorLH<T, SID>, SizePolicy> Data;
    };

    namespace GFx
    {
        namespace AS3
        {
            // GC ref-counted base: the count shares its dword with GC flag bits
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF
                };

                void Release()
                {
                    if ((RefCount & Mask_RefCount) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;

            public:
                const void* const* vfptr;
                void* unk08[3];
                unsigned RefCount;
            };

            // AS3 smart pointer: a set low bit marks a pointer that holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }

                SPtr& SetPtr(T* p);
                SPtr& operator=(const Pickable<T>& v)
                {
                    if (v.GetPtr() != pObject)
                    {
                        Release();
                        pObject = v.GetPtr();
                    }
                    return *this;
                }
                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            class Value
            {
            public:
                unsigned GetKind() const { return Flags & 0x1F; }
                bool IsUndefined() const { return GetKind() == 0; }
                bool IsString() const { return GetKind() == 10; }
                const ASString& AsString() const { return reinterpret_cast<const ASString&>(p1); }

                unsigned Flags;
                void* Bonus;
                void* p1;
                void* p2;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            class Multiname
            {
            public:
                const Value& GetName() const { return Name; }
                int GetNsKind() const { return Kind & 3; }
                enum NsType { NS_Qualified = 0, NS_Runtime = 1, NS_Multi = 2, NS_Mask = 3 };
                NsType GetNsType() const { return static_cast<NsType>(Kind & NS_Mask); }
                bool IsQName() const
                {
                    switch (GetNsType())
                    {
                    case NS_Qualified:
                    case NS_Runtime:
                        return true;
                    default:
                        return false;
                    }
                }
                // GetNamespace: out of line and unnamed in the symbol map
                Instances::fl::Namespace& AS3_Multiname_GetNamespace() const;

                int Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            class StringManager
            {
            public:
                ASStringManager* GetStringManager() const { return pStringManager; }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            namespace Instances
            {
                namespace fl
                {
                    // stand-in: only the URI and the prefix are reached here
                    class Namespace : public RefCountBaseGC<328>
                    {
                    public:
                        const ASString& GetUri() const { return Uri; }
                        const Value& GetPrefix() const { return Prefix; }

                        void* unk28[2];
                        ASString Uri;
                        void* unk40;
                        Value Prefix;
                    };
                }
            }

            namespace InstanceTraits
            {
                class Traits;
            }

            // stand-in: class traits keep the instance traits at 0xc8
            class ClassTraitsXMLList
            {
            public:
                InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                void* unk00[25];
                InstanceTraits::Traits* ITraits;
            };

            class XMLSupport
            {
            public:
                virtual void vf00();
                virtual void vf08();
                virtual void vf10();
                virtual void vf18();
                virtual void vf20();
                virtual void vf28();
                virtual void vf30();
                virtual void vf38();
                virtual void vf40();
                virtual void vf48();
                virtual void vf50();
                virtual void vf58();
                virtual ClassTraitsXMLList& GetClassTraitsXMLList() const;
                InstanceTraits::Traits& GetITraitsXMLList() const { return GetClassTraitsXMLList().GetInstanceTraits(); }
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.pObject; }
                XMLSupport& GetXMLSupport() const { return *pXMLSupport; }
                Instances::fl::Namespace* GetDefXMLNamespace() const { return DefXMLNamespace.pObject; }

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[4];
                XMLSupport* pXMLSupport;
                void* unk40[45];
                SPtr<Instances::fl::Namespace> PublicNamespace;
                void* unk1b0[26];
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
            };

            // stand-in: traits keep the VM pointer at 0x80
            class Traits
            {
            public:
                void* Alloc() const;
                VM& GetVM() const { return *pVM; }

                void* unk00[16];
                VM* pVM;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            // stand-in: the instance base; its constructor is out of line and the
            // derived constructor stores its own vftable by hand
            class Instance : public RefCountBaseGC<328>
            {
            public:
                Instance(InstanceTraits::Traits& t);

                InstanceTraits::Traits& GetInstanceTraits() const { return *pTraits; }
                VM& GetVM() const { return pTraits->GetVM(); }

                InstanceTraits::Traits* pTraits;
                void* unk30[2];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    public:
                        Object(InstanceTraits::Traits& t) : Instance(t) {}
                        // the derived class passes its vftable (unnamed in the symbol map)
                        Object(InstanceTraits::Traits& t, const void* const* vt) : Instance(t) { vfptr = vt; }
                    };

                    class XMLList;

                    // stand-in: vtable slot 26 returns the node kind
                    class XML
                    {
                    public:
                        enum Kind
                        {
                            kElement = 1
                        };

                        virtual void vf000();
                        virtual void vf008();
                        virtual void vf010();
                        virtual void vf018();
                        virtual void vf020();
                        virtual void vf028();
                        virtual void vf030();
                        virtual void vf038();
                        virtual void vf040();
                        virtual void vf048();
                        virtual void vf050();
                        virtual void vf058();
                        virtual void vf060();
                        virtual void vf068();
                        virtual void vf070();
                        virtual void vf078();
                        virtual void vf080();
                        virtual void vf088();
                        virtual void vf090();
                        virtual void vf098();
                        virtual void vf0a0();
                        virtual void vf0a8();
                        virtual void vf0b0();
                        virtual void vf0b8();
                        virtual void vf0c0();
                        virtual void vf0c8();
                        virtual Kind GetKind() const;
                        virtual void vf0d8();
                        virtual void vf0e0();
                        virtual void vf0e8();
                        virtual void vf0f0();
                        virtual void vf0f8();
                        virtual void vf100();
                        virtual void vf108();
                        virtual void vf110();
                        virtual void vf118();
                        virtual void CollectChildren(XMLList* list, int kind, const ASString* name);
                        virtual void vf128();
                        virtual void vf130();
                        virtual void vf138();
                        virtual void vf140();
                        virtual void vf148();
                        virtual void vf150();
                        virtual void vf158();
                        virtual void CollectAttributes(XMLList* list);
                        virtual void vf168();
                        virtual void vf170();
                        virtual void vf178();
                        virtual Namespace* FindNamespaceByURI(const ASString& uri, XML* stop);

                        VM& GetVM() const { return pTraits->GetVM(); }
                        Pickable<XMLList> MakeXMLListInstance(const Multiname& mn);


                        void* unk08[4];
                        Traits* pTraits;

                    };

                    class XMLList : public Object
                    {
                    public:
                        XMLList(InstanceTraits::Traits& t) : Object(t, DAT_142ec25a0), TargetProperty(0)
                        {
                        }

                        void SetTargetProperty(const ASString& tprop)
                        {
                            if (TargetProperty)
                                TargetProperty->Release();
                            TargetProperty = tprop.GetNode();
                            TargetProperty->AddRef();
                        }

                        static Pickable<XMLList> MakeInstance(InstanceTraits::Traits& t, Object& tobj, const ASString& tprop, Namespace& tns)
                        {
                            XMLList* p = new (t.Alloc()) XMLList(t);
                            p->TargetObject.SetPtr(&tobj);
                            p->SetTargetProperty(tprop);
                            p->TargetNamespace.SetPtr(&tns);
                            return Pickable<XMLList>(p);
                        }

                        static Pickable<XMLList> MakeInstance(InstanceTraits::Traits& t)
                        {
                            return Pickable<XMLList>(new (t.Alloc()) XMLList(t));
                        }


                        Pickable<XMLList> MakeListX(InstanceTraits::Traits& itr)
                        {
                            if (TargetNamespace.GetPtr() && TargetObject.GetPtr() && TargetProperty)
                                return MakeInstance(itr, *TargetObject.GetPtr(), ASString(TargetProperty), *TargetNamespace.GetPtr());
                            return MakeInstance(itr);
                        }

                        SPtr<Object> TargetObject;
                        ASStringNode* TargetProperty;
                        SPtr<Namespace> TargetNamespace;
                        ArrayLH<SPtr<XML> > List;
                    };

                    // src: PC_PDB_2019 0x142198d90
                    Pickable<XMLList> XML::MakeXMLListInstance(const Multiname& mn)
                    {
                        Pickable<XMLList> result(0);
                        if (mn.GetName().IsString())
                        {
                            Namespace* ns;
                            if (mn.IsQName() && mn.Obj.GetPtr())
                            {
                                ns = &mn.AS3_Multiname_GetNamespace();
                                if (ns->GetPrefix().IsUndefined())
                                {
                                    Namespace* found = FindNamespaceByURI(ns->GetUri(), 0);
                                    if (found)
                                        ns = found;
                                }
                            }
                            else
                            {
                                ns = GetVM().GetDefXMLNamespace();
                                if (ns == 0)
                                    ns = &GetVM().GetPublicNamespace();
                                else
                                {
                                    if (ns->GetPrefix().IsUndefined())
                                    {
                                        Namespace* found = FindNamespaceByURI(ns->GetUri(), 0);
                                        if (found)
                                            ns = found;
                                    }
                                }
                            }
                            result = XMLList::MakeInstance(GetVM().GetXMLSupport().GetITraitsXMLList(), *reinterpret_cast<Object*>(this), ASString(mn.GetName().AsString()), *ns);
                        }
                        else
                            result = XMLList::MakeInstance(GetVM().GetXMLSupport().GetITraitsXMLList());
                        return result;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142198d90

// @f4 0x142198fb0
// Scaleform::GFx::AS3::Instances::fl::XML::Matches   as3_obj_xml.cpp:1587
namespace f4m_142198fc0 {
// src: PC_PDB_2019 0x142198fc0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots, enum values, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[])
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        const T& operator[](unsigned __int64 index) const { return Data.Data[index]; }

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members, ReleaseNode, AddRef, Release)
        struct ASStringNode
        {
            void ReleaseNode();
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            uint8_t unknown000[0x18];
            unsigned long RefCount;
            uint8_t unknown01c[0x4];
            unsigned int Size;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, GetSize, IsEmpty)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            unsigned int GetSize() const { return pNode->Size; }
            bool IsEmpty() const { return GetSize() == 0; }
        };

        // src: PDB 1.10.155 (base, constructor, destructor, operator==)
        class ASString : public ASConstString
        {
        public:
            ASString(ASStringNode* node)
            {
                pNode = node;
                pNode->AddRef();
            }
            ~ASString() { pNode->Release(); }

            bool operator==(const ASString& other) const { return pNode == other.pNode; }
        };

        namespace AS3
        {
            class VM;

            namespace Abc
            {
                // src: PDB 1.10.155 (enum values)
                enum MultinameKind
                {
                    MN_QName = 0
                };

                // src: PDB 1.10.155 (enum values)
                enum MultinameKindBits
                {
                    MN_NS_Mask = 3,
                    MN_NS_Qualified = 0,
                    MN_NS_Runtime = 1,
                    MN_NS_Multi = 2,
                    MN_NameLate = 4,
                    MN_Attr = 8
                };

                // src: PDB 1.10.155 (enum values)
                enum NamespaceKind
                {
                    NS_Undefined = -1,
                    NS_Public = 0
                };
            }

            // src: PDB 1.10.155 (slots, layout)
            class GASRefCountBase
            {
            public:
            virtual void unknown000();
            virtual ~GASRefCountBase();
            virtual void unknown010();

                uint8_t unknown008[0x20];
            };

            template <class T> class SPtr;

            // src: PDB 1.10.155 (member, GetPtr)
            template <>
            class SPtr<GASRefCountBase>
            {
            public:
                GASRefCountBase* GetPtr() const { return pObject; }

                GASRefCountBase* pObject;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base, members, GetKind, GetUri, operator==)
                    class Namespace : public GASRefCountBase
                    {
                    public:
                        Abc::NamespaceKind GetKind() const { return static_cast<Abc::NamespaceKind>(Kind); }
                        const ASString& GetUri() const { return Uri; }

                        bool operator==(const Namespace& other) const { return (Uri == other.Uri) && (Kind == other.Kind); }

                        __int64 Kind : 4;
                        uint8_t unknown030[0x8];
                        ASString Uri;
                    };
                }
            }

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<Instances::fl::Namespace>
            {
            public:
                Instances::fl::Namespace& operator*() const { return *pObject; }
                Instances::fl::Namespace* GetPtr() const { return pObject; }

                Instances::fl::Namespace* pObject;
            };

            // src: PDB 1.10.155 (base, member, GetNamespaces)
            class NamespaceSet : public GASRefCountBase
            {
            public:
                const ArrayLH<SPtr<Instances::fl::Namespace>, 2, ArrayDefaultPolicy>& GetNamespaces() const { return Namespaces; }

                ArrayLH<SPtr<Instances::fl::Namespace>, 2, ArrayDefaultPolicy> Namespaces;
            };

            // src: PDB 1.10.155 (members, KindType, IsString, AsString)
            class Value
            {
            public:
                enum KindType
                {
                    kString = 10
                };

                union V1U
                {
                    ASStringNode* VStr;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    V1U _1;
                    uint8_t unknown008[0x8];
                };

                union VU
                {
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsString() const { return GetKind() == kString; }
                ASString AsString() const { return ASString(value.VS._1.VStr); }

                unsigned long Flags;
                uint8_t unknown004[0xc];
                VU value;
            };

            // src: PDB 1.10.155 (members, kind tests, GetName, GetNamespace, GetNamespaceSet, ContainsNamespace)
            class Multiname
            {
            public:
                Abc::MultinameKind GetKind() const { return Kind; }
                Abc::MultinameKindBits getNamespaceBits() const
                {
                    return static_cast<Abc::MultinameKindBits>(static_cast<unsigned int>(Kind) &
                                                               static_cast<unsigned int>(Abc::MN_NS_Mask));
                }

                bool IsAttr() const { return (static_cast<unsigned int>(GetKind()) & static_cast<unsigned int>(Abc::MN_Attr)) != 0; }
                bool IsQName() const
                {
                    const Abc::MultinameKindBits bits = getNamespaceBits();
                    return bits == Abc::MN_NS_Qualified || bits == Abc::MN_NS_Runtime;
                }
                bool IsAnyType() const;
                bool IsAnyNamespace() const { return IsQName() && Obj.GetPtr() == 0; }
                bool ContainsNamespace(const Instances::fl::Namespace& space) const;

                const Value& GetName() const { return Name; }
                Instances::fl::Namespace& AS3_Multiname_GetNamespace() const;   // Multiname::GetNamespace (src: PDB 1.10.155)
                NamespaceSet& GetNamespaceSet() const { return *static_cast<NamespaceSet*>(Obj.GetPtr()); }

                Abc::MultinameKind Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            // src: PDB 1.10.155 (members, GetPublicNamespace, GetDefXMLNamespace)
            class VM
            {
            public:
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }
                Instances::fl::Namespace* GetDefXMLNamespace() const { return DefXMLNamespace.GetPtr(); }

                uint8_t unknown000[0x1a8];
                SPtr<Instances::fl::Namespace> PublicNamespace;
                uint8_t unknown1b0[0xd0];
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<Traits>
            {
            public:
                Traits& operator*() const { return *pObject; }

                Traits* pObject;
            };

            // src: PDB 1.10.155 (base, slots, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknownVirtual030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();

                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    };

                    // src: PDB 1.10.155 (base, slots, Matches)
                    class XML : public Object
                    {
                    public:
                        virtual void unknown0a0();
                        virtual void unknown0a8();
                        virtual void unknown0b0();
                        virtual void unknown0b8();
                        virtual void unknown0c0();
                        virtual void unknown0c8();
                        virtual void unknown0d0();
                        virtual void unknown0d8();
                        virtual void unknown0e0();
                        virtual void unknown0e8();
                        virtual const ASString& GetName() const;
                        virtual const Namespace& GetNamespace() const;

                        bool Matches(const Multiname& prop_name) const;
                    };

                    bool XML::Matches(const Multiname& prop_name) const
                    {
                        bool result = false;

                        if (prop_name.GetName().IsString())
                        {
                            const ASString name = prop_name.GetName().AsString();

                            if (GetName() == name || prop_name.IsAnyType())
                            {
                                if (prop_name.IsQName())
                                {
                                    if (prop_name.IsAnyNamespace())
                                    {
                                        result = true;
                                    }
                                    else
                                    {
                                        // an unqualified element name stands for the default namespace
                                        const Namespace& qualifier = prop_name.AS3_Multiname_GetNamespace();
                                        VM& vm = GetVM();
                                        Namespace* defaultNs = vm.GetDefXMLNamespace();
                                        const ASString& defaultUri = defaultNs ? defaultNs->GetUri() : vm.GetPublicNamespace().GetUri();

                                        const ASString& uri = qualifier.GetKind() == Abc::NS_Public && (prop_name.IsAttr() || !qualifier.GetUri().IsEmpty())
                                                                  ? qualifier.GetUri()
                                                                  : defaultUri;

                                        if (uri == GetNamespace().GetUri())
                                        {
                                            result = true;
                                        }
                                    }
                                }
                                else if (prop_name.IsAnyType())
                                {
                                    result = true;
                                }
                                else
                                {
                                    VM& vm = GetVM();
                                    const Namespace& currentNs = GetNamespace();

                                    // attributes do not use the default namespace
                                    Namespace* defaultNs = 0;
                                    if (!prop_name.IsAttr())
                                    {
                                        defaultNs = vm.GetDefXMLNamespace();
                                    }

                                    if (defaultNs == 0)
                                    {
                                        defaultNs = &vm.GetPublicNamespace();
                                    }

                                    if (prop_name.ContainsNamespace(vm.GetPublicNamespace()))
                                    {
                                        const NamespaceSet& set = prop_name.GetNamespaceSet();
                                        const ArrayLH<SPtr<Namespace>, 2, ArrayDefaultPolicy>& namespaces = set.GetNamespaces();
                                        const unsigned __int64 count = namespaces.GetSize();

                                        for (unsigned __int64 j = 0; j < count; ++j)
                                        {
                                            const Namespace& candidate = *namespaces[j];
                                            if (candidate.GetKind() == Abc::NS_Public)
                                            {
                                                if (candidate.GetUri().IsEmpty())
                                                {
                                                    // no URI: compare with the default namespace
                                                    if (defaultNs->GetUri() == currentNs.GetUri())
                                                    {
                                                        result = true;
                                                        break;
                                                    }
                                                }
                                                else
                                                {
                                                    if (candidate.GetUri() == currentNs.GetUri())
                                                    {
                                                        result = true;
                                                        break;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                    else
                                    {
                                        if (*defaultNs == currentNs)
                                        {
                                            result = true;
                                        }
                                    }
                                }
                            }
                        }

                        return result;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142198fc0

// @f4 0x14219a590
// Scaleform::GFx::AS3::XMLParser::ProcessingInstructionExpatCallback   as3_obj_xml.cpp:755
namespace f4m_14219a5a0 {
// src: PC_PDB_2019 0x14219a5a0
// static void Scaleform::GFx::AS3::XMLParser::ProcessingInstructionExpatCallback(void* userData, char const* target,
//     char const* data) (Scaleform/GFx/AS3/Obj/AS3_Obj_All.cpp): expat callback for <?target data?>; creates a
// processing-instruction node and hangs it under the current element, or makes it a root and stops the parser.

struct XML_ParserStruct;

// XML_StopParser (expat; not bound yet)
int XML_StopParser_f(XML_ParserStruct* parser, unsigned char resumable);

namespace Scaleform {

typedef unsigned __int64 UPInt;

// src: Scaleform SDK (Pickable: a pointer handed over without AddRef)
template <class T>
class Pickable {
public:
    explicit Pickable(T* p) : pV(p) {}

    T* GetPtr() const { return pV; }

    T* pV;
};

// src: Scaleform SDK (MemoryHeap)
class MemoryHeap {
public:
    struct AllocInfo;

    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
};

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorDH {
};

// src: Scaleform SDK (ArrayDataBase)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

// src: Scaleform SDK (ArrayDataDH)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        new (&this->Data[this->Size - 1]) T(val);
    }

    const void* pHeap;
};

// src: Scaleform SDK (ArrayDH)
template <class T, int SID, class SizePolicy>
class ArrayDH {
public:
    void PushBack(const T& val) { Data.PushBack(val); }

    ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> Data;
};

namespace GFx {

// src: Scaleform SDK (ASStringNode)
struct ASStringNode {
public:
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;          // 00
    void* pManager;             // 08
    ASStringNode* pNextAlloc;   // 10
    int RefCount;               // 18
};

// src: Scaleform SDK (ASString)
class ASString {
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

// src: Scaleform SDK (ASStringManager)
class ASStringManager {
public:
    ASStringNode* CreateStringNode(const char* pstr);
    ASString CreateString(const char* pstr) { return ASString(CreateStringNode(pstr)); }
};

namespace AS3 {

// src: Scaleform SDK (RefCountBaseGC: GC reference count in the low 22 bits)
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~0x70400000u;
    }
    void Release() const
    {
        if ((RefCount & 0x3fffff) != 0)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();

    void* pRCCRaw;              // 08
    void* pNext;                // 10
    void* pPrev;                // 18
    mutable unsigned RefCount;  // 20
};

// src: Scaleform SDK (AS3 SPtr: bit 0 of the pointer marks a tagged, unowned value)
template <class T>
class SPtr {
public:
    SPtr(const Pickable<T>& v) : pObject(v.GetPtr()) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr() { Release(); }

    SPtr& operator=(const SPtr& other)
    {
        if (&other != this)
        {
            if (other.pObject)
                other.pObject->AddRef();
            Release();
            pObject = other.pObject;
        }
        return *this;
    }

    T* operator->() const { return pObject; }
    T* GetPtr() const { return pObject; }
    operator bool() const { return pObject != 0; }

    T* pObject;

private:
    void Release()
    {
        if (pObject)
        {
            if ((UPInt)pObject & 1)
                pObject = (T*)((UPInt)pObject - 1);
            else
                pObject->Release();
        }
    }
};

// src: Scaleform SDK (AS3::StringManager: the builtin strings, then the movie's string manager)
class StringManager {
public:
    ASString CreateString(const char* pstr) const { return pStringManager->CreateString(pstr); }

    char unk00[0x208];
    ASStringManager* pStringManager;   // 208
};

class VM {
public:
    StringManager& GetStringManager() const { return StringManagerRef; }
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

    char unk00[0x10];
    StringManager& StringManagerRef;       // 10
    char unk18[0x30 - 0x18];
    MemoryHeap* MHeap;                     // 30
};

namespace Instances { namespace fl {
class XML;
} }

namespace InstanceTraits {
class Traits {
public:
    VM& GetVM() const { return *pVM; }

    char unk00[0x80];
    VM* pVM;   // 80
};

namespace fl {
class XML : public Traits {
public:
    Pickable<Instances::fl::XML> MakeInstanceProcInstr(InstanceTraits::Traits& t, const ASString& target, const ASString& data, Instances::fl::XML* parent);
};
}
}

class Instance : public RefCountBaseGC<328> {
public:
    Instance(InstanceTraits::Traits& t);

    char unk28[0x40 - 0x28];
};

// The vtables of Instances::fl::XML and Instances::fl::XMLProcInstr.
extern const void* const DAT_142ec1950[];
extern const void* const DAT_142ec2210[];

namespace Instances {
namespace fl {

// src: Scaleform SDK (Instances::fl::Object); the vtable of the class being built is passed in.
class __declspec(novtable) Object : public Instance {
public:
    Object(InstanceTraits::Traits& t, const void* const* vftable) : Instance(t)
    {
        *reinterpret_cast<const void* const**>(this) = vftable;
    }
};

class __declspec(novtable) XML : public Object {
public:
    enum Kind { kNone, kElement, kAttr, kText, kComment, kInstruction };

    XML(InstanceTraits::Traits& t, const ASString& text, XML* parent, const void* const* vftable)
        : Object(t, DAT_142ec1950), Text(text), Parent(parent)
    {
        if (parent)
            parent->AddRef();
        *reinterpret_cast<const void* const**>(this) = vftable;
    }

    virtual void AppendChild(const SPtr<XML>& child);   // b8
    virtual void VSlot24();
    virtual void VSlot25();
    virtual Kind GetKind() const;                        // d0

    ASString Text;   // 40
    XML* Parent;     // 48
};

class __declspec(novtable) XMLProcInstr : public XML {
public:
    XMLProcInstr(InstanceTraits::Traits& t, const ASString& target, const ASString& data, XML* parent)
        : XML(t, target, parent, DAT_142ec2210), Data(data)
    {
    }

    ASString Data;   // 50
};

}
}

namespace InstanceTraits {
namespace fl {
inline Pickable<Instances::fl::XML> XML::MakeInstanceProcInstr(InstanceTraits::Traits& t, const ASString& target, const ASString& data, Instances::fl::XML* parent)
{
    void* mem = GetVM().GetMemoryHeap()->Alloc(sizeof(Instances::fl::XMLProcInstr));
    return Pickable<Instances::fl::XML>(mem ? new (mem) Instances::fl::XMLProcInstr(t, target, data, parent) : 0);
}
}
}

class XMLParser {
public:
    enum Kind { kNone, kElement, kText, kComment, kInstruction, kCData, kAttr, kProcInstr };

private:
    void SetNodeKind(Kind kind);
    static void ProcessingInstructionExpatCallback(void* userData, const char* target, const char* data);

    const char NsSep;                                                    // 00
    Kind NodeKind;                                                       // 04
    InstanceTraits::fl::XML& ITr;                                        // 08
    XML_ParserStruct* Parser;                                            // 10
    SPtr<Instances::fl::XML> pCurrElem;                                  // 18
    ArrayDH<SPtr<Instances::fl::XML>, 2, ArrayDefaultPolicy> RootElements;   // 20
};

void XMLParser::ProcessingInstructionExpatCallback(void* userData, const char* target, const char* data)
{
    XMLParser& self = *static_cast<XMLParser*>(userData);
    self.SetNodeKind(kProcInstr);

    InstanceTraits::fl::XML& itr = self.ITr;
    StringManager& sm = itr.GetVM().GetStringManager();
    Pickable<Instances::fl::XML> el =
        itr.MakeInstanceProcInstr(itr, sm.CreateString(target), sm.CreateString(data), self.pCurrElem.GetPtr());
    SPtr<Instances::fl::XML> ptr_el = el;

    if (self.pCurrElem && self.pCurrElem->GetKind() == Instances::fl::XML::kElement)
        self.pCurrElem->AppendChild(ptr_el);
    else
    {
        self.pCurrElem = ptr_el;
        self.RootElements.PushBack(ptr_el);
        XML_StopParser_f(self.Parser, 1);
    }
}

}
}
}
}   // namespace f4m_14219a5a0

// @f4 0x14219dea0
// Scaleform::GFx::AS3::Instances::fl::XMLElement::SetChildren   as3_obj_xml.cpp:2816
namespace f4m_14219deb0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class XML;
}
} // namespace Instances
using Instances::fl::XML;
struct StringNode {
  char links[24];
  unsigned refs;
};
extern void GFx_ASStringNode_ReleaseNode(void *);
struct StringRef {
  StringNode *node;
  explicit StringRef(StringNode *p) : node(p) { ++node->refs; }
  ~StringRef() {
    StringNode *p = node;
    if (!--p->refs)
      GFx_ASStringNode_ReleaseNode(p);
  }
};
struct CheckResult {
  bool success;
  CheckResult(const CheckResult &rhs) : success(rhs.success) {}
  operator bool() const { return success; }
};
class Value {
public:
  unsigned flags;
  char typeData[12];
  XML *object;
  bool IsObject() const {
    unsigned kind = flags & 31;
    return kind >= 12 && kind <= 15;
  }
  CheckResult AS3_Value_Convert2String(StringRef &s) const;
};
struct Heap {
  struct Ops {
    void *entries[10];
    void *(*Alloc)(Heap *, size_t, void *);
  } *ops;
};
struct Strings {
  char state[0x208];
  char *nodes;
};
struct VM {
  char state[16];
  Strings *strings;
  char gc[24];
  Heap *heap;
};
struct Traits {
  char state[128];
  VM *vm;
};
struct Error {
  int id;
  StringNode *message;
};
extern Error *VM_Error_ctor(Error *, unsigned, VM *);
extern void AS3_VM_ThrowTypeError(void *, void *);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_3(void *, const void *, size_t);
extern bool GFx_AS3_IsXMLObject(void *), GFx_AS3_IsXMLListObject(void *);
extern void *AS3_SPtr_SetPtr_3(void *, void *);
extern void *Scaleform_ArrayBase_op_assign_2(void *, void *);
extern void AS3_RefCountBaseGC_ReleaseInternal(void *);
extern void AS3_Instance_ctor(XML *, Traits *);
extern const char DAT_142ec1950[], DAT_142ec2050[];
namespace Instances {
namespace fl {
class XML {
public:
  const void *vtable;
  char baseObject[24];
  unsigned refFlags;
  Traits *traits;
  char instanceState[16];
  StringNode *text;
  XML *parent;
  void AddRef() { refFlags = (refFlags + 1) & 0x8fbfffffu; }
};
struct XMLText : XML {
  XMLText(Traits *type, const StringRef &s, XML *parentNode) {
    AS3_Instance_ctor(this, type);
    vtable = DAT_142ec1950;
    text = s.node;
    ++s.node->refs;
    parent = parentNode;
    if (parentNode)
      parentNode->AddRef();
    vtable = DAT_142ec2050;
  }
};
struct XmlPtr {
  XML *ptr;
  explicit XmlPtr(XML *p, bool retain) : ptr(p) {
    if (retain && p)
      p->AddRef();
  }
  ~XmlPtr() {
    if (ptr && !(reinterpret_cast<size_t>(ptr) & 1) &&
        (ptr->refFlags & 0x3fffff)) {
      --ptr->refFlags;
      AS3_RefCountBaseGC_ReleaseInternal(ptr);
    }
  }
};
struct XmlArray {
  XML **data;
  size_t size;
  __forceinline void Push(XML *p) {
    Scaleform_ArrayDataBase_ResizeNoConstruct_3(this, this, size + 1);
    XML **slot = &data[size - 1];
    if (slot) {
      *slot = p;
      if (p)
        p->AddRef();
    }
  }
};
struct XMLList : XML {
  char listState[8];
  XmlArray children;
};
class XMLElement : public XML {
  char properties[56];
  XmlArray children;
  __forceinline bool SetParent(XML *child, VM *vm) {
    for (XML *ancestor = this; ancestor; ancestor = ancestor->parent) {
      if (ancestor == child) {
        Error error;
        AS3_VM_ThrowTypeError(vm, VM_Error_ctor(&error, 1118, vm));
        StringNode *message = error.message;
        if (!--message->refs)
          GFx_ASStringNode_ReleaseNode(message);
        return false;
      }
    }
    AS3_SPtr_SetPtr_3(&child->parent, this);
    return true;
  }

public:
  void SetChildren(const Value &value);
};
// src: PC_PDB_2019 0x14219deb0
void XMLElement::SetChildren(const Value &value) {
  VM *vm = traits->vm;
  Scaleform_ArrayDataBase_ResizeNoConstruct_3(&children, &children, 0);
  if (value.IsObject() && GFx_AS3_IsXMLObject(value.object)) {
    XML *child = value.object;
    if (SetParent(child, vm)) {
      XmlPtr hold(child, true);
      children.Push(hold.ptr);
    }
  } else if (value.IsObject() && GFx_AS3_IsXMLListObject(value.object)) {
    XMLList *list = static_cast<XMLList *>(value.object);
    const size_t count = list->children.size;
    for (size_t i = 0; i < count; i++)
      if (!SetParent(list->children.data[i], vm))
        return;
    Scaleform_ArrayBase_op_assign_2(&children, &list->children);
  } else {
    StringRef txt(reinterpret_cast<StringNode *>(vm->strings->nodes + 0x40));
    if (value.AS3_Value_Convert2String(txt)) {
      Traits *type = traits;
      Heap *heap = type->vm->heap;
      void *storage = heap->ops->Alloc(heap, sizeof(XMLText), 0);
      XML *node = storage ? new (storage) XMLText(type, txt, this) : 0;
      XmlPtr hold(node, false);
      children.Push(hold.ptr);
    }
  }
}
} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14219deb0

// @f4 0x14219e300
// Scaleform::GFx::AS3::XMLParser::SetNodeKind   as3_obj_xml.cpp:152
namespace f4m_14219e310 {
namespace Scaleform {

typedef unsigned __int64 UPInt;
struct ArrayDefaultPolicy { UPInt Capacity; };
class MemoryHeap;
class StringBuffer;
template<class T, int Stat> struct AllocatorDH;

template<class T>
class Pickable
{
public:
    explicit Pickable(T* p) : pV(p) {}
    T* GetPtr() const { return pV; }

private:
    T* pV;
};

template<class T, class Allocator, class Policy>
class ArrayDataBase
{
public:
    void ResizeNoConstruct(const void* heap, UPInt size);

    T* Data;
    UPInt Size;
    Policy SizePolicy;
};

template<class T, class Allocator, class Policy>
class ArrayDataDH : public ArrayDataBase<T, Allocator, Policy>
{
public:
    void PushBack(const T& value)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        new (this->Data + this->Size - 1) T(value);
    }

    const MemoryHeap* pHeap;
};

template<class T, int Stat, class Policy>
class ArrayDH
{
public:
    void PushBack(const T& value) { Data.PushBack(value); }

private:
    ArrayDataDH<T, AllocatorDH<T, Stat>, Policy> Data;
};

template<class T, int Stat, class Policy>
class ArrayDH_POD
{
    T* Data;
    UPInt Size;
    Policy SizePolicy;
    const MemoryHeap* pHeap;
};

namespace GFx {

class ASStringManager;

struct ASStringNode
{
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount;
    unsigned HashFlags;
    unsigned Size;
};

class ASConstString
{
public:
    ASConstString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASConstString() { pNode->Release(); }

    ASStringNode* TruncateWhitespaceNode() const;
    bool IsEmpty() const { return pNode->Size == 0; }

protected:
    ASStringNode* pNode;
};

class ASString : public ASConstString
{
public:
    ASString(ASStringNode* node) : ASConstString(node) {}

    ASString TruncateWhitespace() const { return ASString(TruncateWhitespaceNode()); }
    void Clear();

    ASString& operator=(const ASString& other)
    {
        AssignNode(other.pNode);
        return *this;
    }

private:
    void AssignNode(ASStringNode* node)
    {
        node->AddRef();
        pNode->Release();
        pNode = node;
    }
};

namespace AS3 {

template<int Stat> class RefCountCollector;
class Value;
class Traits;
class Multiname;
class CheckResult;
class AbsoluteIndex;
class GlobalSlotIndex;
class PropRef;
class SlotInfo;
class NamespaceArray;
namespace Instances { namespace fl { class XML; class XMLList; class Namespace; } }

template<int Stat>
class RefCountBaseGC
{
public:
    typedef void (*GcOpFunction)(RefCountCollector<Stat>*, const RefCountBaseGC**);

    virtual void ForEachChild_GC(RefCountCollector<Stat>* prcc, GcOpFunction op) const;
    virtual ~RefCountBaseGC();

    void AddRef_Unsafe() const
    {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }

    void Release() const
    {
        if (RefCount & 0x3fffff) {
            --RefCount;
            ReleaseInternal();
        }
    }

protected:
    virtual void Finalize_GC();

private:
    void ReleaseInternal() const;

    UPInt CollectorAndFlags;   // tagged collector pointer
    RefCountBaseGC* pNext;
    RefCountBaseGC* pPrev;
    mutable unsigned RefCount; // count and collector flags share this word
};

template<class T>
class SPtr
{
public:
    template<class U>
    SPtr(const Pickable<U>& v) : pObject(v.GetPtr()) {}

    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef_Unsafe();
    }

    ~SPtr()
    {
        if (pObject) {
            UPInt bits = reinterpret_cast<UPInt>(pObject);
            if (bits & 1)
                pObject = reinterpret_cast<T*>(bits - 1);
            else
                pObject->Release();
        }
    }

    SPtr& operator=(const SPtr& other)
    {
        if (&other != this) {
            if (other.pObject)
                other.pObject->AddRef_Unsafe();
            if (pObject) {
                UPInt bits = reinterpret_cast<UPInt>(pObject);
                if (bits & 1)
                    pObject = reinterpret_cast<T*>(bits - 1);
                else
                    pObject->Release();
            }
            pObject = other.pObject;
        }
        return *this;
    }

    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }

private:
    T* pObject;
};

class Object : public RefCountBaseGC<328>
{
public:
    enum Attribute;
    class UserDataHolder;

    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
    virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
    virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
    virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
    virtual CheckResult DeleteProperty(const Multiname& prop_name);
    virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
    virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
    virtual void AS3Constructor(unsigned argc, const Value* argv);
    virtual void Construct(Value& result, unsigned argc, const Value* argv, bool extCall);
    virtual void UnknownVirtual68();   // slot name not known
    virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v, Attribute a);
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
    virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
    virtual PropRef FindDynamicSlot(const Multiname& mn);
    virtual const SlotInfo* InitializeOnDemand(const SlotInfo* si, const ASString& name, const Instances::fl::Namespace& ns, UPInt& index);
    virtual void UnknownVirtualA0();   // slot name not known

private:
    // Inferred from the instance constructor, property lookup and SetUserData.
    Traits* pTraits;
    void* pDynamicAttributeTable;
    UserDataHolder* pUserData;
};

class Instance : public Object {};

class Class : public Object
{
    UPInt uiUnknown40;   // meaning unknown
    UPInt uiUnknown48;   // meaning unknown
};

class Traits
{
};

namespace Instances { namespace fl {

class Namespace;

class XML : public Instance
{
public:
    enum Kind { kNone, kElement, kText, kComment, kInstruction, kAttr };   // values above kElement guessed

    virtual void AddInScopeNamespace(const Namespace& ns);
    virtual void AppendChild(const SPtr<XML>& child);
    virtual CheckResult AppendChild(const Value& child);
    virtual void UnknownVirtualC0();   // slot name not known
    virtual void ToXMLString(StringBuffer& buf, long ident, const NamespaceArray* ns, const NamespaceArray* parent_ns);
    virtual Kind GetKind() const;
};

class XMLText : public XML {};

} }

namespace Classes { namespace fl {

class XML : public Class
{
public:
    // Settings of the XML class object; offsets from this function, names from the AS3 XML class properties.
    bool ignoreComments;                  // at 0x50 (guess)
    bool ignoreProcessingInstructions;    // at 0x51 (guess)
    bool ignoreWhitespace;                // at 0x52
};

} }

namespace InstanceTraits {

class Traits : public AS3::Traits {};

namespace fl {

class XML : public Traits
{
public:
    Pickable<Instances::fl::XMLText> MakeInstanceText(Traits& t, const ASString& data, Instances::fl::XML* parent);
};

} }

}

}

}

struct XML_ParserStruct;

// Traits::GetConstructor (not bound in the symbol map).
Scaleform::GFx::AS3::Class& AS3_Traits_GetConstructor(Scaleform::GFx::AS3::Traits& tr);

namespace Scaleform { namespace GFx { namespace AS3 {

class XMLParser
{
public:
    enum Kind { kNone, kElement, kText };   // names guessed; kText = 2 from this function

private:
    void SetNodeKind(Kind k);

    const char NsSep;
    Kind NodeKind;
    InstanceTraits::fl::XML& ITr;
    XML_ParserStruct* Parser;
    SPtr<Instances::fl::XML> pCurrElem;
    ArrayDH<SPtr<Instances::fl::XML>, 2, ArrayDefaultPolicy> RootElements;
    ASString Text;
    ArrayDH_POD<Kind, 2, ArrayDefaultPolicy> KindStack;
};

// src: PC_PDB_2019 0x14219e310
void XMLParser::SetNodeKind(Kind k)
{
    if (NodeKind == k)
        return;

    if (NodeKind == kText)
    {
        if (static_cast<Classes::fl::XML&>(AS3_Traits_GetConstructor(ITr)).ignoreWhitespace)
            Text = Text.TruncateWhitespace();

        if (!Text.IsEmpty())
        {
            SPtr<Instances::fl::XML> ptr_el = ITr.MakeInstanceText(ITr, Text, pCurrElem.GetPtr());
            if (pCurrElem.GetPtr() && pCurrElem->GetKind() == Instances::fl::XML::kElement)
                pCurrElem->AppendChild(ptr_el);
            else
            {
                RootElements.PushBack(ptr_el);
                pCurrElem = ptr_el;
            }
            Text.Clear();
        }
    }

    NodeKind = k;
}

} } }
}   // namespace f4m_14219e310

// @f4 0x14219e5c0
// Scaleform::GFx::AS3::Instances::fl::XML::SetProperty   as3_obj_xml.cpp:4552
namespace f4m_14219e5d0 {
namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;
};

class ASString {
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class Value;

class VM {
public:
    enum ErrorID {
        eWriteSealedError = 1087
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);

        ErrorID ID;
        ASString Message;
    };

    void ThrowUninitializedError(const Error& e);
};

class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }

    bool Result;
};

class Multiname;

CheckResult GetVectorInd(const Multiname& mn, unsigned long& ind);

class Traits {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    VM* pVM;

    VM& GetVM() const { return *pVM; }
};

namespace Instances {
namespace fl {

class Object {
public:
    virtual ~Object();
    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    Traits* pTraits;

    VM& GetVM() const { return pTraits->GetVM(); }
};

class XML : public Object {
public:
    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
};

// src: PC_PDB_2019 0x14219e5d0
CheckResult XML::SetProperty(const Multiname& prop_name, const Value& value) {
    unsigned long ind;
    if (GetVectorInd(prop_name, ind)) {
        VM& vm = GetVM();
        vm.ThrowUninitializedError(VM::Error(VM::eWriteSealedError, vm));
        return false;
    }
    return false;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14219e5d0

// @f4 0x1421a1f70
// Scaleform::GFx::AS3::Instances::fl::Array::ToLocaleStringInternal   as3_obj_array.cpp:1884
namespace f4m_1421a1f80 {
namespace Scaleform {
class MemoryHeap;
class StringBuffer {
public:
  char *pData;
  size_t Size, BufferSize, GrowSize;
  bool LengthIsSize;
  MemoryHeap *pHeap;
  const char *ToCStr() const { return pData ? pData : ""; }
  size_t GetSize() const { return Size; }
  StringBuffer(MemoryHeap *);
  ~StringBuffer();
  void AppendString(const char *, __int64 = -1);
};
namespace GFx {
struct ASStringNode {
  const char *pData;
  void *pManager;
  ASStringNode *pNext;
  unsigned RefCount, HashFlags, Size;
  void ReleaseNode();
};
class ASString {
public:
  ASStringNode *pNode;
  ASString(ASStringNode *node) : pNode(node) { ++pNode->RefCount; }
  ASString(const ASString &other) : pNode(other.pNode) { ++pNode->RefCount; }
  ~ASString() {
    ASStringNode *n = pNode;
    if (!--n->RefCount)
      n->ReleaseNode();
  }
};
class ASStringManager {
public:
  ASStringNode *CreateConstStringNode(const char *, size_t, unsigned long);
  ASStringNode *CreateStringNode(const char *, size_t);
};
namespace AS3 {
extern void AS3_Value_ReleaseInternal(void *);
extern void AS3_RefCountBaseGC_ReleaseInternal(void *);
class Value;
extern void AS3_Value_ctor_3(Value *, const ASString &);
class Value {
public:
  unsigned Flags;
  void *Bonus;
  ASStringNode *object;
  void *extra;
  Value() : Flags(0), Bonus(0) {}
  Value(const ASString &s) { AS3_Value_ctor_3(this, s); }

private:
  void ReleaseWeakRef();

public:
  enum ValueKind { Uninitialized, LastPrimitive = 9 };
  ValueKind Kind() const { return (ValueKind)(Flags & 31); }
  ~Value() {
    if (Kind() > LastPrimitive) {
      if (static_cast<unsigned char>(Flags >> 9) & 1)
        ReleaseWeakRef();
      else
        AS3_Value_ReleaseInternal(this);
    }
  }
  bool NullOrUndefined() const {
    unsigned kind = Flags & 31;
    return !kind || ((kind - 12 <= 3 || kind == 10) && !object);
  }
};
namespace Instances {
namespace fl {
class Namespace {
public:
  char gcState[32];
  unsigned RefCount;
  void Release() {
    if (!(reinterpret_cast<size_t>(this) & 1) && (RefCount & 0x3fffff)) {
      --RefCount;
      AS3_RefCountBaseGC_ReleaseInternal(this);
    }
  }
};
} // namespace fl
} // namespace Instances
struct NamespacePtr {
  Instances::fl::Namespace *ptr;
  ~NamespacePtr() {
    if (ptr)
      ptr->Release();
  }
};
class Multiname {
  unsigned Kind;
  NamespacePtr Obj;
  Value Name;

public:
  Multiname(Instances::fl::Namespace &, const Value &);
};
class StringManager {
public:
  char strings[520];
  ASStringManager *manager;
  ASStringManager &GetManager() const { return *manager; }
};
class VM {
public:
  char beforeStrings[16];
  StringManager *strings;
  StringManager &GetStringManager() const { return *strings; }
  char state[24];
  MemoryHeap *heap;
  char internals[0x1a8 - 0x38];
  Instances::fl::Namespace *publicNamespace;
};
class CheckResult {
public:
  bool Result;
  ~CheckResult() {}
};
extern CheckResult ExecutePropertyUnsafe(VM &, const Multiname &, const Value &,
                                         Value &, unsigned, const Value *);
extern ASString AsString(const Value &, StringManager &);
extern __int64 Scaleform_HashSetBase_findIndexAlt(const void *, const size_t &);
struct SparseArray {
  size_t Length, ValueHLowInd, ValueHHighInd;
  Value DefaultValue;
  struct {
    Value *data;
    size_t size;
    size_t capacity;
    void *policy;
  } ValueA;
  struct Node {
    size_t key;
    Value value;
    char metadata[16];
  };
  struct Table {
    char header[32];
    Node entries[1];
  };
  struct {
    Table *table;
    void *heap;
  } ValueH;
  const Value &Get(size_t index) const {
    if (index < ValueA.size)
      return ValueA.data[index];
    if (index >= ValueHLowInd && index <= ValueHHighInd) {
      __int64 slot = Scaleform_HashSetBase_findIndexAlt(&ValueH, index);
      if (slot >= 0) {
        Node *n = &ValueH.table->entries[slot];
        if (n) {
          const Value *v = &n->value;
          if (v)
            return *v;
        }
      }
    }
    return DefaultValue;
  }
};
namespace Instances {
namespace fl {
class Array {
  char objectData[40];
  struct Traits {
    char state[128];
    VM *vm;
  } *traits;
  char instanceData[16];
  SparseArray SA;
  VM &GetVM() const { return *traits->vm; }

protected:
  ASString ToLocaleStringInternal() const;
};
// src: PC_PDB_2019 0x1421a1f80
ASString Array::ToLocaleStringInternal() const {
  StringBuffer buff(GetVM().heap);
  for (size_t i = 0; i < SA.Length; ++i) {
    if (i)
      buff.AppendString(",");
    const Value &value = SA.Get(i);
    if (value.NullOrUndefined())
      continue;
    Multiname prop_name(
        *GetVM().publicNamespace,
        Value(ASString(
            GetVM().GetStringManager().GetManager().CreateConstStringNode(
                "toLocaleString", 14, 0))));
    Value r;
    if (!ExecutePropertyUnsafe(GetVM(), prop_name, value, r, 0, 0).Result)
      break;
    if (r.Kind() == 10)
      buff.AppendString(ASString(r.object).pNode->pData);
    else
      buff.AppendString(AsString(r, GetVM().GetStringManager()).pNode->pData);
  }
  return ASString(GetVM().GetStringManager().GetManager().CreateStringNode(
      buff.ToCStr(), buff.GetSize()));
}
} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421a1f80

// @f4 0x1421a2300
// Scaleform::GFx::AS3::Instances::fl::RegExp::ToString   as3_obj_regexp.cpp:353
namespace f4m_1421a2310 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            enum
            {
                Size_Mask = 0x7FFFFFFF
            };

            UPInt GetSize() const { return Size & ((UPInt)0x7FFFFFFFFFFFFFFF); }
            void Release()
            {
                if (_InterlockedDecrement(reinterpret_cast<long*>(&RefCount)) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        String(const wchar_t* data);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)((UPInt)pData & ~(UPInt)3); }
        const char* ToCStr() const { return GetData()->Data; }
        UPInt GetSize() const { return GetData()->GetSize(); }

        DataDesc* pData;
    };

    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C& robj) : pObject(&robj) {}
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        operator C*() const { return pObject; }

        C* pObject;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASString& operator=(const ASString& src)
            {
                src.pNode->AddRef();
                pNode->Release();
                pNode = src.pNode;
                return *this;
            }
            ASString operator+(const ASString& src) const;

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            __forceinline ASString CreateEmptyString() { return ASString(&EmptyStringNode); }
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            __forceinline ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0) { return ASString(CreateConstStringNode(pstr, length, stringFlags)); }
            __forceinline ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            __forceinline ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
            __forceinline ASString CreateString(const String& str) { return CreateString(str.ToCStr(), str.GetSize()); }

            void* unk00[8];
            ASStringNode EmptyStringNode;
        };

        namespace AS3
        {
            class StringManager
            {
            public:
                __forceinline ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                __forceinline ASString CreateEmptyString() { return pStringManager->CreateEmptyString(); }
                __forceinline ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }
                __forceinline ASString CreateString(const String& str) { return pStringManager->CreateString(str); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }

                void* unk00[2];
                StringManager& StringManagerRef;
            };

            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                void* unk00[16];
                VM* pVM;
            };

            namespace Instances
            {
                namespace fl
                {
                    // stand-in: only the traits and the pattern are reached here
                    class RegExp
                    {
                    public:
                        VM& GetVM() const { return pTraits->GetVM(); }
                        ASString ToString();
                        __forceinline ASString GetSourceString()
                        {
                            ASString pattern = GetVM().GetStringManager().CreateEmptyString();
                            sourceGet(pattern);
                            return pattern;
                        }
                        __forceinline void sourceGet(ASString& result) { result = GetVM().GetStringManager().CreateString(Pattern); }

                    protected:
                        ASString optionFlagsGet();

                    public:
                        void* unk00[5];
                        Traits* pTraits;
                        void* unk30[4];
                        String Pattern;
                    };

                    // src: PC_PDB_2019 0x1421a2310
                    ASString RegExp::ToString()
                    {
                        StringManager& sm = GetVM().GetStringManager();
                        return sm.CreateConstString("/") + GetSourceString() + sm.CreateConstString("/") + optionFlagsGet();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421a2310

// @f4 0x1421a47d0
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::decodeURIComponent   as3_obj_global.cpp:589
namespace f4m_1421a47e0 {
// src: PC_PDB_2019 0x1421a47e0
// GlobalObjectCPP::decodeURIComponent (Scaleform/GFx/AS3/Obj/AS3_Obj_All.cpp): unescapes a URI component; a
// malformed one throws URIError 1052.

namespace Scaleform {
class MemoryHeap;
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

typedef unsigned __int64 UPInt;

// src: Scaleform SDK (MemoryHeap, Free is virtual slot 12)
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual bool ArenaIsEmpty();
    virtual MemoryHeap* CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(UPInt size, const void* info);
    virtual void* Alloc(UPInt size, UPInt align, const void* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
};

// src: Scaleform SDK (Memory)
class Memory
{
public:
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

// src: Scaleform SDK (String: the data pointer carries the heap type in its low two bits)
class String
{
public:
    struct DataDesc
    {
        static const UPInt Size_Mask = 0x7FFFFFFFFFFFFFFFull;

        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                Memory::Free(this);
        }
        UPInt GetSize() const { return Size & Size_Mask; }

        UPInt Size;
        volatile long RefCount;
        char Data[1];
    };

    String();
    ~String() { GetData()->Release(); }

    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }
    const char* ToCStr() const { return GetData()->Data; }
    UPInt GetSize() const { return GetData()->GetSize(); }

    union
    {
        DataDesc* pData;
        UPInt HeapTypeBits;
    };
};

namespace GFx {

// src: Scaleform SDK (ASStringNode)
struct ASStringNode
{
    void ReleaseNode();
    void AddRef() { RefCount++; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;              // 00
    void* pManager;                 // 08
    ASStringNode* pNextAlloc;       // 10
    int RefCount;                   // 18
    unsigned HashFlags;             // 1C
    unsigned Size;                  // 20
};

// src: Scaleform SDK (ASString)
class ASString
{
public:
    ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASString& operator=(const ASString& s)
    {
        s.pNode->AddRef();
        pNode->Release();
        pNode = s.pNode;
        return *this;
    }

    const char* ToCStr() const { return pNode->pData; }
    UPInt GetSize() const { return pNode->Size; }

    ASStringNode* pNode;
};

// src: Scaleform SDK (ASStringManager)
class ASStringManager
{
public:
    ASStringNode* CreateStringNode(const char* pstr, UPInt length);
    __forceinline ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
};

namespace ASUtils { namespace AS3 {
bool Unescape(const char* str, UPInt len, String& result, bool isURIComponent);
} }

namespace AS3 {

// src: Scaleform SDK (AS3 StringManager: the builtin-string table over the GFx string manager)
class StringManager
{
public:
    __forceinline ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }

    char m_builtins[0x208];             // 000
    ASStringManager* pStringManager;    // 208
};

class VM
{
public:
    enum ErrorID
    {
        eInvalidURIError = 1052
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        int ID;
        ASString Message;
    };

    StringManager& GetStringManager() { return *StringManagerRef; }
    void ThrowURIError(const Error& e);

    char m_pad00[0x10];
    StringManager* StringManagerRef;    // 10
};

// src: Scaleform SDK (Traits, reduced)
class Traits
{
public:
    char m_pad00[0x80];
    VM* pVM;                            // 80
};

namespace Instances {
namespace fl {

// src: PC_PDB_2019 (GlobalObjectCPP, reduced: the traits pointer of its Object base)
class GlobalObjectCPP
{
public:
    VM& GetVM() const { return *pTraits->pVM; }
    void decodeURIComponent(ASString& result, const ASString& uri);

    char m_pad00[0x28];
    Traits* pTraits;                    // 28
};

void GlobalObjectCPP::decodeURIComponent(ASString& result, const ASString& uri)
{
    String unescapedStr;
    if (!ASUtils::AS3::Unescape(uri.ToCStr(), uri.GetSize(), unescapedStr, true))
    {
        VM& vm = GetVM();
        vm.ThrowURIError(VM::Error(VM::eInvalidURIError, vm));
        return;
    }
    result = GetVM().GetStringManager().CreateString(unescapedStr.ToCStr(), unescapedStr.GetSize());
}

}
}
}
}
}
}   // namespace f4m_1421a47e0

// @f4 0x1421a4b10
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::encodeURI   as3_obj_global.cpp:604
namespace f4m_1421a4b20 {
// src: PC_PDB_2019 0x1421a4b20

namespace Scaleform {

class MemoryHeap {
public:
    virtual void vf00() = 0;
    virtual void vf01() = 0;
    virtual void vf02() = 0;
    virtual void vf03() = 0;
    virtual void vf04() = 0;
    virtual void vf05() = 0;
    virtual void vf06() = 0;
    virtual void vf07() = 0;
    virtual void vf08() = 0;
    virtual void vf09() = 0;
    virtual void vf10() = 0;
    virtual void vf11() = 0;
    virtual void vf12() = 0;
    virtual void vf13() = 0;
    virtual void vf14() = 0;
    virtual void vf15() = 0;
    virtual void vf16() = 0;
    virtual void vf17() = 0;
    virtual void vf18() = 0;
    virtual void vf19() = 0;
    virtual void vf20() = 0;
    virtual void vf21() = 0;
    virtual void vf22() = 0;
    virtual void vf23() = 0;
    virtual void vf24() = 0;
    virtual void vf25() = 0;
    virtual void vf26() = 0;
    virtual void vf27() = 0;
    virtual void vf28() = 0;
    virtual void vf29() = 0;
    virtual void vf30() = 0;
    virtual void vf31() = 0;
    virtual void vf32() = 0;
    virtual void vf33() = 0;
    virtual void vf34() = 0;
    virtual void vf35() = 0;
    virtual void vf36() = 0;
    virtual void vf37() = 0;
    virtual void vf38() = 0;
    virtual void vf39() = 0;
    virtual void vf40() = 0;
    virtual void vf41() = 0;
    virtual void vf42() = 0;
    virtual void vf43() = 0;
    virtual void vf44() = 0;
    virtual void vf45() = 0;
    virtual void vf46() = 0;
    virtual void vf47() = 0;
    virtual void vf48() = 0;
    virtual MemoryHeap* GetHeapByAddress(const void*) = 0;
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class String {
protected:
    struct DataDesc {
        unsigned __int64 Size;
        volatile long RefCount;
        char Data[1];
        unsigned __int64 GetSize() const { return Size & 0x7fffffffffffffffULL; }
    };
    union {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
public:
    const char* GetChars() const {
        return (const char*)((uintptr_t)pData & ~(uintptr_t)3) + 0xc;
    }
    unsigned __int64 GetLength() const {
        const DataDesc* d = (const DataDesc*)((uintptr_t)pData & ~(uintptr_t)3);
        return d->Size & 0x7fffffffffffffffULL;
    }
    String() throw();
    ~String() {
        DataDesc* d = (DataDesc*)((uintptr_t)pData & ~(uintptr_t)3);
        if (_InterlockedDecrement(&d->RefCount) == 0) {
            void* alloc = Scaleform_Memory_pGlobalHeap;
            void** vt = *(void***)alloc;
            ((void (*)(void*, void*))vt[0x60 / 8])(alloc, d);
        }
    }
};

namespace GFx {

struct ASStringManager;

struct ASStringNode {
    const char* pData;           // +0x00
    ASStringManager* pManager;   // +0x08
    ASStringNode* pLower;        // +0x10
    unsigned int RefCount;       // +0x18
    unsigned int HashFlags;      // +0x1c
    unsigned int Size;           // +0x20

    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;
    ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString& operator=(const ASString& other) {
        ASStringNode* n = other.pNode;
        n->AddRef();
        ASStringNode* old = pNode;
        if (--old->RefCount == 0) old->ReleaseNode();
        pNode = n;
        return *this;
    }
    ~ASString() { pNode->Release(); }
};

struct ASStringManager {
    ASStringNode* CreateStringNode(const char* chars, size_t length);
};

namespace ASUtils {
namespace AS3 {
void EncodeURI(const char* uri, size_t length, String& result, bool encodeReserved);
}
}

namespace AS3 {
namespace Instances {
namespace fl {

class GlobalObjectCPP {
public:
    char pad_00[0x28];
    void* pTraits;

    void encodeURI(ASString& result, const ASString& uri);
};

// src: PC_PDB_2019 0x1421a4b20
void GlobalObjectCPP::encodeURI(ASString& result, const ASString& uri)
{
    String encodedStr;
    ASUtils::AS3::EncodeURI(uri.pNode->pData, uri.pNode->Size, encodedStr, false);

    void* obj1 = *(void**)((char*)pTraits + 0x80);
    void* obj2 = *(void**)((char*)obj1 + 0x10);
    ASStringManager* manager = *(ASStringManager**)((char*)obj2 + 0x208);

    ASString tmp(manager->CreateStringNode(encodedStr.GetChars(), encodedStr.GetLength()));
    result = tmp;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421a4b20

// @f4 0x1421a4ca0
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::escape   as3_obj_global.cpp:676
namespace f4m_1421a4cb0 {
// src: PC_PDB_2019 0x1421a4cb0 (function name, class names)
// src: PDB 1.10.155 (members, parameter, local and helper names, layouts, base classes, enum values, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (slot Free)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unknownVirtual008();
        virtual void unknownVirtual010();
        virtual void unknownVirtual018();
        virtual void unknownVirtual020();
        virtual void unknownVirtual028();
        virtual void unknownVirtual030();
        virtual void unknownVirtual038();
        virtual void unknownVirtual040();
        virtual void unknownVirtual048();
        virtual void unknownVirtual050();
        virtual void unknownVirtual058();
        virtual void Free(void* p) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (members, DataDesc with members, Release, GetSize; constructor, destructor, GetData, ToCStr, GetSize)
    class String
    {
    public:
        struct DataDesc
        {
            unsigned __int64 GetSize() const { return Size & 0x7fffffffffffffffull; }
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                {
                    Scaleform_Memory_pGlobalHeap->Free(this);
                }
            }

            unsigned __int64 Size;
            volatile long RefCount;
            char Data[1];
        };

        String();
        ~String() { GetData()->Release(); }

        // the low two bits of the pointer carry the heap type
        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(reinterpret_cast<unsigned __int64>(pData) & ~3ull); }
        const char* ToCStr() const { return GetData()->Data; }
        unsigned __int64 GetSize() const { return GetData()->GetSize(); }

        DataDesc* pData;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void ReleaseNode();
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            const char* pData;
            uint8_t unknown008[0x10];
            unsigned long RefCount;
            uint8_t unknown01c[0x4];
            unsigned int Size;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, ToCStr, GetSize)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            const char* ToCStr() const { return pNode->pData; }
            unsigned int GetSize() const { return pNode->Size; }
        };

        // src: PDB 1.10.155 (base, constructor, destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node)
            {
                pNode = node;
                pNode->AddRef();
            }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (member, GetEmptyStringNode, CreateStringNode, CreateString)
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
            ASStringNode* CreateStringNode(const char* str, unsigned __int64 length);
            ASString CreateString(const char* str, unsigned __int64 length) { return ASString(CreateStringNode(str, length)); }

            uint8_t unknown000[0x40];
            ASStringNode EmptyStringNode;
        };

        // src: PDB 1.10.155 (members, CreateEmptyString, CreateString, GetBuiltin)
        template <class Kind, int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateEmptyString() const { return ASString(pStringManager->GetEmptyStringNode()); }
            ASString CreateString(const char* str, unsigned __int64 length) const
            {
                return pStringManager->CreateString(str, length);
            }
            const ASString& GetBuiltin(Kind kind) const { return static_cast<const ASString&>(Builtins[kind]); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace ASUtils
        {
            namespace AS3
            {
                void Escape(const char* str, unsigned __int64 length, String& escapedStr, bool flag);
            }
        }

        namespace AS3
        {
            // src: PDB 1.10.155 (enum values)
            enum BuiltinType
            {
                AS3Builtin_undefined = 1,
                AS3Builtin_null = 2
            };

            // src: PDB 1.10.155 (base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (member, constructor, destructor, conversion)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}

                operator bool() const { return Result; }

                bool Result;
            };

            class Object;

            // src: PDB 1.10.155 (members, KindType, unions, kind tests, Convert2String, Assign, operator=)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kString = 10,
                    kNamespace = 11,
                    kThunkClosure = 0x10
                };

                union V1U
                {
                    Object* VObj;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    V1U _1;
                    uint8_t unknown008[0x8];
                };

                union VU
                {
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                static bool IsUndefined(KindType kind) { return kind == kUndefined; }
                static bool IsString(KindType kind) { return kind == kString; }
                static bool IsObject(KindType kind) { return kind > kNamespace && kind < kThunkClosure; }

                bool IsNull() const
                {
                    KindType kind = GetKind();
                    return (IsObject(kind) || IsString(kind)) && value.VS._1.VObj == 0;
                }
                bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }

                CheckResult Convert2String(ASString& result) const;

                void Assign(const ASString& v);
                Value& operator=(const ASString& v)
                {
                    Assign(v);
                    return *this;
                }

                unsigned long Flags;
                uint8_t unknown004[0xc];
                VU value;
            };

            // src: PDB 1.10.155 (member, GetStringManager)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }

                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, operator*)
            template <class T>
            class SPtr
            {
            public:
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM, GetStringManager)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }
                StringManager& GetStringManager() const { return GetVM().GetStringManager(); }

                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base, escape)
                    class GlobalObjectCPP : public Object
                    {
                    public:
                        void escape(Value& result, unsigned int argc, const Value* const argv);
                    };

                    void GlobalObjectCPP::escape(Value& result, unsigned int argc, const Value* const argv)
                    {
                        // no argument gives "undefined", null or undefined give "null"
                        if (argc > 0)
                        {
                            const Value& arg = argv[0];
                            if (arg.IsNullOrUndefined())
                            {
                                result = GetVM().GetStringManager().GetBuiltin(AS3Builtin_null);
                            }
                            else
                            {
                                ASString s = GetStringManager().CreateEmptyString();
                                if (arg.Convert2String(s))
                                {
                                    String escapedStr;
                                    ASUtils::AS3::Escape(s.ToCStr(), s.GetSize(), escapedStr, false);
                                    result = GetVM().GetStringManager().CreateString(escapedStr.ToCStr(), escapedStr.GetSize());
                                }
                            }
                        }
                        else
                        {
                            result = GetVM().GetStringManager().GetBuiltin(AS3Builtin_undefined);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421a4cb0

// @f4 0x1421a5260
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::fscommand   as3_obj_global.cpp:873
namespace f4m_1421a5270 {
// Minimal private layouts; the shared headers do not define Scaleform types yet.
namespace Scaleform { namespace GFx {

struct ASStringNode {
    const char* pData;
    void*       pManager;
    void*       pLower;
    unsigned    RefCount;
    unsigned    Size;
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASString {
public:
    ASStringNode* pNode;
    ASString(ASStringNode* n) : pNode(n) { pNode->AddRef(); }
    ASString(const ASString& o) : pNode(o.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    const char* ToCStr() const { return pNode->pData; }
};

struct FSCommandHandler {
    virtual void unused0();
    virtual void Callback(void* movie, const char* command, const char* args) = 0;
};

struct MovieImpl {
    char             fill[0x230];
    FSCommandHandler* pFSCommandHandler;
};

struct MovieHolder { char fill[0x10]; MovieImpl* pMovie; };

struct StringManagerRef { ASStringNode* emptyNode; };

struct RootNode {
    char fill0[0x10];
    StringManagerRef* strings;
    char fill1[0x2d0 - 0x18];
    MovieHolder* holder;
};

struct VMRef { char fill[0x80]; RootNode* root; };

namespace AS3 {

struct Value {
    unsigned Flags;
    unsigned pad;
    char     bonus[8];
    ASStringNode* pNode;
    void*    extra;
};

}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

class GlobalObjectCPP {
public:
    char   fill[0x28];
    VMRef* pVM;
    void fscommand(Value& result, unsigned argc, const Value* const argv);
};

// src: PC_PDB_2019 0x1421a5270
void GlobalObjectCPP::fscommand(Value& result, unsigned argc, const Value* const argv)
{
    RootNode* root = pVM->root;
    MovieImpl* movie = root->holder->pMovie;
    FSCommandHandler* handler = movie->pFSCommandHandler;
    if (handler && argc != 0) {
        ASString command = argv[0].pNode;
        ASString args = argc > 1 ? ASString(argv[1].pNode)
                                 : ASString(pVM->root->strings->emptyNode);
        handler->Callback(movie, command.ToCStr(), args.ToCStr());
    }
}

}}}}}
}   // namespace f4m_1421a5270

// @f4 0x1421a5430
// Scaleform::GFx::AS3::Instances::fl::Domain::getClass   as3_obj_domain.cpp:90
namespace f4m_1421a5440 {
// src: PC_PDB_2019 0x1421a5440 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, constructor)
    class StringDataPtr
    {
    public:
        StringDataPtr(const char* pstr) : pStr(pstr), Size(pstr ? strlen(pstr) : 0) {}

        const char* pStr;
        unsigned __int64 Size;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (member)
        struct ASStringNode
        {
            const char* pData;
        };

        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, GetBuffer)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            const char* GetBuffer() const { return pNode->pData; }
        };

        class ASString : public ASConstString
        {
        };

        namespace AS3
        {
            class VM;
            class WeakProxy;
            class Object;
            class Class;
            class VMAppDomain;

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, destructor, operators, Release)
            template <class T>
            class SPtr
            {
            public:
                ~SPtr() { Release(); }

                T* operator->() const { return pObject; }
                T& operator*() const { return *pObject; }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                T* pObject;
            };

            // src: PDB 1.10.155 (members, KindType, unions, kind helpers, SetNull, Assign, assignment, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kClassTraits = 9,
                    kObject = 12
                };

                union Extra
                {
                    WeakProxy* pWeakProxy;
                    uint8_t unknown000[0x8];
                };

                union V1U
                {
                    Object* VObj;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    V1U _1;
                    uint8_t unknown008[0x8];
                };

                union VU
                {
                    VU(Object* v) { VS._1.VObj = v; }

                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                ~Value() { Release(); }

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                void SetKind(KindType v) { Flags = (Flags & ~0x1fu) | static_cast<unsigned long>(v); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

                void SetNull()
                {
                    Release();
                    SetKind(kObject);
                    value = (Object*)0;
                }

                void Assign(Class* v);
                Value& operator=(Class* v)
                {
                    Assign(v);
                    return *this;
                }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            AS3_Value_ReleaseInternal();
                        }
                    }
                }

                void AS3_Value_ReleaseInternal();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                VU value;

            private:
                void ReleaseWeakRef();
            };

            namespace Abc
            {
                // src: PDB 1.10.155 (enum value)
                enum MultinameKind
                {
                    MN_QName = 0
                };
            }

            // src: PDB 1.10.155 (members, constructor)
            class Multiname
            {
            public:
                Multiname(const VM& vm, const StringDataPtr& name);

                Abc::MultinameKind Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            // src: PDB 1.10.155 (base, members, GetVM, GetConstructor)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                Class& AS3_Traits_GetConstructor();   // Traits::GetConstructor (src: PDB 1.10.155)

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (base, member, GetInstanceTraits)
                class Traits : public AS3::Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                    uint8_t unknown088[0x40];
                    SPtr<InstanceTraits::Traits> ITraits;
                };
            }

            // src: PDB 1.10.155 (GetClassTrait)
            class VMAppDomain
            {
            public:
                ClassTraits::Traits** GetClassTrait(const Multiname& mn);
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };

                    // src: PDB 1.10.155 (base, member, getClass)
                    class Domain : public Object
                    {
                    public:
                        void getClass(Value& result, const ASString& name);

                        uint8_t unknown030[0x10];
                        SPtr<VMAppDomain> VMDomain;
                    };

                    void Domain::getClass(Value& result, const ASString& name)
                    {
                        // the class registered under the name in this domain, or null
                        ClassTraits::Traits** traits = VMDomain->GetClassTrait(Multiname(GetVM(), name.GetBuffer()));
                        result.SetNull();
                        if (traits != 0)
                        {
                            result = &(*traits)->GetInstanceTraits().AS3_Traits_GetConstructor();
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421a5440

// @f4 0x1421a56d0
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::getQualifiedClassName   as3_obj_global.cpp:944
namespace f4m_1421a56e0 {
// src: symbol map (?getQualifiedClassName@GlobalObjectCPP@fl@Instances@AS3@GFx@Scaleform@@QEAAXAEAVASString@56@AEBVValue@456@@Z)

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;
};

class ASString {
public:
    ~ASString() { pNode->Release(); }
    ASString& operator=(const ASString& other)
    {
        ASStringNode* node = other.pNode;
        node->AddRef();
        pNode->Release();
        pNode = node;
        return *this;
    }

    ASStringNode* pNode;
};

namespace AS3 {

class Value;
class VM;

class Traits {
public:
    enum QNameFormat { qnfWithColons, qnfWithDot };

    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual ASString GetQualifiedName(QNameFormat f) const;

    VM& GetVM() const { return *pVM; }

    char unk08[0x80 - 0x08];
    VM* pVM;   // 80
};

}
}
}

Scaleform::GFx::AS3::Traits& AS3_VM_GetInstanceTraits(Scaleform::GFx::AS3::VM& vm, const Scaleform::GFx::AS3::Value& v);

namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM {
public:
    Traits& GetValueTraits(const Value& v) { return AS3_VM_GetInstanceTraits(*this, v); }
};

namespace Instances {
namespace fl {

class GlobalObjectCPP {
public:
    VM& GetVM() const { return pTraits->GetVM(); }
    void getQualifiedClassName(ASString& result, const Value& value);

    char unk00[0x28];
    Traits* pTraits;   // 28
};

void GlobalObjectCPP::getQualifiedClassName(ASString& result, const Value& value)
{
    result = GetVM().GetValueTraits(value).GetQualifiedName(Traits::qnfWithColons);
}

}
}
}
}
}
}   // namespace f4m_1421a56e0

// @f4 0x1421a5ac0
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::isXMLName   as3_obj_global.cpp:728
namespace f4m_1421a5ad0 {
extern unsigned short Scaleform_UnicodeAlphaBits[], Scaleform_UnicodeDigitBits[];
namespace Scaleform {
namespace GFx {
struct ASStringNode {
  const char *pData;
  void *pManager, *pLower;
  unsigned RefCount, HashFlags, Size;
  void ReleaseNode();
};
class ASConstString {
public:
  ASStringNode *pNode;
  unsigned long GetCharAt(unsigned) const;
  unsigned GetLength() const;
};
class ASString : public ASConstString {
public:
  ASString(ASStringNode *const &n) {
    pNode = n;
    ++pNode->RefCount;
  }
  ~ASString() {
    ASStringNode *p = pNode;
    if (!--p->RefCount)
      p->ReleaseNode();
  }
};
namespace AS3 {
class CheckResult {
  bool ok;

public:
  CheckResult(bool b) : ok(b) {}
  operator bool() const { return ok; }
};
class Value {
public:
  unsigned Flags;
  void *bonus;
  void *obj;
  CheckResult Convert2String(ASString &) const;
  bool isNullOrUndefined() const {
    unsigned k = Flags & 31;
    return !k || ((k - 12 <= 3 || k == 10) && !obj);
  }
};
class VM {
public:
  char state[16];
  struct StringManager {
    char builtins[0x208];
    struct Nodes {
      char header[64];
      ASStringNode empty;
    } *nodes;
  } *strings;
  enum ErrorID { InvalidArgument = 1050 };
  struct Error {
    ErrorID id;
    ASString message;
    Error(ErrorID, VM &);
  };
  void AS3_VM_ThrowArgumentError(const Error &);
};
namespace Instances {
namespace fl {
class GlobalObjectCPP {
  char header[40];
  struct Traits {
    char header[128];
    VM *vm;
  } *traits;
  static int inTable(unsigned short ch, const unsigned short *table) {
    unsigned index = table[size_t(ch) >> 8];
    if (!index)
      return false;
    if (index == 1)
      return true;
    return (table[index + ((ch >> 4) & 15)] & (1u << (ch & 15))) != 0;
  }

public:
  void isXMLName(bool &, const Value &);
};
// src: PC_PDB_2019 0x1421a5ad0
void GlobalObjectCPP::isXMLName(bool &result, const Value &str) {
  if (str.isNullOrUndefined()) {
    result = false;
    return;
  }
  ASString name(&traits->vm->strings->nodes->empty);
  if (!str.Convert2String(name)) {
    VM &vm = *traits->vm;
    vm.AS3_VM_ThrowArgumentError(VM::Error(VM::InvalidArgument, vm));
  }
  if (!name.pNode->Size) {
    result = false;
    return;
  }
  unsigned short ch = (unsigned short)name.GetCharAt(0);
  if (!inTable(ch, Scaleform_UnicodeAlphaBits) && ch != '_') {
    result = false;
    return;
  }
  for (unsigned i = 1; i < name.GetLength(); ++i) {
    ch = (unsigned short)name.GetCharAt(i);
    if (!inTable(ch, Scaleform_UnicodeDigitBits) && !inTable(ch, Scaleform_UnicodeAlphaBits) &&
        ch != '-' && ch != '.' && ch != '_') {
      result = false;
      return;
    }
  }
  result = true;
}
} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421a5ad0

// @f4 0x1421a6330
// Scaleform::GFx::AS3::Instances::fl::Domain::loadBytes   as3_obj_domain.cpp:55
namespace f4m_1421a6340 {
// src: PC_PDB_2019 0x1421a6340
// Scaleform::GFx::AS3::Instances::fl::Domain::loadBytes

typedef unsigned __int64 UInt64;
typedef unsigned int UInt32;
typedef unsigned char UInt8;

namespace Scaleform {

class RefCountVImpl {
public:
    void Release() throw();
};

class MemoryHeap {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0;
    virtual void v03() = 0; virtual void v04() = 0; virtual void v05() = 0;
    virtual void v06() = 0; virtual void v07() = 0; virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void* AllocateStream(UInt64 size, UInt64 align) throw() = 0;
    virtual void v11() = 0;
    virtual void Deallocate(void* ptr) throw() = 0;
    virtual void v13() = 0;
    virtual void* AllocateGC(void* owner, UInt64 size, const UInt32* id) throw() = 0;
};

extern "C" { extern MemoryHeap* Scaleform_Memory_pGlobalHeap; }

class String {
    struct DataDesc {
        UInt64 Size;
        long RefCount;
        char Data[1];
    };
    union { DataDesc* pData; UInt64 HeapTypeBits; };
public:
    String(const char* text) throw();
    void operator=(const String& other) throw();
    ~String() throw() {
        DataDesc* block = reinterpret_cast<DataDesc*>(reinterpret_cast<UInt64>(pData) & ~static_cast<UInt64>(3));
        if (_InterlockedDecrement(&block->RefCount) == 0)
            Scaleform_Memory_pGlobalHeap->Deallocate(block);
    }
};

struct ArrayDefaultPolicy {};
template<class T, unsigned int N> struct AllocatorLH {};

template<class T, class A, class P> struct ArrayDataBase {
    T* Data;
    UInt64 Size;
    UInt64 Capacity;
    void Reserve(const void* src, UInt64 count) throw();
    void Clear() {
        UInt64 oldSize = Size;
        if (0 < oldSize) {
            if (0 < (Capacity >> 1))
                Reserve(this, 0);
        }
        Size = 0;
    }
};

template<class T, class A, class P> struct ArrayData : ArrayDataBase<T, A, P> {
    void Resize(UInt64 count) throw();
};

template<class T> class Ptr {
public:
    T* pObject;
    Ptr(T* p) throw() : pObject(p) {}
    ~Ptr() throw() { if (pObject) pObject->Release(); }
};

namespace GFx { namespace AS3 {

class Value {
public:
    UInt64 Flags;
    UInt64 Bonus;
    UInt64 value[2];
};

template<unsigned int N> class RefCountBaseGC {
    template<class T> friend class SPtr;
    void ReleaseInternal() const throw();
public:
    void* vtbl_;
    char pad_[0x20 - 8];
    unsigned int refCount_;
};

class VMAbcFile : public RefCountBaseGC<328> {};

template<class T> class SPtr {
public:
    T* pObject;
    SPtr() : pObject(0) {}
    ~SPtr() throw() {
        T* p = pObject;
        if (!p) return;
        if ((UInt64)p & 1) return;
        unsigned int refs = p->refCount_;
        if ((refs & 0x3fffff) != 0) {
            --refs;
            p->refCount_ = refs;
            p->ReleaseInternal();
        }
    }
};

class VMAppDomain {};

namespace Abc {

class File : public Scaleform::RefCountVImpl {
public:
    File() throw();
    char pad0_[0x10];
    UInt32 DataSize;
    char pad1_[4];
    Scaleform::String Source;
};

class Reader {
public:
    UInt64 size;
    const UInt8* data;
    Reader(UInt64 s, const UInt8* d) throw() : size(s), data(d) {}
    bool Read(File& file) throw();
};

} // namespace Abc

template<class T> class AutoPtr {
public:
    T* ptr;
    AutoPtr(T* p) throw() : ptr(p) {}
    ~AutoPtr() throw() { if (ptr) Scaleform_Memory_pGlobalHeap->Deallocate(ptr); }
    T* operator->() throw() { return ptr; }
};

class VM {
public:
    SPtr<VMAbcFile> LoadFile(const Ptr<Abc::File>& file, VMAppDomain& domain, bool flag) throw();
};

struct VMHolder {
    char pad_[0x80];
    VM* vm;
};

namespace Instances { namespace fl_utils {

class ByteArray {
public:
    char pad_[0x48];
    UInt32 Length;
    char pad1_[4];
    UInt8* DataPtr;
};

}} // namespace Instances::fl_utils

namespace Instances { namespace fl {

class Domain {
    char pad0_[0x28];
    VMHolder* holder_;
    char pad1_[0x10];
    VMAppDomain* VMDomain;
    Scaleform::String Path;
    Scaleform::ArrayData<UInt8, Scaleform::AllocatorLH<UInt8, 328>, Scaleform::ArrayDefaultPolicy> FileData;
public:
    void loadBytes(const Value& value, fl_utils::ByteArray* byteArray);
};

}} // namespace Instances::fl
}} // namespace GFx::AS3
} // namespace Scaleform

void Scaleform::GFx::AS3::Instances::fl::Domain::loadBytes(
    const Scaleform::GFx::AS3::Value& value,
    Scaleform::GFx::AS3::Instances::fl_utils::ByteArray* byteArray)
{
    UInt32 size = byteArray->Length;
    FileData.Resize(size);
    memcpy(FileData.Data, byteArray->DataPtr, size);

    void* rmem = Scaleform_Memory_pGlobalHeap->AllocateStream(0x10, 0);
    AutoPtr<Abc::Reader> reader(rmem ? new (rmem) Abc::Reader(size, FileData.Data) : 0);

    UInt32 id = 0x152;
    Abc::File* raw = static_cast<Abc::File*>(Scaleform_Memory_pGlobalHeap->AllocateGC(this, 0x170, &id));
    {
        Ptr<Abc::File> pfile(raw ? new (raw) Abc::File() : 0);

        {
            Scaleform::String source("ByteArray");
            pfile.pObject->Source = source;
        }
        pfile.pObject->DataSize = size;

        bool ok = reader->Read(*pfile.pObject);
        if (ok) {
            holder_->vm->LoadFile(pfile, *VMDomain, false);
        } else {
            FileData.Clear();
        }
    }
}
}   // namespace f4m_1421a6340

// @f4 0x1421a69e0
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::navigateToURL   as3_obj_global.cpp:833
namespace f4m_1421a69f0 {
// src: PC_PDB_2019 0x1421a69f0 (function name, class names)
// src: PDB 1.10.155 (members, parameter and local names, layouts, base classes, virtual slots, enum values, helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (slot Free)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unknownVirtual008();
        virtual void unknownVirtual010();
        virtual void unknownVirtual018();
        virtual void unknownVirtual020();
        virtual void unknownVirtual028();
        virtual void unknownVirtual030();
        virtual void unknownVirtual038();
        virtual void unknownVirtual040();
        virtual void unknownVirtual048();
        virtual void unknownVirtual050();
        virtual void unknownVirtual058();
        virtual void Free(void* p) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (members, DataDesc with members, Release, GetSize; constructor, destructor, GetData)
    class String
    {
    public:
        struct DataDesc
        {
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                {
                    Scaleform_Memory_pGlobalHeap->Free(this);
                }
            }

            unsigned __int64 Size;
            volatile long RefCount;
            char Data[1];
        };

        String(const char* text, unsigned __int64 length);
        ~String() { GetData()->Release(); }

        // the low two bits of the pointer carry the heap type
        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(reinterpret_cast<unsigned __int64>(pData) & ~3ull); }

        DataDesc* pData;
    };

    // src: PDB 1.10.155 (class)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();

        void Scaleform_RefCountImpl_Release();   // RefCountImpl::Release (src: PDB 1.10.155)

        int RefCount;
    };

    template <class T, int Group> class RefCountBase;

    template <class T> class Ptr;

    namespace GFx
    {
        class Movie;
        class State;
        class LogState;
        class UrlNavigator;
    }

    // src: PDB 1.10.155 (base)
    template <>
    class RefCountBase<GFx::Movie, 327> : public RefCountImpl
    {
    };

    // src: PDB 1.10.155 (base)
    template <>
    class RefCountBase<GFx::State, 2> : public RefCountImpl
    {
    };

    // src: PDB 1.10.155 (member, constructor, destructor, conversion)
    template <>
    class Ptr<GFx::LogState>
    {
    public:
        ~Ptr();

        operator GFx::LogState*() const { return pObject; }

        GFx::LogState* pObject;
    };

    // src: PDB 1.10.155 (member, constructor, destructor, conversion)
    template <>
    class Ptr<GFx::UrlNavigator>
    {
    public:
        Ptr(GFx::UrlNavigator& object) : pObject(&object) {}
        ~Ptr();

        operator GFx::UrlNavigator*() const { return pObject; }

        GFx::UrlNavigator* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (base, member, StateType values)
        class State : public RefCountBase<State, 2>
        {
        public:
            enum StateType
            {
                State_UrlNavigator = 0x24
            };

            StateType SType;
        };

        template <class T> class LogBase;

        // src: PDB 1.10.155 (LogWarning)
        template <>
        class LogBase<LogState>
        {
        public:
            void LogWarning(const char* format, ...) const;
        };

        // src: PDB 1.10.155 (bases, member)
        class LogState : public State, public LogBase<LogState>
        {
        public:
            void* pLog;
        };

        // src: PDB 1.10.155 (base, slots)
        class UrlNavigator : public State
        {
        public:
            virtual void NavigateToUrl(const String& url) = 0;
        };

        // src: PDB 1.10.155 (class)
        class FileTypeConstants
        {
        };

        // src: PDB 1.10.155 (base, slots, GetLogState, GetUrlNavigator)
        class StateBag : public FileTypeConstants
        {
        public:
            virtual StateBag* GetStateBagImpl() const;
            virtual ~StateBag();
            virtual void SetState(State::StateType which, State* entry);
            virtual State* GetStateAddRef(State::StateType which) const;

            Ptr<LogState> GetLogState() const;
            Ptr<UrlNavigator> GetUrlNavigator() const
            {
                return *static_cast<UrlNavigator*>(GetStateAddRef(State::State_UrlNavigator));
            }
        };

        // src: PDB 1.10.155 (bases)
        class Movie : public RefCountBase<Movie, 327>, public StateBag
        {
        };

        // src: PDB 1.10.155 (base)
        class MovieImpl : public Movie
        {
        };

        // src: PDB 1.10.155 (member, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        // src: PDB 1.10.155 (members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void ReleaseNode();
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            const char* pData;
            uint8_t unknown008[0x10];
            unsigned long RefCount;
            uint8_t unknown01c[0x4];
            unsigned int Size;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, ToCStr, GetSize)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            const char* ToCStr() const { return pNode->pData; }
            unsigned int GetSize() const { return pNode->Size; }
        };

        // src: PDB 1.10.155 (base, constructor, destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node)
            {
                pNode = node;
                pNode->AddRef();
            }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (member, GetEmptyStringNode)
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }

            uint8_t unknown000[0x40];
            ASStringNode EmptyStringNode;
        };

        // src: PDB 1.10.155 (members, CreateEmptyString)
        template <class Kind, int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateEmptyString() const { return ASString(pStringManager->GetEmptyStringNode()); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            enum BuiltinType
            {
                AS3Builtin_undefined = 1
            };

            // src: PDB 1.10.155 (base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            class Value;

            // src: PDB 1.10.155 (base)
            class MovieRoot : public ASMovieRootBase
            {
            };

            // src: PDB 1.10.155 (member, GetStringManager)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }

                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
            };

            // src: PDB 1.10.155 (base, member, GetMovieImpl)
            class ASVM : public VM
            {
            public:
                MovieImpl* GetMovieImpl() const { return pMovieRoot->GetMovieImpl(); }

                uint8_t unknown018[0x2b8];
                MovieRoot* pMovieRoot;
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            template <class T> class SPtr;

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<Traits>
            {
            public:
                Traits& operator*() const { return *pObject; }

                Traits* pObject;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM, GetStringManager)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }
                StringManager& GetStringManager() const { return GetVM().GetStringManager(); }

                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl_net
                {
                    // src: PDB 1.10.155 (base, urlGet)
                    class URLRequest : public Object
                    {
                    public:
                        void urlGet(ASString& result);
                    };
                }

                namespace fl
                {
                    // src: PDB 1.10.155 (base, navigateToURL)
                    class GlobalObjectCPP : public Object
                    {
                    public:
                        void navigateToURL(const Value& result, fl_net::URLRequest* request, const ASString& window);
                    };
                }
            }
        }
    }

    inline Ptr<GFx::LogState>::~Ptr()
    {
        if (pObject)
        {
            pObject->Scaleform_RefCountImpl_Release();
        }
    }

    inline Ptr<GFx::UrlNavigator>::~Ptr()
    {
        if (pObject)
        {
            pObject->Scaleform_RefCountImpl_Release();
        }
    }

    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl
                {
                    void GlobalObjectCPP::navigateToURL(const Value& result, fl_net::URLRequest* request, const ASString& window)
                    {
                        // the navigator interface is a state of the movie; warn in the log when none is set
                        MovieImpl* movie = static_cast<const ASVM&>(GetVM()).GetMovieImpl();
                        UrlNavigator* opener = movie->GetUrlNavigator();
                        if (!opener)
                        {
                            LogState* sink = static_cast<const ASVM&>(GetVM()).GetMovieImpl()->GetLogState();
                            if (sink)
                            {
                                sink->LogWarning("navigateToURL failed! UrlNavigator state is not installed.");
                            }
                            return;
                        }

                        ASString url = request->GetStringManager().CreateEmptyString();
                        request->urlGet(url);
                        opener->NavigateToUrl(String(url.ToCStr(), url.GetSize()));
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421a69f0

// @f4 0x1421a6de0
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::parseFloat   as3_obj_global.cpp:659
namespace f4m_1421a6df0 {
// strncmp through its import thunk (this unit calls the thunk directly; bound in the shared symbol map)
int strncmp_f(const char* _Str1, const char* _Str2, size_t _MaxCount);

namespace Scaleform {
    typedef size_t UPInt;
    typedef ptrdiff_t SPInt;

    // src: PC_PDB_2019 (class name).  The heap's Free is its 13th virtual.
    class MemoryHeap {
    public:
        virtual void VirtualFunction00();
        virtual void VirtualFunction01();
        virtual void VirtualFunction02();
        virtual void VirtualFunction03();
        virtual void VirtualFunction04();
        virtual void VirtualFunction05();
        virtual void VirtualFunction06();
        virtual void VirtualFunction07();
        virtual void VirtualFunction08();
        virtual void VirtualFunction09();
        virtual void VirtualFunction10();
        virtual void VirtualFunction11();
        virtual void Free(void* ptr);
    };
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap
extern const char DAT_142d27270[];             // "0x"
extern const char DAT_142ec3980[];             // "0X"

namespace Scaleform {
    // src: PC_PDB_2019 (class and constructor names)
    class String {
    public:
        struct DataDesc {
            UPInt Size;
            volatile long RefCount;

            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0) {
                    Scaleform_Memory_pGlobalHeap->Free(this);
                }
            }
        };

        String(const char* data);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<UPInt>(3)); }

        UPInt HeapTypeBits;
    };

    // src: PC_PDB_2019 (namespace and function name)
    namespace UTF8Util {
        SPInt GetByteIndex(SPInt index, const char* putf8str, SPInt length);
    }

    namespace GFx {
        // src: PC_PDB_2019 (class name).  Reasoned layout.
        class ASStringNode {
        public:
            const char* pData;
            uint8_t unk08[0x20 - 0x08];
            unsigned int Size;
        };

        // src: PC_PDB_2019 (class name)
        class ASString {
        public:
            const char* ToCStr() const { return pNode->pData; }
            unsigned int GetSize() const { return pNode->Size; }

            ASStringNode* pNode;
        };

        // src: PC_PDB_2019 (namespace and function names)
        namespace ASUtils {
            unsigned long SkipWhiteSpace(const String& str);
        }
        namespace NumberUtil {
            double StringToDouble(const char* str, unsigned long strLen, unsigned long* endcharindex);
        }

        namespace AS3 {
            namespace Instances {
                namespace fl {
                    // src: PC_PDB_2019 (class name and member)
                    class GlobalObjectCPP {
                    public:
                        void parseFloat(double& result, const ASString& str);
                    };
                }
            }
        }
    }
}

using namespace Scaleform;
using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x1421a6df0
void Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::parseFloat(double& result, const ASString& str)
{
    const unsigned int uiLength = str.GetSize();
    unsigned long offset = 0;
    const char* pStr = str.ToCStr();
    {
        const String kStr(pStr);
        offset = static_cast<unsigned long>(UTF8Util::GetByteIndex(ASUtils::SkipWhiteSpace(kStr), pStr, uiLength));
    }

    // Hexadecimal is not a float.
    const char* pNumber = pStr + offset;
    if (strncmp_f(pNumber, DAT_142d27270, 2) == 0 || strncmp_f(pNumber, DAT_142ec3980, 2) == 0) {
        result = 0.0;
        return;
    }
    result = NumberUtil::StringToDouble(pNumber, uiLength - offset, &offset);
}
}   // namespace f4m_1421a6df0

// @f4 0x1421a74c0
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::setInterval   as3_obj_global.cpp:972
namespace f4m_1421a74d0 {
// src: PC_PDB_2019 0x1421a74d0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and local names, layouts, base classes, virtual slots, enum values, helpers)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (class)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();

        void Scaleform_RefCountImpl_Release();   // RefCountImpl::Release (src: PDB 1.10.155)

        int RefCount;
    };

    template <class Parent, int Group> class RefCountBaseStatImpl;

    // src: PDB 1.10.155 (base, operator new and delete in a heap)
    template <>
    class RefCountBaseStatImpl<RefCountImpl, 323> : public RefCountImpl
    {
    public:
        static void* operator new(unsigned __int64 size, MemoryHeap* heap) { return heap->Alloc(size, 0); }
        static void operator delete(void* memory, MemoryHeap* heap) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    template <class T, int Group> class RefCountBase;

    namespace GFx
    {
        class MovieImpl;
        class ASIntervalTimerIntf;
    }

    template <>
    class RefCountBase<GFx::ASIntervalTimerIntf, 323> : public RefCountBaseStatImpl<RefCountImpl, 323>
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (base, slots)
        class ASIntervalTimerIntf : public RefCountBase<ASIntervalTimerIntf, 323>
        {
        public:
            virtual void Start(MovieImpl* proot) = 0;
        };

        // src: PDB 1.10.155 (AddIntervalTimer)
        class MovieImpl
        {
        public:
            int AddIntervalTimer(ASIntervalTimerIntf* timer);
        };

        // src: PDB 1.10.155 (member, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        // src: PDB 1.10.155 (members, ReleaseNode, Release)
        struct ASStringNode
        {
            void ReleaseNode();
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            uint8_t unknown000[0x18];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (base, destructor)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }
        };

        namespace AS3
        {
            class WeakProxy;

            // src: PDB 1.10.155 (member, constructor, destructor, operator bool)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            // src: PDB 1.10.155 (members, KindType, constructor, assignment, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kUInt = 3,
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    unsigned long VUInt;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    V1U _1;
                    uint8_t unknown008[0x8];
                };

                union VU
                {
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                Value(unsigned long v) : Flags(kUInt), Bonus() { value.VS._1.VUInt = v; }
                ~Value() { Release(); }

                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                void Assign(const Value& other);
                CheckResult Convert2UInt32(unsigned long& result) const;

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            AS3_Value_ReleaseInternal();
                        }
                    }
                }

                void AS3_Value_ReleaseInternal();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                VU value;

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (base, constructor, slots, SetArguments)
            class IntervalTimer : public ASIntervalTimerIntf
            {
            public:
                IntervalTimer(const Value& function, unsigned int delay, bool timeOut);

                virtual void Start(MovieImpl* proot);

                void SetArguments(unsigned int num, const Value* argArr);

                uint8_t unknown010[0x60];
            };

            class MovieRoot : public ASMovieRootBase
            {
            };

            // src: PDB 1.10.155 (members, ErrorID, Error, GetMemoryHeap)
            class VM
            {
            public:
                enum ErrorID
                {
                    eWrongArgumentCountError = 0x427
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                void AS3_VM_ThrowArgumentError(const Error& e);   // VM::ThrowArgumentError (src: PDB 1.10.155)

                MemoryHeap* GetMemoryHeap() const { return MHeap; }

                uint8_t unknown000[0x30];
                MemoryHeap* const MHeap;
            };

            // src: PDB 1.10.155 (base, member, GetMovieImpl)
            class ASVM : public VM
            {
            public:
                MovieImpl* GetMovieImpl() const { return pMovieRoot->GetMovieImpl(); }

                uint8_t unknown038[0x298];
                MovieRoot* pMovieRoot;
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            template <class T> class SPtr;

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<Traits>
            {
            public:
                Traits& operator*() const { return *pObject; }

                Traits* pObject;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
            };
        }
    }

    template <class T> class Ptr;

    // src: PDB 1.10.155 (member, constructor, destructor, operator->, conversion)
    template <>
    class Ptr<GFx::AS3::IntervalTimer>
    {
    public:
        Ptr(GFx::AS3::IntervalTimer& object) : pObject(&object) {}
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Scaleform_RefCountImpl_Release();
            }
        }

        GFx::AS3::IntervalTimer* operator->() const { return pObject; }
        operator GFx::AS3::IntervalTimer*() const { return pObject; }

        GFx::AS3::IntervalTimer* pObject;
    };

    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl
                {
                    class GlobalObjectCPP : public Object
                    {
                    public:
                        void setInterval(Value& result, unsigned int argc, const Value* const argv);
                    };

                    void GlobalObjectCPP::setInterval(Value& result, unsigned int argc, const Value* const argv)
                    {
                        if (argc < 2)
                        {
                            GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eWrongArgumentCountError, GetVM()));
                            return;
                        }

                        unsigned long delay;
                        if (!argv[1].Convert2UInt32(delay))
                        {
                            return;
                        }

                        Ptr<IntervalTimer> intervalTimer = *new (GetVM().GetMemoryHeap()) IntervalTimer(argv[0], delay, false);
                        if (argc > 2)
                        {
                            intervalTimer->SetArguments(argc - 2, &argv[2]);
                        }
                        MovieImpl* movie = static_cast<const ASVM&>(GetVM()).GetMovieImpl();

                        result = Value(static_cast<unsigned long>(movie->AddIntervalTimer(intervalTimer)));
                        intervalTimer->Start(movie);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421a74d0

// @f4 0x1421a7bd0
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::setTimeout   as3_obj_global.cpp:990
namespace f4m_1421a7be0 {
// src: PC_PDB_2019 0x1421a7be0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and local names, layouts, base classes, virtual slots, enum values, helpers)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (class)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();

        void Scaleform_RefCountImpl_Release();   // RefCountImpl::Release (src: PDB 1.10.155)

        int RefCount;
    };

    template <class Base, int Stat> class RefCountBaseStatImpl;

    // src: PDB 1.10.155 (base, operator new and delete in a heap)
    template <>
    class RefCountBaseStatImpl<RefCountImpl, 323> : public RefCountImpl
    {
    public:
        static void* operator new(unsigned __int64 size, MemoryHeap* heap) { return heap->Alloc(size, 0); }
        static void operator delete(void* memory, MemoryHeap* heap) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    template <class C, int Stat> class RefCountBase;

    namespace GFx
    {
        class MovieImpl;
        class ASIntervalTimerIntf;
    }

    template <>
    class RefCountBase<GFx::ASIntervalTimerIntf, 323> : public RefCountBaseStatImpl<RefCountImpl, 323>
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (base, slots)
        class ASIntervalTimerIntf : public RefCountBase<ASIntervalTimerIntf, 323>
        {
        public:
            virtual void Start(MovieImpl* proot) = 0;
        };

        // src: PDB 1.10.155 (AddIntervalTimer)
        class MovieImpl
        {
        public:
            int AddIntervalTimer(ASIntervalTimerIntf* timer);
        };

        // src: PDB 1.10.155 (member, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        // src: PDB 1.10.155 (members, ReleaseNode, Release)
        struct ASStringNode
        {
            void ReleaseNode();
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            uint8_t unknown000[0x18];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (base, destructor)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }
        };

        namespace AS3
        {
            class WeakProxy;

            // src: PDB 1.10.155 (member, constructor, destructor, operator bool)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            // src: PDB 1.10.155 (members, KindType, constructor, assignment, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kUInt = 3,
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    unsigned long VUInt;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    V1U _1;
                    uint8_t unknown008[0x8];
                };

                union VU
                {
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                Value(unsigned long v) : Flags(kUInt), Bonus() { value.VS._1.VUInt = v; }
                ~Value() { Release(); }

                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                void Assign(const Value& other);
                CheckResult Convert2UInt32(unsigned long& result) const;

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            AS3_Value_ReleaseInternal();
                        }
                    }
                }

                void AS3_Value_ReleaseInternal();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                VU value;

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (base, constructor, slots, SetArguments)
            class IntervalTimer : public ASIntervalTimerIntf
            {
            public:
                IntervalTimer(const Value& function, unsigned int delay, bool timeOut);

                virtual void Start(MovieImpl* proot);

                void SetArguments(unsigned int num, const Value* argArr);

                uint8_t unknown010[0x60];
            };

            class MovieRoot : public ASMovieRootBase
            {
            };

            // src: PDB 1.10.155 (members, ErrorID, Error, GetMemoryHeap)
            class VM
            {
            public:
                enum ErrorID
                {
                    eWrongArgumentCountError = 0x427
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                void AS3_VM_ThrowArgumentError(const Error& e);   // VM::ThrowArgumentError (src: PDB 1.10.155)

                MemoryHeap* GetMemoryHeap() const { return MHeap; }

                uint8_t unknown000[0x30];
                MemoryHeap* const MHeap;
            };

            // src: PDB 1.10.155 (base, member, GetMovieImpl)
            class ASVM : public VM
            {
            public:
                MovieImpl* GetMovieImpl() const { return pMovieRoot->GetMovieImpl(); }

                uint8_t unknown038[0x298];
                MovieRoot* pMovieRoot;
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            template <class T> class SPtr;

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<Traits>
            {
            public:
                Traits& operator*() const { return *pObject; }

                Traits* pObject;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
            };
        }
    }

    template <class T> class Ptr;

    // src: PDB 1.10.155 (member, constructor, destructor, operator->, conversion)
    template <>
    class Ptr<GFx::AS3::IntervalTimer>
    {
    public:
        Ptr(GFx::AS3::IntervalTimer& object) : pObject(&object) {}
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Scaleform_RefCountImpl_Release();
            }
        }

        GFx::AS3::IntervalTimer* operator->() const { return pObject; }
        operator GFx::AS3::IntervalTimer*() const { return pObject; }

        GFx::AS3::IntervalTimer* pObject;
    };

    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl
                {
                    class GlobalObjectCPP : public Object
                    {
                    public:
                        void setTimeout(Value& result, unsigned int argc, const Value* const argv);
                    };

                    void GlobalObjectCPP::setTimeout(Value& result, unsigned int argc, const Value* const argv)
                    {
                        if (argc < 2)
                        {
                            GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eWrongArgumentCountError, GetVM()));
                            return;
                        }

                        unsigned long delay;
                        if (!argv[1].Convert2UInt32(delay))
                        {
                            return;
                        }

                        Ptr<IntervalTimer> timer = *new (GetVM().GetMemoryHeap()) IntervalTimer(argv[0], delay, true);
                        if (argc > 2)
                        {
                            timer->SetArguments(argc - 2, &argv[2]);
                        }
                        MovieImpl* proot = static_cast<const ASVM&>(GetVM()).GetMovieImpl();

                        result = Value(static_cast<unsigned long>(proot->AddIntervalTimer(timer)));
                        timer->Start(proot);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421a7be0

// @f4 0x1421a83c0
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::unescape   as3_obj_global.cpp:701
namespace f4m_1421a83d0 {
// src: PC_PDB_2019 0x1421a83d0 (function name, class names)
// src: PDB 1.10.155 (members, parameter, local and helper names, layouts, base classes, enum values, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (slot Free)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unknownVirtual008();
        virtual void unknownVirtual010();
        virtual void unknownVirtual018();
        virtual void unknownVirtual020();
        virtual void unknownVirtual028();
        virtual void unknownVirtual030();
        virtual void unknownVirtual038();
        virtual void unknownVirtual040();
        virtual void unknownVirtual048();
        virtual void unknownVirtual050();
        virtual void unknownVirtual058();
        virtual void Free(void* p) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (members, DataDesc with members, Release, GetSize; constructor, destructor, GetData, ToCStr, GetSize)
    class String
    {
    public:
        struct DataDesc
        {
            unsigned __int64 GetSize() const { return Size & 0x7fffffffffffffffull; }
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                {
                    Scaleform_Memory_pGlobalHeap->Free(this);
                }
            }

            unsigned __int64 Size;
            volatile long RefCount;
            char Data[1];
        };

        String();
        ~String() { GetData()->Release(); }

        // the low two bits of the pointer carry the heap type
        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(reinterpret_cast<unsigned __int64>(pData) & ~3ull); }
        const char* ToCStr() const { return GetData()->Data; }
        unsigned __int64 GetSize() const { return GetData()->GetSize(); }

        DataDesc* pData;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void ReleaseNode();
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            const char* pData;
            uint8_t unknown008[0x10];
            unsigned long RefCount;
            uint8_t unknown01c[0x4];
            unsigned int Size;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, ToCStr, GetSize)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            const char* ToCStr() const { return pNode->pData; }
            unsigned int GetSize() const { return pNode->Size; }
        };

        // src: PDB 1.10.155 (base, constructor, destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node)
            {
                pNode = node;
                pNode->AddRef();
            }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (member, GetEmptyStringNode, CreateStringNode, CreateString)
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
            ASStringNode* CreateStringNode(const char* str, unsigned __int64 length);
            ASString CreateString(const char* str, unsigned __int64 length) { return ASString(CreateStringNode(str, length)); }

            uint8_t unknown000[0x40];
            ASStringNode EmptyStringNode;
        };

        // src: PDB 1.10.155 (members, CreateEmptyString, CreateString, GetBuiltin)
        template <class Kind, int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateEmptyString() const { return ASString(pStringManager->GetEmptyStringNode()); }
            ASString CreateString(const char* str, unsigned __int64 length) const
            {
                return pStringManager->CreateString(str, length);
            }
            const ASString& GetBuiltin(Kind kind) const { return static_cast<const ASString&>(Builtins[kind]); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace ASUtils
        {
            namespace AS3
            {
                bool Unescape(const char* str, unsigned __int64 length, String& decoded, bool flag);
            }
        }

        namespace AS3
        {
            // src: PDB 1.10.155 (enum values)
            enum BuiltinType
            {
                AS3Builtin_undefined = 1,
                AS3Builtin_null = 2
            };

            // src: PDB 1.10.155 (base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (member, constructor, destructor, conversion)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}

                operator bool() const { return Result; }

                bool Result;
            };

            class Object;

            // src: PDB 1.10.155 (members, KindType, unions, kind tests, Convert2String, Assign, operator=)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kString = 10,
                    kNamespace = 11,
                    kThunkClosure = 0x10
                };

                union V1U
                {
                    Object* VObj;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    V1U _1;
                    uint8_t unknown008[0x8];
                };

                union VU
                {
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                static bool IsUndefined(KindType kind) { return kind == kUndefined; }
                static bool IsString(KindType kind) { return kind == kString; }
                static bool IsObject(KindType kind) { return kind > kNamespace && kind < kThunkClosure; }

                bool IsNull() const
                {
                    KindType kind = GetKind();
                    return (IsObject(kind) || IsString(kind)) && value.VS._1.VObj == 0;
                }
                bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }

                CheckResult Convert2String(ASString& result) const;

                void Assign(const ASString& v);
                Value& operator=(const ASString& v)
                {
                    Assign(v);
                    return *this;
                }

                unsigned long Flags;
                uint8_t unknown004[0xc];
                VU value;
            };

            // src: PDB 1.10.155 (member, GetStringManager)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }

                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, operator*)
            template <class T>
            class SPtr
            {
            public:
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM, GetStringManager)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }
                StringManager& GetStringManager() const { return GetVM().GetStringManager(); }

                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base, unescape)
                    class GlobalObjectCPP : public Object
                    {
                    public:
                        void unescape(Value& result, unsigned int argc, const Value* const argv);
                    };

                    void GlobalObjectCPP::unescape(Value& result, unsigned int argc, const Value* const argv)
                    {
                        // no argument gives "undefined", null or undefined give "null"
                        if (argc > 0)
                        {
                            const Value& arg = argv[0];
                            if (arg.IsNullOrUndefined())
                            {
                                result = GetVM().GetStringManager().GetBuiltin(AS3Builtin_null);
                            }
                            else
                            {
                                ASString s = GetStringManager().CreateEmptyString();
                                if (arg.Convert2String(s))
                                {
                                    String unescapedStr;
                                    ASUtils::AS3::Unescape(s.ToCStr(), s.GetSize(), unescapedStr, false);
                                    result = GetVM().GetStringManager().CreateString(unescapedStr.ToCStr(), unescapedStr.GetSize());
                                }
                            }
                        }
                        else
                        {
                            result = GetVM().GetStringManager().GetBuiltin(AS3Builtin_undefined);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421a83d0
