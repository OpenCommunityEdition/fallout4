#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <new>
#include <type_traits>

// @f4 0x14240b650
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_gfx::FocusEventEx>   as3_value.h:712
namespace f4m_14240b660 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_14240b660

// @f4 0x14240b670
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent>   as3_value.h:712
namespace f4m_14240b680 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_2(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_14240b680

// @f4 0x14240b690
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_gfx::IMECandidateListStyle>   as3_value.h:712
namespace f4m_14240b6a0 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_3(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_14240b6a0

// @f4 0x14240b6b0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_gfx::IMEEventEx>   as3_value.h:712
namespace f4m_14240b6c0 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_4(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_14240b6c0

// @f4 0x14240b6d0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_gfx::KeyboardEventEx>   as3_value.h:712
namespace f4m_14240b6e0 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_5(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_14240b6e0

// @f4 0x14240b6f0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_gfx::MouseCursorEvent>   as3_value.h:712
namespace f4m_14240b700 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_6(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_14240b700

// @f4 0x14240b710
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx>   as3_value.h:712
namespace f4m_14240b720 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_7(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_14240b720

// @f4 0x14240b730
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_gfx::TextEventEx>   as3_value.h:712
namespace f4m_14240b740 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_8(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_14240b740

// @f4 0x14240b980
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Rend   sf_hash.h:383
namespace f4m_14240b990 {
// src: PDB 1.10.155 0x14240b990

namespace Scaleform
{

typedef unsigned __int64 UPInt;
typedef __int64 SInt64;

class String
{
public:
    const char* ToCStr() const
    {
        UPInt base = reinterpret_cast<UPInt>(pData) & ~static_cast<UPInt>(3);
        return reinterpret_cast<const char*>(base + 12);
    }

    UPInt GetSize() const
    {
        UPInt base = reinterpret_cast<UPInt>(pData) & ~static_cast<UPInt>(3);
        return *reinterpret_cast<const UPInt*>(base) & 0x7FFFFFFFFFFFFFFFui64;
    }

    static UPInt BernsteinHashFunctionCIS(const void* pdata, UPInt size, UPInt seed);

    struct NoCaseHashFunctor
    {
        static UPInt GetHash(const String& str)
        {
            return String::BernsteinHashFunctionCIS(str.ToCStr(), str.GetSize(), 5381);
        }
    };

private:
    const char* pData;
};

namespace Render
{
namespace Text
{
struct ImageDesc;
}
}

template<class T>
class Ptr
{
public:
    T* pObject;
};

template<class Value, class HashF>
struct StringLH_HashNode
{
    typedef String KeyType;
    typedef Value ValueType;

    struct NodeHashF
    {
        static UPInt GetHash(const KeyType& key) { return HashF::GetHash(key); }
    };

    struct NodeAltHashF
    {
        static UPInt GetHash(const KeyType& key) { return HashF::GetHash(key); }
    };

    String Key;
};

template<class T, int Alignment>
struct AllocatorLH
{
    enum { Align = Alignment };
};

template<class HashNode, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashNode Node;
    UPInt Hash;
    UPInt Reserved0;
    UPInt Reserved1;
};

template<class HashNode, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    Entry* Entries;

private:
    template<class K>
    SInt64 findIndexCore(const K& key, UPInt hash) const;

public:
    template<class K>
    SInt64 FindIndexCore(const K& key, UPInt hash) const
    {
        return findIndexCore(key, hash);
    }
};

typedef Render::Text::ImageDesc ImageDescType;
typedef Ptr<ImageDescType> ImageDescPtr;
typedef StringLH_HashNode<ImageDescPtr, String::NoCaseHashFunctor> AltNode;
typedef AllocatorLH<ImageDescPtr, 2> AltAllocator;
typedef HashsetCachedNodeEntry<AltNode, AltNode::NodeHashF> AltEntry;
typedef HashSetBase<AltNode, AltNode::NodeHashF, AltNode::NodeAltHashF, AltAllocator, AltEntry> AltHashSet;

}

void* Scaleform_HashSetBase_GetAlt(Scaleform::AltHashSet* self, const Scaleform::String& key)
{
    if (self->Entries)
    {
        Scaleform::UPInt hash = Scaleform::AltNode::NodeHashF::GetHash(key);
        Scaleform::AltEntry* entries = self->Entries;
        Scaleform::SInt64 index = self->FindIndexCore(key, hash & entries->Hash);

        if (index >= 0)
            return &entries[index + 1];
    }
    return 0;
}
}   // namespace f4m_14240b990

// @f4 0x14240c1e0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_gfx::FocusEventEx>   as3_value.h:675
namespace f4m_14240c1f0 {
// AS3_Value_Pick_2: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_14240c1f0 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_14240c1f0 a_pred);

void AS3_Value_Pick_2(void* a_first, void* a_last, Less_14240c1f0 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_14240c1f0

// @f4 0x14240c1f0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_gfx::GamePadAnalogEvent>   as3_value.h:675
namespace f4m_14240c200 {
// AS3_Value_Pick_3: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_14240c200 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_14240c200 a_pred);

void AS3_Value_Pick_3(void* a_first, void* a_last, Less_14240c200 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_14240c200

// @f4 0x14240c200
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_gfx::IMECandidateListStyle>   as3_value.h:675
namespace f4m_14240c210 {
// AS3_Value_Pick_4: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_14240c210 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_14240c210 a_pred);

void AS3_Value_Pick_4(void* a_first, void* a_last, Less_14240c210 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_14240c210

// @f4 0x14240c210
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_gfx::IMEEventEx>   as3_value.h:675
namespace f4m_14240c220 {
// AS3_Value_Pick_5: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_14240c220 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_14240c220 a_pred);

void AS3_Value_Pick_5(void* a_first, void* a_last, Less_14240c220 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_14240c220

// @f4 0x14240c220
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_gfx::KeyboardEventEx>   as3_value.h:675
namespace f4m_14240c230 {
// AS3_Value_Pick_6: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_14240c230 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_14240c230 a_pred);

void AS3_Value_Pick_6(void* a_first, void* a_last, Less_14240c230 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_14240c230

// @f4 0x14240c230
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_gfx::MouseCursorEvent>   as3_value.h:675
namespace f4m_14240c240 {
// AS3_Value_Pick_7: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_14240c240 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_14240c240 a_pred);

void AS3_Value_Pick_7(void* a_first, void* a_last, Less_14240c240 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_14240c240

// @f4 0x14240c240
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx>   as3_value.h:675
namespace f4m_14240c250 {
// AS3_Value_Pick_8: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_14240c250 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_14240c250 a_pred);

void AS3_Value_Pick_8(void* a_first, void* a_last, Less_14240c250 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_14240c250

// @f4 0x14240c250
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_gfx::TextEventEx>   as3_value.h:675
namespace f4m_14240c260 {
// AS3_Value_Pick_9: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_14240c260 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_14240c260 a_pred);

void AS3_Value_Pick_9(void* a_first, void* a_last, Less_14240c260 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_14240c260

// @f4 0x14240c3b0
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Rend   sf_hash.h:690
namespace f4m_14240c3c0 {
struct StringData
{
    size_t sizeAndFlags;
    int32_t references;
    char text[1];

    size_t Size() const
    {
        return sizeAndFlags & (static_cast<size_t>(-1) >> 1);
    }
};

struct StringKey
{
    uintptr_t dataAndFlags;

    const StringData* Data() const
    {
        return reinterpret_cast<const StringData*>(dataAndFlags & ~uintptr_t(3));
    }
};

struct HashTableData
{
    size_t entryCount;
    size_t indexMask;
};

struct StringHashTable
{
    HashTableData* table;

    ptrdiff_t Scaleform_HashSetBase_findIndexAlt(const StringKey& key) const;
};

size_t Scaleform_String_BernsteinHashFunctionCIS(const char* text, size_t length, size_t seed);
ptrdiff_t Scaleform_HashSetBase_findIndexCore(const StringHashTable* table, const StringKey& key, size_t bucket);

ptrdiff_t StringHashTable::Scaleform_HashSetBase_findIndexAlt(const StringKey& key) const
{
    if (!table)
        return -1;

    const StringData* data = key.Data();
    const size_t hash = Scaleform_String_BernsteinHashFunctionCIS(data->text, data->Size(), 5381);
    return Scaleform_HashSetBase_findIndexCore(this, key, table->indexMask & hash);
}
}   // namespace f4m_14240c3c0

// @f4 0x14240c420
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Rend   sf_hash.h:700
namespace f4m_14240c430 {
namespace Scaleform
{

// A string holds a tagged pointer to its data block; characters start 0xc bytes in.
class String
{
public:
    const char* GetBuffer() const
    {
        return reinterpret_cast<const char*>((m_data & ~uintptr_t(3)) + 0xc);
    }

    bool operator==(const String& other) const { return strcmp(GetBuffer(), other.GetBuffer()) == 0; }

private:
    uintptr_t m_data;
};

class StringLH : public String
{
};

template <class Node, class Hash>
class HashsetCachedNodeEntry
{
public:
    enum { Empty = -2, EndOfChain = -1 };

    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash>
struct StringLH_HashNode
{
    struct NodeHashF
    {
        size_t operator()(const StringLH_HashNode& node) const { return Hash()(node.First); }
    };

    struct NodeAltHashF;

    StringLH First;
    Node Second;
};

struct NoCaseHashFunctor
{
    size_t operator()(const String& key) const { return 0; }
};

template <class T, int N>
struct AllocatorLH
{
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
private:
    template <class Key>
    intptr_t findIndexCore(const Key& key, size_t hashValue) const;

    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef StringLH_HashNode<void*, NoCaseHashFunctor> ImageDescNode;
typedef HashsetCachedNodeEntry<ImageDescNode, ImageDescNode::NodeHashF> ImageDescEntry;
typedef HashSetBase<ImageDescNode, ImageDescNode::NodeHashF, ImageDescNode::NodeAltHashF,
                    AllocatorLH<void*, 2>, ImageDescEntry> ImageDescHashSet;

// src: PC_PDB_2019 0x14240c430
template <>
template <>
intptr_t ImageDescHashSet::findIndexCore<String>(const String& key, size_t hashValue) const
{
    TableType* table = pTable;
    intptr_t index = hashValue;
    const ImageDescEntry* entry = &table->Entries()[index];

    if (entry->NextInChain != ImageDescEntry::Empty && entry->HashValue == hashValue)
    {
        for (;;)
        {
            if (entry->HashValue == hashValue && entry->Value.First == key)
                return index;

            index = entry->NextInChain;
            if (index == ImageDescEntry::EndOfChain)
                break;
            entry = &table->Entries()[index];
        }
    }

    return ImageDescEntry::EndOfChain;
}
} // namespace Scaleform
}   // namespace f4m_14240c430

// @f4 0x14240fea0
// Scaleform::GFx::AS3::DefArgs3<Scaleform::GFx::AS3::Instances::fl_display::Sprite *,Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &>::~DefArgs3<Scaleform::GFx::AS3::Instances::fl_disp
namespace f4m_14240feb0 {
// An object with a plain (not interlocked) reference count at +0x18.
struct CountedObject_14240feb0
{
	void* m_00;        // 00
	void* m_08;        // 08
	void* m_10;        // 10
	int   m_refCount;  // 18
};

void GFx_ASStringNode_ReleaseNode(CountedObject_14240feb0* a_object);

// Holds two counted objects at +8 and +0x10.
struct CountedPair_14240feb0
{
	void*                    m_00;      // 00
	CountedObject_14240feb0* m_first;   // 08
	CountedObject_14240feb0* m_second;  // 10

	void AS3_DefArgs3_dtor();
};

// Drops one reference on each object, the second first; an object whose count reaches zero goes to GFx_ASStringNode_ReleaseNode.
void CountedPair_14240feb0::AS3_DefArgs3_dtor()
{
	CountedObject_14240feb0* second = m_second;
	if (--second->m_refCount == 0)
		GFx_ASStringNode_ReleaseNode(second);
	CountedObject_14240feb0* first = m_first;
	if (--first->m_refCount == 0)
		GFx_ASStringNode_ReleaseNode(first);
}
}   // namespace f4m_14240feb0

// @f4 0x142410020
// Scaleform::GFx::AS3::UnboxArgV1<unsigned long,unsigned long>::~UnboxArgV1<unsigned long,unsigned long>
namespace f4m_142410030 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3, kNumber = 4 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(uint32_t value) : VUInt(value) {}

        uint32_t VUInt;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
        value = VU(v);
    }

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    ~UnboxArgV0();

    VM& vm;
    Value& result;
    R r;
};

template <class R>
inline UnboxArgV0<R>::~UnboxArgV0()
{
    if (!vm.IsException()) {
        Value& value = result;
        value.SetUInt32(r);
    }
}

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    ~UnboxArgV1();

    A0 a0;
};


// The holder's destructor.  src: modding community (Buffout 4 PDB)
template <>
UnboxArgV1<unsigned long, unsigned long>::~UnboxArgV1()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142410030

// @f4 0x142410060
// Scaleform::GFx::AS3::UnboxArgV1<unsigned long,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::~UnboxArgV1<unsigned long,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>
namespace f4m_142410070 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3, kNumber = 4 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(uint32_t value) : VUInt(value) {}

        uint32_t VUInt;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
        value = VU(v);
    }

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

namespace Instances {
namespace fl_display {
class DisplayObject;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    ~UnboxArgV0();

    VM& vm;
    Value& result;
    R r;
};

template <class R>
inline UnboxArgV0<R>::~UnboxArgV0()
{
    if (!vm.IsException()) {
        Value& value = result;
        value.SetUInt32(r);
    }
}

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    ~UnboxArgV1();

    A0 a0;
};


// The holder's destructor.  src: modding community (Buffout 4 PDB)
template <>
UnboxArgV1<unsigned long, Instances::fl_display::DisplayObject*>::~UnboxArgV1()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142410070

// @f4 0x1424100a0
// Scaleform::GFx::AS3::UnboxArgV1<unsigned long,Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *>::~UnboxArgV1<unsigned long,Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject
namespace f4m_1424100b0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3, kNumber = 4 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(uint32_t value) : VUInt(value) {}

        uint32_t VUInt;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
        value = VU(v);
    }

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

namespace Instances {
namespace fl_display {
class InteractiveObject;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    ~UnboxArgV0();

    VM& vm;
    Value& result;
    R r;
};

template <class R>
inline UnboxArgV0<R>::~UnboxArgV0()
{
    if (!vm.IsException()) {
        Value& value = result;
        value.SetUInt32(r);
    }
}

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    ~UnboxArgV1();

    A0 a0;
};


// The holder's destructor.  src: modding community (Buffout 4 PDB)
template <>
UnboxArgV1<unsigned long, Instances::fl_display::InteractiveObject*>::~UnboxArgV1()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1424100b0

// @f4 0x1424100e0
// Scaleform::GFx::AS3::UnboxArgV1<unsigned long,Scaleform::GFx::AS3::Instances::fl_text::TextField *>::~UnboxArgV1<unsigned long,Scaleform::GFx::AS3::Instances::fl_text::TextField *>
namespace f4m_1424100f0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3, kNumber = 4 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(uint32_t value) : VUInt(value) {}

        uint32_t VUInt;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
        value = VU(v);
    }

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

namespace Instances {
namespace fl_text {
class TextField;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    ~UnboxArgV0();

    VM& vm;
    Value& result;
    R r;
};

template <class R>
inline UnboxArgV0<R>::~UnboxArgV0()
{
    if (!vm.IsException()) {
        Value& value = result;
        value.SetUInt32(r);
    }
}

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    ~UnboxArgV1();

    A0 a0;
};


// The holder's destructor.  src: modding community (Buffout 4 PDB)
template <>
UnboxArgV1<unsigned long, Instances::fl_text::TextField*>::~UnboxArgV1()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1424100f0

// @f4 0x142410120
// Scaleform::GFx::AS3::UnboxArgV1<double,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::~UnboxArgV1<double,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>
namespace f4m_142410130 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3, kNumber = 4 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(double value) : VNumber(value) {}

        double VNumber;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetNumber(double v)
    {
        SetKind(kNumber);
        value = VU(v);
    }

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

namespace Instances {
namespace fl_display {
class DisplayObject;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    ~UnboxArgV0();

    VM& vm;
    Value& result;
    R r;
};

template <class R>
inline UnboxArgV0<R>::~UnboxArgV0()
{
    if (!vm.IsException()) {
        Value& value = result;
        value.SetNumber(r);
    }
}

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    ~UnboxArgV1();

    A0 a0;
};


// The holder's destructor.  src: modding community (Buffout 4 PDB)
template <>
UnboxArgV1<double, Instances::fl_display::DisplayObject*>::~UnboxArgV1()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142410130

// @f4 0x142410550
// Scaleform::GFx::AS3::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *>::~UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *>
namespace f4m_142410560 {
struct MovieState
{
    uint8_t state[0xa8];
    bool callbackSuppressed;
};

union ValuePayload
{
    bool boolean;
    uint64_t words[2];

    explicit ValuePayload(bool value) : boolean(value) {}
};

struct MovieValue
{
    uint32_t type;
    void* objectInterface;
    ValuePayload payload;

};

inline void SetBoolean(bool value, MovieValue* result)
{
    result->type = (result->type & ~0x1fu) | 1u;
    result->payload = ValuePayload(value);
}

struct CallbackContext
{
    const MovieState* movie;
    MovieValue* result;
    bool value;
};

void AS3_UnboxArgV1_dtor_9(const CallbackContext* context)
{
    if (!context->movie->callbackSuppressed)
    {
        SetBoolean(context->value, context->result);
    }
}
}   // namespace f4m_142410560

// @f4 0x142410590
// Scaleform::GFx::AS3::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_text::TextField *>::~UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_text::TextField *>
namespace f4m_1424105a0 {
// Stores a boolean into a typed value slot unless the owner is locked (reasoned name kept as FUN_).

struct ValueOwner
{
    void* vtable;
    unsigned long long fields[20];
    bool locked;
};

struct ValuePayload_1424105a0
{
    union
    {
        bool b;
        long long i;
    };
    long long extra;
};

struct ValueSlot
{
    unsigned int typeFlags;
    unsigned int unused;
    unsigned long long reserved;
    ValuePayload_1424105a0 payload;
};

struct SetBoolContext_1424105a0
{
    ValueOwner* owner;
    ValueSlot* slot;
    bool value;
};

inline void StoreBool(ValueSlot* slot, bool value)
{
    slot->typeFlags = (slot->typeFlags & ~0x1eu) | 1u;
    ValuePayload_1424105a0 p;
    p.b = value;
    slot->payload = p;
}

void AS3_UnboxArgV1_dtor_10(SetBoolContext_1424105a0* ctx)
{
    if (!ctx->owner->locked)
    {
        ValueSlot* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace f4m_1424105a0

// @f4 0x1424106f0
// Scaleform::GFx::AS3::UnboxArgV2<bool,unsigned long,unsigned long>::~UnboxArgV2<bool,unsigned long,unsigned long>
namespace f4m_142410700 {
// Stores a boolean into a typed value slot unless the owner is locked (reasoned name kept as FUN_).

struct ValueOwner
{
    void* vtable;
    unsigned long long fields[20];
    bool locked;
};

struct ValuePayload_142410700
{
    union
    {
        bool b;
        long long i;
    };
    long long extra;
};

struct ValueSlot
{
    unsigned int typeFlags;
    unsigned int unused;
    unsigned long long reserved;
    ValuePayload_142410700 payload;
};

struct SetBoolContext_142410700
{
    ValueOwner* owner;
    ValueSlot* slot;
    bool value;
};

inline void StoreBool(ValueSlot* slot, bool value)
{
    slot->typeFlags = (slot->typeFlags & ~0x1eu) | 1u;
    ValuePayload_142410700 p;
    p.b = value;
    slot->payload = p;
}

void AS3_UnboxArgV2_dtor(SetBoolContext_142410700* ctx)
{
    if (!ctx->owner->locked)
    {
        ValueSlot* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace f4m_142410700

// @f4 0x142410730
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::Sprite *,Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &>::~UnboxArgV3<S
namespace f4m_142410740 {
struct Counted_142410740
{
    char pad[0x18];
    int refCount;
};

struct Pair_142410740
{
    char pad[0x18];
    Counted_142410740* first;
    Counted_142410740* second;
};

void GFx_ASStringNode_ReleaseNode(Counted_142410740* obj);

void AS3_UnboxArgV3_dtor(Pair_142410740* self)
{
    Counted_142410740* b = self->second;
    if (--b->refCount == 0)
        GFx_ASStringNode_ReleaseNode(b);
    Counted_142410740* a = self->first;
    if (--a->refCount == 0)
        GFx_ASStringNode_ReleaseNode(a);
}
}   // namespace f4m_142410740

// @f4 0x142411500
// Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>::operator=   sf_refcount.h:704
namespace f4m_142411510 {
struct MemoryManagerVtbl_142411510;

struct MemoryManager_142411510
{
    MemoryManagerVtbl_142411510* vtbl;
};

struct MemoryManagerVtbl_142411510
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(MemoryManager_142411510* self, void* block);
};

struct RefCountedBlock_142411510
{
    int32_t refCount;
};

extern MemoryManager_142411510* Scaleform_Memory_pGlobalHeap;

RefCountedBlock_142411510* Scaleform_RefCountWeakSupportImpl_CreateWeakProxy(RefCountedBlock_142411510* block);

void Scaleform_WeakPtr_op_assign(RefCountedBlock_142411510** target, RefCountedBlock_142411510** source)
{
    RefCountedBlock_142411510* incoming = *source;

    if (incoming != 0)
    {
        RefCountedBlock_142411510* result = Scaleform_RefCountWeakSupportImpl_CreateWeakProxy(incoming);

        RefCountedBlock_142411510* previous = *target;
        if (previous != 0 && --previous->refCount == 0)
            Scaleform_Memory_pGlobalHeap->vtbl->unk60(Scaleform_Memory_pGlobalHeap, previous);

        *target = result;
    }
    else
    {
        RefCountedBlock_142411510* previous = *target;
        if (previous != 0 && --previous->refCount == 0)
            Scaleform_Memory_pGlobalHeap->vtbl->unk60(Scaleform_Memory_pGlobalHeap, previous);

        *target = 0;
    }
}
}   // namespace f4m_142411510

// @f4 0x1424128b0
// Scaleform::StringHashLH<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>,2,Scaleform::String::NoCaseHashFunctor,Scaleform::StringLH_HashNode<Scaleform::Ptr<Scaleform::Render::Text::ImageDesc>,Scalef   sf_stringhash.h:261
namespace f4m_1424128c0 {
void* Scaleform_HashSetBase_GetAlt(void* first, void* second, void* third, void* fourth);

void* Scaleform_StringHashLH_Get(void* first, void* second, void* third, void* fourth)
{
    void* result = Scaleform_HashSetBase_GetAlt(first, second, third, fourth);
    if (result != 0)
        return (char*)result + 8;
    return 0;
}
}   // namespace f4m_1424128c0

// @f4 0x142412ac0
// Scaleform::GFx::TextField::GetImageDescAssoc   gfx_textfield.h:432
namespace f4m_142412ad0 {
struct Obj {
    char m_pad_0x0[0x120];
    void* m_value;
};

void* GFx_TextField_GetImageDescAssoc(Obj* self) { return self->m_value; }
}   // namespace f4m_142412ad0
