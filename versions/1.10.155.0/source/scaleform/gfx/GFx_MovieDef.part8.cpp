#include "f4_common.h"
#include <new>
#include <string.h>
#include <atomic>
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <math.h>
#include <stdarg.h>
#include "BSTArray.h"

// @f4 0x1421ed1d0
// Scaleform::Ptr<Scaleform::GFx::MovieDefImpl::BindTaskData>::Ptr<Scaleform::GFx::MovieDefImpl::BindTaskData><Scaleform::GFx::MovieDefImpl::BindTaskData>   sf_refcount.h:409
namespace f4m_1421ed1e0 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1421ed1e0

// @f4 0x1421ed210
// Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>::Ptr<Scaleform::Render::ShapeMeshProvider><Scaleform::Render::ShapeMeshProvider>   sf_refcount.h:409
namespace f4m_1421ed220 {
typedef void (*Callback1V)(uint64_t);

int64_t * Scaleform_Ptr_ctor_2(int64_t *argument1,int64_t *argument2)
{
  int64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 8)))((uint64_t)(value1 + 0x10));
  }
  *argument1 = *argument2;
  return argument1;
}
}   // namespace f4m_1421ed220

// @f4 0x1421ed260
// Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>::operator==<Scaleform::String::NoCaseKey>   sf_hash.h:1156
namespace f4m_1421ed270 {
// src: PC_PDB_2019 0x1421ed2a0

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef int              SInt32;

class String {
protected:
    struct DataDesc {
        UPInt           Size;
        volatile SInt32 RefCount;
        char            Data[1];
    };

    enum HeapType {
        HT_Global  = 0,
        HT_Local   = 1,
        HT_Dynamic = 2,
        HT_Mask    = 3
    };

    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;

    DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData        = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }

public:
    const char* ToCStr() const { return GetData()->Data; }

    static int CompareNoCase(const char* a, const char* b);

    struct NoCaseHashFunctor {
    };

    // Case-insensitive key: the string the node is compared against.
    struct NoCaseKey {
        const String* pStr;
        NoCaseKey(const String& str) : pStr(&str) {}
    };
};

// Case-insensitive comparison of a stored string with a lookup key.
inline bool operator==(const String& str, const String::NoCaseKey& strKey)
{
    return (String::CompareNoCase(str.ToCStr(), strKey.pStr->ToCStr()) == 0);
}

// A structure-local version of String.
struct Entry_1421ed270 { void* a; void* b; };

class StringLH : public String {
public:
    StringLH();
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U        Second;

    template <class K>
    bool operator==(const K& src) const { return (First == src); }
};

template <>
template <>
bool StringLH_HashNode<Entry_1421ed270, String::NoCaseHashFunctor>::operator==<String::NoCaseKey>(const String::NoCaseKey& src) const
{
    return (First == src);
}

}  // namespace Scaleform
}   // namespace f4m_1421ed270

// @f4 0x1421ed290
// Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>::operator==<Scaleform::String::NoCaseKey>   sf_stringhash.h:146
namespace f4m_1421ed2a0 {
// src: PC_PDB_2019 0x1421ed2a0

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef int              SInt32;

class String {
protected:
    struct DataDesc {
        UPInt           Size;
        volatile SInt32 RefCount;
        char            Data[1];
    };

    enum HeapType {
        HT_Global  = 0,
        HT_Local   = 1,
        HT_Dynamic = 2,
        HT_Mask    = 3
    };

    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;

    DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData        = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }

public:
    const char* ToCStr() const { return GetData()->Data; }

    static int CompareNoCase(const char* a, const char* b);

    struct NoCaseHashFunctor {
    };

    // Case-insensitive key: the string the node is compared against.
    struct NoCaseKey {
        const String* pStr;
        NoCaseKey(const String& str) : pStr(&str) {}
    };
};

// Case-insensitive comparison of a stored string with a lookup key.
inline bool operator==(const String& str, const String::NoCaseKey& strKey)
{
    return (String::CompareNoCase(str.ToCStr(), strKey.pStr->ToCStr()) == 0);
}

// A structure-local version of String.
class StringLH : public String {
public:
    StringLH();
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U        Second;

    template <class K>
    bool operator==(const K& src) const { return (First == src); }
};

template <>
template <>
bool StringLH_HashNode<unsigned int, String::NoCaseHashFunctor>::operator==<String::NoCaseKey>(const String::NoCaseKey& src) const
{
    return (First == src);
}

}  // namespace Scaleform
}   // namespace f4m_1421ed2a0

// @f4 0x1421ed2c0
// Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>::operator==<Scaleform::String::NoCaseKey>   sf_stringhash.h:146
namespace f4m_1421ed2d0 {
// src: PC_PDB_2019 0x1421ed2d0

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef int              SInt32;

class String {
protected:
    struct DataDesc {
        UPInt           Size;
        volatile SInt32 RefCount;
        char            Data[1];
    };

    enum HeapType { HT_Global = 0, HT_Local = 1, HT_Dynamic = 2, HT_Mask = 3 };

    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;

    DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData        = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }

public:
    const char* ToCStr() const { return GetData()->Data; }

    static int CompareNoCase(const char* a, const char* b);

    struct NoCaseHashFunctor {
    };

    // Case-insensitive key: the string the node is compared against.
    struct NoCaseKey {
        const String* pStr;
        NoCaseKey(const String& str) : pStr(&str) {}
    };
};

// Case-insensitive comparison of a stored string with a lookup key.
inline bool operator==(const String& str, const String::NoCaseKey& strKey)
{
    return (String::CompareNoCase(str.ToCStr(), strKey.pStr->ToCStr()) == 0);
}

// A structure-local version of String.
class StringLH : public String {
public:
    StringLH();
};

namespace GFx {

// A reference-counted handle to a resource the movie definition owns.
class ResourceHandle {
public:
    void* pResource;  // +0x00
    void* pManager;   // +0x08
};

}  // namespace GFx

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U        Second;

    template <class K>
    bool operator==(const K& src) const { return (First == src); }
};

template <>
template <>
bool StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor>::operator==<String::NoCaseKey>(const String::NoCaseKey& src) const
{
    return (First == src);
}

}  // namespace Scaleform
}   // namespace f4m_1421ed2d0

// @f4 0x1421ed6b0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>,Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>::NodeHashF,Scal   sf_hash.h:283
namespace f4m_1421ed6c0 {
extern uint64_t Scaleform_String_BernsteinHashFunctionCIS(uint64_t, uint64_t, uint64_t);
extern void Scaleform_HashSetBase_add(uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_HashSetBase_Add(uint64_t argument1,uint64_t argument2,uint64_t *argument3)
{
  uint64_t value1;

  value1 = Scaleform_String_BernsteinHashFunctionCIS((uint64_t)((int64_t)(*argument3 & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*argument3 & 0xfffffffffffffffc) & 0x7fffffffffffffff), (uint64_t)(0x1505));
  Scaleform_HashSetBase_add((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(value1));
  return;
}
}   // namespace f4m_1421ed6c0

// @f4 0x1421ed710
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>::NodeHashF,Scalef   sf_hash.h:283
namespace f4m_1421ed720 {
extern uint64_t Scaleform_String_BernsteinHashFunctionCIS(uint64_t, uint64_t, uint64_t);
extern void Scaleform_HashSetBase_add_2(uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_HashSetBase_Add_2(uint64_t argument1,uint64_t argument2,uint64_t *argument3)
{
  uint64_t value1;

  value1 = Scaleform_String_BernsteinHashFunctionCIS((uint64_t)((int64_t)(*argument3 & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*argument3 & 0xfffffffffffffffc) & 0x7fffffffffffffff), (uint64_t)(0x1505));
  Scaleform_HashSetBase_add_2((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(value1));
  return;
}
}   // namespace f4m_1421ed720

// @f4 0x1421ed770
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::   sf_hash.h:283
namespace f4m_1421ed780 {
extern uint64_t Scaleform_String_BernsteinHashFunctionCIS(uint64_t, uint64_t, uint64_t);
extern void Scaleform_HashSetBase_add_3(uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_HashSetBase_Add_3(uint64_t argument1,uint64_t argument2,uint64_t *argument3)
{
  uint64_t value1;

  value1 = Scaleform_String_BernsteinHashFunctionCIS((uint64_t)((int64_t)(*argument3 & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*argument3 & 0xfffffffffffffffc) & 0x7fffffffffffffff), (uint64_t)(0x1505));
  Scaleform_HashSetBase_add_3((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(value1));
  return;
}
}   // namespace f4m_1421ed780

// @f4 0x1421ed810
// Scaleform::HashSet<Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>,Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>::NodeHashF,Scalefor   sf_hash.h:933
namespace f4m_1421ed820 {
// src: PC_PDB_2019 0x1421ed820 (declaration types; members are read and written at byte offsets)
// Scaleform::HashSet<HashNode<String,bool,String::NoCaseHashFunctor>, ...>::Add<NodeRef>(const NodeRef&) (symbols file)

// Scaleform::String::BernsteinHashFunctionCIS
uint64_t Scaleform_String_BernsteinHashFunctionCIS(const void* pdata, uint64_t size, uint64_t seed);

// Scaleform::String::DataDesc
struct StringData1421ed820
{
    enum { Flag_LengthIsSizeShift = 63 };
    uint64_t Size;
    int32_t RefCount;
    char Data[1];

    uint64_t GetSize() const { return Size & ~((uint64_t)1 << Flag_LengthIsSizeShift); }
};

// Scaleform::String
struct String1421ed820
{
    enum { HT_Mask = 3 };
    union DataDescUnion
    {
        StringData1421ed820* pData;
        uint64_t HeapTypeBits;
    };
    union
    {
        StringData1421ed820* pData;
        uint64_t HeapTypeBits;
    };

    StringData1421ed820* GetData() const
    {
        DataDescUnion u;
        u.pData = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(uint64_t)HT_Mask);
        return u.pData;
    }
    uint64_t GetSize() const { return GetData()->GetSize(); }
    const char* ToCStr() const { return GetData()->Data; }
};

// String::NoCaseHashFunctor
struct NoCaseHashFunctor1421ed820
{
    uint64_t operator()(const String1421ed820& data) const
    {
        uint64_t size = data.GetSize();
        const char* pdata = data.ToCStr();
        return Scaleform_String_BernsteinHashFunctionCIS(pdata, size, 5381);
    }
};

// HashNode<String,bool,NoCaseHashFunctor>::NodeRef
struct NodeRef1421ed820
{
    const String1421ed820* pFirst;
    const bool* pSecond;

    uint64_t GetHash() const { return NoCaseHashFunctor1421ed820()(*pFirst); }
};

// HashNode::NodeHashF
struct NodeHashF1421ed820
{
    template<class K>
    uint64_t operator()(const K& data) const { return data.GetHash(); }
};

class HashSet1421ed820
{
public:
    void* pTable;

    // HashSetBase::add
    void Scaleform_HashSetBase_add_4(void* pmemAddr, const NodeRef1421ed820& key, uint64_t hashValue);

    void Scaleform_HashSet_Add(const NodeRef1421ed820& key);
};

void HashSet1421ed820::Scaleform_HashSet_Add(const NodeRef1421ed820& key)
{
    const uint64_t hashValue = NodeHashF1421ed820()(key);
    Scaleform_HashSetBase_add_4(this, key, hashValue);
}
}   // namespace f4m_1421ed820

// @f4 0x1421ed870
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>,Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>::NodeHashF,Scal   sf_hash.h:283
namespace f4m_1421ed880 {
namespace Scaleform
{
	typedef size_t UPInt;

	template <class T, int SID> struct AllocatorGH
	{
	};

	// src: Scaleform 4 SDK (SF_String.h)
	class String
	{
	public:
		enum
		{
			HeapTypeMask = 3
		};

		struct DataDesc
		{
			enum
			{
				Size_LengthIsSizeShift = (sizeof(UPInt) * 8 - 1)
			};

			UPInt GetSize() const { return Size & ~((UPInt)1 << Size_LengthIsSizeShift); }

			UPInt Size;
			volatile int RefCount;
			char Data[1];
		};

		union DataDescUnion
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};

		DataDesc* GetData() const
		{
			DataDescUnion u;
			u.pData = pData;
			u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HeapTypeMask);
			return u.pData;
		}
		UPInt GetSize() const { return GetData()->GetSize(); }
		const char* ToCStr() const { return GetData()->Data; }

		static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);

		struct NoCaseHashFunctor
		{
			UPInt operator()(const String& data) const
			{
				UPInt size = data.GetSize();
				const char* chars = data.ToCStr();
				return BernsteinHashFunctionCIS(chars, size);
			}
		};

		union
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};
	};

	// src: Scaleform 4 SDK (SF_Hash.h)
	template <class C, class U, class HashF> struct HashNode
	{
		struct NodeRef
		{
			const C* pFirst;
			const U* pSecond;
		};

		struct NodeHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};

		struct NodeAltHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};
	};

	template <class C, class HashF> class HashsetCachedNodeEntry
	{
	};

	template <class C, class HashF, class AltHashF, class Allocator, class Entry> class HashSetBase
	{
	public:
		struct TableType;

		template <class CRef> void Add(void* pmemAddr, const CRef& key)
		{
			const UPInt hashValue = HashF()(key);
			add(pmemAddr, key, hashValue);
		}

	private:
		template <class CRef> void add(void* pmemAddr, const CRef& key, UPInt hashValue);

		TableType* pTable;
	};

	typedef HashNode<String, bool, String::NoCaseHashFunctor> NodeT;

	// src: PC_PDB_2019 0x1421ed880 (Scaleform 4 GFx_MovieDef.cpp)
	template void HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorGH<bool, 2>,
		HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> >::Add<NodeT::NodeRef>(void* pmemAddr, const NodeT::NodeRef& key);
}
}   // namespace f4m_1421ed880

// @f4 0x1421ed8e0
// Scaleform::HashSet<Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>::NodeHashF,Scaleform:   sf_hash.h:933
namespace f4m_1421ed8f0 {
// src: PC_PDB_2019 0x1421ed8f0 (declaration types; members are read and written at byte offsets)
// Scaleform::HashSet<StringLH_HashNode<unsigned int,String::NoCaseHashFunctor>, ...>::Add<NodeRef>(const NodeRef&) (symbols file)

// Scaleform::String::BernsteinHashFunctionCIS
uint64_t Scaleform_String_BernsteinHashFunctionCIS(const void* pdata, uint64_t size, uint64_t seed);

// Scaleform::String::DataDesc
struct StringData1421ed8f0
{
    enum { Flag_LengthIsSizeShift = 63 };
    uint64_t Size;
    int32_t RefCount;
    char Data[1];

    uint64_t GetSize() const { return Size & ~((uint64_t)1 << Flag_LengthIsSizeShift); }
};

// Scaleform::String
struct String1421ed8f0
{
    enum { HT_Mask = 3 };
    union DataDescUnion
    {
        StringData1421ed8f0* pData;
        uint64_t HeapTypeBits;
    };
    union
    {
        StringData1421ed8f0* pData;
        uint64_t HeapTypeBits;
    };

    StringData1421ed8f0* GetData() const
    {
        DataDescUnion u;
        u.pData = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(uint64_t)HT_Mask);
        return u.pData;
    }
    uint64_t GetSize() const { return GetData()->GetSize(); }
    const char* ToCStr() const { return GetData()->Data; }
};

// String::NoCaseHashFunctor
struct NoCaseHashFunctor1421ed8f0
{
    uint64_t operator()(const String1421ed8f0& data) const
    {
        uint64_t size = data.GetSize();
        const char* pdata = data.ToCStr();
        return Scaleform_String_BernsteinHashFunctionCIS(pdata, size, 5381);
    }
};

// StringLH_HashNode<unsigned int,NoCaseHashFunctor>::NodeRef
struct NodeRef1421ed8f0
{
    const String1421ed8f0* pFirst;
    const uint32_t* pSecond;

    uint64_t GetHash() const { return NoCaseHashFunctor1421ed8f0()(*pFirst); }
};

// StringLH_HashNode::NodeHashF
struct NodeHashF1421ed8f0
{
    template<class K>
    uint64_t operator()(const K& data) const { return data.GetHash(); }
};

class HashSet1421ed8f0
{
public:
    void* pTable;

    // HashSetBase::add
    void Scaleform_HashSetBase_add_5(void* pmemAddr, const NodeRef1421ed8f0& key, uint64_t hashValue);

    void Scaleform_HashSet_Add_2(const NodeRef1421ed8f0& key);
};

void HashSet1421ed8f0::Scaleform_HashSet_Add_2(const NodeRef1421ed8f0& key)
{
    const uint64_t hashValue = NodeHashF1421ed8f0()(key);
    Scaleform_HashSetBase_add_5(this, key, hashValue);
}
}   // namespace f4m_1421ed8f0

// @f4 0x1421ed940
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>::NodeHashF,Scalef   sf_hash.h:283
namespace f4m_1421ed950 {
namespace Scaleform
{
	typedef size_t UPInt;

	template <class T, int SID> struct AllocatorLH
	{
	};

	namespace GFx
	{
		class ResourceHandle;
	}

	// src: Scaleform 4 SDK (SF_String.h)
	class String
	{
	public:
		enum
		{
			HeapTypeMask = 3
		};

		struct DataDesc
		{
			enum
			{
				Size_LengthIsSizeShift = (sizeof(UPInt) * 8 - 1)
			};

			UPInt GetSize() const { return Size & ~((UPInt)1 << Size_LengthIsSizeShift); }

			UPInt Size;
			volatile int RefCount;
			char Data[1];
		};

		union DataDescUnion
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};

		DataDesc* GetData() const
		{
			DataDescUnion u;
			u.pData = pData;
			u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HeapTypeMask);
			return u.pData;
		}
		UPInt GetSize() const { return GetData()->GetSize(); }
		const char* ToCStr() const { return GetData()->Data; }

		static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);

		struct NoCaseHashFunctor
		{
			UPInt operator()(const String& data) const
			{
				UPInt size = data.GetSize();
				const char* chars = data.ToCStr();
				return BernsteinHashFunctionCIS(chars, size);
			}
		};

		union
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};
	};

	// src: Scaleform 4 SDK (SF_StringHash.h)
	template <class U, class HashF> struct StringLH_HashNode
	{
		struct NodeRef
		{
			const String* pFirst;
			const U* pSecond;
		};

		struct NodeHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};

		struct NodeAltHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};
	};

	template <class C, class HashF> class HashsetCachedNodeEntry
	{
	};

	template <class C, class HashF, class AltHashF, class Allocator, class Entry> class HashSetBase
	{
	public:
		struct TableType;

		template <class CRef> void Add(void* pmemAddr, const CRef& key)
		{
			const UPInt hashValue = HashF()(key);
			add(pmemAddr, key, hashValue);
		}

	private:
		template <class CRef> void add(void* pmemAddr, const CRef& key, UPInt hashValue);

		TableType* pTable;
	};

	typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> NodeT;

	// src: PC_PDB_2019 0x1421ed950 (Scaleform 4 GFx_MovieDef.cpp)
	template void HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorLH<unsigned int, 2>,
		HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> >::Add<NodeT::NodeRef>(void* pmemAddr, const NodeT::NodeRef& key);
}
}   // namespace f4m_1421ed950

// @f4 0x1421ed9b0
// Scaleform::HashSet<Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCa   sf_hash.h:933
namespace f4m_1421ed9c0 {
// src: PC_PDB_2019 0x1421ed9c0 (declaration types; members are read and written at byte offsets)
// Scaleform::HashSet<StringLH_HashNode<GFx::ResourceHandle,String::NoCaseHashFunctor>, ...>::Add<NodeRef>(const NodeRef&) (symbols file)

// Scaleform::String::BernsteinHashFunctionCIS
uint64_t Scaleform_String_BernsteinHashFunctionCIS(const void* pdata, uint64_t size, uint64_t seed);

// Scaleform::String::DataDesc
struct StringData1421ed9c0
{
    enum { Flag_LengthIsSizeShift = 63 };
    uint64_t Size;
    int32_t RefCount;
    char Data[1];

    uint64_t GetSize() const { return Size & ~((uint64_t)1 << Flag_LengthIsSizeShift); }
};

// Scaleform::String
struct String1421ed9c0
{
    enum { HT_Mask = 3 };
    union DataDescUnion
    {
        StringData1421ed9c0* pData;
        uint64_t HeapTypeBits;
    };
    union
    {
        StringData1421ed9c0* pData;
        uint64_t HeapTypeBits;
    };

    StringData1421ed9c0* GetData() const
    {
        DataDescUnion u;
        u.pData = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(uint64_t)HT_Mask);
        return u.pData;
    }
    uint64_t GetSize() const { return GetData()->GetSize(); }
    const char* ToCStr() const { return GetData()->Data; }
};

// String::NoCaseHashFunctor
struct NoCaseHashFunctor1421ed9c0
{
    uint64_t operator()(const String1421ed9c0& data) const
    {
        uint64_t size = data.GetSize();
        const char* pdata = data.ToCStr();
        return Scaleform_String_BernsteinHashFunctionCIS(pdata, size, 5381);
    }
};

// StringLH_HashNode<ResourceHandle,NoCaseHashFunctor>::NodeRef
struct NodeRef1421ed9c0
{
    const String1421ed9c0* pFirst;
    const void* pSecond;   // const ResourceHandle*

    uint64_t GetHash() const { return NoCaseHashFunctor1421ed9c0()(*pFirst); }
};

// StringLH_HashNode::NodeHashF
struct NodeHashF1421ed9c0
{
    template<class K>
    uint64_t operator()(const K& data) const { return data.GetHash(); }
};

class HashSet1421ed9c0
{
public:
    void* pTable;

    // HashSetBase::add
    void Scaleform_HashSetBase_add_6(void* pmemAddr, const NodeRef1421ed9c0& key, uint64_t hashValue);

    void Scaleform_HashSet_Add_3(const NodeRef1421ed9c0& key);
};

void HashSet1421ed9c0::Scaleform_HashSet_Add_3(const NodeRef1421ed9c0& key)
{
    const uint64_t hashValue = NodeHashF1421ed9c0()(key);
    Scaleform_HashSetBase_add_6(this, key, hashValue);
}
}   // namespace f4m_1421ed9c0

// @f4 0x1421eda10
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::   sf_hash.h:283
namespace f4m_1421eda20 {
namespace Scaleform
{
	typedef size_t UPInt;

	template <class T, int SID> struct AllocatorLH
	{
	};

	namespace GFx
	{
		class ResourceHandle;
	}

	// src: Scaleform 4 SDK (SF_String.h)
	class String
	{
	public:
		enum
		{
			HeapTypeMask = 3
		};

		struct DataDesc
		{
			enum
			{
				Size_LengthIsSizeShift = (sizeof(UPInt) * 8 - 1)
			};

			UPInt GetSize() const { return Size & ~((UPInt)1 << Size_LengthIsSizeShift); }

			UPInt Size;
			volatile int RefCount;
			char Data[1];
		};

		union DataDescUnion
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};

		DataDesc* GetData() const
		{
			DataDescUnion u;
			u.pData = pData;
			u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HeapTypeMask);
			return u.pData;
		}
		UPInt GetSize() const { return GetData()->GetSize(); }
		const char* ToCStr() const { return GetData()->Data; }

		static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);

		struct NoCaseHashFunctor
		{
			UPInt operator()(const String& data) const
			{
				UPInt size = data.GetSize();
				const char* chars = data.ToCStr();
				return BernsteinHashFunctionCIS(chars, size);
			}
		};

		union
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};
	};

	// src: Scaleform 4 SDK (SF_StringHash.h)
	template <class U, class HashF> struct StringLH_HashNode
	{
		struct NodeRef
		{
			const String* pFirst;
			const U* pSecond;
		};

		struct NodeHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};

		struct NodeAltHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};
	};

	template <class C, class HashF> class HashsetCachedNodeEntry
	{
	};

	template <class C, class HashF, class AltHashF, class Allocator, class Entry> class HashSetBase
	{
	public:
		struct TableType;

		template <class CRef> void Add(void* pmemAddr, const CRef& key)
		{
			const UPInt hashValue = HashF()(key);
			add(pmemAddr, key, hashValue);
		}

	private:
		template <class CRef> void add(void* pmemAddr, const CRef& key, UPInt hashValue);

		TableType* pTable;
	};

	typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> NodeT;

	// src: PC_PDB_2019 0x1421eda20 (Scaleform 4 GFx_MovieDef.cpp)
	template void HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorLH<GFx::ResourceHandle, 2>,
		HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> >::Add<NodeT::NodeRef>(void* pmemAddr, const NodeT::NodeRef& key);
}
}   // namespace f4m_1421eda20

// @f4 0x1421eda80
// Scaleform::HashSetBase<Scaleform::String,Scaleform::String::NoCaseHashFunctor,Scaleform::String::NoCaseHashFunctor,Scaleform::AllocatorGH<Scaleform::String,2>,Scaleform::HashsetCachedEntry<Scaleform::   sf_hash.h:283
namespace f4m_1421eda90 {
extern uint64_t Scaleform_String_BernsteinHashFunctionCIS(uint64_t, uint64_t, uint64_t);
extern void Scaleform_HashSetBase_add_7(uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_HashSetBase_Add_4(uint64_t argument1,uint64_t argument2,uint64_t *argument3)
{
  uint64_t value1;

  value1 = Scaleform_String_BernsteinHashFunctionCIS((uint64_t)((int64_t)(*argument3 & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*argument3 & 0xfffffffffffffffc) & 0x7fffffffffffffff), (uint64_t)(0x1505));
  Scaleform_HashSetBase_add_7((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(value1));
  return;
}
}   // namespace f4m_1421eda90

// @f4 0x1421edbf0
// Scaleform::Hash<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor,Scaleform::AllocatorGH<bool,2>,Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>,Scaleform::H   sf_hash.h:1390
namespace f4m_1421edc00 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void* Scaleform_HashSetBase_findIndexAlt(void*, void*, void*);

void* Scaleform_Hash_FindAlt(void* apArg1, Object* apArg2, void* apArg3)
{
    void* result = Scaleform_HashSetBase_findIndexAlt(apArg1, apArg3, apArg3);
    if ((__int64)result >= 0)
    {
        apArg2->m8 = result;
        apArg2->m0 = apArg1;
        return apArg2;
    }
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_1421edc00

// @f4 0x1421edc40
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>,Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>::NodeHashF,Scal   sf_hash.h:664
namespace f4m_1421edc50 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void* Scaleform_HashSetBase_findIndexAlt(void*, void*, void*);

void* Scaleform_HashSetBase_FindAlt(void* apArg1, Object* apArg2, void* apArg3)
{
    void* result = Scaleform_HashSetBase_findIndexAlt(apArg1, apArg3, apArg3);
    if ((__int64)result >= 0)
    {
        apArg2->m8 = result;
        apArg2->m0 = apArg1;
        return apArg2;
    }
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_1421edc50

// @f4 0x1421edc90
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>::NodeHashF,Scalef   sf_hash.h:664
namespace f4m_1421edca0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void* Scaleform_HashSetBase_findIndexAlt_2(void*, void*, void*);

void* Scaleform_HashSetBase_FindAlt_2(void* apArg1, Object* apArg2, void* apArg3)
{
    void* result = Scaleform_HashSetBase_findIndexAlt_2(apArg1, apArg3, apArg3);
    if ((__int64)result >= 0)
    {
        apArg2->m8 = result;
        apArg2->m0 = apArg1;
        return apArg2;
    }
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_1421edca0

// @f4 0x1421edce0
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::   sf_hash.h:664
namespace f4m_1421edcf0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void* Scaleform_HashSetBase_findIndexAlt_3(void*, void*, void*);

void* Scaleform_HashSetBase_FindAlt_3(void* apArg1, Object* apArg2, void* apArg3)
{
    void* result = Scaleform_HashSetBase_findIndexAlt_3(apArg1, apArg3, apArg3);
    if ((__int64)result >= 0)
    {
        apArg2->m8 = result;
        apArg2->m0 = apArg1;
        return apArg2;
    }
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_1421edcf0

// @f4 0x1421edd30
// Scaleform::StringHashLH<unsigned int,2,Scaleform::String::NoCaseHashFunctor,Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>,Scaleform::HashsetCachedNodeEntry<Scaleform:   sf_stringhash.h:302
namespace f4m_1421edd40 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void* Scaleform_HashSetBase_findIndexAlt_2(void*, void*, void*);

void* Scaleform_StringHashLH_FindAlt(void* apArg1, Object* apArg2, void* apArg3)
{
    void* result = Scaleform_HashSetBase_findIndexAlt_2(apArg1, apArg3, apArg3);
    if ((__int64)result >= 0)
    {
        apArg2->m8 = result;
        apArg2->m0 = apArg1;
        return apArg2;
    }
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_1421edd40

// @f4 0x1421edd80
// Scaleform::StringHashLH<Scaleform::GFx::ResourceHandle,2,Scaleform::String::NoCaseHashFunctor,Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>,Scalefor   sf_stringhash.h:302
namespace f4m_1421edd90 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void* Scaleform_HashSetBase_findIndexAlt_3(void*, void*, void*);

void* Scaleform_StringHashLH_FindAlt_2(void* apArg1, Object* apArg2, void* apArg3)
{
    void* result = Scaleform_HashSetBase_findIndexAlt_3(apArg1, apArg3, apArg3);
    if ((__int64)result >= 0)
    {
        apArg2->m8 = result;
        apArg2->m0 = apArg1;
        return apArg2;
    }
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_1421edd90

// @f4 0x1421eddd0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourceHandle,Scaleform::GFx::ResourceId::HashOp>,Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::   sf_hash.h:664
namespace f4m_1421edde0 {
struct Table_1421edde0
{
    void* unk00;
    uint64_t mask;
};

struct Container_1421edde0
{
    Table_1421edde0* table;
};

struct Result_1421edde0
{
    Container_1421edde0* owner;
    int64_t index;
};

int64_t Scaleform_HashSetBase_findIndexCore(Container_1421edde0* container, uint32_t* key, uint64_t hash);

Result_1421edde0* Scaleform_HashSetBase_FindAlt_4(Container_1421edde0* container, Result_1421edde0* result, uint32_t* key)
{
    Table_1421edde0* table = container->table;
    if (table != 0)
    {
        uint64_t hash = ((uint64_t)*key >> 8) ^ *key;
        hash &= table->mask;
        int64_t index = Scaleform_HashSetBase_findIndexCore(container, key, hash);
        if (index >= 0)
        {
            result->index = index;
            result->owner = container;
            return result;
        }
    }
    result->owner = 0;
    result->index = 0;
    return result;
}
}   // namespace f4m_1421edde0

// @f4 0x1421ede40
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourceHandle,Scaleform::GFx::ResourceId::HashOp>,Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::   sf_hash.h:676
namespace f4m_1421ede50 {
struct Container_1421edde0;

struct Inner_1421ede50 {
    uint64_t unk00;                  
    uint64_t mask;                   
};

struct Context_1421ede50 {
    Inner_1421ede50* inner;          
};

struct LookupResult_1421ede50 {
    Context_1421ede50* owner;        
    intptr_t item;                   
};
int64_t Scaleform_HashSetBase_findIndexCore(Container_1421edde0*,uint32_t*,uint64_t);

LookupResult_1421ede50* Scaleform_HashSetBase_FindAlt_5(Context_1421ede50* context, LookupResult_1421ede50* result, uint32_t* value)
{
    Inner_1421ede50* inner = context->inner;
    Context_1421ede50* owner = context;
    intptr_t found = -1;
    if (inner != 0) {
        uint32_t number = *value;
        uint64_t key = ((uint64_t)number >> 8) ^ number;
        key &= inner->mask;
        found = Scaleform_HashSetBase_findIndexCore((Container_1421edde0*)context, value, key);
    }
    if (found < 0) {
        owner = 0;
        found = 0;
    }
    result->owner = owner;
    result->item = found;
    return result;
}
}   // namespace f4m_1421ede50

// @f4 0x1421edea0
// Scaleform::HashSetBase<unsigned int,Scaleform::FixedSizeHash<unsigned int>,Scaleform::FixedSizeHash<unsigned int>,Scaleform::AllocatorLH<unsigned int,2>,Scaleform::HashsetCachedEntry<unsigned int,Scal   sf_hash.h:355
namespace f4m_1421edeb0 {
struct Element
{
    uint8_t unknown000[0x18];
};

struct Data
{
    uint8_t unknown000[0x20];
    Element unknown020[1];
};

struct Object
{
    Data* unknown000;
};

int64_t Scaleform_HashSetBase_findIndex();

void* Scaleform_HashSetBase_Get(Object* object)
{
    int64_t index = Scaleform_HashSetBase_findIndex();
    if (index >= 0)
        return &object->unknown000->unknown020[index];
    return nullptr;
}
}   // namespace f4m_1421edeb0

// @f4 0x1421eded0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::ShapeMeshProvider *,Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>,Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider *>    sf_hash.h:383
namespace f4m_1421edee0 {
struct Element
{
    uint8_t unknown000[0x20];
};

struct Object
{
    Element* unknown000;
};

int64_t Scaleform_HashSetBase_findIndexAlt_4(Object* object);

Element* Scaleform_HashSetBase_GetAlt(Object* object)
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt_4(object);
    if (index >= 0)
        return &object->unknown000[index + 1];
    return nullptr;
}
}   // namespace f4m_1421edee0

// @f4 0x1421edf00
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>::NodeHashF,Scalef   sf_hash.h:374
namespace f4m_1421edf10 {
struct Element
{
    uint8_t unknown000[0x20];
};

struct Object
{
    Element* unknown000;
};

int64_t Scaleform_HashSetBase_findIndexAlt_2(Object* object);

Element* Scaleform_HashSetBase_GetAlt_2(Object* object)
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt_2(object);
    if (index >= 0)
        return &object->unknown000[index + 1];
    return nullptr;
}
}   // namespace f4m_1421edf10

// @f4 0x1421edf30
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::   sf_hash.h:374
namespace f4m_1421edf40 {
struct Container_1421edf40 {
    uint8_t* data; 
};

int64_t Scaleform_HashSetBase_findIndexAlt_3(Container_1421edf40* self);

void* Scaleform_HashSetBase_GetAlt_3(Container_1421edf40* self)
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt_3(self);
    if (index >= 0)
        return self->data + (index * 5) * 8 + 0x20;
    return 0;
}
}   // namespace f4m_1421edf40

// @f4 0x1421edf60
// Scaleform::StringHashLH<unsigned int,2,Scaleform::String::NoCaseHashFunctor,Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>,Scaleform::HashsetCachedNodeEntry<Scaleform:   sf_stringhash.h:245
namespace f4m_1421edf70 {
// The key passed to the alternate-hash lookup: one pointer to a string.
struct NoCaseKey_1421edf70
{
    const void* m_string;  // 00
};

// A hash node, 32 bytes: the value at +8.
struct HashNode_1421edf70
{
    uint64_t m_unk00;       // 00
    unsigned int m_value;   // 08
    unsigned int m_unk0c;   // 0C
    uint64_t m_unk10;       // 10
    uint64_t m_unk18;       // 18
};

// The hash set stores its nodes in an array pointed to by its first field.
struct StringHash_1421edf70
{
    HashNode_1421edf70* m_nodes;  // 00

    bool Scaleform_StringHashLH_GetAlt(const NoCaseKey_1421edf70& a_key, unsigned int* a_value) const;
};

// findIndexAlt: returns the node index, or a negative value if not found.
int64_t Scaleform_HashSetBase_findIndexAlt_2(const void* a_set, const NoCaseKey_1421edf70& a_key);

// src: PC_PDB_2019 0x1421edf70
bool StringHash_1421edf70::Scaleform_StringHashLH_GetAlt(const NoCaseKey_1421edf70& a_key, unsigned int* a_value) const
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt_2(this, a_key);
    if (index >= 0) {
        HashNode_1421edf70* node = m_nodes + (index + 1);
        if (node != 0) {
            if (a_value != 0) {
                *a_value = node->m_value;
            }
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1421edf70

// @f4 0x1421edfb0
// Scaleform::StringHashLH<Scaleform::GFx::ResourceHandle,2,Scaleform::String::NoCaseHashFunctor,Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>,Scalefor   sf_stringhash.h:245
namespace f4m_1421edfc0 {
// src: PC_PDB_2019 0x1421edfc0
// Scaleform StringHashLH<ResourceHandle, NoCaseHashFunctor>::GetAlt<String::NoCaseKey> (const): looks the name up
// case-insensitively; when found, optionally copies the resource handle out (adjusting resource references) and
// returns true, otherwise returns false.

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

    struct NoCaseKey
    {
        const String* pStr;
    };

protected:
    void* pData;
};

class StringLH : public String
{
};

namespace GFx
{
class Resource
{
public:
    void AddRef();
    void Release();
};

class ResourceHandle
{
public:
    enum HandleType
    {
        RH_Pointer,
        RH_Index
    };

    ResourceHandle& operator=(const ResourceHandle& src)
    {
        if ((src.HType == RH_Pointer) && src.pResource)
            src.pResource->AddRef();
        if ((HType == RH_Pointer) && pResource)
            pResource->Release();
        HType = src.HType;
        pResource = src.pResource;
        return *this;
    }

    HandleType HType;
    Resource* pResource;
};
}

template <class T, int SID>
struct AllocatorLH
{
};

template <class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
    };

    StringLH First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    template <class K>
    const C* GetAlt(const K& key) const
    {
        __int64 index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }

private:
    const Entry& E(unsigned __int64 index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

    template <class K>
    __int64 findIndexAlt(const K& key) const;

    TableType* pTable;
};

template <class U, int SID, class HashF, class HashNode, class Entry>
class StringHashLH
{
public:
    template <class K>
    bool GetAlt(const K& key, U* pvalue) const;

    HashSetBase<HashNode, typename HashNode::NodeHashF, typename HashNode::NodeAltHashF, AllocatorLH<U, SID>, Entry> mHash;
};

typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> ResourceNode;
typedef HashsetCachedNodeEntry<ResourceNode, ResourceNode::NodeHashF> ResourceEntry;

template <>
template <>
bool StringHashLH<GFx::ResourceHandle, 2, String::NoCaseHashFunctor, ResourceNode, ResourceEntry>::GetAlt<
    String::NoCaseKey>(const String::NoCaseKey& key, GFx::ResourceHandle* pvalue) const
{
    const ResourceNode* p = mHash.GetAlt(key);
    if (p)
    {
        if (pvalue)
            *pvalue = p->Second;
        return true;
    }
    return false;
}
}
}   // namespace f4m_1421edfc0

// @f4 0x1421ee040
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::StringLH,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >,Scaleform::HashNode<Scaleform::GFx::ResourceId,Scalefor   sf_hash.h:383
namespace f4m_1421ee050 {
struct Element
{
    uint8_t unknown000[0x20];
};

struct Object
{
    Element* unknown000;
};

int64_t Scaleform_HashSetBase_findIndexAlt_5(Object* object);

Element* Scaleform_HashSetBase_GetAlt_4(Object* object)
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt_5(object);
    if (index >= 0)
        return &object->unknown000[index + 1];
    return nullptr;
}
}   // namespace f4m_1421ee050

// @f4 0x1421ee080
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::ShapeMeshProvider *,Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>,Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider *>    sf_hash.h:263
namespace f4m_1421ee090 {
struct RefBase_1421ee090 {
    virtual void V0();
    virtual void AddRef();
    virtual void Release();
};
struct ShapeMesh_1421ee090 {
    uint64_t u00, u08;
    RefBase_1421ee090 ref;
};
struct PtrShape_1421ee090 { ShapeMesh_1421ee090* pObject; };
struct NodeRef_1421ee090 { ShapeMesh_1421ee090* const* pFirst; const PtrShape_1421ee090* pSecond; };
struct HashNode_1421ee090 {
    ShapeMesh_1421ee090* first;
    PtrShape_1421ee090 second;
    void operator=(const NodeRef_1421ee090& src) {
        first = *src.pFirst;
        const PtrShape_1421ee090* s = src.pSecond;
        if (s->pObject) s->pObject->ref.AddRef();
        if (second.pObject) second.pObject->ref.Release();
        second.pObject = s->pObject;
    }
};
struct Entry_1421ee090 {
    int64_t nextInChain;
    uint64_t cachedHash;
    HashNode_1421ee090 value;
};
struct Table_1421ee090 { uint64_t entryCount; uint64_t sizeMask; Entry_1421ee090 entries[1]; };
extern "C" void Scaleform_HashSetBase_add_8(void* self, void* pmemAddr, const NodeRef_1421ee090& key, uint64_t hash);
static inline uint64_t FixedHash8_1421ee090(const void* data) {
    uint64_t size = 8;
    const uint8_t* p = static_cast<const uint8_t*>(data);
    uint64_t h = 5381;
    while (size) {
        h = h * 65599 + p[--size];
    }
    return h;
}
struct HashSet_1421ee090 {
    Table_1421ee090* pTable;
    int64_t FindIndexCore(const NodeRef_1421ee090& key, uint64_t hashValue) const {
        int64_t index = static_cast<int64_t>(hashValue);
        const Entry_1421ee090* e = &pTable->entries[index];
        if (e->nextInChain == -2 || e->cachedHash != hashValue) return -1;
        for (;;) {
            if (e->cachedHash == hashValue && e->value.first == *key.pFirst) return index;
            index = e->nextInChain;
            if (index == -1) break;
            e = &pTable->entries[index];
        }
        return -1;
    }
    void Set(void* pmemAddr, const NodeRef_1421ee090& key);
};
// src: PC_PDB_2019 0x1421ee090
void HashSet_1421ee090::Set(void* pmemAddr, const NodeRef_1421ee090& key) {
    uint64_t hashValue = FixedHash8_1421ee090(key.pFirst);
    int64_t index = -1;
    if (pTable != 0) {
        index = FindIndexCore(key, hashValue & pTable->sizeMask);
    }
    if (index >= 0) {
        pTable->entries[index].value = key;
    } else {
        Scaleform_HashSetBase_add_8(this, pmemAddr, key, hashValue);
    }
}
}   // namespace f4m_1421ee090

// @f4 0x1421ee1b0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::StringLH,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >,Scaleform::HashNode<Scaleform::GFx::ResourceId,Scalefor   sf_hash.h:263
namespace f4m_1421ee1c0 {
// src: PC_PDB_2019 0x1421ee1c0
// Scaleform::HashSetBase<HashNode<GFx::ResourceId, StringLH, FixedSizeHash<GFx::ResourceId>>, ...>::Set<NodeRef>
// (Scaleform/GFx/GFx_MovieDef.cpp): stores the value for a resource id, adding a new entry when it is not present.

struct ResourceIdStandIn
{
    uint32_t idValue;
    bool operator==(const ResourceIdStandIn& other) const { return idValue == other.idValue; }
};

struct StringLHStandIn
{
    void* dataDesc;
};

// Scaleform::String::operator=(const String&)
void Scaleform_String_op_assign(StringLHStandIn* destination, const StringLHStandIn* source);

struct ResourceNodeRef
{
    const ResourceIdStandIn* pFirst;
    const StringLHStandIn* pSecond;
};

struct ResourceHashNode
{
    ResourceIdStandIn first;
    StringLHStandIn second;

    ResourceHashNode& operator=(const ResourceNodeRef& src)
    {
        first = *src.pFirst;
        Scaleform_String_op_assign(&second, src.pSecond);
        return *this;
    }
};

struct ResourceHashEntry
{
    int64_t nextInChain;      // -2 empty, -1 end of chain
    uint64_t hashValue;
    ResourceHashNode value;

    bool IsEmpty() const { return nextInChain == -2; }
};

struct ResourceHashTable
{
    uint64_t entryCount;
    uint64_t sizeMask;
    ResourceHashEntry entries[1];
};

inline uint64_t HashResourceIdBytes(const void* data, uint64_t size)
{
    const uint8_t* bytes = (const uint8_t*)data;
    uint64_t hash = 5381;
    do
    {
        size--;
        hash = hash * 65599 + bytes[size];
    } while (size > 0);
    return hash;
}

struct ResourceHashSet
{
    ResourceHashTable* pTable;

    // Scaleform HashSetBase::add<NodeRef>
    void Scaleform_HashSetBase_add_9(void* pmemAddr, const ResourceNodeRef& key, uint64_t hashValue);

    ResourceHashEntry& E(int64_t index) { return pTable->entries[index]; }

    int64_t FindIndexCore(const ResourceNodeRef& key, uint64_t hashValue)
    {
        int64_t index = (int64_t)hashValue;
        ResourceHashEntry* entry = &E(index);
        if (entry->IsEmpty() || entry->hashValue != hashValue)
            return -1;
        for (;;)
        {
            if (entry->hashValue == hashValue && entry->value.first == *key.pFirst)
                return index;
            index = entry->nextInChain;
            if (index == -1)
                break;
            entry = &E(index);
        }
        return -1;
    }

    void Scaleform_HashSetBase_Set(void* pmemAddr, const ResourceNodeRef& key);
};

void ResourceHashSet::Scaleform_HashSetBase_Set(void* pmemAddr, const ResourceNodeRef& key)
{
    uint64_t hashValue = HashResourceIdBytes(key.pFirst, sizeof(ResourceIdStandIn));
    int64_t index = -1;
    if (pTable != 0)
        index = FindIndexCore(key, hashValue & pTable->sizeMask);
    if (index >= 0)
        E(index).value = key;
    else
        Scaleform_HashSetBase_add_9(pmemAddr, key, hashValue);
}
}   // namespace f4m_1421ee1c0

// @f4 0x1421ee2b0
// Scaleform::HashSetBase<Scaleform::String,Scaleform::String::NoCaseHashFunctor,Scaleform::String::NoCaseHashFunctor,Scaleform::AllocatorGH<Scaleform::String,2>,Scaleform::HashsetCachedEntry<Scaleform::   sf_hash.h:263
namespace f4m_1421ee2c0 {
namespace Scaleform {

struct StringData {
    unsigned __int64 LengthAndFlags;  // length in the low 63 bits
    unsigned int RefCount;
    char Text[1];
};

struct String {
    unsigned __int64 HeapTypeBits;  // StringData pointer with flag bits in the low two bits
};

struct StringLH : String {};

struct HashSetBase {
    struct TableType {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };
    TableType* pTable;
};

}  // namespace Scaleform

extern "C" unsigned __int64 Scaleform_String_BernsteinHashFunctionCIS(const void* text, unsigned __int64 length, unsigned __int64 init);
extern "C" __int64 Scaleform_HashSetBase_findIndexCore_2(Scaleform::HashSetBase* self, const Scaleform::StringLH* key, unsigned __int64 hashAndMask);
extern "C" void Scaleform_String_op_assign(Scaleform::String* dest, const Scaleform::StringLH* src);
extern "C" void Scaleform_HashSetBase_add_10(Scaleform::HashSetBase* self, void* pmemAddr, const Scaleform::StringLH* key, unsigned __int64 hash);

void Scaleform_HashSetBase_Set_2(Scaleform::HashSetBase* self, void* pmemAddr, const Scaleform::StringLH* key)
{
    Scaleform::StringData* data = (Scaleform::StringData*)(key->HeapTypeBits & 0xFFFFFFFFFFFFFFFCull);
    unsigned __int64 hash = Scaleform_String_BernsteinHashFunctionCIS(data->Text, data->LengthAndFlags & 0x7FFFFFFFFFFFFFFFull, 0x1505ull);
    Scaleform::HashSetBase::TableType* table = self->pTable;
    if (table != nullptr)
    {
        __int64 index = Scaleform_HashSetBase_findIndexCore_2(self, key, hash & table->SizeMask);
        if (index >= 0)
        {
            Scaleform::String* dest = (Scaleform::String*)&table[index + 2].EntryCount + index;
            Scaleform_String_op_assign(dest, key);
            return;
        }
    }
    Scaleform_HashSetBase_add_10(self, pmemAddr, key, hash);
}
}   // namespace f4m_1421ee2c0

// @f4 0x1421ee360
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::ShapeMeshProvider *,Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>,Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider *>    sf_hash.h:741
namespace f4m_1421ee370 {
extern "C" {
void __fastcall Scaleform_HashSetBase_CheckExpand(void* self, void* pmemAddr);
void* __fastcall Scaleform_HashsetCachedNodeEntry_ctor(void* dst, const void* src);
}

namespace Scaleform {

struct RefBase_1421ee370 {
    virtual void Dummy0();
    virtual void AddRef();
    virtual void Release();
};

struct RefObj_1421ee370 {
    uint64_t pad[2];
    RefBase_1421ee370 base;
};

struct Ptr_1421ee370 {
    RefObj_1421ee370* pObject;
    void Construct(const Ptr_1421ee370& src) {
        if (src.pObject) {
            src.pObject->base.AddRef();
        }
        pObject = src.pObject;
    }
    void operator=(const Ptr_1421ee370& src) {
        if (src.pObject) {
            src.pObject->base.AddRef();
        }
        if (pObject) {
            pObject->base.Release();
        }
        pObject = src.pObject;
    }
};

struct HashNode_1421ee370 {
    void* First;
    Ptr_1421ee370 Second;
    void Construct(const HashNode_1421ee370& src) {
        First = src.First;
        Second.Construct(src.Second);
    }
    void operator=(const HashNode_1421ee370& src) {
        First = src.First;
        Second = src.Second;
    }
};

struct Entry_1421ee370 {
    intptr_t NextInChain;
    size_t HashValue;
    HashNode_1421ee370 Value;
    Entry_1421ee370(const Entry_1421ee370& o) {
        Scaleform_HashsetCachedNodeEntry_ctor(this, &o);
    }
    void SetValue(const HashNode_1421ee370& k) { Value = k; }
};

struct TableType_1421ee370 {
    size_t EntryCount;
    size_t SizeMask;
    Entry_1421ee370 Entries[1];
};

struct HashSetBase_1421ee370 {
    TableType_1421ee370* pTable;
    Entry_1421ee370& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const HashNode_1421ee370& key, size_t hashValue);
};

// Inserts a cached-hash refcounted object entry into the coalesced hash set.
// src: PC_PDB_2019 0x1421ee370
void HashSetBase_1421ee370::add(void* pmemAddr, const HashNode_1421ee370& key, size_t hashValue) {
    Scaleform_HashSetBase_CheckExpand(this, pmemAddr);
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry_1421ee370* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.Construct(key);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry_1421ee370* pblank = &E(blankIndex);
        size_t naturalIndex = pe->HashValue;
        if (naturalIndex == hashValue) {
            new (pblank) Entry_1421ee370(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry_1421ee370* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry_1421ee370(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
    pe->HashValue = hashValue;
}

} // namespace Scaleform
}   // namespace f4m_1421ee370

// @f4 0x1421ee500
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourceHandle,Scaleform::GFx::ResourceId::HashOp>,Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::   sf_hash.h:741
namespace f4m_1421ee510 {
extern "C" {
void __fastcall Scaleform_HashSetBase_CheckExpand_2(void* self, void* pmemAddr);
void __fastcall GFx_Resource_AddRef(void* p);
void __fastcall Scaleform_HashNode_op_assign(void* dst, const void* src);
}

namespace Scaleform {

struct HashNode_1421ee510 {
    uint32_t FirstId;
    uint32_t pad04;
    uint32_t HType;
    uint32_t pad0c;
    void* pResource;
    HashNode_1421ee510(const HashNode_1421ee510& o)
        : FirstId(o.FirstId), HType(o.HType), pResource(o.pResource) {
        if (HType == 0 && pResource) {
            GFx_Resource_AddRef(pResource);
        }
    }
};

struct Entry_1421ee510 {
    intptr_t NextInChain;
    HashNode_1421ee510 Value;
    Entry_1421ee510(const Entry_1421ee510& o) : NextInChain(o.NextInChain), Value(o.Value) {}
};

struct TableType_1421ee510 {
    size_t EntryCount;
    size_t SizeMask;
    Entry_1421ee510 Entries[1];
};

struct HashSetBase_1421ee510 {
    TableType_1421ee510* pTable;
    Entry_1421ee510& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const HashNode_1421ee510& key, size_t hashValue);
};

// Inserts a ResourceId-to-ResourceHandle hash node into the coalesced hash set.
// src: PC_PDB_2019 0x1421ee510
void HashSetBase_1421ee510::add(void* pmemAddr, const HashNode_1421ee510& key, size_t hashValue) {
    Scaleform_HashSetBase_CheckExpand_2(this, pmemAddr);
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry_1421ee510* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.FirstId = key.FirstId;
        pe->Value.HType = key.HType;
        pe->Value.pResource = key.pResource;
        if (pe->Value.HType == 0 && pe->Value.pResource) {
            GFx_Resource_AddRef(pe->Value.pResource);
        }
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry_1421ee510* pblank = &E(blankIndex);
        uint32_t id = pe->Value.FirstId;
        size_t naturalIndex = ((id >> 8) ^ id) & pTable->SizeMask;
        if (naturalIndex == hashValue) {
            new (pblank) Entry_1421ee510(*pe);
            Scaleform_HashNode_op_assign(&pe->Value, &key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry_1421ee510* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry_1421ee510(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            Scaleform_HashNode_op_assign(&pe->Value, &key);
            pe->NextInChain = -1;
        }
    }
}

} // namespace Scaleform
}   // namespace f4m_1421ee510

// @f4 0x1421eec00
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::ShapeMeshProvider *,Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>,Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider *>    sf_hash.h:741
namespace f4m_1421eec10 {
extern "C" {
void __fastcall Scaleform_HashSetBase_setRawCapacity(void* self, void* pmemAddr, size_t newSize);
void* __fastcall Scaleform_HashsetCachedNodeEntry_ctor(void* dst, const void* src);
}

namespace Scaleform {

struct RefBase_1421eec10 {
    virtual void Dummy0();
    virtual void AddRef();
    virtual void Release();
};

struct RefObj_1421eec10 {
    uint64_t pad[2];
    RefBase_1421eec10 base;
};

struct Ptr_1421eec10 {
    RefObj_1421eec10* pObject;
    void Construct(const Ptr_1421eec10& src) {
        if (src.pObject) {
            src.pObject->base.AddRef();
        }
        pObject = src.pObject;
    }
    void operator=(const Ptr_1421eec10& src) {
        if (src.pObject) {
            src.pObject->base.AddRef();
        }
        if (pObject) {
            pObject->base.Release();
        }
        pObject = src.pObject;
    }
};

struct NodeRef_1421eec10 {
    void* const* pFirst;
    const Ptr_1421eec10* pSecond;
};
struct HashNode_1421eec10 {
    void* First;
    Ptr_1421eec10 Second;
    void Construct(const NodeRef_1421eec10& src) {
        First = *src.pFirst;
        Second.Construct(*src.pSecond);
    }
    void operator=(const NodeRef_1421eec10& src) {
        First = *src.pFirst;
        Second = *src.pSecond;
    }
};

struct Entry_1421eec10 {
    intptr_t NextInChain;
    size_t HashValue;
    HashNode_1421eec10 Value;
    Entry_1421eec10(const Entry_1421eec10& o) {
        Scaleform_HashsetCachedNodeEntry_ctor(this, &o);
    }
    void SetValue(const NodeRef_1421eec10& k) { Value = k; }
};

struct TableType_1421eec10 {
    size_t EntryCount;
    size_t SizeMask;
    Entry_1421eec10 Entries[1];
};

struct HashSetBase_1421eec10 {
    TableType_1421eec10* pTable;
    Entry_1421eec10& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const NodeRef_1421eec10& key, size_t hashValue);
};

// Inserts a cached-hash refcounted object entry into the coalesced hash set.
// src: PC_PDB_2019 0x1421eec10
void HashSetBase_1421eec10::add(void* pmemAddr, const NodeRef_1421eec10& key, size_t hashValue) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry_1421eec10* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.Construct(key);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry_1421eec10* pblank = &E(blankIndex);
        size_t naturalIndex = pe->HashValue;
        if (naturalIndex == hashValue) {
            new (pblank) Entry_1421eec10(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry_1421eec10* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry_1421eec10(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
    pe->HashValue = hashValue;
}

} // namespace Scaleform
}   // namespace f4m_1421eec10

// @f4 0x1421eedf0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourceHandle,Scaleform::GFx::ResourceId::HashOp>,Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::   sf_hash.h:741
namespace f4m_1421eee00 {
extern "C" {
void __fastcall Scaleform_HashSetBase_setRawCapacity_2(void* self, void* pmemAddr, size_t newSize);
void __fastcall GFx_Resource_AddRef(void* p);
void* __fastcall Scaleform_HashNode_op_assign_2(void* dst, const void* src);
}

namespace Scaleform {

struct ResourceHandle_1421eee00 {
    uint32_t HType;
    void* pResource;
    ResourceHandle_1421eee00(const ResourceHandle_1421eee00& o) : HType(o.HType), pResource(o.pResource) {
        if (HType == 0 && pResource) {
            GFx_Resource_AddRef(pResource);
        }
    }
    void Construct(const ResourceHandle_1421eee00& o) {
        HType = o.HType;
        pResource = o.pResource;
        if (HType == 0 && pResource) {
            GFx_Resource_AddRef(pResource);
        }
    }
};

struct NodeRef_1421eee00 {
    const uint32_t* pFirst;
    const ResourceHandle_1421eee00* pSecond;
};

struct HashNode_1421eee00 {
    uint32_t FirstId;
    ResourceHandle_1421eee00 Second;
    HashNode_1421eee00(const HashNode_1421eee00& o) : FirstId(o.FirstId), Second(o.Second) {}
    void Construct(const NodeRef_1421eee00& o) {
        FirstId = *o.pFirst;
        Second.Construct(*o.pSecond);
    }
};

struct Entry_1421eee00 {
    intptr_t NextInChain;
    HashNode_1421eee00 Value;
    Entry_1421eee00(const Entry_1421eee00& o) : NextInChain(o.NextInChain), Value(o.Value) {}
};

struct TableType_1421eee00 {
    size_t EntryCount;
    size_t SizeMask;
    Entry_1421eee00 Entries[1];
};

struct HashSetBase_1421eee00 {
    TableType_1421eee00* pTable;
    Entry_1421eee00& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const NodeRef_1421eee00& key, size_t hashValue);
};

// Inserts a ResourceId-to-ResourceHandle node ref into the coalesced hash set.
// src: PC_PDB_2019 0x1421eee00
void HashSetBase_1421eee00::add(void* pmemAddr, const NodeRef_1421eee00& key, size_t hashValue) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_2(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_2(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry_1421eee00* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.Construct(key);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry_1421eee00* pblank = &E(blankIndex);
        uint32_t id = pe->Value.FirstId;
        size_t naturalIndex = ((id >> 8) ^ id) & pTable->SizeMask;
        if (naturalIndex == hashValue) {
            new (pblank) Entry_1421eee00(*pe);
            Scaleform_HashNode_op_assign_2(&pe->Value, &key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry_1421eee00* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry_1421eee00(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            Scaleform_HashNode_op_assign_2(&pe->Value, &key);
            pe->NextInChain = -1;
        }
    }
}

} // namespace Scaleform
}   // namespace f4m_1421eee00

// @f4 0x1421ef8f0
// Scaleform::HashSetBase<unsigned int,Scaleform::FixedSizeHash<unsigned int>,Scaleform::FixedSizeHash<unsigned int>,Scaleform::AllocatorLH<unsigned int,2>,Scaleform::HashsetCachedEntry<unsigned int,Scal   sf_hash.h:681
namespace f4m_1421ef900 {
// src: PC_PDB_2019 0x1421ef900
// Scaleform HashSetBase<unsigned int>::findIndex: -1 for an empty table, otherwise hashes the key bytes and
// returns the index of the matching entry in its bucket chain, or -1.

namespace Scaleform
{
template <class C>
class FixedSizeHash
{
public:
    unsigned __int64 operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        unsigned __int64 size = sizeof(C);
        unsigned __int64 h = 5381;
        while (size > 0)
        {
            size--;
            h = ((h << 16) + (h << 6) - h) + (unsigned __int64)p[size];
        }
        return h;
    }
};

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return data.GetHash();
        }
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return HashF()(data);
        }
    };

    bool operator==(const C& key) const { return First == key; }
    unsigned __int64 GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashF()(Value) & maskValue; }

    __int64 NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashF()(Value) & maskValue; }

    __int64 NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

private:
    const Entry& E(unsigned __int64 index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

    template <class K>
    __int64 findIndex(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = HashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const
    {
        unsigned __int64 index = hashValue;
        const Entry* e = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;
        for (;;)
        {
            if ((e->GetCachedHash(pTable->SizeMask) == hashValue) && (e->Value == key))
                return index;
            index = e->NextInChain;
            if (index == (unsigned __int64)-1)
                break;
            e = &E(index);
        }
        return -1;
    }

    TableType* pTable;
};

template <>
template <>
__int64 HashSetBase<unsigned int, FixedSizeHash<unsigned int>, FixedSizeHash<unsigned int>, AllocatorLH<unsigned int, 2>,
                    HashsetCachedEntry<unsigned int, FixedSizeHash<unsigned int> > >::findIndex<unsigned int>(const unsigned int& key) const
{
    if (!pTable)
        return -1;
    unsigned __int64 hashValue = FixedSizeHash<unsigned int>()(key) & pTable->SizeMask;
    return findIndexCore(key, hashValue);
}
}
}   // namespace f4m_1421ef900

// @f4 0x1421ef980
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::ShapeMeshProvider *,Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>,Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider *>    sf_hash.h:690
namespace f4m_1421ef990 {
namespace Scaleform
{
namespace Render
{
struct ShapeMeshProvider;  // src: PC_PDB_2019 0x1421ef990
} // namespace Render

struct ShapeMeshProviderPtr  // src: PDB 1.10.155
{
    Render::ShapeMeshProvider* pObject;  // 0x00
    Render::ShapeMeshProvider** pPrev;   // 0x08
};

struct HashsetCachedNodeEntry  // src: PDB 1.10.155
{
    unsigned __int64 NextInChain;  // 0x00
    unsigned __int64 HashValue;    // 0x08
    ShapeMeshProviderPtr Value;    // 0x10
};

struct TableType  // src: PDB 1.10.155
{
    unsigned __int64 EntryCount;        // 0x00
    unsigned __int64 SizeMask;          // 0x08
    HashsetCachedNodeEntry Entries[1];  // 0x10
};

struct HashSetBase  // src: PDB 1.10.155
{
    TableType* pTable;  // 0x00
};
} // namespace Scaleform

// HashSetBase<...>::findIndexAlt  // src: PC_PDB_2019 0x1421ef990
unsigned __int64 Scaleform_HashSetBase_findIndexAlt_4(Scaleform::HashSetBase* self,
                               Scaleform::Render::ShapeMeshProvider* const& key)
{
    Scaleform::TableType* pTable = self->pTable;
    if (pTable == nullptr)
        return (unsigned __int64)-1;

    const unsigned __int8* pKeyBytes = (const unsigned __int8*)&key;
    unsigned __int64 remaining = 8;
    unsigned __int64 hash = 5381;
    do
    {
        hash = hash * 65599 + pKeyBytes[--remaining];
    } while (remaining != 0);

    unsigned __int64 hashIndex = hash & pTable->SizeMask;
    unsigned __int64 index = hashIndex;
    Scaleform::HashsetCachedNodeEntry* entry = &pTable->Entries[index];
    if (entry->NextInChain == (unsigned __int64)-2 || entry->HashValue != hashIndex)
    {
        index = (unsigned __int64)-1;
    }
    else
    {
        while (entry->HashValue != hashIndex || entry->Value.pObject != key)
        {
            index = entry->NextInChain;
            if (index == (unsigned __int64)-1)
            {
                index = (unsigned __int64)-1;
                break;
            }
            entry = &pTable->Entries[index];
        }
    }
    return index;
}
}   // namespace f4m_1421ef990

// @f4 0x1421efa10
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>,Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>::NodeHashF,Scal   sf_hash.h:690
namespace f4m_1421efa20 {
struct SFString_1422e4560
{
    struct DataDesc
    {
        uint64_t Size;
        volatile int32_t RefCount;
        char Data[1];
        uint64_t GetSize() const { return Size & 0x7FFFFFFFFFFFFFFFull; }
    };
    union DataDescUnion
    {
        DataDesc* pData;
        uint64_t HeapTypeBits;
    };
    DataDescUnion u;
    DataDesc* GetData() const
    {
        DataDescUnion d;
        d.pData = u.pData;
        d.HeapTypeBits = (d.HeapTypeBits & ~(uint64_t)3);
        return d.pData;
    }
    uint64_t GetSize() const { return GetData()->GetSize(); }
    const char* ToCStr() const { return GetData()->Data; }
};

struct NoCaseKey_1422e4560
{
    const SFString_1422e4560* pStr;
};

uint64_t Scaleform_String_BernsteinHashFunctionCIS(const void* pdata, uint64_t size, uint64_t seed);

struct TableType_1422e4560
{
    uint64_t EntryCount;
    uint64_t SizeMask;
};

struct HashSet_1422e4560
{
    TableType_1422e4560* pTable;
    int64_t Scaleform_HashSetBase_findIndexCore_3(const NoCaseKey_1422e4560& key, uint64_t hashValue) const;
    int64_t Scaleform_HashSetBase_findIndexAlt_6(const NoCaseKey_1422e4560& key) const;
};

inline uint64_t AltHash_1422e4560(const NoCaseKey_1422e4560& key)
{
    return Scaleform_String_BernsteinHashFunctionCIS(key.pStr->ToCStr(), key.pStr->GetSize(), 5381);
}

int64_t HashSet_1422e4560::Scaleform_HashSetBase_findIndexAlt_6(const NoCaseKey_1422e4560& key) const
{
    if (!pTable)
        return -1;
    uint64_t hashValue = AltHash_1422e4560(key) & pTable->SizeMask;
    return Scaleform_HashSetBase_findIndexCore_3(key, hashValue);
}
}   // namespace f4m_1421efa20

// @f4 0x1421efa80
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>::NodeHashF,Scalef   sf_hash.h:690
namespace f4m_1421efa90 {
struct SFString_1421efa90
{
    struct DataDesc
    {
        uint64_t Size;
        volatile int32_t RefCount;
        char Data[1];
        uint64_t GetSize() const { return Size & 0x7FFFFFFFFFFFFFFFull; }
    };
    union DataDescUnion
    {
        DataDesc* pData;
        uint64_t HeapTypeBits;
    };
    DataDescUnion u;
    DataDesc* GetData() const
    {
        DataDescUnion d;
        d.pData = u.pData;
        d.HeapTypeBits = (d.HeapTypeBits & ~(uint64_t)3);
        return d.pData;
    }
    uint64_t GetSize() const { return GetData()->GetSize(); }
    const char* ToCStr() const { return GetData()->Data; }
};

struct NoCaseKey_1421efa90
{
    const SFString_1421efa90* pStr;
};

uint64_t Scaleform_String_BernsteinHashFunctionCIS(const void* pdata, uint64_t size, uint64_t seed);

struct TableType_1421efa90
{
    uint64_t EntryCount;
    uint64_t SizeMask;
};

struct HashSet_1421efa90
{
    TableType_1421efa90* pTable;
    int64_t Scaleform_HashSetBase_findIndexCore_4(const NoCaseKey_1421efa90& key, uint64_t hashValue) const;
    int64_t Scaleform_HashSetBase_findIndexAlt_2(const NoCaseKey_1421efa90& key) const;
};

inline uint64_t AltHash_1421efa90(const NoCaseKey_1421efa90& key)
{
    return Scaleform_String_BernsteinHashFunctionCIS(key.pStr->ToCStr(), key.pStr->GetSize(), 5381);
}

int64_t HashSet_1421efa90::Scaleform_HashSetBase_findIndexAlt_2(const NoCaseKey_1421efa90& key) const
{
    if (!pTable)
        return -1;
    uint64_t hashValue = AltHash_1421efa90(key) & pTable->SizeMask;
    return Scaleform_HashSetBase_findIndexCore_4(key, hashValue);
}
}   // namespace f4m_1421efa90

// @f4 0x1421efaf0
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::   sf_hash.h:690
namespace f4m_1421efb00 {
struct SFString_1421efb00
{
    struct DataDesc
    {
        uint64_t Size;
        volatile int32_t RefCount;
        char Data[1];
        uint64_t GetSize() const { return Size & 0x7FFFFFFFFFFFFFFFull; }
    };
    union DataDescUnion
    {
        DataDesc* pData;
        uint64_t HeapTypeBits;
    };
    DataDescUnion u;
    DataDesc* GetData() const
    {
        DataDescUnion d;
        d.pData = u.pData;
        d.HeapTypeBits = (d.HeapTypeBits & ~(uint64_t)3);
        return d.pData;
    }
    uint64_t GetSize() const { return GetData()->GetSize(); }
    const char* ToCStr() const { return GetData()->Data; }
};

struct NoCaseKey_1421efb00
{
    const SFString_1421efb00* pStr;
};

uint64_t Scaleform_String_BernsteinHashFunctionCIS(const void* pdata, uint64_t size, uint64_t seed);

struct TableType_1421efb00
{
    uint64_t EntryCount;
    uint64_t SizeMask;
};

struct HashSet_1421efb00
{
    TableType_1421efb00* pTable;
    int64_t Scaleform_HashSetBase_findIndexCore_5(const NoCaseKey_1421efb00& key, uint64_t hashValue) const;
    int64_t Scaleform_HashSetBase_findIndexAlt_3(const NoCaseKey_1421efb00& key) const;
};

inline uint64_t AltHash_1421efb00(const NoCaseKey_1421efb00& key)
{
    return Scaleform_String_BernsteinHashFunctionCIS(key.pStr->ToCStr(), key.pStr->GetSize(), 5381);
}

int64_t HashSet_1421efb00::Scaleform_HashSetBase_findIndexAlt_3(const NoCaseKey_1421efb00& key) const
{
    if (!pTable)
        return -1;
    uint64_t hashValue = AltHash_1421efb00(key) & pTable->SizeMask;
    return Scaleform_HashSetBase_findIndexCore_5(key, hashValue);
}
}   // namespace f4m_1421efb00

// @f4 0x1421efb90
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::StringLH,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >,Scaleform::HashNode<Scaleform::GFx::ResourceId,Scalefor   sf_hash.h:690
namespace f4m_1421efba0 {
namespace Scaleform {

class StringLH {
public:
    void* pData;
};

template <class T>
class FixedSizeHash {
public:
    static size_t SDBM_Hash(const void* dataIn, size_t size, size_t seed = 5381)
    {
        const unsigned char* data = static_cast<const unsigned char*>(dataIn);
        size_t h = seed;
        while (size > 0) {
            --size;
            h = (h << 16) + (h << 6) - h + static_cast<size_t>(data[size]);
        }
        return h;
    }

    size_t operator()(const T& data) const
    {
        return SDBM_Hash(&data, sizeof(T));
    }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;

    struct NodeHashF {
        template <class K>
        size_t operator()(const K& data) const
        {
            return HashF()(data);
        }
    };

    struct NodeAltHashF {
        template <class K>
        size_t operator()(const K& data) const
        {
            return HashF()(data);
        }
    };
};

template <class T, int SID>
struct AllocatorLH {
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    intptr_t NextInChain;
    size_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    size_t GetCachedHash(size_t) const { return HashValue; }
};

namespace GFx {

class ResourceId {
public:
    unsigned long Id;

    bool operator==(const ResourceId& other) const
    {
        return Id == other.Id;
    }
};

}

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        size_t EntryCount;
        size_t SizeMask;
    };

    TableType* pTable;

    const Entry& E(size_t index) const
    {
        return reinterpret_cast<const Entry*>(pTable + 1)[index];
    }

private:
    template <class K>
    __int64 findIndexAlt(const K& key) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
template <class K>
__int64 HashSetBase<C, HashF, AltHashF, Allocator, Entry>::findIndexAlt(const K& key) const
{
    if (pTable == 0)
        return -1;

    size_t hashValue = AltHashF()(key) & pTable->SizeMask;
    __int64 index = static_cast<__int64>(hashValue);
    const Entry* e = &E(static_cast<size_t>(index));
    if (e->IsEmpty() || e->GetCachedHash(pTable->SizeMask) != hashValue)
        return -1;

    for (;;) {
        if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value.First == key)
            return index;

        index = e->NextInChain;
        if (index == -1)
            break;

        e = &E(static_cast<size_t>(index));
    }

    return -1;
}

typedef HashNode<GFx::ResourceId, StringLH, FixedSizeHash<GFx::ResourceId> > ResourceIdNode;
typedef HashSetBase<
    ResourceIdNode,
    ResourceIdNode::NodeHashF,
    ResourceIdNode::NodeAltHashF,
    AllocatorLH<GFx::ResourceId, 2>,
    HashsetCachedNodeEntry<ResourceIdNode, ResourceIdNode::NodeHashF>
> ResourceIdHashSetBase;

// src: PC_PDB_2019 0x1421efba0
template <>
template <>
__int64 ResourceIdHashSetBase::findIndexAlt<GFx::ResourceId>(const GFx::ResourceId& key) const
{
    if (pTable == 0)
        return -1;

    size_t hashValue = ResourceIdNode::NodeAltHashF()(key) & pTable->SizeMask;
    __int64 index = static_cast<__int64>(hashValue);
    const HashsetCachedNodeEntry<ResourceIdNode, ResourceIdNode::NodeHashF>* e = &E(static_cast<size_t>(index));
    if (e->IsEmpty() || e->GetCachedHash(pTable->SizeMask) != hashValue) {
        index = -1;
    } else {
        for (;;) {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value.First == key)
                break;

            index = e->NextInChain;
            if (index == -1) {
                index = -1;
                break;
            }

            e = &E(static_cast<size_t>(index));
        }
    }

    return index;
}

}
}   // namespace f4m_1421efba0

// @f4 0x1421efc20
// Scaleform::HashSetBase<unsigned int,Scaleform::FixedSizeHash<unsigned int>,Scaleform::FixedSizeHash<unsigned int>,Scaleform::AllocatorLH<unsigned int,2>,Scaleform::HashsetCachedEntry<unsigned int,Scal   sf_hash.h:700
namespace f4m_1421efc30 {
struct Node_1421efc30 {
    int64_t next;     
    uint64_t key;     
    uint32_t value;   
    uint32_t unk14;
};

int64_t Scaleform_HashSetBase_findIndexCore_6(void** containerPtr, uint32_t* keyPtr, uint64_t index)
{
    uint64_t* entries = (uint64_t*)*containerPtr;
    int64_t result = index;

    Node_1421efc30* node = (Node_1421efc30*)&entries[(index + 1) * 3 - 1];
    if (node->next != -2 && node->key == index)
    {
        for (;;)
        {
            if (node->key == index && node->value == *keyPtr)
                return result;

            int64_t next = node->next;
            if (next == -1)
                break;

            result = next;
            node = (Node_1421efc30*)&entries[(next + 1) * 3 - 1];
        }
    }

    return -1;
}
}   // namespace f4m_1421efc30

// @f4 0x1421efc70
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::ShapeMeshProvider *,Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>,Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider *>    sf_hash.h:700
namespace f4m_1421efc80 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct ShapeMeshProvider;

struct HashNode
{
    intptr_t next;
    uintptr_t hash;
    ShapeMeshProvider* value;
    uint8_t unknown018[0x8];
};

struct HashTable
{
    uint8_t unknown000[0x10];
    HashNode entries[1];
};

class HashSetBase
{
public:
    int64_t Scaleform_HashSetBase_findIndexCore_7(ShapeMeshProvider* const& key, uintptr_t hash) const;
    HashTable* table;
};

int64_t HashSetBase::Scaleform_HashSetBase_findIndexCore_7(ShapeMeshProvider* const& key, uintptr_t hash) const
{
    HashTable* table = this->table;
    HashNode* entry = &table->entries[hash];
    uintptr_t index = hash;
    if (entry->next == -2 || entry->hash != hash)
        return -1;
    while (true)
    {
        if (entry->hash == hash && entry->value == key)
            return index;
        index = entry->next;
        if (index == -1)
            return -1;
        entry = &table->entries[index];
    }
}
}   // namespace f4m_1421efc80

// @f4 0x1421efcd0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>,Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>::NodeHashF,Scal   sf_hash.h:700
namespace f4m_1421efce0 {
namespace Scaleform
{
	typedef size_t UPInt;
	typedef __int64 SPInt;

	template <class T, int SID> struct AllocatorGH
	{
	};

	// src: Scaleform 4 SDK (SF_String.h)
	class String
	{
	public:
		enum
		{
			HeapTypeMask = 3
		};

		struct DataDesc
		{
			enum
			{
				Size_LengthIsSizeShift = (sizeof(UPInt) * 8 - 1)
			};

			UPInt GetSize() const { return Size & ~((UPInt)1 << Size_LengthIsSizeShift); }

			UPInt Size;
			volatile int RefCount;
			char Data[1];
		};

		union DataDescUnion
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};

		DataDesc* GetData() const
		{
			DataDescUnion u;
			u.pData = pData;
			u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HeapTypeMask);
			return u.pData;
		}
		UPInt GetSize() const { return GetData()->GetSize(); }
		const char* ToCStr() const { return GetData()->Data; }

		static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);
		static int CompareNoCase(const char* a, const char* b);

		struct NoCaseKey
		{
			const String* pStr;
		};

		bool operator==(const NoCaseKey& strKey) const { return CompareNoCase(ToCStr(), strKey.pStr->ToCStr()) == 0; }

		struct NoCaseHashFunctor
		{
			UPInt operator()(const String& data) const
			{
				UPInt size = data.GetSize();
				const char* chars = data.ToCStr();
				return BernsteinHashFunctionCIS(chars, size);
			}
		};

		union
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};
	};

	// src: Scaleform 4 SDK (SF_Hash.h)
	template <class C, class U, class HashF> struct HashNode
	{
		C First;
		U Second;

		template <class K> bool operator==(const K& data) const { return First == data; }

		struct NodeHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};

		struct NodeAltHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};
	};

	// src: Scaleform 4 SDK (SF_Hash.h)
	template <class C, class HashF> class HashsetCachedNodeEntry
	{
	public:
		bool IsEmpty() const { return NextInChain == -2; }
		UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }

		SPInt NextInChain;
		UPInt HashValue;
		C Value;
	};

	template <class C, class HashF, class AltHashF, class Allocator, class Entry> class HashSetBase
	{
	public:
		struct TableType
		{
			UPInt EntryCount;
			UPInt SizeMask;
		};

		template <class K> SPInt findIndexCore(const K& key, UPInt hashValue) const
		{
			UPInt index = hashValue;
			const Entry* e = &E(index);

			if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
				return -1;

			while (1)
			{
				if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
				{
					return index;
				}

				index = e->NextInChain;
				if (index == (UPInt)-1)
					break;

				e = &E(index);
			}
			return -1;
		}

	private:
		const Entry& E(UPInt index) const { return ((const Entry*)(pTable + 1))[index]; }

		TableType* pTable;
	};

	typedef HashNode<String, bool, String::NoCaseHashFunctor> NodeT;

	// src: PC_PDB_2019 0x1421efce0 (Scaleform 4 GFx_MovieDef.cpp)
	template SPInt HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorGH<bool, 2>,
		HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> >::findIndexCore<String::NoCaseKey>(const String::NoCaseKey& key, UPInt hashValue) const;
}
}   // namespace f4m_1421efce0

// @f4 0x1421efd80
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>::NodeHashF,Scalef   sf_hash.h:700
namespace f4m_1421efd90 {
namespace Scaleform
{
	typedef size_t UPInt;
	typedef __int64 SPInt;

	template <class T, int SID> struct AllocatorLH
	{
	};

	// src: Scaleform 4 SDK (SF_String.h)
	class String
	{
	public:
		enum
		{
			HeapTypeMask = 3
		};

		struct DataDesc
		{
			enum
			{
				Size_LengthIsSizeShift = (sizeof(UPInt) * 8 - 1)
			};

			UPInt GetSize() const { return Size & ~((UPInt)1 << Size_LengthIsSizeShift); }

			UPInt Size;
			volatile int RefCount;
			char Data[1];
		};

		union DataDescUnion
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};

		DataDesc* GetData() const
		{
			DataDescUnion u;
			u.pData = pData;
			u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HeapTypeMask);
			return u.pData;
		}
		UPInt GetSize() const { return GetData()->GetSize(); }
		const char* ToCStr() const { return GetData()->Data; }

		static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);
		static int CompareNoCase(const char* a, const char* b);

		struct NoCaseKey
		{
			const String* pStr;
		};

		struct NoCaseHashFunctor
		{
			UPInt operator()(const String& data) const
			{
				UPInt size = data.GetSize();
				const char* chars = data.ToCStr();
				return BernsteinHashFunctionCIS(chars, size);
			}
		};

		union
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};
	};

	// src: Scaleform 4 SDK (SF_StringHash.h)
	template <class U, class HashF> struct StringLH_HashNode
	{
		String First;
		U Second;

		template <class K> bool operator==(const K& key) const
		{
			return String::CompareNoCase(First.ToCStr(), key.pStr->ToCStr()) == 0;
		}

		struct NodeHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};

		struct NodeAltHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};
	};

	// src: Scaleform 4 SDK (SF_Hash.h)
	template <class C, class HashF> class HashsetCachedNodeEntry
	{
	public:
		bool IsEmpty() const { return NextInChain == -2; }
		UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }

		SPInt NextInChain;
		UPInt HashValue;
		C Value;
	};

	template <class C, class HashF, class AltHashF, class Allocator, class Entry> class HashSetBase
	{
	public:
		struct TableType
		{
			UPInt EntryCount;
			UPInt SizeMask;
		};

		template <class K> SPInt findIndexCore(const K& key, UPInt hashValue) const
		{
			UPInt index = hashValue;
			const Entry* e = &E(index);

			if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
				return -1;

			while (1)
			{
				if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
				{
					return index;
				}

				index = e->NextInChain;
				if (index == (UPInt)-1)
					break;

				e = &E(index);
			}
			return -1;
		}

	private:
		const Entry& E(UPInt index) const { return ((const Entry*)(pTable + 1))[index]; }

		TableType* pTable;
	};

	typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> NodeT;

	// src: PC_PDB_2019 0x1421efd90 (Scaleform 4 GFx_MovieDef.cpp)
	template SPInt HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorLH<unsigned int, 2>,
		HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> >::findIndexCore<String::NoCaseKey>(const String::NoCaseKey& key, UPInt hashValue) const;
}
}   // namespace f4m_1421efd90

// @f4 0x1421efe30
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::   sf_hash.h:700
namespace f4m_1421efe40 {
// src: PC_PDB_2019 0x1421efe40 (function name, class names)
// src: PDB 1.10.155 (member, parameter, helper and template names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class, DataDesc with its Data member (the bytes before it are not read), NoCaseKey with its pStr member, DataDescUnion, the
    // members pData and HeapTypeBits, CompareNoCase, operator==, ToCStr, GetData): a counted string whose data
    // pointer carries the heap type in its low bits
    class String
    {
    public:
        struct DataDesc
        {
            unsigned char unknown000[0xc];
            char Data[1];
        };

        struct NoCaseKey
        {
            const String* pStr;
        };

        static int CompareNoCase(const char* str1, const char* str2);

        bool operator==(const NoCaseKey& strKey) const
        {
            return CompareNoCase(ToCStr(), strKey.pStr->ToCStr()) == 0;
        }

        // the low two bits carry the heap type and are cleared to reach the data
        DataDesc* GetData() const
        {
            DataDescUnion parts;
            parts.pData = pData;
            parts.HeapTypeBits = (parts.HeapTypeBits & ~static_cast<unsigned __int64>(3));
            return parts.pData;
        }
        const char* ToCStr() const { return GetData()->Data; }

        struct NoCaseHashFunctor
        {
        };

    private:
        union DataDescUnion
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };

        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };
    };

    // src: PDB 1.10.155 (class and its base)
    class StringLH : public String
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (class and its layout); not read here
        class ResourceHandle
        {
        public:
            unsigned char unknown000[0x10];
        };
    }

    // src: PDB 1.10.155 (struct, members First and Second, the key-equality template, NodeHashF, NodeAltHashF)
    template <class T, class Hashing>
    struct StringLH_HashNode
    {
        template <class Probe>
        bool operator==(const Probe& other) const { return First == other; }

        struct NodeHashF
        {
        };

        struct NodeAltHashF
        {
        };

        StringLH First;
        T Second;
    };

    // src: PDB 1.10.155 (struct)
    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members NextInChain, HashValue and Value, IsEmpty, GetCachedHash)
    template <class Item, class Hashing>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        Item Value;
    };

    // src: PDB 1.10.155 (members pTable, TableType with EntryCount and SizeMask, E, findIndexCore)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        TableType* pTable;

    private:
        // the entries follow the table's header
        const EntryType& E(unsigned __int64 index) const { return reinterpret_cast<const EntryType*>(pTable + 1)[index]; }

        template <class Probe>
        __int64 findIndexCore(const Probe& key, unsigned __int64 hashValue) const;
    };

    typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> ResourceNode;

    template <>
    template <>
    __int64 HashSetBase<ResourceNode, ResourceNode::NodeHashF, ResourceNode::NodeAltHashF,
                        AllocatorLH<GFx::ResourceHandle, 2>,
                        HashsetCachedNodeEntry<ResourceNode, ResourceNode::NodeHashF> >
        ::findIndexCore<String::NoCaseKey>(const String::NoCaseKey& key, unsigned __int64 hashValue) const
    {
        unsigned __int64 index = hashValue;
        const HashsetCachedNodeEntry<ResourceNode, ResourceNode::NodeHashF>* entry = &E(index);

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
            if (index == static_cast<unsigned __int64>(-1))
            {
                break;
            }

            entry = &E(index);
        }
        return -1;
    }
}
}   // namespace f4m_1421efe40

// @f4 0x1421effa0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourceHandle,Scaleform::GFx::ResourceId::HashOp>,Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::   sf_hash.h:700
namespace f4m_1421effb0 {
namespace Scaleform
{
namespace GFx
{
class Resource;
class ResourceLib;

class ResourceId
{
public:
    class HashOp
    {
    public:
        size_t operator()(const ResourceId& key) const
        {
            const size_t id = key.Id;
            return (id >> 8) ^ id;
        }
    };

    bool operator==(const ResourceId& key) const { return Id == key.Id; }

private:
    unsigned long Id;
};

class ResourceHandle
{
    Resource* pResource;
    ResourceLib* pLibrary;
};
}

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF
    {
        size_t operator()(const HashNode& node) const { return Hash()(node.First); }
    };

    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class T, int Stat>
struct AllocatorLH;

template <class Node, class Hash>
class HashsetNodeEntry
{
public:
    enum { Empty = -2, EndOfChain = -1 };

    size_t GetCachedHash(size_t mask) const { return Hash()(Value) & mask; }

    intptr_t NextInChain;
    Node Value;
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

typedef HashNode<GFx::ResourceId, GFx::ResourceHandle, GFx::ResourceId::HashOp> ResourceNode;
typedef HashsetNodeEntry<ResourceNode, ResourceNode::NodeHashF> ResourceEntry;
typedef HashSetBase<ResourceNode, ResourceNode::NodeHashF, ResourceNode::NodeAltHashF,
                    AllocatorLH<GFx::ResourceId, 2>, ResourceEntry> ResourceHashSet;

// src: PC_PDB_2019 0x1421effb0
template <>
template <>
intptr_t ResourceHashSet::findIndexCore<GFx::ResourceId>(const GFx::ResourceId& key, size_t hashValue) const
{
    TableType* table = pTable;
    intptr_t index = hashValue;
    const ResourceEntry* entry = &table->Entries()[index];

    if (entry->NextInChain != ResourceEntry::Empty &&
        entry->GetCachedHash(table->SizeMask) == hashValue)
    {
        for (;;)
        {
            if (entry->GetCachedHash(table->SizeMask) == hashValue && entry->Value.First == key)
                return index;

            index = entry->NextInChain;
            if (index == ResourceEntry::EndOfChain)
                break;
            entry = &table->Entries()[index];
        }
    }

    return ResourceEntry::EndOfChain;
}
}
}   // namespace f4m_1421effb0

// @f4 0x1421f0080
// Scaleform::HashSetBase<Scaleform::String,Scaleform::String::NoCaseHashFunctor,Scaleform::String::NoCaseHashFunctor,Scaleform::AllocatorGH<Scaleform::String,2>,Scaleform::HashsetCachedEntry<Scaleform::   sf_hash.h:700
namespace f4m_1421f0090 {
namespace Scaleform
{

class String
{
public:
    struct NoCaseHashFunctor
    {
        size_t operator()(const String& key) const
        {
            return static_cast<size_t>(key.HeapTypeBits);
        }
    };

    struct DataDesc
    {
        size_t Size;
        long RefCount;
        char Data[1];
    };

    const DataDesc* GetData() const
    {
        return reinterpret_cast<const DataDesc*>(HeapTypeBits & ~uintptr_t(3));
    }

    const char* ToCStr() const { return GetData()->Data; }

    bool operator==(const String& other) const
    {
        return strcmp(ToCStr(), other.ToCStr()) == 0;
    }

private:
    uintptr_t HeapTypeBits;
};

class StringLH : public String
{
};

template <class T, int SID>
struct AllocatorGH
{
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    enum { Empty = -2, EndOfChain = -1 };

    intptr_t NextInChain;
    size_t HashValue;
    C Value;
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

typedef HashsetCachedEntry<String, String::NoCaseHashFunctor> StringEntry;
typedef HashSetBase<String, String::NoCaseHashFunctor, String::NoCaseHashFunctor,
                    AllocatorGH<String, 2>, StringEntry> StringHashSet;

// src: PC_PDB_2019 0x1421f0090
template <>
template <>
intptr_t StringHashSet::findIndexCore<StringLH>(const StringLH& key, size_t hashValue) const
{
    TableType* table = pTable;
    intptr_t index = hashValue;
    const StringEntry* entry = &table->Entries()[index];

    if (entry->NextInChain != StringEntry::Empty && entry->HashValue == hashValue)
    {
        for (;;)
        {
            if (entry->HashValue == hashValue && entry->Value == key)
                return index;

            index = entry->NextInChain;
            if (index == StringEntry::EndOfChain)
                break;
            entry = &table->Entries()[index];
        }
    }

    return StringEntry::EndOfChain;
}
}
}   // namespace f4m_1421f0090

// @f4 0x1421f0200
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,Scaleform::AllocatorDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,2>,Scaleform::ArrayDefaultPolicy> >::ArrayB   sf_array.h:434
namespace f4m_1421f0210 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

void Scaleform_ArrayDataDH_Append(Object*, void*, void*);

void* Scaleform_ArrayBase_ctor(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = apArg2->m18;
    Scaleform_ArrayDataDH_Append(apArg1, apArg2->m0, apArg2->m8);
    return apArg1;
}
}   // namespace f4m_1421f0210

// @f4 0x1421f0260
// Scaleform::ArrayDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,2,Scaleform::ArrayDefaultPolicy>::ArrayDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,2,Scaleform::ArrayDefaultPolicy>   sf_array.h:922
namespace f4m_1421f0270 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

void Scaleform_ArrayDataDH_Append(Object*, void*, void*);

void* Scaleform_ArrayDH_ctor(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = apArg2->m18;
    Scaleform_ArrayDataDH_Append(apArg1, apArg2->m0, apArg2->m8);
    return apArg1;
}
}   // namespace f4m_1421f0270

// @f4 0x1421f0440
// Scaleform::ArrayDataDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,Scaleform::AllocatorDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,2>,Scaleform::ArrayDefaultPolicy>::ArrayDataDH<Scaleform::GFx::M   sf_array.h:290
namespace f4m_1421f0450 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

void Scaleform_ArrayDataDH_Append(Object*, void*, void*);

void* Scaleform_ArrayDataDH_ctor(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = apArg2->m18;
    Scaleform_ArrayDataDH_Append(apArg1, apArg2->m0, apArg2->m8);
    return apArg1;
}
}   // namespace f4m_1421f0450

// @f4 0x1421f05e0
// Scaleform::HashNode<Scaleform::Render::ShapeMeshProvider *,Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>,Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider *> >::HashNode<Scaleform::   sf_hash.h:1147
namespace f4m_1421f05f0 {
typedef void (*Callback1V)(uint64_t);

uint64_t * Scaleform_HashNode_ctor(uint64_t *argument1,uint64_t *argument2)
{
  int64_t value1;

  *argument1 = *argument2;
  value1 = argument2[1];
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 8)))((uint64_t)(value1 + 0x10));
  }
  argument1[1] = argument2[1];
  return argument1;
}
}   // namespace f4m_1421f05f0

// @f4 0x1421f0620
// Scaleform::HashNode<Scaleform::Render::ShapeMeshProvider *,Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>,Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider *> >::HashNode<Scaleform::   sf_hash.h:1148
namespace f4m_1421f0630 {
typedef void (*Callback1V)(uint64_t);

uint64_t * Scaleform_HashNode_ctor_2(uint64_t *argument1,uint64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  *argument1 = *(uint64_t *)*argument2;
  value1 = (int64_t *)argument2[1];
  value2 = *value1;
  if (value2 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value2 + 0x10) + 8)))((uint64_t)(value2 + 0x10));
  }
  argument1[1] = *value1;
  return argument1;
}
}   // namespace f4m_1421f0630

// @f4 0x1421f0670
// Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourceHandle,Scaleform::GFx::ResourceId::HashOp>::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourceHandle,Scaleform::GFx::Re   sf_hash.h:1147
namespace f4m_1421f0680 {
extern void GFx_Resource_AddRef(void);

uint32_t * Scaleform_HashNode_ctor_3(uint32_t *argument1,uint32_t *argument2)
{
  int value1;
  int64_t value2;

  *argument1 = *argument2;
  value1 = argument2[2];
  argument1[2] = value1;
  value2 = *(int64_t *)(argument2 + 4);
  *(int64_t *)(argument1 + 4) = value2;
  if ((value1 == 0) && (value2 != 0)) {
    GFx_Resource_AddRef();
  }
  return argument1;
}
}   // namespace f4m_1421f0680

// @f4 0x1421f06b0
// Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourceHandle,Scaleform::GFx::ResourceId::HashOp>::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourceHandle,Scaleform::GFx::Re   sf_hash.h:1148
namespace f4m_1421f06c0 {
extern void GFx_Resource_AddRef(void);

uint32_t * Scaleform_HashNode_ctor_4(uint32_t *argument1,uint64_t *argument2)
{
  int value1;
  int *value2;
  int64_t value3;

  *argument1 = *(uint32_t *)*argument2;
  value2 = (int *)argument2[1];
  value1 = *value2;
  argument1[2] = value1;
  value3 = *(int64_t *)(value2 + 2);
  *(int64_t *)(argument1 + 4) = value3;
  if ((value1 == 0) && (value3 != 0)) {
    GFx_Resource_AddRef();
  }
  return argument1;
}
}   // namespace f4m_1421f06c0

// @f4 0x1421f06f0
// Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::StringLH,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >::HashNode<Scaleform::GFx::ResourceId,Scaleform::StringLH,Scaleform::FixedSizeH   sf_hash.h:1147
namespace f4m_1421f0700 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

void Scaleform_StringLH_CopyConstructHelper(void*, void*);

void* Scaleform_HashNode_ctor_5(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    Scaleform_StringLH_CopyConstructHelper(&apArg1->m8, &apArg2->m8);
    return apArg1;
}
}   // namespace f4m_1421f0700

// @f4 0x1421f0720
// Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::StringLH,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >::HashNode<Scaleform::GFx::ResourceId,Scaleform::StringLH,Scaleform::FixedSizeH   sf_hash.h:1148
namespace f4m_1421f0730 {
extern void Scaleform_StringLH_CopyConstructHelper(uint64_t, uint64_t);

uint32_t * Scaleform_HashNode_ctor_6(uint32_t *argument1,uint64_t *argument2)
{
  *argument1 = *(uint32_t *)*argument2;
  Scaleform_StringLH_CopyConstructHelper((uint64_t)(argument1 + 2), (uint64_t)(argument2[1]));
  return argument1;
}
}   // namespace f4m_1421f0730

// @f4 0x1421f0750
// Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>   sf_hash.h:1147
namespace f4m_1421f0760 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void Scaleform_String_ctor(void*, void*);

void* Scaleform_HashNode_ctor_7(Object2* apArg1, Object* apArg2)
{
    Scaleform_String_ctor(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace f4m_1421f0760

// @f4 0x1421f0780
// Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>   sf_hash.h:1148
namespace f4m_1421f0790 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    unsigned char m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void Scaleform_String_ctor(void*, void*);

void* Scaleform_HashNode_ctor_8(Object3* apArg1, Object* apArg2)
{
    Scaleform_String_ctor(apArg1, apArg2->m0);
    apArg1->m8 = apArg2->m8->m0;
    return apArg1;
}
}   // namespace f4m_1421f0790

// @f4 0x1421f08c0
// Scaleform::HashsetCachedEntry<Scaleform::String,Scaleform::String::NoCaseHashFunctor>::HashsetCachedEntry<Scaleform::String,Scaleform::String::NoCaseHashFunctor>   sf_hash.h:153
namespace f4m_1421f08d0 {
// src: PC_PDB_2019 0x1421f08d0
// HashsetCachedEntry<String, NoCaseHashFunctor> copy constructor.
struct EntryStub {
	unsigned long long first;
	unsigned long long second;
	void *text;
};

void *Scaleform_String_ctor(void *dst, const void *src);

EntryStub *Scaleform_HashsetCachedEntry_ctor(EntryStub *self, const EntryStub *e)
{
	self->first = e->first;
	self->second = e->second;
	Scaleform_String_ctor(&self->text, &e->text);
	return self;
}
}   // namespace f4m_1421f08d0

// @f4 0x1421f08f0
// Scaleform::HashsetCachedEntry<Scaleform::String,Scaleform::String::NoCaseHashFunctor>::HashsetCachedEntry<Scaleform::String,Scaleform::String::NoCaseHashFunctor>   sf_hash.h:155
namespace f4m_1421f0900 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

void Scaleform_String_ctor(void*, void*, void*);

void* Scaleform_HashsetCachedEntry_ctor_2(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = apArg3;
    Scaleform_String_ctor(&apArg1->m10, apArg2, apArg3);
    return apArg1;
}
}   // namespace f4m_1421f0900

// @f4 0x1421f0910
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::ShapeMeshProvider *,Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>,Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshP   sf_hash.h:1234
namespace f4m_1421f0920 {
typedef void (*Callback1V)(uint64_t);

uint64_t * Scaleform_HashsetCachedNodeEntry_ctor_2(uint64_t *argument1,uint64_t *argument2,uint64_t argument3)
{
  int64_t value1;

  *argument1 = argument3;
  argument1[2] = *argument2;
  value1 = argument2[1];
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 8)))((uint64_t)(value1 + 0x10));
  }
  argument1[3] = argument2[1];
  return argument1;
}
}   // namespace f4m_1421f0920

// @f4 0x1421f0960
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::ShapeMeshProvider *,Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>,Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshP   sf_hash.h:1236
namespace f4m_1421f0970 {
typedef void (*Callback1V)(uint64_t);

uint64_t * Scaleform_HashsetCachedNodeEntry_ctor_3(uint64_t *argument1,uint64_t *argument2,uint64_t argument3)
{
  int64_t *value1;
  int64_t value2;

  *argument1 = argument3;
  argument1[2] = *(uint64_t *)*argument2;
  value1 = (int64_t *)argument2[1];
  value2 = *value1;
  if (value2 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value2 + 0x10) + 8)))((uint64_t)(value2 + 0x10));
  }
  argument1[3] = *value1;
  return argument1;
}
}   // namespace f4m_1421f0970

// @f4 0x1421f09b0
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::ShapeMeshProvider *,Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>,Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshP   sf_hash.h:1232
namespace f4m_1421f09c0 {
typedef void (*Callback1V)(uint64_t);

uint64_t * Scaleform_HashsetCachedNodeEntry_ctor(uint64_t *argument1,uint64_t *argument2)
{
  int64_t value1;

  *argument1 = *argument2;
  argument1[1] = argument2[1];
  argument1[2] = argument2[2];
  value1 = argument2[3];
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 8)))((uint64_t)(value1 + 0x10));
  }
  argument1[3] = argument2[3];
  return argument1;
}
}   // namespace f4m_1421f09c0

// @f4 0x1421f0a00
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::StringLH,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >,Scaleform::HashNode<Scaleform::GFx::Resource   sf_hash.h:1234
namespace f4m_1421f0a10 {
extern void Scaleform_StringLH_CopyConstructHelper(uint64_t, uint64_t);

uint64_t * Scaleform_HashsetCachedNodeEntry_ctor_4(uint64_t *argument1,uint32_t *argument2,uint64_t argument3)
{
  *argument1 = argument3;
  *(uint32_t *)(argument1 + 2) = *argument2;
  Scaleform_StringLH_CopyConstructHelper((uint64_t)(argument1 + 3), (uint64_t)(argument2 + 2));
  return argument1;
}
}   // namespace f4m_1421f0a10

// @f4 0x1421f0a30
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::StringLH,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >,Scaleform::HashNode<Scaleform::GFx::Resource   sf_hash.h:1236
namespace f4m_1421f0a40 {
extern void Scaleform_StringLH_CopyConstructHelper(uint64_t, uint64_t);

uint64_t * Scaleform_HashsetCachedNodeEntry_ctor_5(uint64_t *argument1,uint64_t *argument2,uint64_t argument3)
{
  *argument1 = argument3;
  *(uint32_t *)(argument1 + 2) = *(uint32_t *)*argument2;
  Scaleform_StringLH_CopyConstructHelper((uint64_t)(argument1 + 3), (uint64_t)(argument2[1]));
  return argument1;
}
}   // namespace f4m_1421f0a40

// @f4 0x1421f0a60
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::StringLH,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >,Scaleform::HashNode<Scaleform::GFx::Resource   sf_hash.h:1232
namespace f4m_1421f0a70 {
// addr: 0x1421f0a70
// src: reasoned struct copy with string helper

namespace Scaleform {
class String final {
    uint8_t pad[0x18];
};

struct Struct_1421f0a70;

class StringLH final {
    uint8_t pad[0x18];
    friend struct Struct_1421f0a70;
    private:
    void CopyConstructHelper(const String& other);
};

struct Struct_1421f0a70 {
    uint64_t a;
    uint64_t b;
    uint32_t c;
    uint32_t pad32;
    Scaleform::StringLH str;

    void Copy1421f0a70(const Struct_1421f0a70& source) {
        a = source.a;
        b = source.b;
        c = source.c;
        str.CopyConstructHelper(reinterpret_cast<const Scaleform::String&>(source.str));
    }
};
}

extern "C" Scaleform::Struct_1421f0a70* Scaleform_HashsetCachedNodeEntry_ctor_6(Scaleform::Struct_1421f0a70* self, const Scaleform::Struct_1421f0a70* source)
{
    self->Copy1421f0a70(*source);
    return self;
}
}   // namespace f4m_1421f0a70

// @f4 0x1421f0aa0
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>,Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>::Nod   sf_hash.h:1234
namespace f4m_1421f0ab0 {
// src: PC_PDB_2019 0x1421f0ab0
// Scaleform hash-set cached entry for a case-insensitive String -> bool node: stores the chain link and copies the
// node (the cached hash value is filled in by the caller).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

    String(const String& src);

private:
    void* pData;
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, __int64 next);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef HashNode<String, bool, String::NoCaseHashFunctor> StringBoolNoCaseNode;

template <>
HashsetCachedNodeEntry<StringBoolNoCaseNode, StringBoolNoCaseNode::NodeHashF>::HashsetCachedNodeEntry(
    const StringBoolNoCaseNode& key, __int64 next)
    : NextInChain(next), Value(key)
{
}
}
}   // namespace f4m_1421f0ab0

// @f4 0x1421f0ae0
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>,Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>::Nod   sf_hash.h:1236
namespace f4m_1421f0af0 {
namespace Scaleform {
class String { public: String(const String& src); uintptr_t HeapTypeBits; struct NoCaseHashFunctor {}; };
template <class C, class U, class HashF>
struct HashNode {
    struct NodeRef { const C* pFirst; const U* pSecond; };
    struct NodeHashF {};
    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    C First;
    U Second;
};
template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    HashsetCachedNodeEntry(const typename C::NodeRef& key, intptr_t next);
    intptr_t NextInChain;
    size_t HashValue;
    C Value;
};
}

using namespace Scaleform;
typedef HashNode<String, bool, String::NoCaseHashFunctor> SBNode;

// src: PC_PDB_2019 0x1421f0af0
template <>
HashsetCachedNodeEntry<SBNode, SBNode::NodeHashF>::HashsetCachedNodeEntry(const SBNode::NodeRef& key, intptr_t next) : NextInChain(next), Value(key) {
}
}   // namespace f4m_1421f0af0

// @f4 0x1421f0b30
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>,Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>::Nod   sf_hash.h:1232
namespace f4m_1421f0b40 {
// src: PC_PDB_2019 0x1421f0b40
// Scaleform hash-set cached entry for a case-insensitive String -> bool node: copy constructor (chain link, cached
// hash value and node).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

    String(const String& src);

private:
    void* pData;
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, __int64 next);
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef HashNode<String, bool, String::NoCaseHashFunctor> StringBoolNoCaseNode;

template <>
HashsetCachedNodeEntry<StringBoolNoCaseNode, StringBoolNoCaseNode::NodeHashF>::HashsetCachedNodeEntry(
    const HashsetCachedNodeEntry& e)
    : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value)
{
}
}
}   // namespace f4m_1421f0b40

// @f4 0x1421f0b80
// Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>::NodeH   sf_hash.h:1234
namespace f4m_1421f0b90 {
namespace Scaleform {

class String
{
public:
    struct NoCaseHashFunctor {};
    uintptr_t pData;
};

class StringLH : public String
{
public:
    StringLH(const StringLH& src) { CopyConstructHelper(src); }
private:
    void CopyConstructHelper(const String& src);
};

template <class C, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF {};
    StringLH First;
    C Second;
    StringLH_HashNode(const StringLH_HashNode& o) : First(o.First), Second(o.Second) {}
};

template <class C, class H>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, int64_t next);
    int64_t NextInChain;
    uint64_t HashValue;
    C Value;
};

// src: PC_PDB_2019 0x1421f0b90
template <class C, class H>
HashsetCachedNodeEntry<C, H>::HashsetCachedNodeEntry(const C& key, int64_t next)
    : NextInChain(next), Value(key)
{
}

typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> Node;
template HashsetCachedNodeEntry<Node, Node::NodeHashF>::HashsetCachedNodeEntry(const Node&, int64_t);

}
}   // namespace f4m_1421f0b90

// @f4 0x1421f0bc0
// Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>::NodeH   sf_hash.h:1236
namespace f4m_1421f0bd0 {
// src: PC_PDB_2019 0x1421f0bd0
// Scaleform hash-set cached entry for a case-insensitive StringLH -> uint node, built from a node reference: stores
// the chain link and copies the referenced key and value (the cached hash value is filled in by the caller).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

protected:
    void* pData;
};

class StringLH : public String
{
public:
    StringLH(const String& src) { CopyConstructHelper(src); }
    StringLH(const StringLH& src) { CopyConstructHelper(src); }

private:
    void CopyConstructHelper(const String& src);
};

template <class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };

    struct NodeRef
    {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    StringLH First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, __int64 next);
    HashsetCachedNodeEntry(const typename C::NodeRef& keyRef, __int64 next);
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> StringLHUIntNode;

template <>
HashsetCachedNodeEntry<StringLHUIntNode, StringLHUIntNode::NodeHashF>::HashsetCachedNodeEntry(
    const StringLHUIntNode::NodeRef& keyRef, __int64 next)
    : NextInChain(next), Value(keyRef)
{
}
}
}   // namespace f4m_1421f0bd0

// @f4 0x1421f0c00
// Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>::NodeH   sf_hash.h:1232
namespace f4m_1421f0c10 {
// src: PC_PDB_2019 0x1421f0c10
// Scaleform hash-set cached entry for a case-insensitive StringLH -> uint node: copy constructor (chain link, cached
// hash value and node).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

protected:
    void* pData;
};

class StringLH : public String
{
public:
    StringLH(const String& src) { CopyConstructHelper(src); }
    StringLH(const StringLH& src) { CopyConstructHelper(src); }

private:
    void CopyConstructHelper(const String& src);
};

template <class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };

    struct NodeRef
    {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    StringLH First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, __int64 next);
    HashsetCachedNodeEntry(const typename C::NodeRef& keyRef, __int64 next);
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> StringLHUIntNode;

template <>
HashsetCachedNodeEntry<StringLHUIntNode, StringLHUIntNode::NodeHashF>::HashsetCachedNodeEntry(
    const HashsetCachedNodeEntry& e)
    : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value)
{
}
}
}   // namespace f4m_1421f0c10

// @f4 0x1421f0c50
// Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scalefor   sf_hash.h:1234
namespace f4m_1421f0c60 {
// src: PC_PDB_2019 0x1421f0c60
// Scaleform hash-set cached entry for a case-insensitive StringLH -> ResourceHandle node: stores the chain link and
// copies the node (a pointer handle adds a reference to its resource; the cached hash value is filled in by the
// caller).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

protected:
    void* pData;
};

class StringLH : public String
{
public:
    StringLH(const String& src) { CopyConstructHelper(src); }
    StringLH(const StringLH& src) { CopyConstructHelper(src); }

private:
    void CopyConstructHelper(const String& src);
};

namespace GFx
{
class Resource
{
public:
    void AddRef();
};

class ResourceHandle
{
public:
    enum HandleType
    {
        RH_Pointer,
        RH_Index
    };

    ResourceHandle(const ResourceHandle& src)
    {
        HType = src.HType;
        pResource = src.pResource;
        if ((HType == RH_Pointer) && pResource)
            pResource->AddRef();
    }

    HandleType HType;
    Resource* pResource;
};
}

template <class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };

    struct NodeRef
    {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    StringLH First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, __int64 next);
    HashsetCachedNodeEntry(const typename C::NodeRef& keyRef, __int64 next);
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> StringLHResourceNode;

template <>
HashsetCachedNodeEntry<StringLHResourceNode, StringLHResourceNode::NodeHashF>::HashsetCachedNodeEntry(
    const StringLHResourceNode& key, __int64 next)
    : NextInChain(next), Value(key)
{
}
}
}   // namespace f4m_1421f0c60

// @f4 0x1421f0ca0
// Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scalefor   sf_hash.h:1236
namespace f4m_1421f0cb0 {
// src: PC_PDB_2019 0x1421f0cb0
// Scaleform hash-set cached entry for a case-insensitive StringLH -> ResourceHandle node, built from a node reference: stores
// the chain link and copies the referenced key and value (a pointer handle adds a reference to its resource; the cached hash value is filled in by the
// caller).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

protected:
    void* pData;
};

class StringLH : public String
{
public:
    StringLH(const String& src) { CopyConstructHelper(src); }
    StringLH(const StringLH& src) { CopyConstructHelper(src); }

private:
    void CopyConstructHelper(const String& src);
};

namespace GFx
{
class Resource
{
public:
    void AddRef();
};

class ResourceHandle
{
public:
    enum HandleType
    {
        RH_Pointer,
        RH_Index
    };

    ResourceHandle(const ResourceHandle& src)
    {
        HType = src.HType;
        pResource = src.pResource;
        if ((HType == RH_Pointer) && pResource)
            pResource->AddRef();
    }

    HandleType HType;
    Resource* pResource;
};
}

template <class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };

    struct NodeRef
    {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    StringLH First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, __int64 next);
    HashsetCachedNodeEntry(const typename C::NodeRef& keyRef, __int64 next);
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> StringLHResourceNode;

template <>
HashsetCachedNodeEntry<StringLHResourceNode, StringLHResourceNode::NodeHashF>::HashsetCachedNodeEntry(
    const StringLHResourceNode::NodeRef& keyRef, __int64 next)
    : NextInChain(next), Value(keyRef)
{
}
}
}   // namespace f4m_1421f0cb0

// @f4 0x1421f0d00
// Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scalefor   sf_hash.h:1232
namespace f4m_1421f0d10 {
// src: PC_PDB_2019 0x1421f0d10
// Scaleform hash-set cached entry for a case-insensitive StringLH -> ResourceHandle node: copy constructor (chain link, cached
// hash value and node; a pointer handle adds a reference to its resource).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

protected:
    void* pData;
};

class StringLH : public String
{
public:
    StringLH(const String& src) { CopyConstructHelper(src); }
    StringLH(const StringLH& src) { CopyConstructHelper(src); }

private:
    void CopyConstructHelper(const String& src);
};

namespace GFx
{
class Resource
{
public:
    void AddRef();
};

class ResourceHandle
{
public:
    enum HandleType
    {
        RH_Pointer,
        RH_Index
    };

    ResourceHandle(const ResourceHandle& src)
    {
        HType = src.HType;
        pResource = src.pResource;
        if ((HType == RH_Pointer) && pResource)
            pResource->AddRef();
    }

    HandleType HType;
    Resource* pResource;
};
}

template <class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };

    struct NodeRef
    {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    StringLH First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, __int64 next);
    HashsetCachedNodeEntry(const typename C::NodeRef& keyRef, __int64 next);
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> StringLHResourceNode;

template <>
HashsetCachedNodeEntry<StringLHResourceNode, StringLHResourceNode::NodeHashF>::HashsetCachedNodeEntry(
    const HashsetCachedNodeEntry& e)
    : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value)
{
}
}
}   // namespace f4m_1421f0d10

// @f4 0x1421f0d60
// Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourceHandle,Scaleform::GFx::ResourceId::HashOp>,Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::   sf_hash.h:1199
namespace f4m_1421f0d70 {
namespace Scaleform {

namespace GFx {

class Resource {
public:
    void AddRef();
};

struct ResourceId {
    struct HashOp {};
    unsigned int id;
};

struct ResourceHandle {
    unsigned int kind;
    Resource* resource;
};

}  // namespace GFx

template <class K, class V, class H>
struct HashNode {
    struct NodeHashF {};
    K First;
    V Second;
};

template <class T, class F>
class HashsetNodeEntry {
public:
    HashsetNodeEntry(const T& key, long long next);

    long long NextInChain;
    T Value;
};

// src: PC_PDB_2019 0x1421f0d70
template <class T, class F>
HashsetNodeEntry<T, F>::HashsetNodeEntry(const T& key, long long next)
{
    NextInChain = next;
    Value.First.id = key.First.id;
    Value.Second.kind = key.Second.kind;
    Value.Second.resource = key.Second.resource;
    if (Value.Second.kind == 0 && Value.Second.resource != nullptr) {
        Value.Second.resource->AddRef();
    }
}

template class HashsetNodeEntry<HashNode<GFx::ResourceId, GFx::ResourceHandle, GFx::ResourceId::HashOp>,
                                HashNode<GFx::ResourceId, GFx::ResourceHandle, GFx::ResourceId::HashOp>::NodeHashF>;

}  // namespace Scaleform
}   // namespace f4m_1421f0d70

// @f4 0x1421f0da0
// Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourceHandle,Scaleform::GFx::ResourceId::HashOp>,Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::   sf_hash.h:1201
namespace f4m_1421f0db0 {
extern void GFx_Resource_AddRef(void);

uint64_t * Scaleform_HashsetNodeEntry_ctor(uint64_t *argument1,uint64_t *argument2,uint64_t argument3)
{
  int value1;
  int *value2;
  int64_t value3;

  *argument1 = argument3;
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)*argument2;
  value2 = (int *)argument2[1];
  value1 = *value2;
  *(int *)(argument1 + 2) = value1;
  value3 = *(int64_t *)(value2 + 2);
  argument1[3] = value3;
  if ((value1 == 0) && (value3 != 0)) {
    GFx_Resource_AddRef();
  }
  return argument1;
}
}   // namespace f4m_1421f0db0

// @f4 0x1421f0de0
// Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourceHandle,Scaleform::GFx::ResourceId::HashOp>,Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::   sf_hash.h:1197
namespace f4m_1421f0df0 {
extern void GFx_Resource_AddRef(void);

uint64_t * Scaleform_HashsetNodeEntry_ctor_2(uint64_t *argument1,uint64_t *argument2)
{
  int value1;
  int64_t value2;

  *argument1 = *argument2;
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  value1 = *(int *)(argument2 + 2);
  *(int *)(argument1 + 2) = value1;
  value2 = argument2[3];
  argument1[3] = value2;
  if ((value1 == 0) && (value2 != 0)) {
    GFx_Resource_AddRef();
  }
  return argument1;
}
}   // namespace f4m_1421f0df0

// @f4 0x1421f0ed0
// Scaleform::Ptr<Scaleform::GFx::LoadUpdateSync>::Ptr<Scaleform::GFx::LoadUpdateSync>   sf_refcount.h:397
namespace f4m_1421f0ee0 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor_3(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_1421f0ee0

// @f4 0x1421f0f30
// Scaleform::Ptr<Scaleform::GFx::MovieDefBindStates>::Ptr<Scaleform::GFx::MovieDefBindStates>   sf_refcount.h:397
namespace f4m_1421f0f40 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor_4(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_1421f0f40

// @f4 0x1421f0f90
// Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>::Ptr<Scaleform::Render::ShapeMeshProvider>   sf_refcount.h:397
namespace f4m_1421f0fa0 {
struct RefIface_1421f0fa0
{
    virtual void v0();
    virtual void AddRef();
};

struct ShapeMeshProvider_1421f0fa0
{
    virtual void v0();
    virtual void v1();
    char unk08[8];
    RefIface_1421f0fa0 ref;
};

struct Ptr_1421f0fa0
{
    ShapeMeshProvider_1421f0fa0* pObject;
    Ptr_1421f0fa0* Scaleform_Ptr_ctor_5(ShapeMeshProvider_1421f0fa0* pobj);
};

Ptr_1421f0fa0* Ptr_1421f0fa0::Scaleform_Ptr_ctor_5(ShapeMeshProvider_1421f0fa0* pobj)
{
    if (pobj)
        pobj->ref.AddRef();
    pObject = pobj;
    return this;
}
}   // namespace f4m_1421f0fa0

// @f4 0x1421f10d0
// Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>   sf_stringhash.h:137
namespace f4m_1421f10e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

void Scaleform_StringLH_CopyConstructHelper(void*, void*);

void* Scaleform_StringLH_HashNode_ctor(Object2* apArg1, Object* apArg2)
{
    Scaleform_StringLH_CopyConstructHelper(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace f4m_1421f10e0

// @f4 0x1421f1100
// Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>   sf_stringhash.h:138
namespace f4m_1421f1110 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

void Scaleform_StringLH_CopyConstructHelper(void*, void*);

void* Scaleform_StringLH_HashNode_ctor_2(Object3* apArg1, Object* apArg2)
{
    Scaleform_StringLH_CopyConstructHelper(apArg1, apArg2->m0);
    apArg1->m8 = apArg2->m8->m0;
    return apArg1;
}
}   // namespace f4m_1421f1110

// @f4 0x1421f1130
// Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>   sf_stringhash.h:137
namespace f4m_1421f1140 {
extern void Scaleform_StringLH_CopyConstructHelper(void);
extern void GFx_Resource_AddRef(void);

int64_t Scaleform_StringLH_HashNode_ctor_3(int64_t argument1,int64_t argument2)
{
  int value1;
  int64_t value2;

  Scaleform_StringLH_CopyConstructHelper();
  value1 = *(int *)(argument2 + 8);
  *(int *)(argument1 + 8) = value1;
  value2 = *(int64_t *)(argument2 + 0x10);
  *(int64_t *)(argument1 + 0x10) = value2;
  if ((value1 == 0) && (value2 != 0)) {
    GFx_Resource_AddRef();
  }
  return argument1;
}
}   // namespace f4m_1421f1140

// @f4 0x1421f1170
// Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>   sf_stringhash.h:138
namespace f4m_1421f1180 {
extern void Scaleform_StringLH_CopyConstructHelper(uint64_t, uint64_t);
extern void GFx_Resource_AddRef(void);

int64_t Scaleform_StringLH_HashNode_ctor_4(int64_t argument1,uint64_t *argument2)
{
  int value1;
  int *value2;
  int64_t value3;

  Scaleform_StringLH_CopyConstructHelper((uint64_t)(argument1), (uint64_t)(*argument2));
  value2 = (int *)argument2[1];
  value1 = *value2;
  *(int *)(argument1 + 8) = value1;
  value3 = *(int64_t *)(value2 + 2);
  *(int64_t *)(argument1 + 0x10) = value3;
  if ((value1 == 0) && (value3 != 0)) {
    GFx_Resource_AddRef();
  }
  return argument1;
}
}   // namespace f4m_1421f1180

// @f4 0x1421f1540
// Scaleform::GFx::ConstShapeNoStyles::ConstShapeNoStyles   gfx_shapeswf.h:165
namespace f4m_1421f1550 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void GFx_ShapeDataBase_ctor(ConstructedObject* object);

extern const char DAT_142eca500;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* GFx_ConstShapeNoStyles_ctor(ConstructedObject* object)
{
    GFx_ShapeDataBase_ctor(object);
    object->vtable = &DAT_142eca500;
    return object;
}
}   // namespace f4m_1421f1550

// @f4 0x1421f1750
// Scaleform::GFx::GFxPlaceObjectUnpacked::GFxPlaceObjectUnpacked   gfx_moviedef.h:1791
namespace f4m_1421f1760 {
// src: PC_PDB_2019 0x1421f1760
// Scaleform GFx place-object record: the unpacked placement of one character.

extern const unsigned char DAT_142eca4a0[];

namespace Scaleform {
namespace Render {

class FilterSet;

// Color transform of an unpacked character (32 bytes).
class Cxform
{
public:
    Cxform();
    ~Cxform();

    float Values[8];
};

// 2x4 component matrix.
struct Matrix2x4
{
    float M[2][4];
};

// Intrusive pointer to a reference-counted object.
template <class T>
class Ptr
{
public:
    T* pObject;
};

}

namespace GFx {

struct ResourceId
{
    unsigned int Id;
};

struct CharPosInfoFlags
{
    unsigned short Flags;
};

// src: PDB 1.10.155
class __declspec(align(16)) CharPosInfo
{
public:
    CharPosInfo()
        : ColorTransform()
    {
        Matrix_1.M[0][0] = 1.0f;
        Matrix_1.M[0][1] = 0.0f;
        Matrix_1.M[0][2] = 0.0f;
        Matrix_1.M[0][3] = 0.0f;
        Matrix_1.M[1][0] = 0.0f;
        Matrix_1.M[1][1] = 1.0f;
        Matrix_1.M[1][2] = 0.0f;
        Matrix_1.M[1][3] = 0.0f;
        pFilters.pObject = 0;
        CharacterId.Id = 0x40000;
    }

    Scaleform::Render::Cxform ColorTransform;                        // 00
    Scaleform::Render::Matrix2x4 Matrix_1;                           // 20
    Scaleform::Render::Ptr<Scaleform::Render::FilterSet> pFilters;   // 40
    float Ratio;                                                     // 48
    int Depth;                                                       // 4c
    ResourceId CharacterId;                                          // 50
    const char* ClassName;                                           // 58
    unsigned short ClipDepth;                                        // 60
    CharPosInfoFlags Flags;                                          // 62
    unsigned char BlendMode;                                         // 64
    unsigned char Visible;                                           // 65
};

// src: PDB 1.10.155
class GFxPlaceObjectBase
{
public:
    GFxPlaceObjectBase(void* apVftable)
        : pVftable(apVftable)
    {
    }

    void* pVftable;   // 00
};

class GFxPlaceObjectUnpacked : public GFxPlaceObjectBase
{
public:
    GFxPlaceObjectUnpacked();

    CharPosInfo Pos;   // 10
};

GFxPlaceObjectUnpacked::GFxPlaceObjectUnpacked()
    : GFxPlaceObjectBase((void*)DAT_142eca4a0)
    , Pos()
{
    Pos.ClipDepth = 0;
    Pos.Flags.Flags = 0;
    Pos.Ratio = 0.0f;
    Pos.Depth = 0;
    Pos.ClassName = 0;
    Pos.BlendMode = 0;
    Pos.Visible = 1;
}

}
}
}   // namespace f4m_1421f1760

// @f4 0x1421f17c0
// Scaleform::GFx::ImageCreateExportInfo::ImageCreateExportInfo   gfx_imagecreator.h:119
namespace f4m_1421f17d0 {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    uint8_t pad38[0x10];
    unsigned char m48; // +0x48
};

void Scaleform_String_ctor_2(void*, void*, int, int);

void* GFx_ImageCreateExportInfo_ctor(Object* apArg1, void* apArg2, int apArg3, int apArg4)
{
    apArg1->m0 = 2;
    apArg1->m8 = apArg2;
    apArg1->m10 = apArg3;
    apArg1->m14 = apArg4;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    Scaleform_String_ctor_2(&apArg1->m48, apArg2, apArg3, apArg4);
    return apArg1;
}
}   // namespace f4m_1421f17d0

// @f4 0x1421f1820
// Scaleform::GFx::ProgressHandler::Info::Info   gfx_loader.h:710
namespace f4m_1421f1830 {
// src: PC_PDB_2019 0x1421f1830 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

namespace Scaleform {
class String
{
public:
    String(Scaleform::String const&);
    ~String();

    uint8_t data[0x8];
};
}


namespace Scaleform {
namespace GFx {
namespace ProgressHandler {
class Info
{
public:
    Info(Scaleform::String const&, unsigned int, unsigned int, unsigned int, unsigned int);

    Scaleform::String FileUrl;   // 00
    unsigned int BytesLoaded;   // 08
    unsigned int TotalBytes;   // 0C
    unsigned int FrameLoading;   // 10
    unsigned int TotalFrames;   // 14
};
}
}
}


Scaleform::GFx::ProgressHandler::Info::Info(Scaleform::String const& fileUrl, unsigned int bytesLoaded, unsigned int totalBytes, unsigned int frameLoading, unsigned int totalFrames)
    : FileUrl(fileUrl), BytesLoaded((unsigned int)bytesLoaded), TotalBytes((unsigned int)totalBytes), FrameLoading((unsigned int)frameLoading), TotalFrames((unsigned int)totalFrames)
{
}
}   // namespace f4m_1421f1830

// @f4 0x1421f1d60
// Scaleform::GFx::LoadUpdateSync::LoadUpdateSync   gfx_moviedef.h:331
namespace f4m_1421f1d70 {
struct Object;

struct Object
{
    void* volatile m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    char pad11[0x27];
    unsigned char m38; // +0x38
    uint8_t pad39[0x7];
    unsigned char m40; // +0x40
};

extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142eca278[];
void Scaleform_Mutex_ctor(void*, unsigned char, int);
void Scaleform_WaitCondition_ctor(void*);

void* GFx_LoadUpdateSync_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142d274a0;
    (&apArg1->m0)[0] = DAT_142eca278;
    (&apArg1->m8)[0] = 1;
    Scaleform_Mutex_ctor(&apArg1->m10, 1, 0);
    Scaleform_WaitCondition_ctor(&apArg1->m38);
    apArg1->m40 = 0;
    return apArg1;
}
}   // namespace f4m_1421f1d70

// @f4 0x1421f1f80
// Scaleform::GFx::MovieDataDef::MovieDataDef   gfx_moviedef.cpp:119
namespace f4m_1421f1f90 {
namespace Scaleform
{
struct AllocInfo;

class MemoryHeap
{
public:
    // src: CreateHeap parameter type and heap descriptor initialization.
    struct HeapDesc
    {
        unsigned Flags;
        size_t MinAlign;
        size_t Granularity;
        size_t Reserve;
        size_t Threshold;
        size_t Limit;
        size_t HeapId;
        size_t Arena;

        HeapDesc(unsigned flags, size_t minAlign, size_t granularity, size_t reserve,
                 size_t threshold, size_t limit, size_t heapId, size_t arena)
        {
            Flags = flags;
            MinAlign = minAlign;
            Limit = limit;
            Granularity = granularity;
            Reserve = reserve;
            Threshold = threshold;
            HeapId = heapId;
            Arena = arena;
        }
    };

    struct LimitHandler;
    virtual ~MemoryHeap();
    virtual void SetLimitHandler(LimitHandler*);
    virtual void SetLimit(size_t);
    virtual void GetHeapInfo(void*) const;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void AddRef();
    virtual void Release();
    virtual MemoryHeap* GetAllocHeap(const void*);
    virtual size_t GetUsableSize(const void*);
    virtual void* Alloc(size_t size, const AllocInfo* info = 0);
    virtual void* Alloc(size_t size, size_t alignment, const AllocInfo* info);
    virtual void* AllocAutoHeap(const void* owner, size_t size, const AllocInfo* info);
    virtual void Free(void* memory);

    void ReleaseOnFree(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class String
{
    // src: tagged string descriptor used by the string lifetime operations.
    struct DataDesc
    {
        size_t Size;
        std::atomic<long> RefCount;
        char Data[1];
    };

    uintptr_t HeapTypeBits;
    DataDesc* GetData() const
    {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~uintptr_t(3));
    }

public:
    String(const char*, const char*, const char*);
    void Release()
    {
        DataDesc* data = GetData();
        if (--data->RefCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(data);
    }

    const char* ToCStr() const { return GetData()->Data; }
};

const char* GetShortFilename(const char* path);

class RefCountVImpl
{
public:
    void Release();
};

namespace GFx
{
class ResourceLibBase;

extern const void* const DAT_142eafc20[];
extern const void* const DAT_142eca2b0[];
extern const void* const DAT_142eca340[];

class Resource
{
protected:
    // src: resource dispatch, reference count and library initialized by the constructor.
    const void* const* ResourceVTable;
    struct AtomicValueBase
    {
        volatile long Value;

        AtomicValueBase() {}
    };

    struct AtomicRefCount : AtomicValueBase
    {
        AtomicRefCount() {}
        void SetValue(long count) { Value = count; }
    };

    AtomicRefCount RefCount;
    ResourceLibBase* pLib;

    Resource() : ResourceVTable(DAT_142eafc20)
    {
        RefCount.SetValue(1);
        pLib = 0;
    }
};

class TimelineDef : public Resource
{
protected:
    // src: the constructor uses the default internal resource ID.
    unsigned ResourceID;
    TimelineDef() : ResourceID(0x40000) {}
};

class ResourceReport
{
protected:
    const void* const* ReportVTable;

    ResourceReport(const void* const*& primaryTable, const void* const* primary,
                   const void* const* secondary)
    {
        primaryTable = primary;
        ReportVTable = secondary;
    }
};

class ResourceKey
{
    class KeyInterface;
    KeyInterface* pKeyInterface;
    void* hKeyData;

public:
    ResourceKey(const ResourceKey&);
};

template <class T>
class Ptr
{
    T* pObject;

public:
    Ptr() : pObject(0) {}
    void Pick(T* object)
    {
        if (pObject)
            pObject->Release();
        pObject = object;
    }
    T* GetPtr() const { return pObject; }
};

// src: PC_PDB_2019 0x1421f1f90
class MovieDataDef : public TimelineDef, public ResourceReport
{
public:
    enum MovieDataType
    {
        MovieDataType_Default
    };

    MovieDataDef(const ResourceKey& creationKey, MovieDataType mtype, const char* purl,
                 MemoryHeap* pargHeap, bool debugHeap, unsigned __int64 memoryArena);

private:
    // src: nested constructor symbol and allocation size.
    class LoadTaskData : public RefCountVImpl
    {
    public:
        LoadTaskData(MovieDataDef* movie, const char* url, MemoryHeap* heap) throw();
    };

    ResourceKey mResourceKey;
    MovieDataType MovieType;
    Ptr<LoadTaskData> pData;
};

// src: PC_PDB_2019 0x1421f1f90
MovieDataDef::MovieDataDef(const ResourceKey& creationKey, MovieDataType mtype, const char* purl,
                           MemoryHeap* pargHeap, bool debugHeap, unsigned __int64 memoryArena)
    : ResourceReport(ResourceVTable, DAT_142eca2b0, DAT_142eca340),
      mResourceKey(creationKey), MovieType(mtype)
{
    MemoryHeap* heap = pargHeap;
    if (!heap)
    {
        String heapName("MovieData \"", GetShortFilename(purl), "\"");
        MemoryHeap::HeapDesc desc(4 | (debugHeap ? 0x1000 : 0), 16, 8192, 0,
                                  size_t(-1), 0, 4, memoryArena);
        heap = Scaleform_Memory_pGlobalHeap->CreateHeap(heapName.ToCStr(), desc);
        heapName.Release();
    }

    void* memory = heap->Alloc(528);
    pData.Pick(memory ? new (memory) LoadTaskData(this, purl, heap) : 0);
    if (!pargHeap)
        heap->ReleaseOnFree(pData.GetPtr());
}
}
}
}   // namespace f4m_1421f1f90

// @f4 0x1421f2430
// Scaleform::GFx::ResourceHandle::ResourceHandle   gfx_resourcehandle.h:76
namespace f4m_1421f2440 {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

void GFx_Resource_AddRef(void*, void*);

void* GFx_ResourceHandle_ctor(Object* apArg1, void* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = apArg2;
    if (apArg2 != 0)
    {
        GFx_Resource_AddRef(apArg2, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1421f2440

// @f4 0x1421f2470
// Scaleform::GFx::MovieDataDef::LoadTaskData::ResourceLocker::ResourceLocker   gfx_moviedef.h:770
namespace f4m_1421f2480 {
struct TargetObject_1421f2480
{
    uint32_t unk00;
    uint32_t unk04;
    uint8_t unk08[0xe4 - 0x08];
    int state;                  
    uint8_t unkE8[0x148 - 0xe8];
    CRITICAL_SECTION section;    
};

struct Handle_1421f2480
{
    TargetObject_1421f2480* target; 
};

Handle_1421f2480* LoadTaskData_ResourceLocker_ctor(Handle_1421f2480* handle, TargetObject_1421f2480* target)
{
    handle->target = 0;
    if (target->state < 2)
    {
        handle->target = target;
        EnterCriticalSection(&target->section);
    }
    return handle;
}
}   // namespace f4m_1421f2480

// @f4 0x1421f24d0
// Scaleform::GFx::MovieDataDef::SceneInfo::SceneInfo
namespace f4m_1421f24e0 {
void Scaleform_StringDH_CopyConstructHelper(void* dest, void* src, void* arg);
void Scaleform_ArrayDataDH_Append(void* dest, void* src, void* arg);

struct Source_1421f24e0 {
    uint64_t unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct Dest_1421f24e0 {
    uint64_t unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

Dest_1421f24e0* MovieDataDef_SceneInfo_ctor(Dest_1421f24e0* dest, Source_1421f24e0* src)
{
    Scaleform_StringDH_CopyConstructHelper(dest, src, src->unk08);
    dest->unk10 = src->unk10;
    dest->unk14 = src->unk14;
    uint64_t* slot = &dest->unk18;
    slot[0] = 0;
    slot[1] = 0;
    slot[2] = 0;
    slot[3] = src->unk30;
    Scaleform_ArrayDataDH_Append(&dest->unk18, src->unk18, src->unk20);
    return dest;
}
}   // namespace f4m_1421f24e0

// @f4 0x1421f2530
// Scaleform::GFx::MovieDataDef::SceneInfo::SceneInfo   gfx_moviedef.h:499
namespace f4m_1421f2540 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    int m10;
    int m14;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
};

void Scaleform_StringDH_CopyConstructHelper(void*, void*, void*, int);

void* MovieDataDef_SceneInfo_ctor_2(Object* apArg1, void* apArg2, void* apArg3, int apArg4)
{
    Scaleform_StringDH_CopyConstructHelper(apArg1, apArg3, apArg2, apArg4);
    apArg1->m10 = apArg4;
    (&apArg1->m10)[1] = 0;
    (&apArg1->m18)[0] = 0;
    (&apArg1->m20)[0] = 0;
    (&apArg1->m28)[0] = 0;
    apArg1->m30 = apArg2;
    return apArg1;
}
}   // namespace f4m_1421f2540

// @f4 0x1421f2590
// Scaleform::StringLH::StringLH   sf_string.h:456
namespace f4m_1421f25a0 {
void Scaleform_StringLH_CopyConstructHelper(void*);

void* Scaleform_StringLH_ctor(void* apArg1)
{
    Scaleform_StringLH_CopyConstructHelper(apArg1);
    return apArg1;
}
}   // namespace f4m_1421f25a0

// @f4 0x1421f25b0
// Scaleform::StringLH::StringLH   sf_string.h:457
namespace f4m_1421f25c0 {
void Scaleform_StringLH_CopyConstructHelper(void*);

void* Scaleform_StringLH_ctor_2(void* apArg1)
{
    Scaleform_StringLH_CopyConstructHelper(apArg1);
    return apArg1;
}
}   // namespace f4m_1421f25c0

// @f4 0x1421f25d0
// Scaleform::GFx::ProgressHandler::TagInfo::TagInfo   gfx_loader.h:726
namespace f4m_1421f25e0 {
// src: PC_PDB_2019 0x1421f25e0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

namespace Scaleform {
class String
{
public:
    String(Scaleform::String const&);
    ~String();

    uint8_t data[0x8];
};
}


namespace Scaleform {
namespace GFx {
namespace ProgressHandler {
class TagInfo
{
public:
    TagInfo(Scaleform::String const&, int, int, int, int);

    Scaleform::String FileUrl;   // 00
    int TagType;   // 08
    int TagOffset;   // 0C
    int TagLength;   // 10
    int TagDataOffset;   // 14
};
}
}
}


Scaleform::GFx::ProgressHandler::TagInfo::TagInfo(Scaleform::String const& fileUrl, int tagType, int tagOffset, int tagLength, int tagDataOffset)
    : FileUrl(fileUrl), TagType((int)tagType), TagOffset((int)tagOffset), TagLength((int)tagLength), TagDataOffset((int)tagDataOffset)
{
}
}   // namespace f4m_1421f25e0

// @f4 0x1421f2690
// Scaleform::Array<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,264,Scaleform::ArrayDefaultPolicy>::~Array<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,264,Scaleform::ArrayDefaultPolicy>
namespace f4m_1421f26a0 {
void GFx_Resource_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_Array_dtor(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            GFx_Resource_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace f4m_1421f26a0

// @f4 0x1421f2740
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::MovieDataDef::SceneInfo,Scaleform::AllocatorLH<Scaleform::GFx::MovieDataDef::SceneInfo,2>,Scaleform::ArrayDefaultPolicy> >::~ArrayBase<Scalefo
namespace f4m_1421f2750 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_DestructArray(void*, void*);

void Scaleform_ArrayBase_dtor(Object* apArg1)
{
    Scaleform_ConstructorMov_DestructArray(apArg1->m0, apArg1->m8);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace f4m_1421f2750

// @f4 0x1421f2770
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,264>,Scaleform::ArrayDefaultPolicy> >::~Array
namespace f4m_1421f2780 {
void GFx_Resource_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_dtor_2(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            GFx_Resource_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace f4m_1421f2780

// @f4 0x1421f27e0
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,264>,Scaleform::ArrayDefaultPolicy> >::~Array
namespace f4m_1421f27f0 {
class Allocator_1421f27f0
{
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
    virtual void Free(void* block);     // 0x60
};

extern Allocator_1421f27f0* Scaleform_Memory_pGlobalHeap;
inline Allocator_1421f27f0& GetAllocator_1421f27f0() { return *Scaleform_Memory_pGlobalHeap; }

namespace Scaleform { namespace GFx { class Resource { public: void Release(); }; } }

struct ArrayBase_1421f27f0
{
    Scaleform::GFx::Resource** Data;
    uint64_t Size;
    uint64_t Policy;
    uint64_t Pad;

    ~ArrayBase_1421f27f0() throw();
};

// src: PC_PDB_2019 0x1421f27f0
ArrayBase_1421f27f0::~ArrayBase_1421f27f0() throw()
{
    Scaleform::GFx::Resource** p = Data + Size - 1;
    for (uint64_t i = Size; i > 0; i--)
    {
        if (*p)
            (*p)->Release();
        p--;
    }
    GetAllocator_1421f27f0().Free(Data);
}
}   // namespace f4m_1421f27f0

// @f4 0x1421f28a0
// Scaleform::ArrayData<Scaleform::GFx::MovieDataDef::SceneInfo,Scaleform::AllocatorLH<Scaleform::GFx::MovieDataDef::SceneInfo,2>,Scaleform::ArrayDefaultPolicy>::~ArrayData<Scaleform::GFx::MovieDataDef::
namespace f4m_1421f28b0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_DestructArray(void*, void*);

void Scaleform_ArrayData_dtor(Object* apArg1)
{
    Scaleform_ConstructorMov_DestructArray(apArg1->m0, apArg1->m8);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace f4m_1421f28b0

// @f4 0x1421f28d0
// Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,264>,Scaleform::ArrayDefaultPolicy>::~ArrayData<Scaleform::Ptr<Sca
namespace f4m_1421f28e0 {
void GFx_Resource_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayData_dtor_2(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            GFx_Resource_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace f4m_1421f28e0

// @f4 0x1421f2940
// Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,264>,Scaleform::ArrayDefaultPolicy>::~ArrayData<Scaleform::Ptr<Sca
namespace f4m_1421f2950 {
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
    virtual void Free(void* p);   // 60
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap
namespace Scaleform {
namespace GFx {
class Resource { public: void Release(); };
class MovieDefImpl : public Resource {};
}
template <class C>
class Ptr {
public:
    ~Ptr() { if (pObject) pObject->Release(); }
    C* pObject;
};
template <class T, int SID>
struct AllocatorLH {
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void DestructArray(T* p, size_t count) {
        p += count - 1;
        for (size_t i = 0; i < count; ++i, --p)
            p->~T();
    }
};
struct ArrayDefaultPolicy { size_t Capacity; };
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    ~ArrayDataBase() {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    ~ArrayData();
};
}

using namespace Scaleform;

// src: PC_PDB_2019 0x1421f2950
template <>
ArrayData<Ptr<GFx::MovieDefImpl>, AllocatorLH<Ptr<GFx::MovieDefImpl>, 264>, ArrayDefaultPolicy>::~ArrayData() {
}
}   // namespace f4m_1421f2950

// @f4 0x1421f29e0
// Scaleform::ArrayDataBase<Scaleform::GFx::MovieDataDef::FrameLabelInfo,Scaleform::AllocatorDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,2>,Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform::G   sf_array.h:94
namespace f4m_1421f29f0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern "C" long _InterlockedDecrement(long* value);

struct FrameLabelInfo
{
    void* allocation;
    uint8_t unknown008[0x10];
};

struct ArrayDataBase
{
    FrameLabelInfo* elements;
    uint64_t count;
};

struct AllocationHeader
{
    uint8_t unknown000[8];
    long refCount;
};

class VirtualObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor(ArrayDataBase* object)
{
    uint64_t count = object->count;
    FrameLabelInfo* current = object->elements + (count - 1);
    if (count != 0)
    {
        do
        {
            void* header = (void*)((uint64_t)current->allocation & 0xfffffffffffffffcULL);
            if (_InterlockedDecrement(&((AllocationHeader*)header)->refCount) == 0)
                Scaleform_Memory_pGlobalHeap->unknown060(header);
            --count;
            --current;
        } while (count != 0);
    }
    Scaleform_Memory_pGlobalHeap->unknown060(object->elements);
}
}   // namespace f4m_1421f29f0

// @f4 0x1421f2a60
// Scaleform::ArrayDataBase<Scaleform::GFx::MovieDataDef::SceneInfo,Scaleform::AllocatorLH<Scaleform::GFx::MovieDataDef::SceneInfo,2>,Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform::GFx::MovieD   sf_array.h:94
namespace f4m_1421f2a70 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_DestructArray(void*, void*);

void Scaleform_ArrayDataBase_dtor_2(Object* apArg1)
{
    Scaleform_ConstructorMov_DestructArray(apArg1->m0, apArg1->m8);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace f4m_1421f2a70

// @f4 0x1421f2a90
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,264>,Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform:   sf_array.h:94
namespace f4m_1421f2aa0 {
void GFx_Resource_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_3(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            GFx_Resource_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace f4m_1421f2aa0

// @f4 0x1421f2b00
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,264>,Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform:   sf_array.h:94
namespace f4m_1421f2b10 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    unsigned __int64 m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void GFx_Resource_Release(void*);

void Scaleform_ArrayDataBase_dtor_4(Object* apArg1)
{
    unsigned __int64 value = apArg1->m8;
    void* value3 = (uint8_t*)apArg1->m0 + (apArg1->m8 - 1) * 8;
    Object2* cur = (Object2*)value3;
    unsigned __int64 cur2 = value;
    while ((cur2) != 0)
    {
        if (cur->m0 != 0)
        {
            GFx_Resource_Release(cur->m0);
        }
        cur = (Object2*)((uint8_t*)cur - 0x8);
        cur2 = cur2 - 1;
    }
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace f4m_1421f2b10

// @f4 0x1421f2b90
// Scaleform::ArrayLH<Scaleform::GFx::MovieDataDef::SceneInfo,2,Scaleform::ArrayDefaultPolicy>::~ArrayLH<Scaleform::GFx::MovieDataDef::SceneInfo,2,Scaleform::ArrayDefaultPolicy>
namespace f4m_1421f2ba0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_DestructArray(void*, void*);

void Scaleform_ArrayLH_dtor(Object* apArg1)
{
    Scaleform_ConstructorMov_DestructArray(apArg1->m0, apArg1->m8);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace f4m_1421f2ba0

// @f4 0x1421f2bc0
// Scaleform::ArrayLH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,264,Scaleform::ArrayDefaultPolicy>::~ArrayLH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,264,Scaleform::ArrayDefaultPolicy>
namespace f4m_1421f2bd0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    unsigned __int64 m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void GFx_Resource_Release(void*);

void Scaleform_ArrayLH_dtor_2(Object* apArg1)
{
    unsigned __int64 value = apArg1->m8;
    void* value3 = (uint8_t*)apArg1->m0 + (apArg1->m8 - 1) * 8;
    Object2* cur = (Object2*)value3;
    unsigned __int64 cur2 = value;
    while ((cur2) != 0)
    {
        if (cur->m0 != 0)
        {
            GFx_Resource_Release(cur->m0);
        }
        cur = (Object2*)((uint8_t*)cur - 0x8);
        cur2 = cur2 - 1;
    }
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace f4m_1421f2bd0

// @f4 0x1421f2c20
// Scaleform::AutoPtr<Scaleform::ArrayLH<Scaleform::GFx::MovieDataDef::SceneInfo,2,Scaleform::ArrayDefaultPolicy> >::~AutoPtr<Scaleform::ArrayLH<Scaleform::GFx::MovieDataDef::SceneInfo,2,Scaleform::Array   sf_autoptr.h:43
namespace f4m_1421f2c30 {
// src: reasoned name unknown; kept as the placeholder (AutoPtr<ArrayLH<MovieDataDef::SceneInfo>>'s destructor).
// Deletes the owned scene array (destroying its elements and freeing its buffer) and clears the pointer.

struct SceneInfo1421f2c30;

void Scaleform_ConstructorMov_DestructArray(SceneInfo1421f2c30* data, size_t count);   // ConstructorMov<SceneInfo>::DestructArray

class MemoryHeap1421f2c30
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* p);
};

extern MemoryHeap1421f2c30* Scaleform_Memory_pGlobalHeap;   // Scaleform's global heap

struct SceneArray1421f2c30
{
    ~SceneArray1421f2c30()
    {
        Scaleform_ConstructorMov_DestructArray(Data, Size);
        Scaleform_Memory_pGlobalHeap->Free(Data);
    }

    static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }

    SceneInfo1421f2c30* Data;
    size_t Size;
};

struct ScenesPtr1421f2c30
{
    void Scaleform_AutoPtr_dtor();

    SceneArray1421f2c30* pObject;
    bool Owner;
};

void ScenesPtr1421f2c30::Scaleform_AutoPtr_dtor()
{
    if (pObject)
    {
        if (Owner)
        {
            Owner = false;
            delete pObject;
        }
        pObject = 0;
    }
    Owner = false;
}
}   // namespace f4m_1421f2c30

// @f4 0x1421f2d80
// Scaleform::HashSet<unsigned int,Scaleform::FixedSizeHash<unsigned int>,Scaleform::FixedSizeHash<unsigned int>,Scaleform::AllocatorLH<unsigned int,2>,Scaleform::HashsetCachedEntry<unsigned int,Scalefor   sf_hash.h:919
namespace f4m_1421f2d90 {
// src: PC_PDB_2019 0x1421f2d90
// Scaleform HashSet destructor: frees every used entry (NextInChain -2 = empty), then the table through the global heap.
class MemoryHeap_1421f2d90
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void Free(void* p); // slot 12
};
extern MemoryHeap_1421f2d90* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

struct Entry_1421f2d90
{
    __int64 NextInChain;
    char rest[0x18 - 8];
    bool IsEmpty() const { return NextInChain == -2; }
    void Free() { NextInChain = -2; }
};

struct TableType_1421f2d90
{
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
};

struct HashSet_1421f2d90
{
    Entry_1421f2d90& E(unsigned __int64 index) { return ((Entry_1421f2d90*)(pTable + 1))[index]; }
    ~HashSet_1421f2d90()
    {
        if (pTable)
        {
            for (unsigned __int64 i = 0, n = pTable->SizeMask; i <= n; i++)
            {
                Entry_1421f2d90* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            Scaleform_Memory_pGlobalHeap->Free(pTable);
            pTable = 0;
        }
    }
    TableType_1421f2d90* pTable;
};

void Scaleform_HashSet_dtor(HashSet_1421f2d90* p)
{
    p->~HashSet_1421f2d90();
}
}   // namespace f4m_1421f2d90

// @f4 0x1421f2e40
// Scaleform::HashSetBase<unsigned int,Scaleform::FixedSizeHash<unsigned int>,Scaleform::FixedSizeHash<unsigned int>,Scaleform::AllocatorLH<unsigned int,2>,Scaleform::HashsetCachedEntry<unsigned int,Scal   sf_hash.h:202
namespace f4m_1421f2e50 {
namespace Scaleform {

class MemoryHeap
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
    virtual void Free(void* ptr);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class C>
struct FixedSizeHash {};

template <class C, class H>
struct HashsetCachedEntry
{
    bool IsEmpty() const { return NextInChain == (int64_t)-2; }
    void Clear() { NextInChain = (int64_t)-2; }

    int64_t NextInChain;        // 0x00
    uint64_t HashValue;         // 0x08
    C Value;                    // 0x10
};

template <class C, int Id>
struct AllocatorLH {};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        uint64_t EntryCount;    // 0x00
        uint64_t SizeMask;      // 0x08
    };

    ~HashSetBase();

    Entry& E(uint64_t index) const { return *(Entry*)((char*)pTable + sizeof(TableType) + index * sizeof(Entry)); }

    TableType* pTable;
};

// src: PC_PDB_2019 0x1421f2e50
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
HashSetBase<C, HashF, AltHashF, Allocator, Entry>::~HashSetBase()
{
    if (pTable)
    {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            Entry* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        Scaleform_Memory_pGlobalHeap->Free(pTable);
        pTable = 0;
    }
}

template class HashSetBase<unsigned int, FixedSizeHash<unsigned int>, FixedSizeHash<unsigned int>, AllocatorLH<unsigned int, 2>, HashsetCachedEntry<unsigned int, FixedSizeHash<unsigned int> > >;

}
}   // namespace f4m_1421f2e50

// @f4 0x1421f2ea0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::ShapeMeshProvider *,Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>,Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider *>    sf_hash.h:202
namespace f4m_1421f2eb0 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual __int64 Unk_0C(__int64);
};
typedef void (*Callback)(__int64);

extern __int64 Scaleform_Memory_pGlobalHeap;

__int64 Scaleform_HashSetBase_dtor(__int64 obj)
{
    __int64 value;
    __int64 index;
    __int64 count;
    __int64 ptr;
    __int64 ptr2;
    __int64 result = *(__int64*)obj;
    if (result != 0) {
        value = *(__int64*)((char*)result + 8);
        index = 0;
        count = value + 1;
        do {
            ptr = *(__int64*)obj;
            if (*(__int64*)((char*)ptr + index + 16) != -2) {
                ptr2 = *(__int64*)((char*)ptr + index + 40);
                if (ptr2 != 0) {
                    ((Callback)*(__int64*)((char*)*(__int64*)((char*)ptr2 + 0x10) + 0x10))(ptr2 + 16);
                }
                *(__int64*)((char*)ptr + index + 16) = -2;
            }
            index += 32;
            --count;
        } while (count != 0);
        result = ((VObject*)Scaleform_Memory_pGlobalHeap)->Unk_0C(*(__int64*)obj);
        *(__int64*)obj = count;
    }
    return result;
}
}   // namespace f4m_1421f2eb0

// @f4 0x1421f2f30
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourceHandle,Scaleform::GFx::ResourceId::HashOp>,Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::   sf_hash.h:202
namespace f4m_1421f2f40 {
struct MemoryManager_1421f7e50;

class MemoryManager_1421f2f40 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

struct Slot_1421f2f40 {
    int64_t key;            
    uint64_t unk08;         
    uint32_t handle;        
    uint32_t unk24;         
    void* object;           
};

struct Table_1421f2f40 {
    uint64_t unk00;         
    uint64_t lastIndex;     
    Slot_1421f2f40 slots[1];    
};

class HandleManager_1421f2f40;

extern MemoryManager_1421f7e50* Scaleform_Memory_pGlobalHeap;

void GFx_Resource_Release(void* object);

void Scaleform_HashSetBase_dtor_2(Table_1421f2f40** self)
{
    Table_1421f2f40* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot_1421f2f40* slot = &(*self)->slots[index];
            if (slot->key != -2) {
                if (slot->handle == 0 && slot->object) {
                    GFx_Resource_Release(slot->object);
                }
                slot->key = -2;
            }
        }
        ((MemoryManager_1421f2f40*)Scaleform_Memory_pGlobalHeap)->unk60(*self);
        *self = 0;
    }
}
}   // namespace f4m_1421f2f40

// @f4 0x1421f2fc0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::StringLH,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >,Scaleform::HashNode<Scaleform::GFx::ResourceId,Scalefor   sf_hash.h:202
namespace f4m_1421f2fd0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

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
            void Release()
            {
                const long old = _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), -1);
                if (old - 1 == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        struct NoCaseHashFunctor
        {
        };

        ~String() { GetData()->Release(); }
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    template <class C, class HashF>
    struct StringLH_HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        StringLH First;
        C Second;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    template <class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        void Free()
        {
            Value.~C();
            NextInChain = -2;
        }

        SPInt NextInChain;
        UPInt HashValue;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        ~HashSetBase();
        __forceinline void Clear()
        {
            if (pTable)
        {
            UPInt i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++)
            {
                Entry* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            Allocator::Free(pTable);
            pTable = 0;
        }
        }

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        Entry& E(UPInt index)
        {
            return *(((Entry*)(pTable + 1)) + index);
        }

        TableType* pTable;
    };

    namespace GFx
    {
        class ResourceId
        {
        public:
            unsigned Id;
        };
    }

    template <class C>
    class FixedSizeHash
    {
    };

    template <class C, class U, class HashF>
    struct HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        C First;
        U Second;
    };

    typedef HashNode<GFx::ResourceId, StringLH, FixedSizeHash<GFx::ResourceId> > NodeT;
    typedef HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorLH<GFx::ResourceId, 2>, HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> > HashT;

    // src: PC_PDB_2019 0x1421f2fd0
    template <>
    HashT::~HashSetBase()
    {
        Clear();
    }
}
}   // namespace f4m_1421f2fd0

// @f4 0x1421f3060
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>,Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>::NodeHashF,Scal   sf_hash.h:202
namespace f4m_1421f3070 {
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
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
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct GlobalHeap
{
    static MemoryHeap& get() { return *Scaleform_Memory_pGlobalHeap; }
    static void Free(void* p) { if (p) get().Free(p); }
};

namespace Scaleform {

template <class T, int SID> struct AllocatorGH {};
template <class T, class H> class HashsetCachedNodeEntry {};

class String
{
public:
    struct NoCaseHashFunctor {};
    struct DataDesc
    {
        uint64_t Size;
        volatile long RefCount;     // 0x08
    };

    ~String() throw()
    {
        DataDesc* d = (DataDesc*)(pData & ~(uintptr_t)3);
        if (_InterlockedDecrement(&d->RefCount) == 0)
            GlobalHeap::get().Free(d);
    }

    uintptr_t pData;
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF {};
    struct NodeAltHashF {};
    C First;
    U Second;
};

typedef HashNode<String, bool, String::NoCaseHashFunctor> StringNode_1421f3070;

struct SetEntry
{
    int64_t nextInChain;            // 0x00
    int64_t hashValue;              // 0x08
    StringNode_1421f3070 value;     // 0x10
};

struct SetTable
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    SetEntry entries[1];            // 0x10
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    ~HashSetBase();

    SetTable* pTable;
};

// src: PC_PDB_2019 0x1421f3070
template <>
HashSetBase<StringNode_1421f3070, StringNode_1421f3070::NodeHashF, StringNode_1421f3070::NodeAltHashF,
            AllocatorGH<bool, 2>, HashsetCachedNodeEntry<StringNode_1421f3070, StringNode_1421f3070::NodeHashF> >::~HashSetBase()
{
    if (pTable)
    {
        uint64_t mask = pTable->sizeMask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            SetEntry& entry = pTable->entries[i];
            if (entry.nextInChain != -2)
            {
                entry.value.~HashNode();
                entry.nextInChain = -2;
            }
        }
        GlobalHeap::Free(pTable);
        pTable = 0;
    }
}

}
}   // namespace f4m_1421f3070

// @f4 0x1421f3100
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>::NodeHashF,Scalef   sf_hash.h:202
namespace f4m_1421f3110 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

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
            void Release()
            {
                const long old = _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), -1);
                if (old - 1 == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        struct NoCaseHashFunctor
        {
        };

        ~String() { GetData()->Release(); }
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    template <class C, class HashF>
    struct StringLH_HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        StringLH First;
        C Second;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    template <class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        void Free()
        {
            Value.~C();
            NextInChain = -2;
        }

        SPInt NextInChain;
        UPInt HashValue;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        ~HashSetBase();
        __forceinline void Clear()
        {
            if (pTable)
        {
            UPInt i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++)
            {
                Entry* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            Allocator::Free(pTable);
            pTable = 0;
        }
        }

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        Entry& E(UPInt index)
        {
            return *(((Entry*)(pTable + 1)) + index);
        }

        TableType* pTable;
    };

    typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> NodeT;
    typedef HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorLH<unsigned int, 2>, HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> > HashT;

    // src: PC_PDB_2019 0x1421f3110
    template <>
    HashT::~HashSetBase()
    {
        Clear();
    }
}
}   // namespace f4m_1421f3110

// @f4 0x1421f31a0
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::   sf_hash.h:202
namespace f4m_1421f31b0 {
struct MemoryManager_1421f7e50;

class Manager_1421f31b0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

class HandleManager_142068630;

extern MemoryManager_1421f7e50* Scaleform_Memory_pGlobalHeap;

struct RefCounted_1421f31b0 {
    void* vtable;                       
    long refCount;                      
};

struct Slot_1421f31b0 {
    int64_t key;                        
    uint64_t unk08;                     
    RefCounted_1421f31b0* ref;          
    uint32_t flag;                      
    uint32_t unk1c;                     
    void* callback;                     
};

struct Table_1421f31b0 {
    uint64_t unk00;                     
    uint64_t lastIndex;                 
    Slot_1421f31b0 slots[1];            
};

void GFx_Resource_Release(void* object);

void Scaleform_HashSetBase_dtor_3(Table_1421f31b0** self)
{
    Table_1421f31b0* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot_1421f31b0& slot = (*self)->slots[index];
            if (slot.key == -2)
                continue;

            if (slot.flag == 0 && slot.callback)
                GFx_Resource_Release(slot.callback);

            RefCounted_1421f31b0* ref = (RefCounted_1421f31b0*)((uintptr_t)slot.ref & ~(uintptr_t)3);
            if (_InterlockedDecrement(&ref->refCount) == 0)
                ((Manager_1421f31b0*)(*reinterpret_cast<HandleManager_142068630**>(&Scaleform_Memory_pGlobalHeap)))->unk60(ref);

            slot.key = -2;
        }
        ((Manager_1421f31b0*)(*reinterpret_cast<HandleManager_142068630**>(&Scaleform_Memory_pGlobalHeap)))->unk60(*self);
        *self = 0;
    }
}
}   // namespace f4m_1421f31b0

// @f4 0x1421f3250
// Scaleform::HashSetBase<Scaleform::String,Scaleform::String::NoCaseHashFunctor,Scaleform::String::NoCaseHashFunctor,Scaleform::AllocatorGH<Scaleform::String,2>,Scaleform::HashsetCachedEntry<Scaleform::   sf_hash.h:202
namespace f4m_1421f3260 {
struct MemoryManager_1421f7e50;

class HandleManager_1421f3260;

class MemoryManager_1421f3260 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern MemoryManager_1421f7e50* Scaleform_Memory_pGlobalHeap;

struct RefObject_1421f3260 {
    uint64_t unk00;      
    long refCount;       
};

struct Slot_1421f3260 {
    int64_t key;                       
    uint64_t unk08;                    
    RefObject_1421f3260* obj;          
};

struct Table_1421f3260 {
    uint64_t unk00;                    
    uint64_t lastIndex;                
    Slot_1421f3260 slots[1];           
};

void Scaleform_HashSetBase_dtor_4(Table_1421f3260** self)
{
    Table_1421f3260* table = *self;
    if (table)
    {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index)
        {
            Slot_1421f3260& slot = (*self)->slots[index];
            if (slot.key != -2)
            {
                RefObject_1421f3260* obj = (RefObject_1421f3260*)((uintptr_t)slot.obj & ~(uintptr_t)3);
                if (_InterlockedDecrement(&obj->refCount) == 0)
                    ((MemoryManager_1421f3260*)(*reinterpret_cast<HandleManager_1421f3260**>(&Scaleform_Memory_pGlobalHeap)))->unk60(obj);
                slot.key = -2;
            }
        }
        if (*self)
            ((MemoryManager_1421f3260*)(*reinterpret_cast<HandleManager_1421f3260**>(&Scaleform_Memory_pGlobalHeap)))->unk60(*self);
        *self = 0;
    }
}
}   // namespace f4m_1421f3260

// @f4 0x1421f32f0
// Scaleform::HashSetLH<unsigned int,Scaleform::FixedSizeHash<unsigned int>,Scaleform::FixedSizeHash<unsigned int>,2,Scaleform::HashsetCachedEntry<unsigned int,Scaleform::FixedSizeHash<unsigned int> > >:   sf_hash.h:976
namespace f4m_1421f3300 {
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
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
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct GlobalHeap
{
    static MemoryHeap& get() { return *Scaleform_Memory_pGlobalHeap; }
};

namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, class H> class HashsetCachedEntry {};

template <class T> class FixedSizeHash {};

struct SetEntry
{
    int64_t nextInChain;            // 0x00
    unsigned int value;
    unsigned int pad;
    int64_t pad2;
};

struct SetTable
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    SetEntry entries[1];            // 0x10
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    ~HashSetBase()
    {
        if (pTable)
        {
            uint64_t mask = pTable->sizeMask;
            for (uint64_t i = 0; i <= mask; ++i)
            {
                SetEntry& entry = pTable->entries[i];
                if (entry.nextInChain != -2)
                    entry.nextInChain = -2;
            }
            GlobalHeap::get().Free(pTable);
            pTable = 0;
        }
    }

    SetTable* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};

template <class C, class HashF, class AltHashF, int SID, class Entry>
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
public:
    ~HashSetLH();
};

// src: PC_PDB_2019 0x1421f3300
template <>
HashSetLH<unsigned int, FixedSizeHash<unsigned int>, FixedSizeHash<unsigned int>, 2,
          HashsetCachedEntry<unsigned int, FixedSizeHash<unsigned int> > >::~HashSetLH()
{
}

}
}   // namespace f4m_1421f3300

// @f4 0x1421f34d0
// Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>::~StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>
namespace f4m_1421f34e0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern "C" long _InterlockedDecrement(long* value);

namespace Scaleform {
namespace GFx {

class Resource
{
public:
    void Release();
};

}
}

struct RefCountNode
{
    uint8_t unknown000[8];
    long refCount;
};

struct HashNode
{
    uint64_t unknown000;
    uint32_t unknown008;
    uint8_t unknown00c[4];
    Scaleform::GFx::Resource* resource;
};

class Allocator
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_StringLH_HashNode_dtor(HashNode* object)
{
    if (object->unknown008 == 0)
    {
        Scaleform::GFx::Resource* resource = object->resource;
        if (resource != NULL)
            resource->Release();
    }
    RefCountNode* node = (RefCountNode*)(object->unknown000 & 0xfffffffffffffffcull);
    if (_InterlockedDecrement(&node->refCount) == 0)
        Scaleform_Memory_pGlobalHeap->unknown060(node);
}
}   // namespace f4m_1421f34e0

// @f4 0x1421f3520
// Scaleform::GFx::MovieDefImpl::BindTaskData::~BindTaskData   gfx_moviedef.cpp:1877
namespace f4m_1421f3530 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x10];
    unsigned char m30; // +0x30
    uint8_t pad31[0x4f];
    void* m80; // +0x80
    unsigned __int64 m88; // +0x88
    uint8_t pad90[0x8];
    unsigned char m98; // +0x98
    uint8_t pad99[0x27];
    void* mc0; // +0xc0
    unsigned __int64 mc8; // +0xc8
    uint8_t padd0[0x8];
    unsigned char md8; // +0xd8
    uint8_t padd9[0xf];
    Object2* me8; // +0xe8
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

struct Object5
{
    void* m0; // +0x0
};

extern Object4* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142eca368[];
void* Scaleform_Mutex_DoLock(void*);
void* Scaleform_Mutex_Unlock(void*);
void Scaleform_RefCountImplCore_dtor(void*);
void* Scaleform_RefCountImpl_Release(void*);
void* Scaleform_Lock_dtor(void*);
void* GFx_Resource_Release(void*);
void* GFx_ResourceBinding_dtor(void*);
void* GFx_ResourceBinding_Destroy(void*);
void* Scaleform_HashSetBase_dtor(void*);

void MovieDefImpl_BindTaskData_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142eca368;
    if (apArg1->me8 != 0)
    {
        Scaleform_Mutex_DoLock(&apArg1->me8->m10);
    }
    GFx_ResourceBinding_Destroy(&apArg1->m30);
    if (apArg1->me8 != 0)
    {
        Scaleform_Mutex_Unlock(&apArg1->me8->m10);
    }
    if (apArg1->me8 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->me8);
    }
    Scaleform_HashSetBase_dtor(&apArg1->md8);
    unsigned __int64 value7 = apArg1->mc8;
    void* value8 = (uint8_t*)apArg1->mc0 + (apArg1->mc8 - 1) * 8;
    Object3* cur = (Object3*)value8;
    unsigned __int64 cur2 = value7;
    while ((cur2) != 0)
    {
        if (cur->m0 != 0)
        {
            GFx_Resource_Release(cur->m0);
        }
        cur = (Object3*)((uint8_t*)cur - 0x8);
        cur2 = cur2 - 1;
    }
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->mc0);
    Scaleform_Lock_dtor(&apArg1->m98);
    void* value14 = (uint8_t*)apArg1->m80 + (apArg1->m88 - 1) * 8;
    unsigned __int64 value15 = apArg1->m88;
    Object5* cur3 = (Object5*)value14;
    unsigned __int64 cur4 = value15;
    while ((cur4) != 0)
    {
        if (cur3->m0 != 0)
        {
            GFx_Resource_Release(cur3->m0);
        }
        cur3 = (Object5*)((uint8_t*)cur3 - 0x8);
        cur4 = cur4 - 1;
    }
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m80);
    GFx_ResourceBinding_dtor(&apArg1->m30);
    if (apArg1->m18 != 0)
    {
        GFx_Resource_Release(apArg1->m18);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace f4m_1421f3530

// @f4 0x1421f3680
// Scaleform::GFx::DataAllocator::~DataAllocator   gfx_moviedef.cpp:65
namespace f4m_1421f3690 {
// src: PC_PDB_2019 0x1421f3690
class MemMgr_1421f3690
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Free(void* p);
};

extern MemMgr_1421f3690* Scaleform_Memory_pGlobalHeap;

struct Holder_1421f3690
{
	char m_pad[0x10];
	void* m_pList;
};

// src: PC_PDB_2019 0x1421f3690
void FreeList_1421f3690(Holder_1421f3690* pC)
{
	while (pC->m_pList != 0)
	{
		void* pNext = *(void**)pC->m_pList;
		MemMgr_1421f3690& mgr = *Scaleform_Memory_pGlobalHeap;
		mgr.Free(pC->m_pList);
		pC->m_pList = pNext;
	}
}
}   // namespace f4m_1421f3690

// @f4 0x1421f3850
// Scaleform::GFx::GFxMovieDataDefFileKeyData::~GFxMovieDataDefFileKeyData
namespace f4m_1421f3860 {
struct MemoryManager_1421f7e50;
struct Object_1421f3d80;

struct Block_1421f3860
{
    uint64_t unk00;
    long refCount;
};

struct Owner_1421f3860
{
    uint8_t unk00[0x10];
    uint64_t taggedBlock;
    void* unk18;
    uint8_t unk20[0x8];
    void* unk28;
};

struct Allocator_1421f3860
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern MemoryManager_1421f7e50* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountImpl_Release(void* ptr);
void Scaleform_RefCountImplCore_dtor(Object_1421f3d80*);

void GFx_GFxMovieDataDefFileKeyData_dtor(Owner_1421f3860* owner)
{
    if (owner->unk28 != 0)
        Scaleform_RefCountImpl_Release(owner->unk28);
    if (owner->unk18 != 0)
        Scaleform_RefCountImpl_Release(owner->unk18);

    Block_1421f3860* block = (Block_1421f3860*)(owner->taggedBlock & ~(uint64_t)3);
    if (_InterlockedDecrement(&block->refCount) == 0)
        (*reinterpret_cast<Allocator_1421f3860**>(&Scaleform_Memory_pGlobalHeap))->unk60(block);

    Scaleform_RefCountImplCore_dtor(reinterpret_cast<Object_1421f3d80*>(owner));
}
}   // namespace f4m_1421f3860

// @f4 0x1421f38b0
// Scaleform::GFx::GFxMovieDefImplKey::~GFxMovieDefImplKey
namespace f4m_1421f38c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
};

void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);
void GFx_Resource_Release(void*);

void GFx_GFxMovieDefImplKey_dtor(Object* apArg1)
{
    if (apArg1->m18 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m18);
    }
    if (apArg1->m10 != 0)
    {
        GFx_Resource_Release(apArg1->m10);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace f4m_1421f38c0

// @f4 0x1421f3900
// Scaleform::GFx::GFxPlaceObjectUnpacked::~GFxPlaceObjectUnpacked   gfx_moviedef.h:1792
namespace f4m_1421f3910 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    void* m50; // +0x50
};

extern unsigned char DAT_142eba370[];
extern unsigned char DAT_142eca4a0[];
void Scaleform_RefCountImpl_Release(void*);

void* GFx_GFxPlaceObjectUnpacked_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142eca4a0;
    if (apArg1->m50 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m50);
    }
    apArg1->m0 = DAT_142eba370;
    return DAT_142eba370;
}
}   // namespace f4m_1421f3910

// @f4 0x1421f3970
// Scaleform::GFx::ImportData::~ImportData
namespace f4m_1421f3980 {
struct Allocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* refCounted);
};

struct Owner
{
    uint8_t unknown000[0x18];
    void* target;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_5(Owner* object);

void GFx_ImportData_dtor(Owner* object)
{
    void* target = object->target;
    uintptr_t alignedBits = (uintptr_t)target & ~(uintptr_t)3;
    if (_InterlockedDecrement((long*)(alignedBits + 8)) == 0)
        Scaleform_Memory_pGlobalHeap->unknown060((void*)alignedBits);
    Scaleform_ArrayDataBase_dtor_5(object);
}
}   // namespace f4m_1421f3980

// @f4 0x1421f3d10
// Scaleform::GFx::MovieDataDef::LoadTaskDataBase::~LoadTaskDataBase
namespace f4m_1421f3d20 {
struct MemoryManager_1421f7e50;
struct Object_1421f3d80;

struct Node_1421f3d20
{
    Node_1421f3d20* next;              
};

struct Container_1421f3d20
{
    uint8_t unk00[0x20];              
    Node_1421f3d20* head;             
};

class Manager_1421f3d20
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void process(Node_1421f3d20* node);
};

extern MemoryManager_1421f7e50* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(Object_1421f3d80*);

void MovieDataDef_LoadTaskDataBase_dtor(Container_1421f3d20* container)
{
    while (container->head != 0)
    {
        Node_1421f3d20* next = container->head->next;
        (*reinterpret_cast<Manager_1421f3d20**>(&Scaleform_Memory_pGlobalHeap))->process(container->head);
        container->head = next;
    }
    return Scaleform_RefCountImplCore_dtor(reinterpret_cast<Object_1421f3d80*>(container));
}
}   // namespace f4m_1421f3d20

// @f4 0x1421f3d70
// Scaleform::GFx::LoadUpdateSync::~LoadUpdateSync   gfx_moviedef.h:335
namespace f4m_1421f3d80 {
extern void* DAT_142eca278;

struct Object_1421f3d80 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

void Scaleform_WaitCondition_dtor(void* arg);
void Scaleform_Mutex_dtor(void* field);
void Scaleform_RefCountImplCore_dtor(Object_1421f3d80* object);

void GFx_LoadUpdateSync_dtor(Object_1421f3d80* object)
{
    void* vtable = &DAT_142eca278;
    object->vtable = vtable;
    Scaleform_WaitCondition_dtor((char*)object + 0x38);
    Scaleform_Mutex_dtor(&object->unk10);
    Scaleform_RefCountImplCore_dtor(object);
}
}   // namespace f4m_1421f3d80

// @f4 0x1421f3f00
// Scaleform::GFx::MovieDataDef::~MovieDataDef   gfx_moviedef.cpp:145
namespace f4m_1421f3f10 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    Object3* m28; // +0x28
    void* m30; // +0x30
    uint8_t pad38[0x8];
    Object2* m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0xe4];
    int me4; // +0xe4
    uint8_t pade8[0x4];
    unsigned char mec; // +0xec
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*);
};

extern unsigned char DAT_142eafc20[];
extern unsigned char DAT_142eca058[];
extern unsigned char DAT_142eca2b0[];
extern unsigned char DAT_142eca340[];
void Scaleform_RefCountImpl_Release(void*);

void* GFx_MovieDataDef_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142eca2b0;
    apArg1->m20 = DAT_142eca340;
    if (apArg1->m40->me4 <= 1)
    {
        apArg1->m40->mec = 1;
    }
    if (apArg1->m40 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m40);
    }
    if (apArg1->m28 != 0)
    {
        apArg1->m28->vf2(apArg1->m30);
    }
    apArg1->m20 = DAT_142eca058;
    apArg1->m0 = DAT_142eafc20;
    return DAT_142eafc20;
}
}   // namespace f4m_1421f3f10

// @f4 0x1421f3f90
// Scaleform::GFx::MovieDefImpl::~MovieDefImpl   gfx_moviedef.cpp:1211
namespace f4m_1421f3fa0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
};

extern unsigned char DAT_142eae6e8[];
extern unsigned char DAT_142eafc20[];
extern unsigned char DAT_142eca370[];
extern unsigned char DAT_142eca458[];
void Scaleform_RefCountImpl_Release(void*);
void MovieDefImpl_BindTaskData_OnMovieDefRelease(void*);

void* GFx_MovieDefImpl_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142eca370;
    apArg1->m18 = DAT_142eca458;
    MovieDefImpl_BindTaskData_OnMovieDefRelease(apArg1->m38);
    if (apArg1->m38 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m38);
    }
    if (apArg1->m30 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m30);
    }
    if (apArg1->m28 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m28);
    }
    if (apArg1->m20 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m20);
    }
    apArg1->m18 = DAT_142eae6e8;
    apArg1->m0 = DAT_142eafc20;
    return DAT_142eafc20;
}
}   // namespace f4m_1421f3fa0

// @f4 0x1421f4070
// Scaleform::GFx::MovieDataDef::SceneInfo::~SceneInfo
namespace f4m_1421f4080 {
struct Allocator_1421f4080
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern Allocator_1421f4080* Scaleform_Memory_pGlobalHeap;

struct Block_1421f4080
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct Owner_1421f4080
{
    uintptr_t tagged;
    uint8_t unk08[0x10];
    uint8_t sub18;
};

void Scaleform_ArrayDataBase_dtor(void* sub);

void MovieDataDef_SceneInfo_dtor(Owner_1421f4080* owner)
{
    Scaleform_ArrayDataBase_dtor(&owner->sub18);

    Block_1421f4080* block = (Block_1421f4080*)(owner->tagged & ~(uintptr_t)3);
    if (_InterlockedDecrement(&block->refCount) == 0)
        Scaleform_Memory_pGlobalHeap->unk60(block);
}
}   // namespace f4m_1421f4080

// @f4 0x1421f40d0
// Scaleform::GFx::TempBindData::~TempBindData
namespace f4m_1421f40e0 {
// src: PC_PDB_2019 0x1421f40e0
// Scaleform HashSet destructor: frees every used entry (NextInChain -2 = empty), then the table through the global heap.
class MemoryHeap_1421f40e0
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void Free(void* p); // slot 12
};
extern MemoryHeap_1421f40e0* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

struct Entry_1421f40e0
{
    __int64 NextInChain;
    char rest[0x18 - 8];
    bool IsEmpty() const { return NextInChain == -2; }
    void Free() { NextInChain = -2; }
};

struct TableType_1421f40e0
{
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
};

struct HashSet_1421f40e0
{
    Entry_1421f40e0& E(unsigned __int64 index) { return ((Entry_1421f40e0*)(pTable + 1))[index]; }
    ~HashSet_1421f40e0()
    {
        if (pTable)
        {
            for (unsigned __int64 i = 0, n = pTable->SizeMask; i <= n; i++)
            {
                Entry_1421f40e0* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            Scaleform_Memory_pGlobalHeap->Free(pTable);
            pTable = 0;
        }
    }
    TableType_1421f40e0* pTable;
};

void GFx_TempBindData_dtor(HashSet_1421f40e0* p)
{
    p->~HashSet_1421f40e0();
}
}   // namespace f4m_1421f40e0

// @f4 0x1421f4250
// Scaleform::AutoPtr<Scaleform::ArrayLH<Scaleform::GFx::MovieDataDef::SceneInfo,2,Scaleform::ArrayDefaultPolicy> >::operator=   sf_autoptr.h:57
namespace f4m_1421f4260 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
    unsigned char m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_DestructArray(void*, void*);

Object* Scaleform_AutoPtr_op_assign(Object* apArg1, void* apArg2)
{
    void* value4 = apArg1->m0;
    if (apArg1->m0 != apArg2)
    {
        void* value3 = apArg1->m0;
        if (apArg1->m0 != 0)
        {
            void* value2 = apArg1->m0;
            if (apArg1->m8 != 0)
            {
                Object2* value = apArg1->m0;
                apArg1->m8 = 0;
                Scaleform_ConstructorMov_DestructArray(value->m0, value->m8);
                Scaleform_Memory_pGlobalHeap->vf12(value->m0);
                Scaleform_Memory_pGlobalHeap->vf12(value);
                value2 = value;
            }
            value3 = value2;
        }
        apArg1->m0 = (Object2*)apArg2;
        value4 = value3;
    }
    apArg1->m8 = (apArg2 != 0);
    return apArg1;
}
}   // namespace f4m_1421f4260

// @f4 0x1421f42d0
// Scaleform::HashNode<Scaleform::Render::ShapeMeshProvider *,Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>,Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider *> >::operator=
namespace f4m_1421f42e0 {
typedef void (*Callback1V)(uint64_t);

uint64_t * Scaleform_HashNode_op_assign_3(uint64_t *argument1,uint64_t *argument2)
{
  int64_t value1;

  *argument1 = *argument2;
  value1 = argument2[1];
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 8)))((uint64_t)(value1 + 0x10));
  }
  value1 = argument1[1];
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 0x10)))((uint64_t)(value1 + 0x10));
  }
  argument1[1] = argument2[1];
  return argument1;
}
}   // namespace f4m_1421f42e0

// @f4 0x1421f4330
// Scaleform::HashNode<Scaleform::Render::ShapeMeshProvider *,Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>,Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider *> >::operator=   sf_hash.h:1149
namespace f4m_1421f4340 {
typedef void (*Callback1V)(uint64_t);

void Scaleform_HashNode_op_assign_4(uint64_t *argument1,uint64_t *argument2)
{
  int64_t *value1;
  int64_t value2;

  *argument1 = *(uint64_t *)*argument2;
  value1 = (int64_t *)argument2[1];
  value2 = *value1;
  if (value2 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value2 + 0x10) + 8)))((uint64_t)(value2 + 0x10));
  }
  value2 = argument1[1];
  if (value2 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value2 + 0x10) + 0x10)))((uint64_t)(value2 + 0x10));
  }
  argument1[1] = *value1;
  return;
}
}   // namespace f4m_1421f4340

// @f4 0x1421f4390
// Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourceHandle,Scaleform::GFx::ResourceId::HashOp>::operator=
namespace f4m_1421f43a0 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

void GFx_Resource_AddRef(void*, Object*);
void GFx_Resource_Release(void*);

void* Scaleform_HashNode_op_assign(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    if (apArg2->m8 == 0)
    {
        if (apArg2->m10 != 0)
        {
            GFx_Resource_AddRef(apArg2->m10, apArg2);
        }
    }
    if (apArg1->m8 == 0)
    {
        if (apArg1->m10 != 0)
        {
            GFx_Resource_Release(apArg1->m10);
        }
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m10 = apArg2->m10;
    return apArg1;
}
}   // namespace f4m_1421f43a0

// @f4 0x1421f43f0
// Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourceHandle,Scaleform::GFx::ResourceId::HashOp>::operator=   sf_hash.h:1149
namespace f4m_1421f4400 {
// src: PC_PDB_2019 0x1421f4400
namespace Scaleform {
namespace GFx {

class Resource
{
public:
    void AddRef();
    void Release();
};

class ResourceId
{
public:
    class HashOp;
    ResourceId& operator=(const ResourceId& src) { Id = src.Id; return *this; }
    unsigned int Id;
};

class ResourceHandle
{
public:
    enum HandleType { RH_Pointer, RH_Index };
    ResourceHandle& operator=(const ResourceHandle& src)
    {
        if (src.HType == RH_Pointer && src.pResource)
            src.pResource->AddRef();
        if (HType == RH_Pointer && pResource)
            pResource->Release();
        HType = src.HType;
        pResource = src.pResource;
        return *this;
    }
    HandleType HType;
    union
    {
        Resource* pResource;
        unsigned int BindIndex;
    };
};

}

template <class C, class U, class HashF> struct HashNode
{
    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;
    };
    void operator=(const NodeRef& src)
    {
        First = *src.pFirst;
        Second = *src.pSecond;
    }
    C First;
    U Second;
};

template void HashNode<GFx::ResourceId, GFx::ResourceHandle, GFx::ResourceId::HashOp>::operator=(const NodeRef&);

}
}   // namespace f4m_1421f4400

// @f4 0x1421f4450
// Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::StringLH,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >::operator=
namespace f4m_1421f4460 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

void Scaleform_String_op_assign(void*, void*);

void* Scaleform_HashNode_op_assign_5(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    Scaleform_String_op_assign(&apArg1->m8, &apArg2->m8);
    return apArg1;
}
}   // namespace f4m_1421f4460

// @f4 0x1421f44a0
// Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>::operator=
namespace f4m_1421f44b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void Scaleform_String_op_assign(void*, void*);

void* Scaleform_HashNode_op_assign_6(Object2* apArg1, Object* apArg2)
{
    Scaleform_String_op_assign(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace f4m_1421f44b0

// @f4 0x1421f44d0
// Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>::operator=   sf_hash.h:1149
namespace f4m_1421f44e0 {
extern void Scaleform_String_op_assign(uint64_t, uint64_t);

void Scaleform_HashNode_op_assign_7(int64_t argument1,uint64_t *argument2)
{
  Scaleform_String_op_assign((uint64_t)(argument1), (uint64_t)(*argument2));
  *(uint8_t *)(argument1 + 8) = *(uint8_t *)argument2[1];
  return;
}
}   // namespace f4m_1421f44e0

// @f4 0x1421f4500
// Scaleform::Ptr<Scaleform::GFx::MovieDefImpl::BindTaskData>::operator=   sf_refcount.h:462
namespace f4m_1421f4510 {
// src: PC_PDB_2019 0x1421f4510
namespace Scaleform
{
	namespace GFx
	{
		namespace MovieDefImpl
		{
			class BindTaskData;
		}
	}
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<GFx::MovieDefImpl::BindTaskData>;
}
}   // namespace f4m_1421f4510

// @f4 0x1421f4540
// Scaleform::Ptr<Scaleform::GFx::MovieDefImpl::BindTaskData>::operator=   sf_refcount.h:455
namespace f4m_1421f4550 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_op_assign(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1421f4550

// @f4 0x1421f4580
// Scaleform::Ptr<Scaleform::GFx::FileOpener>::operator=   sf_refcount.h:455
namespace f4m_1421f4590 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_op_assign_2(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1421f4590

// @f4 0x1421f45c0
// Scaleform::Ptr<Scaleform::Render::FilterSet>::operator=   sf_refcount.h:447
namespace f4m_1421f45d0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_op_assign_3(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2->m0, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace f4m_1421f45d0

// @f4 0x1421f4600
// Scaleform::Ptr<Scaleform::GFx::FontLib>::operator=   sf_refcount.h:447
namespace f4m_1421f4610 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_op_assign_4(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2->m0, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace f4m_1421f4610

// @f4 0x1421f4640
// Scaleform::Ptr<Scaleform::GFx::ImageCreator>::operator=   sf_refcount.h:455
namespace f4m_1421f4650 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_op_assign_5(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1421f4650

// @f4 0x1421f4680
// Scaleform::Ptr<Scaleform::GFx::ImagePacker>::operator=   sf_refcount.h:462
namespace f4m_1421f4690 {
// src: PC_PDB_2019 0x1421f4690
namespace Scaleform
{
	namespace GFx
	{
		class ImagePacker;
	}
	void Scaleform_RefCountNTSImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountNTSImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<GFx::ImagePacker>;
}
}   // namespace f4m_1421f4690

// @f4 0x1421f46c0
// Scaleform::Ptr<Scaleform::GFx::ImagePacker>::operator=   sf_refcount.h:455
namespace f4m_1421f46d0 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_op_assign_6(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace f4m_1421f46d0

// @f4 0x1421f4710
// Scaleform::Ptr<Scaleform::GFx::MovieDataDef::LoadTaskData>::operator=   sf_refcount.h:462
namespace f4m_1421f4720 {
// src: PC_PDB_2019 0x1421f4720
namespace Scaleform
{
	class Unnamed_1421f4720;
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Unnamed_1421f4720>;
}
}   // namespace f4m_1421f4720

// @f4 0x1421f4750
// Scaleform::Ptr<Scaleform::GFx::LoadUpdateSync>::operator=   sf_refcount.h:462
namespace f4m_1421f4760 {
// src: PC_PDB_2019 0x1421f4760
namespace Scaleform
{
	class Unnamed_1421f4760;
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Unnamed_1421f4760>;
}
}   // namespace f4m_1421f4760

// @f4 0x1421f4790
// Scaleform::Ptr<Scaleform::GFx::LoaderImpl>::operator=   sf_refcount.h:455
namespace f4m_1421f47a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_op_assign_7(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1421f47a0

// @f4 0x1421f47d0
// Scaleform::Ptr<Scaleform::GFx::MovieDefBindStates>::operator=   sf_refcount.h:455
namespace f4m_1421f47e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_op_assign_8(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1421f47e0

// @f4 0x1421f4810
// Scaleform::Ptr<Scaleform::GFx::Resource>::operator=   sf_refcount.h:455
namespace f4m_1421f4820 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void GFx_Resource_AddRef(void*, void*);
void GFx_Resource_Release(void*);

void* Scaleform_Ptr_op_assign_9(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        GFx_Resource_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        GFx_Resource_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1421f4820

// @f4 0x1421f4850
// Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>::operator=
namespace f4m_1421f4860 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

void Scaleform_String_op_assign(void*, void*);

void* Scaleform_StringLH_HashNode_op_assign(Object2* apArg1, Object* apArg2)
{
    Scaleform_String_op_assign(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace f4m_1421f4860

// @f4 0x1421f4880
// Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>::operator=   sf_stringhash.h:139
namespace f4m_1421f4890 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

void Scaleform_String_op_assign(void*, void*);

void* Scaleform_StringLH_HashNode_op_assign_2(Object3* apArg1, Object* apArg2)
{
    Scaleform_String_op_assign(apArg1, apArg2->m0);
    void* value = apArg2->m8;
    apArg1->m8 = apArg2->m8->m0;
    return value;
}
}   // namespace f4m_1421f4890

// @f4 0x1421f48b0
// Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>::operator=
namespace f4m_1421f48c0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

void Scaleform_String_op_assign(void*, void*);
void GFx_Resource_AddRef(void*);
void GFx_Resource_Release(void*);

void* Scaleform_StringLH_HashNode_op_assign_3(Object2* apArg1, Object* apArg2)
{
    Scaleform_String_op_assign(apArg1, apArg2);
    if (apArg2->m8 == 0)
    {
        if (apArg2->m10 != 0)
        {
            GFx_Resource_AddRef(apArg2->m10);
        }
    }
    if (apArg1->m8 == 0)
    {
        if (apArg1->m10 != 0)
        {
            GFx_Resource_Release(apArg1->m10);
        }
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m10 = apArg2->m10;
    return apArg1;
}
}   // namespace f4m_1421f48c0

// @f4 0x1421f4910
// Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>::operator=   sf_stringhash.h:139
namespace f4m_1421f4920 {
struct Source_1421f4920
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
};

struct Wrapper_1421f4920
{
    void* unk00;
    Source_1421f4920* source;
};

struct Target_1421f4920
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
};

void Scaleform_String_op_assign(Target_1421f4920* target, void* arg);
void GFx_Resource_AddRef(void* arg);
void GFx_Resource_Release(void* arg);

void Scaleform_StringLH_HashNode_op_assign_4(Target_1421f4920* target, Wrapper_1421f4920* wrapper)
{
    Scaleform_String_op_assign(target, wrapper->unk00);

    Source_1421f4920* source = wrapper->source;

    if (source->unk00 == 0 && source->unk08 != 0)
        GFx_Resource_AddRef(source->unk08);

    if (target->unk08 == 0 && target->unk10 != 0)
        GFx_Resource_Release(target->unk10);

    target->unk08 = source->unk00;
    target->unk10 = source->unk08;
}
}   // namespace f4m_1421f4920

// @f4 0x1421f4970
// Scaleform::GFx::CharPosInfo::operator=
namespace f4m_1421f4980 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    void* m40; // +0x40
    int m48; // +0x48
    int m4c; // +0x4c
    int m50; // +0x50
    uint8_t pad54[0x4];
    void* m58; // +0x58
    unsigned short m60; // +0x60
    unsigned short m62; // +0x62
    unsigned char m64; // +0x64
    unsigned char m65; // +0x65
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    void* m40; // +0x40
    int m48; // +0x48
    int m4c; // +0x4c
    int m50; // +0x50
    uint8_t pad54[0x4];
    void* m58; // +0x58
    unsigned short m60; // +0x60
    unsigned short m62; // +0x62
    unsigned char m64; // +0x64
    unsigned char m65; // +0x65
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* GFx_CharPosInfo_op_assign(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    apArg1->m10 = apArg2->m10;
    apArg1->m18 = apArg2->m18;
    apArg1->m20 = apArg2->m20;
    apArg1->m24 = apArg2->m24;
    apArg1->m28 = apArg2->m28;
    apArg1->m2c = apArg2->m2c;
    apArg1->m30 = apArg2->m30;
    apArg1->m34 = apArg2->m34;
    apArg1->m38 = apArg2->m38;
    apArg1->m3c = apArg2->m3c;
    if (apArg2->m40 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2->m40, apArg2);
    }
    if (apArg1->m40 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m40);
    }
    apArg1->m40 = apArg2->m40;
    apArg1->m48 = apArg2->m48;
    apArg1->m4c = apArg2->m4c;
    apArg1->m50 = apArg2->m50;
    apArg1->m58 = apArg2->m58;
    apArg1->m60 = apArg2->m60;
    apArg1->m62 = apArg2->m62;
    apArg1->m64 = apArg2->m64;
    apArg1->m65 = apArg2->m65;
    return apArg1;
}
}   // namespace f4m_1421f4980

// @f4 0x1421f4a40
// Scaleform::GFx::ExporterInfoImpl::operator=   gfx_loaderimpl.h:102
namespace f4m_1421f4a50 {
namespace Scaleform {

typedef unsigned short UInt16;
typedef unsigned int UInt32;

struct ArrayDefaultPolicy {
    size_t Capacity;
};

template <class T, int SID, class SizePolicy>
class Array {
public:
    T* Data;
    size_t Size;
    SizePolicy Policy;
};

class String {
public:
    void* pData;
};

namespace GFx {

struct FileTypeConstants {
    enum FileFormatType {
        File_Unopened,
        File_Unknown,
        File_SWF,
        File_GFX
    };
};

struct ExporterInfo {
    FileTypeConstants::FileFormatType Format;
    const char* pPrefix;
    const char* pSWFName;
    UInt16 Version;
    UInt32 ExportFlags;
};

class ExporterInfoImpl {
public:
    const ExporterInfoImpl& operator=(const ExporterInfoImpl& src);

    void SetData(UInt16 version, FileTypeConstants::FileFormatType format, const char* pname, const char* pprefix,
                 UInt32 flags, const Array<unsigned long, 2, ArrayDefaultPolicy>* codeOffsets);

    ExporterInfo SI;
    String Prefix;
    String SWFName;
    Array<unsigned long, 2, ArrayDefaultPolicy> CodeOffsets;
};

// src: PC_PDB_2019 0x1421f4a50
const ExporterInfoImpl& ExporterInfoImpl::operator=(const ExporterInfoImpl& src) {
    SetData(src.SI.Version, src.SI.Format, src.SI.pSWFName, src.SI.pPrefix, src.SI.ExportFlags, 0);
    return *this;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421f4a50

// @f4 0x1421f4a90
// Scaleform::GFx::MovieHeaderData::operator=
namespace f4m_1421f4aa0 {
// src: PC_PDB_2019 0x1421f4aa0 (declaration types; members are read and written at byte offsets)

void GFx_ExporterInfoImpl_SetData(uint8_t*, uint16_t, int32_t, uint8_t*, uint8_t*, uint32_t, uint8_t*);

uint8_t* GFx_MovieHeaderData_op_assign(uint8_t* self, uint8_t* a1)
{
    float t0;
    float t1;
    float t2;
    *(uint32_t*)(self) = *(uint32_t*)(a1);
    *(uint32_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x30) - 0x2c) = *(uint32_t*)(a1 + 0x4);
    t0 = *(float*)(a1 + 0x1c);
    t1 = *(float*)(a1 + 0x18);
    t2 = *(float*)(a1 + 0x14);
    *(uint32_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x30) - 0x20) = *(uint32_t*)(a1 + 0x10);
    *(float*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x30) - 0x1c) = t2;
    *(float*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x30) - 0x18) = t1;
    *(float*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x30) - 0x14) = t0;
    *(uint32_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x30) - 0x10) = *(uint32_t*)(a1 + 0x20);
    *(uint32_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x30) - 0xc) = *(uint32_t*)(a1 + 0x24);
    *(uint32_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x30) - 0x8) = *(uint32_t*)(a1 + 0x28);
    GFx_ExporterInfoImpl_SetData((uint8_t*)((uint64_t)self + (uint64_t)0x30), (uint16_t)*(uint16_t*)(a1 + 0x48), (int32_t)*(uint32_t*)(a1 + 0x30), (uint8_t*)*(uint64_t*)(a1 + 0x40), (uint8_t*)*(uint64_t*)(a1 + 0x38), *(uint32_t*)(a1 + 0x4c), 0);
    return self;
}
}   // namespace f4m_1421f4aa0

// @f4 0x1421f4b10
// Scaleform::StringLH::operator=
namespace f4m_1421f4b20 {
void Scaleform_String_op_assign(void*);

void* Scaleform_StringLH_op_assign(void* apArg1)
{
    Scaleform_String_op_assign(apArg1);
    return apArg1;
}
}   // namespace f4m_1421f4b20

// @f4 0x1421f4e60
// Scaleform::String::operator==   sf_string.h:394
namespace f4m_1421f4e70 {
// src: PC_PDB_2019 0x1421f4e70

// The Scaleform string type is not part of the shared headers, so the pieces this comparison
// needs are declared here.

namespace Scaleform
{

// A reference-counted immutable string. The stored pointer is tagged: its low two bits name
// the heap the characters were allocated from, so the character data is reached by clearing
// them and stepping past the descriptor header.
class String
{
public:
    struct DataDesc
    {
        int RefCount;                     // 0x0
        int Length;                       // 0x4
        int Capacity;                     // 0x8
        char Data[1];                     // 0xc
    };

    // Comparison key that ignores case.
    struct NoCaseKey
    {
        const String* pStr;
    };

    bool operator==(const NoCaseKey& strKey) const;

    // Compares two null-terminated strings without regard to case.
    static int CompareNoCase(const char* a, const char* b);

    const char* GetData() const
    {
        return (const char*)(((unsigned __int64)HeapTypeBits & ~(unsigned __int64)3) + 0xc);
    }

private:
    union
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
};

// A string equals a case-insensitive key when the two character sequences compare equal.
bool String::operator==(const NoCaseKey& strKey) const
{
    const String& rhs = *strKey.pStr;
    return CompareNoCase(GetData(), (const char*)(((unsigned __int64)rhs.HeapTypeBits & ~(unsigned __int64)3) + 0xc)) == 0;
}

}  // namespace Scaleform
}   // namespace f4m_1421f4e70

// @f4 0x1421f5590
// Scaleform::FixedSizeHash<unsigned int>::operator()   sf_hash.h:94
namespace f4m_1421f55a0 {
namespace Scaleform {
namespace Render { class ShapeMeshProvider; }
template <class C>
class FixedSizeHash {
public:
    size_t operator()(const C& data) const;
};
}

// src: PC_PDB_2019 0x1421f55a0
template <>
size_t Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider*>::operator()(Scaleform::Render::ShapeMeshProvider* const& data) const {
    const unsigned char* p = reinterpret_cast<const unsigned char*>(&data);
    size_t size = 4;
    size_t h = 5381;
    while (size > 0) {
        size--;
        h = (h * 65599) + p[size];
    }
    return h;
}
}   // namespace f4m_1421f55a0

// @f4 0x1421f55c0
// Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider *>::operator()   sf_hash.h:94
namespace f4m_1421f55d0 {
int64_t Scaleform_FixedSizeHash_op_call(uint64_t argument1,int64_t argument2)
{
  int64_t value1;
  int64_t value2;
  int64_t value3;

  value2 = 0x1505;
  value3 = 8;
  do {
    value1 = value3 + -1;
    value3 = value3 + -1;
    value2 = value2 * 0x1003f + (uint64_t)*(uint8_t *)(value1 + argument2);
  } while (value3 != 0);
  return value2;
}
}   // namespace f4m_1421f55d0

// @f4 0x1421f55f0
// Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>::operator()   sf_hash.h:94
namespace f4m_1421f5600 {
int64_t Scaleform_FixedSizeHash_op_call_2(uint64_t argument1,int64_t argument2)
{
  int64_t value1;
  int64_t value2;
  int64_t value3;

  value2 = 0x1505;
  value3 = 4;
  do {
    value1 = value3 + -1;
    value3 = value3 + -1;
    value2 = value2 * 0x1003f + (uint64_t)*(uint8_t *)(value1 + argument2);
  } while (value3 != 0);
  return value2;
}
}   // namespace f4m_1421f5600

// @f4 0x1421f5620
// Scaleform::GFx::ResourceId::HashOp::operator()   gfx_resource.h:157
namespace f4m_1421f5630 {
uint64_t ResourceId_HashOp_op_call(void* unused, uint32_t* value)
{
    uint32_t v = *value;
    return (v >> 8) ^ (uint64_t)v;
}
}   // namespace f4m_1421f5630

// @f4 0x1421f5630
// Scaleform::String::NoCaseHashFunctor::operator()   sf_string.h:421
namespace f4m_1421f5640 {
namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            unsigned __int64 Size;
            int RefCount;
            char Data[1];
        };

        struct NoCaseKey
        {
            const String* pStr;
        };

        struct NoCaseHashFunctor
        {
            unsigned __int64 operator()(const NoCaseKey& data) const;
        };

        DataDesc* GetData() const
        {
            union
            {
                DataDesc* pData;
                unsigned __int64 Bits;
            } u;
            u.Bits = HeapTypeBits & ~static_cast<unsigned __int64>(3);
            return u.pData;
        }
        const char* ToCStr() const { return GetData()->Data; }
        // src: PC_PDB_2019 0x142041380
        unsigned __int64 GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }

        // src: PC_PDB_2019 0x142124630
        static unsigned __int64 BernsteinHashFunctionCIS(const void* pdataIn, unsigned __int64 size, unsigned __int64 seed = 5381);

        unsigned __int64 HeapTypeBits;
    };
}

// src: PC_PDB_2019 0x1421f5640
unsigned __int64 Scaleform::String::NoCaseHashFunctor::operator()(const NoCaseKey& data) const
{
    return BernsteinHashFunctionCIS(data.pStr->ToCStr(), data.pStr->GetSize());
}
}   // namespace f4m_1421f5640

// @f4 0x1421f5660
// Scaleform::String::NoCaseHashFunctor::operator()   sf_string.h:416
namespace f4m_1421f5670 {
void Scaleform_String_BernsteinHashFunctionCIS(void* data, uint64_t length, uint32_t seed);

void String_NoCaseHashFunctor_op_call(void* unused, void** source)
{
    uint64_t value = (uint64_t)*source;
    uint64_t* block = (uint64_t*)((value & 0xfffffffffffffffcULL) + 0xc);
    uint64_t length = *(uint64_t*)((char*)block - 0xc) & 0x7fffffffffffffffULL;
    Scaleform_String_BernsteinHashFunctionCIS(block, length, 0x1505);
}
}   // namespace f4m_1421f5670

// @f4 0x1421f56b0
// Scaleform::ArrayLH<Scaleform::GFx::MovieDataDef::SceneInfo,2,Scaleform::ArrayDefaultPolicy>::`scalar deleting destructor'
namespace f4m_1421f56c0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_ConstructorMov_DestructArray(uint64_t, uint64_t);

uint64_t * Scaleform_ArrayLH_scalar_deleting_destructor(uint64_t *argument1,uint32_t argument2)
{
  Scaleform_ConstructorMov_DestructArray((uint64_t)(*argument1), (uint64_t)(argument1[1]));
  ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(*argument1));
  if ((argument2 & 1) != 0) {
    ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(argument1));
  }
  return argument1;
}
}   // namespace f4m_1421f56c0

// @f4 0x1421f5700
// Scaleform::HashNode<Scaleform::Render::ShapeMeshProvider *,Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>,Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider *> >::`scalar deleting des
namespace f4m_1421f5710 {
typedef void (*Callback1V)(uint64_t);
extern void op_delete(uint64_t);

int64_t Scaleform_HashNode_scalar_deleting_destructor(int64_t argument1,uint32_t argument2)
{
  int64_t value1;

  value1 = *(int64_t *)(argument1 + 8);
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 0x10)))((uint64_t)(value1 + 0x10));
  }
  if ((argument2 & 1) != 0) {
    op_delete((uint64_t)(argument1));
  }
  return argument1;
}
}   // namespace f4m_1421f5710

// @f4 0x1421f5740
// Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourceHandle,Scaleform::GFx::ResourceId::HashOp>::`scalar deleting destructor'
namespace f4m_1421f5750 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

void op_delete(Object*);
void GFx_Resource_Release(void*, int);

Object* Scaleform_HashNode_scalar_deleting_destructor_2(Object* apArg1, int apArg2)
{
    if (apArg1->m8 == 0)
    {
        if (apArg1->m10 != 0)
        {
            GFx_Resource_Release(apArg1->m10, apArg2);
        }
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5750

// @f4 0x1421f5780
// Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::StringLH,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >::`scalar deleting destructor'
namespace f4m_1421f5790 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(Object2*);
};


extern Object3* Scaleform_Memory_pGlobalHeap;
void op_delete(Object*);

Object* Scaleform_HashNode_scalar_deleting_destructor_3(Object* apArg1, int apArg2)
{
    Object2* sub = (Object2*)(((unsigned __int64)apArg1->m8) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5790

// @f4 0x1421f57d0
// Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>::`scalar deleting destructor'
namespace f4m_1421f57e0 {
// src: reasoned
struct Heap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};
struct DataDesc { uint64_t a; int32_t RefCount; };
extern Heap* Scaleform_Memory_pGlobalHeap;
struct String {
    uint64_t HeapTypeBits;
};
String* Scaleform_HashNode_scalar_deleting_destructor_4(String* self, unsigned int flags)
{
    DataDesc* d = (DataDesc*)(self->HeapTypeBits & ~(uint64_t)3);
    if (_InterlockedDecrement(reinterpret_cast<long*>(&d->RefCount)) == 0)
        Scaleform_Memory_pGlobalHeap->Free(d);
    if (flags & 1)
        operator delete(self);
    return self;
}
}   // namespace f4m_1421f57e0

// @f4 0x1421f5820
// Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>::`scalar deleting destructor'
namespace f4m_1421f5830 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void op_delete(void*);
void GFx_Resource_Release(void*, int);

void* Scaleform_Ptr_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        GFx_Resource_Release(apArg1->m0, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5830

// @f4 0x1421f5860
// Scaleform::RefCountBase<Scaleform::GFx::MovieDefImpl::BindTaskData,2>::`scalar deleting destructor'
namespace f4m_1421f5870 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5870

// @f4 0x1421f58a0
// Scaleform::RefCountBase<Scaleform::GFx::GFxMovieDataDefFileKeyData,2>::`scalar deleting destructor'
namespace f4m_1421f58b0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f58b0

// @f4 0x1421f58e0
// Scaleform::RefCountBase<Scaleform::GFx::GFxMovieDefImplKey,2>::`scalar deleting destructor'
namespace f4m_1421f58f0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f58f0

// @f4 0x1421f5920
// Scaleform::RefCountBase<Scaleform::GFx::MovieDataDef::LoadTaskDataBase,264>::`scalar deleting destructor'
namespace f4m_1421f5930 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_destructor_4(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5930

// @f4 0x1421f5960
// Scaleform::RefCountBase<Scaleform::GFx::LoadUpdateSync,264>::`scalar deleting destructor'
namespace f4m_1421f5970 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_destructor_5(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5970

// @f4 0x1421f59a0
// Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl,264>::`scalar deleting destructor'
namespace f4m_1421f59b0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f59b0

// @f4 0x1421f59e0
// Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>::`scalar deleting destructor'
namespace f4m_1421f59f0 {
// src: reasoned
struct Heap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};
struct DataDesc { uint64_t a; int32_t RefCount; };
extern Heap* Scaleform_Memory_pGlobalHeap;
struct String {
    uint64_t HeapTypeBits;
};
String* Scaleform_StringLH_HashNode_scalar_deleting_destructor(String* self, unsigned int flags)
{
    DataDesc* d = (DataDesc*)(self->HeapTypeBits & ~(uint64_t)3);
    if (_InterlockedDecrement(reinterpret_cast<long*>(&d->RefCount)) == 0)
        Scaleform_Memory_pGlobalHeap->Free(d);
    if (flags & 1)
        operator delete(self);
    return self;
}
}   // namespace f4m_1421f59f0

// @f4 0x1421f5a30
// Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>::`scalar deleting destructor'
namespace f4m_1421f5a40 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(Object2*);
};


extern Object3* Scaleform_Memory_pGlobalHeap;
void op_delete(Object*);
void GFx_Resource_Release(void*, int);

Object* Scaleform_StringLH_HashNode_scalar_deleting_destructor_2(Object* apArg1, int apArg2)
{
    if (apArg1->m8 == 0 && apArg1->m10 != 0)
    {
        GFx_Resource_Release(apArg1->m10, apArg2);
    }
    Object2* sub = (Object2*)(((unsigned __int64)apArg1->m0) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5a40

// @f4 0x1421f5a90
// Scaleform::GFx::MovieDefImpl::BindTaskData::`scalar deleting destructor'
namespace f4m_1421f5aa0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void MovieDefImpl_BindTaskData_dtor(void*, int);

void* MovieDefImpl_BindTaskData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MovieDefImpl_BindTaskData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5aa0

// @f4 0x1421f5ad0
// Scaleform::GFx::CharacterDef::`scalar deleting destructor'
namespace f4m_1421f5ae0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142eafc20[];

void* GFx_CharacterDef_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eafc20;
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5ae0

// @f4 0x1421f5b10
// Scaleform::GFx::ConstShapeNoStyles::`scalar deleting destructor'
namespace f4m_1421f5b20 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* GFx_ConstShapeNoStyles_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5b20

// @f4 0x1421f5b50
// Scaleform::GFx::FontDataUseNode::`scalar deleting destructor'
namespace f4m_1421f5b60 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void op_delete(void*);
void Scaleform_RefCountImpl_Release(void*, int);

void* GFx_FontDataUseNode_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m8, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5b60

// @f4 0x1421f5b90
// Scaleform::GFx::GFxMovieDataDefFileKeyData::`scalar deleting destructor'
namespace f4m_1421f5ba0 {
struct MemoryManager_1421f7e50;
struct Object_1421f3d80;

struct RefCounted_1421f5ba0
{
    uint32_t unk00;         
    uint32_t unk04;         
    uint32_t refCount;      
};

struct Object_1421f5ba0
{
    uint64_t unk00;         
    uint64_t unk08;         
    uint64_t unk10;         
    void* unk18;            
    uint64_t unk20;         
    void* unk28;            
};

struct Allocator_1421f5ba0
{
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Free(void* ptr);
};

extern MemoryManager_1421f7e50* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountImpl_Release(void* ptr);
void Scaleform_RefCountImplCore_dtor(Object_1421f3d80*);

Object_1421f5ba0* GFx_GFxMovieDataDefFileKeyData_scalar_deleting_destructor(Object_1421f5ba0* object, int flags)
{
    if (object->unk28)
        Scaleform_RefCountImpl_Release(object->unk28);
    if (object->unk18)
        Scaleform_RefCountImpl_Release(object->unk18);

    RefCounted_1421f5ba0* ref = (RefCounted_1421f5ba0*)(object->unk10 & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&ref->refCount) == 0)
        (*reinterpret_cast<Allocator_1421f5ba0**>(&Scaleform_Memory_pGlobalHeap))->Free(ref);

    Scaleform_RefCountImplCore_dtor(reinterpret_cast<Object_1421f3d80*>(object));

    if (flags & 1)
        (*reinterpret_cast<Allocator_1421f5ba0**>(&Scaleform_Memory_pGlobalHeap))->Free(object);

    return object;
}
}   // namespace f4m_1421f5ba0

// @f4 0x1421f5c10
// Scaleform::GFx::GFxMovieDataDefFileKeyInterface::`scalar deleting destructor'
namespace f4m_1421f5c20 {
void op_delete(void *object);

extern void *DAT_142eca020;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *GFx_GFxMovieDataDefFileKeyInterface_scalar_deleting_destructor(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142eca020;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_1421f5c20

// @f4 0x1421f5c40
// Scaleform::GFx::GFxMovieDefImplKey::`scalar deleting destructor'
namespace f4m_1421f5c50 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*, int);
void GFx_Resource_Release(void*);

void* GFx_GFxMovieDefImplKey_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m18 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m18, apArg2);
    }
    if (apArg1->m10 != 0)
    {
        GFx_Resource_Release(apArg1->m10);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5c50

// @f4 0x1421f5ca0
// Scaleform::GFx::GFxMovieDefImplKeyInterface::`scalar deleting destructor'
namespace f4m_1421f5cb0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eca020[];
void op_delete(Object*, unsigned char);

void* GFx_GFxMovieDefImplKeyInterface_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eca020;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1421f5cb0

// @f4 0x1421f5cd0
// Scaleform::GFx::GFxPlaceObjectUnpacked::`scalar deleting destructor'
namespace f4m_1421f5ce0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    void* m50; // +0x50
};

extern unsigned char DAT_142eba370[];
extern unsigned char DAT_142eca4a0[];
void op_delete(void*);
void Scaleform_RefCountImpl_Release(void*, int);

void* GFx_GFxPlaceObjectUnpacked_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eca4a0;
    if (apArg1->m50 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m50, apArg2);
    }
    apArg1->m0 = DAT_142eba370;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5ce0

// @f4 0x1421f5d20
// `Scaleform::GFx::MovieBindProcess::FinishBinding'::`5'::ImagePackVisitor::`scalar deleting destructor'
namespace f4m_1421f5d30 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eca150[];
void op_delete(Object*, unsigned char);

void* f_5_ImagePackVisitor_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eca150;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1421f5d30

// @f4 0x1421f5d50
// Scaleform::GFx::ImportData::`scalar deleting destructor'
namespace f4m_1421f5d60 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct ImportData;
struct StringDataDesc;
struct MemoryHeap;

struct ImportData
{
    uint8_t pad0[0x18];
    void* SourceUrl; // StringLH
};

struct StringDataDesc
{
    uint8_t pad0[0x8];
    long RefCount; // +0x8
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* Free(StringDataDesc*);
};


extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void* op_delete(ImportData*);
void* Scaleform_ArrayDataBase_dtor_5(ImportData*);

// src: PC_PDB_2019 0x1421f5d60 (Scaleform::GFx::ImportData scalar deleting destructor)
ImportData* ImportData_ScalarDeletingDestructor(ImportData* self, int flags)
{
    StringDataDesc* sub = (StringDataDesc*)(((unsigned __int64)self->SourceUrl) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->RefCount) == 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(sub);
    }
    Scaleform_ArrayDataBase_dtor_5(self);
    if ((flags & 1) != 0)
    {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_1421f5d60

// @f4 0x1421f5da0
// Scaleform::GFx::ResourceKey::KeyInterface::`scalar deleting destructor'
namespace f4m_1421f5db0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eca020[];
void op_delete(Object*, unsigned char);

void* ResourceKey_KeyInterface_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eca020;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1421f5db0

// @f4 0x1421f5dd0
// Scaleform::GFx::MovieDataDef::LoadTaskData::`scalar deleting destructor'
namespace f4m_1421f5de0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void MovieDataDef_LoadTaskData_dtor(void*, int);

void* MovieDataDef_LoadTaskData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MovieDataDef_LoadTaskData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5de0

// @f4 0x1421f5e10
// Scaleform::GFx::MovieDataDef::LoadTaskDataBase::`scalar deleting destructor'
namespace f4m_1421f5e20 {
// Scaleform::GFx::MovieDataDef::LoadTaskDataBase::`scalar deleting destructor'
// src: PDB 1.10.155

// Scaleform::Memory::pGlobalHeap: the heap the game frees its objects through.
extern void* Scaleform_Memory_pGlobalHeap;

// Scaleform::RefCountImplCore::~RefCountImplCore (PDB 1.10.155)
void Scaleform_RefCountImplCore_dtor(void* object);

// Stand-in for the game's heap interface; the slot this unit calls is 0x60 (Free).
class MemoryHeap {
public:
    virtual void*  Alloc(size_t size, size_t align) = 0;
    virtual void*  Realloc(void* oldPtr, size_t size) = 0;
    virtual size_t GetUsableSize(void* ptr) = 0;
    virtual size_t GetTotalFootprint() = 0;
    virtual size_t GetUsedSpace() = 0;
    virtual size_t GetTotalSize() = 0;
    virtual size_t GetTotalAllocated() = 0;
    virtual void*  GetBase() = 0;
    virtual void   ReportMemory(void* reportType) = 0;
    virtual void   GetHeapStats(void* stats) = 0;
    virtual void   SetHeapLimit(size_t limit) = 0;
    virtual void   WalkHeap(void* visitor) = 0;
    virtual void   Free(void* ptr) = 0;         // +0x60
};

inline MemoryHeap* GetGlobalHeap()
{
    return static_cast<MemoryHeap*>(Scaleform_Memory_pGlobalHeap);
}

// One entry of the task list the destructor tears down.
struct TaskNode {
    TaskNode* pNext;                            // +0x00
};

class LoadTaskDataBase {
public:
    void*     pVTable;                          // +0x00
    int32_t   refCount;                         // +0x08
    uint32_t  loadFlags;                        // +0x0c
    void*     pMovieDataDef;                    // +0x10
    void*     pLoaderImpl;                      // +0x18
    TaskNode* pTaskList;                        // +0x20
};

void* MovieDataDef_LoadTaskDataBase_scalar_deleting_destructor(LoadTaskDataBase* object, unsigned int flags)
{
    while (object->pTaskList)
    {
        TaskNode* pNext = object->pTaskList->pNext;
        GetGlobalHeap()->Free(object->pTaskList);
        object->pTaskList = pNext;
    }

    Scaleform_RefCountImplCore_dtor(object);

    if (flags & 1)
        GetGlobalHeap()->Free(object);

    return object;
}
}   // namespace f4m_1421f5e20

// @f4 0x1421f5e90
// Scaleform::GFx::LoadUpdateSync::`scalar deleting destructor'
namespace f4m_1421f5ea0 {
struct MemoryManager_1421f7e50;
struct Object_1421f3d80;

extern void* DAT_142eca278;
extern MemoryManager_1421f7e50* Scaleform_Memory_pGlobalHeap;

void Scaleform_WaitCondition_dtor(void* object);
void Scaleform_Mutex_dtor(void* object);
void Scaleform_RefCountImplCore_dtor(Object_1421f3d80*);

struct Object_1421f5ea0
{
    void* vtable;              
    char unk08[0x08];
    char unk10[0x28];
    char unk38[0x08];
};

Object_1421f5ea0* GFx_LoadUpdateSync_scalar_deleting_destructor(Object_1421f5ea0* self, int flags)
{
    self->vtable = &DAT_142eca278;
    Scaleform_WaitCondition_dtor(&self->unk38);
    Scaleform_Mutex_dtor(&self->unk10);
    Scaleform_RefCountImplCore_dtor((Object_1421f3d80*)self);

    if (flags & 1)
    {
        void* manager = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *(void***)manager;
        ((void(__fastcall*)(void*, Object_1421f5ea0*))vtbl[0x60 / 8])(manager, self);
    }

    return self;
}
}   // namespace f4m_1421f5ea0

// @f4 0x1421f5ef0
// Scaleform::GFx::MovieBindProcess::`scalar deleting destructor'
namespace f4m_1421f5f00 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void GFx_MovieBindProcess_dtor(void*, int);

void* GFx_MovieBindProcess_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GFx_MovieBindProcess_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5f00

// @f4 0x1421f5f30
// Scaleform::GFx::MovieDataDef::`scalar deleting destructor'
namespace f4m_1421f5f40 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void GFx_MovieDataDef_dtor(void*, int);

void* GFx_MovieDataDef_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GFx_MovieDataDef_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5f40

// @f4 0x1421f5f70
// Scaleform::GFx::MovieDef::`scalar deleting destructor'
namespace f4m_1421f5f80 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142eae6e8[];
extern unsigned char DAT_142eafc20[];

void* GFx_MovieDef_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m18 = DAT_142eae6e8;
    apArg1->m0 = DAT_142eafc20;
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5f80

// @f4 0x1421f5fb0
// Scaleform::GFx::MovieDefImpl::`scalar deleting destructor'
namespace f4m_1421f5fc0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void GFx_MovieDefImpl_dtor(void*, int);

void* GFx_MovieDefImpl_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GFx_MovieDefImpl_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5fc0

// @f4 0x1421f5ff0
// Scaleform::GFx::PathAllocator::`scalar deleting destructor'
namespace f4m_1421f6000 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void GFx_PathAllocator_dtor(void*, int);

void* GFx_PathAllocator_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GFx_PathAllocator_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f6000

// @f4 0x1421f6030
// Scaleform::GFx::ResourceDataNode::`scalar deleting destructor'
namespace f4m_1421f6040 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*);
};

void op_delete(void*);

void* GFx_ResourceDataNode_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        apArg1->m0->vf2(apArg1->m8);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f6040

// @f4 0x1421f6070
// Scaleform::GFx::ResourceReport::`scalar deleting destructor'
namespace f4m_1421f6080 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eca058[];
void op_delete(Object*, unsigned char);

void* GFx_ResourceReport_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eca058;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1421f6080

// @f4 0x1421f60a0
// Scaleform::GFx::MovieDef::ResourceVisitor::`scalar deleting destructor'
namespace f4m_1421f60b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eca150[];
void op_delete(Object*, unsigned char);

void* MovieDef_ResourceVisitor_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eca150;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1421f60b0

// @f4 0x1421f60d0
// Scaleform::GFx::MovieDataDef::SceneInfo::`scalar deleting destructor'
namespace f4m_1421f60e0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(Object2*);
};


extern Object3* Scaleform_Memory_pGlobalHeap;
void op_delete(void*);
void Scaleform_ArrayDataBase_dtor(void*, int);

void* MovieDataDef_SceneInfo_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    Scaleform_ArrayDataBase_dtor(&apArg1->m18, apArg2);
    Object2* sub = (Object2*)(((unsigned __int64)apArg1->m0) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f60e0

// @f4 0x1421f6120
// Scaleform::GFx::TempBindData::`scalar deleting destructor'
namespace f4m_1421f6130 {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void V10() = 0;
    virtual void V11() = 0;
    virtual void Free(void* apMem) = 0;
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace GFx {

struct TempBindData {
    struct Entry {
        int64_t NextInChain;
        uint64_t First;
        uint64_t Second;
    };

    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
        Entry Entries[1];
    };

    TableType* pTable;

    void ClearTable() {
        if (pTable) {
            uint64_t n = pTable->SizeMask;
            for (uint64_t i = 0; i <= n; ++i) {
                if (pTable->Entries[i].NextInChain != -2) {
                    pTable->Entries[i].NextInChain = -2;
                }
            }
            Scaleform_Memory_pGlobalHeap->Free(pTable);
            pTable = 0;
        }
    }

    void* GFx_TempBindData_scalar_deleting_destructor(unsigned int auiFlags);
};

void* TempBindData::GFx_TempBindData_scalar_deleting_destructor(unsigned int auiFlags) {
    ClearTable();
    if (auiFlags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
    return this;
}

}
}
}   // namespace f4m_1421f6130

// @f4 0x1421f61a0
// Scaleform::GFx::TimelineDef::`scalar deleting destructor'
namespace f4m_1421f61b0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142eafc20[];

void* GFx_TimelineDef_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eafc20;
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f61b0

// @f4 0x1421f61e0
// Scaleform::Hash<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourceHandle,Scaleform::GFx::ResourceId::HashOp,Scaleform::AllocatorLH<Scaleform::GFx::ResourceId,2>,Scaleform::HashNode<Scaleform::GFx::Re   sf_hash.h:1300
namespace f4m_1421f61f0 {
// src: PC_PDB_2019 0x1421f61f0

// Inserts one (key, value) reference into the set's bucket storage.
extern "C" void Scaleform_HashSetBase_add_11(void* pthis, void* powner, void const* pNodeRef, unsigned __int64 hash);

namespace Scaleform
{
    namespace GFx
    {
        class ResourceId
        {
        public:
            // Hash value of a resource identifier.
            class HashOp
            {
            public:
                unsigned __int64 operator()(const ResourceId& key) const
                {
                    return (unsigned __int64)key.Id ^ ((unsigned __int64)key.Id >> 8);
                }
            };

            unsigned long Id;
        };

        class ResourceHandle
        {
        public:
            unsigned long HType;
            unsigned int  BindIndex;
        };
    }

    template <class T, int STAT>
    struct AllocatorLH
    {
    };

    template <class K, class V, class HashF>
    struct HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        // Non-owning pair of pointers to the key and the value of one node.
        struct NodeRef
        {
            NodeRef(const K* key, const V* value) : pKey(key), pValue(value) {}

            const K* pKey;
            const V* pValue;
        };
    };

    template <class Node, class NodeHashF>
    class HashsetNodeEntry
    {
    };

    template <class Node, class NodeHashF, class NodeAltHashF, class Allocator, class Entry>
    class HashSet
    {
    };

    template <class K, class V, class HashF, class Alloc, class Node, class Entry, class Set>
    class Hash
    {
    public:
        void Add(const K& key, const V& value)
        {
            typename Node::NodeRef e(&key, &value);
            Scaleform_HashSetBase_add_11(this, this, &e, HashF()(key));
        }

    private:
        Set mHash;
    };

    typedef GFx::ResourceId     ResourceKey;
    typedef GFx::ResourceHandle ResourceValue;
    typedef AllocatorLH<ResourceKey, 2> ResourceAlloc;
    typedef HashNode<ResourceKey, ResourceValue, ResourceKey::HashOp> ResourceNode;
    typedef HashsetNodeEntry<ResourceNode, ResourceNode::NodeHashF> ResourceEntry;
    typedef HashSet<ResourceNode, ResourceNode::NodeHashF, ResourceNode::NodeAltHashF, ResourceAlloc, ResourceEntry> ResourceSet;
    typedef Hash<ResourceKey, ResourceValue, ResourceKey::HashOp, ResourceAlloc, ResourceNode, ResourceEntry, ResourceSet> ResourceHash;

    template void ResourceHash::Add(ResourceKey const&, ResourceValue const&);
}
}   // namespace f4m_1421f61f0

// @f4 0x1421f6210
// Scaleform::Hash<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor,Scaleform::AllocatorGH<bool,2>,Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>,Scaleform::H   sf_hash.h:1300
namespace f4m_1421f6220 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
};

struct Object2
{
    unsigned __int64 m0;
    uint8_t pad8[0x4u];
    unsigned char mc;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

void* Scaleform_String_BernsteinHashFunctionCIS(void*, unsigned __int64, int32_t) throw();
void* Scaleform_HashSetBase_add_4(void*, void*, void*, void*);

void Scaleform_Hash_Add(void* apArg1, Object* __restrict apArg2, void* apArg3)
{
    void* __restrict value = apArg2->m0;
    StackObj20 tmp;
    tmp.m0 = apArg2;
    (&tmp.m8)[0] = apArg3;
    Object2* sub = (Object2*)(0xfffffffffffffffc & ((unsigned __int64)value));
    Scaleform_HashSetBase_add_4(apArg1, apArg1, &tmp, (Scaleform_String_BernsteinHashFunctionCIS(&sub->mc, sub->m0 & 0x7fffffffffffffff, 0x1505)));
}
}   // namespace f4m_1421f6220

// @f4 0x1421f6270
// Scaleform::StringHashLH<unsigned int,2,Scaleform::String::NoCaseHashFunctor,Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>,Scaleform::HashsetCachedNodeEntry<Scaleform:   sf_stringhash.h:212
namespace f4m_1421f6280 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
};

struct Object2
{
    unsigned __int64 m0;
    uint8_t pad8[0x4u];
    unsigned char mc;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

void* Scaleform_String_BernsteinHashFunctionCIS(void*, unsigned __int64, int32_t) throw();
void* Scaleform_HashSetBase_add_5(void*, void*, void*, void*);

void Scaleform_StringHashLH_Add(void* apArg1, Object* __restrict apArg2, void* apArg3)
{
    void* __restrict value = apArg2->m0;
    StackObj20 tmp;
    tmp.m0 = apArg2;
    (&tmp.m8)[0] = apArg3;
    Object2* sub = (Object2*)(0xfffffffffffffffc & ((unsigned __int64)value));
    Scaleform_HashSetBase_add_5(apArg1, apArg1, &tmp, (Scaleform_String_BernsteinHashFunctionCIS(&sub->mc, sub->m0 & 0x7fffffffffffffff, 0x1505)));
}
}   // namespace f4m_1421f6280

// @f4 0x1421f62d0
// Scaleform::StringHashLH<Scaleform::GFx::ResourceHandle,2,Scaleform::String::NoCaseHashFunctor,Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>,Scalefor   sf_stringhash.h:212
namespace f4m_1421f62e0 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
};

struct Object2
{
    unsigned __int64 m0;
    uint8_t pad8[0x4u];
    unsigned char mc;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

void* Scaleform_String_BernsteinHashFunctionCIS(void*, unsigned __int64, int32_t) throw();
void* Scaleform_HashSetBase_add_6(void*, void*, void*, void*);

void Scaleform_StringHashLH_Add_2(void* apArg1, Object* __restrict apArg2, void* apArg3)
{
    void* __restrict value = apArg2->m0;
    StackObj20 tmp;
    tmp.m0 = apArg2;
    (&tmp.m8)[0] = apArg3;
    Object2* sub = (Object2*)(0xfffffffffffffffc & ((unsigned __int64)value));
    Scaleform_HashSetBase_add_6(apArg1, apArg1, &tmp, (Scaleform_String_BernsteinHashFunctionCIS(&sub->mc, sub->m0 & 0x7fffffffffffffff, 0x1505)));
}
}   // namespace f4m_1421f62e0

// @f4 0x1421f6330
// Scaleform::GFx::MovieDataDef::LoadTaskData::AddFrameName   gfx_moviedef.cpp:864
namespace f4m_1421f6340 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* criticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* criticalSection);

namespace Scaleform {

class String
{
public:
    void* pData;
};

// Windows CRITICAL_SECTION wrapper.
class Lock
{
public:
    uint8_t criticalSection[40];

    void DoLock() { EnterCriticalSection(criticalSection); }
    void Unlock() { LeaveCriticalSection(criticalSection); }

    // Holds a lock for a scope that is released explicitly.
    class Locker
    {
    public:
        Lock* pLock;
        Locker(Lock* lock) : pLock(lock) { pLock->DoLock(); }
        void Release() { pLock->Unlock(); }
    };
};

// Case-insensitive string to frame index map.
class FrameLabelHash
{
public:
    void* pTable;

    void Scaleform_StringHashLH_SetCaseInsensitive(const String& key, const unsigned int& value);
};

namespace GFx {

class LogState;

class MovieDataDef
{
public:
    class LoadTaskData
    {
    public:
        virtual void AddFrameName(const String& name, LogState* plog);

        uint8_t baseData[0xe0];          // 0x08 LoadTaskDataBase and header fields
        unsigned int LoadingFrame;       // 0xe8
        uint8_t loadData[0xa4];          // 0xec resources, exports, bindings
        Lock FrameLabelsLock;            // 0x190
        uint8_t importData[0x38];        // 0x1b8 imports and font data
        FrameLabelHash FrameLabels;      // 0x1f0
    };
};

// src: PC_PDB_2019 0x1421f6340
void MovieDataDef::LoadTaskData::AddFrameName(const String& name, LogState* plog)
{
    (void)plog;
    Lock::Locker lock(&FrameLabelsLock);
    FrameLabels.Scaleform_StringHashLH_SetCaseInsensitive(name, LoadingFrame);
    lock.Release();
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421f6340

// @f4 0x1421f6390
// Scaleform::GFx::MovieDataDef::LoadTaskData::AddNewResourceHandle   gfx_moviedef.cpp:819
namespace f4m_1421f63a0 {
namespace Scaleform {
class HashSetBase_1421eee00;
struct NodeRef_1421eee00;
}
uint8_t * MovieDataDef_LoadTaskData_AddNewResourceHandle(uint8_t *self,uint8_t *a1,uint32_t *a3);
namespace Scaleform {
class HashSetBase_1421eee00 {
public:
    void add(void *, Scaleform::NodeRef_1421eee00 const &, unsigned __int64);
};
}

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(uint8_t *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(uint8_t *);

uint8_t * MovieDataDef_LoadTaskData_AddNewResourceHandle(uint8_t *self,uint8_t *a1,uint32_t *a3)
{
    uint32_t v1;
    struct { uint8_t *v; } w_v2;
    struct { uint32_t *f0; uint8_t *f1; } m_s18;

    v1 = *(uint32_t *)(self + 0x140);
    *(uint32_t *)a1 = 1;
    *(uint32_t *)(a1 + 8) = v1;
    *(int *)(self + 0x140) = *(int *)(self + 0x140) + 1;
    w_v2.v = (uint8_t *)0x0;
    if (*(int *)(self + 0xe4) < 2) {
        w_v2.v = self;
        EnterCriticalSection((uint8_t *)(self + 0x148));
    }
    m_s18.f0 = a3;
    m_s18.f1 = a1;
    ((Scaleform::HashSetBase_1421eee00 *)((uint8_t *)(self + 0x178)))->add((void *)((uint8_t *)(self + 0x178)), *(Scaleform::NodeRef_1421eee00 const *)((uint8_t *)&m_s18.f0), (uint64_t)(*a3 >> 8 ^ *a3));
    if (w_v2.v != (uint8_t *)0x0) {
        LeaveCriticalSection((uint8_t *)(w_v2.v + 0x148));
    }
    return a1;
}
}   // namespace f4m_1421f63a0

// @f4 0x1421f6440
// Scaleform::GFx::GFxMovieDataDefFileKeyInterface::AddRef   gfx_moviedef.cpp:1107
namespace f4m_1421f6450 {
void Scaleform_RefCountImpl_AddRef(void*, void*);

void GFx_GFxMovieDataDefFileKeyInterface_AddRef(void* apArg1, void* apArg2)
{
    Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
}
}   // namespace f4m_1421f6450

// @f4 0x1421f6450
// Scaleform::GFx::GFxMovieDefImplKeyInterface::AddRef   gfx_moviedef.cpp:2295
namespace f4m_1421f6460 {
void Scaleform_RefCountImpl_AddRef(void*, void*);

void GFx_GFxMovieDefImplKeyInterface_AddRef(void* apArg1, void* apArg2)
{
    Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
}
}   // namespace f4m_1421f6460

// @f4 0x1421f6460
// Scaleform::GFx::MovieDataDef::LoadTaskData::AddResource   gfx_moviedef.cpp:811
namespace f4m_1421f6470 {
struct Resource;

struct ResourceId
{
    uint32_t mId;
};

struct LoadTaskData
{
    uint8_t pad0[0xe4];
    int32_t LoadState;
    uint8_t pade8[0x60];
    uint8_t ResourceLock;
    uint8_t pad149[0x2f];
    uint8_t Resources;
};

struct NodeRef
{
    ResourceId* m0;
    void* m8;
};

struct ResourceHandleNode
{
    int32_t m0;
    uint8_t pad4[0x4];
    void* m8;
};

extern "C" void (__stdcall *imp_EnterCriticalSection)(void*);
extern "C" void (__stdcall *imp_LeaveCriticalSection)(void*);

void* GFx_Resource_AddRef(void*);
void* GFx_Resource_Release(void*);
void* Scaleform_HashSetBase_add_11(void*, void*, void*, uint64_t);

void MovieDataDef_LoadTaskData_AddResource(LoadTaskData* loadTaskData, ResourceId* rid, Resource* pres)
{
    ResourceHandleNode resourceHandle;
    NodeRef nodeRef;
    LoadTaskData* lockedData = 0;

    if (loadTaskData->LoadState < 2)
    {
        lockedData = loadTaskData;
        imp_EnterCriticalSection(&loadTaskData->ResourceLock);
    }

    resourceHandle.m0 = 0;
    resourceHandle.m8 = pres;

    if (pres != 0)
    {
        GFx_Resource_AddRef(pres);
    }

    nodeRef.m8 = &resourceHandle;
    uint32_t hash = rid->mId;
    nodeRef.m0 = rid;

    Scaleform_HashSetBase_add_11(&loadTaskData->Resources, &loadTaskData->Resources, &nodeRef, (((uint64_t)hash) >> 8) ^ ((uint64_t)hash));

    if (resourceHandle.m0 == 0 && resourceHandle.m8 != 0)
    {
        GFx_Resource_Release(resourceHandle.m8);
    }

    if (lockedData != 0)
    {
        imp_LeaveCriticalSection(&lockedData->ResourceLock);
    }
}
}   // namespace f4m_1421f6470

// @f4 0x1421f6520
// Scaleform::GFx::MovieDefImpl::BindTaskData::AddResourceImportMovie   gfx_moviedef.cpp:1986
namespace f4m_1421f6530 {
extern "C" {
    void GFx_Resource_AddRef(void* resource);
    void GFx_Resource_Release(void* resource);
    void Scaleform_ArrayDataBase_ResizeNoConstruct(void* arrayBase, const void* oldData, uint64_t newSize);
}

namespace Scaleform {
namespace GFx {

struct MovieDefImpl {
    char reserved[64];
};

struct MoviePtr {
    MovieDefImpl* object;

    MoviePtr(MovieDefImpl* p) : object(p) {
        if (object) GFx_Resource_AddRef(object);
    }
    MoviePtr(const MoviePtr& other) {
        if (other.object) GFx_Resource_AddRef(other.object);
        object = other.object;
    }
    ~MoviePtr() {
        if (object) GFx_Resource_Release(object);
    }
};

struct ImportArray {
    MoviePtr* data;
    uint64_t size;

    void PushBack(const MoviePtr& value) {
        Scaleform_ArrayDataBase_ResizeNoConstruct(this, &data, size + 1);
        MoviePtr* slot = &data[size - 1];
        if (slot) new (slot) MoviePtr(value);
    }
};

struct BindTaskData {
    char prefix[192];
    ImportArray ResourceImports;
    char suffix[256 - 192 - sizeof(ImportArray)];
};

} // namespace GFx
} // namespace Scaleform

void MovieDefImpl_BindTaskData_AddResourceImportMovie(Scaleform::GFx::BindTaskData* self, Scaleform::GFx::MovieDefImpl* pdefImpl) {
    self->ResourceImports.PushBack(pdefImpl);
}
}   // namespace f4m_1421f6530

// @f4 0x1421f6790
// Scaleform::AllocatorBaseGH<264>::Alloc   sf_allocator.h:242
namespace f4m_1421f67a0 {
// src: PC_PDB_2019 0x1421f67a0
// Scaleform::AllocatorBaseGH<264>::Alloc
// Routes the allocation through the global allocator with this class's flag value.

namespace Scaleform
{

// The allocator interface the flag value is handed to.
class Allocator
{
public:
	virtual void* s0();
	virtual void* s1();
	virtual void* s2();
	virtual void* s3();
	virtual void* s4();
	virtual void* s5();
	virtual void* s6();
	virtual void* s7();
	virtual void* s8();
	virtual void* s9();
	virtual void* Alloc(unsigned __int64 size, int* pFlags, unsigned int line);   // 0x50
};

// The global allocator instance.
extern Allocator* Scaleform_Memory_pGlobalHeap;

template <unsigned int N>
class AllocatorBaseGH
{
public:
	static void* Alloc(void const* p, unsigned __int64 size, char const* file, unsigned int line);
};

template <unsigned int N>
void* AllocatorBaseGH<N>::Alloc(void const* p, unsigned __int64 size, char const* file, unsigned int line)
{
	int flags = N;
	return Scaleform_Memory_pGlobalHeap->Alloc(size, &flags, line);
}

}   // namespace Scaleform

template void* Scaleform::AllocatorBaseGH<264>::Alloc(void const* p, unsigned __int64 size, char const* file, unsigned int line);
}   // namespace f4m_1421f67a0

// @f4 0x1421f67c0
// Scaleform::AllocatorBaseLH<264>::Alloc   sf_allocator.h:154
namespace f4m_1421f67d0 {
// src: PC_PDB_2019 0x1421f67d0

class MemoryAllocator
{
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Method4();
    virtual void Method5();
    virtual void Method6();
    virtual void Method7();
    virtual void Method8();
    virtual void Method9();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void* Allocate(void const* ptr, unsigned long long size, unsigned int* align);
};

extern MemoryAllocator* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    template<int N>
    class AllocatorBaseLH
    {
    public:
        static void* Alloc(void const* ptr, unsigned long long size, char const* file,
            unsigned int line);
    };

    template<int N>
    void* AllocatorBaseLH<N>::Alloc(void const* ptr, unsigned long long size, char const* file,
        unsigned int line)
    {
        unsigned int alignment = N;
        return Scaleform_Memory_pGlobalHeap->Allocate(ptr, size, &alignment);
    }

    template class AllocatorBaseLH<264>;
}
}   // namespace f4m_1421f67d0

// @f4 0x1421f67f0
// Scaleform::GFx::DataAllocator::AllocIndividual   gfx_moviedef.cpp:101
namespace f4m_1421f6800 {
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);

uint64_t * GFx_DataAllocator_AllocIndividual(int64_t argument1,int64_t argument2)
{
  uint64_t *value1;

  value1 = (uint64_t *)
           ((Callback3R)(*(uint64_t *)(**(int64_t **)(argument1 + 0x18) + 0x50)))((uint64_t)(*(int64_t **)(argument1 + 0x18)), (uint64_t)(argument2 + 8), (uint64_t)(0));
  if (value1 == (uint64_t *)0x0) {
    return (uint64_t *)0x0;
  }
  *value1 = *(uint64_t *)(argument1 + 0x10);
  *(uint64_t **)(argument1 + 0x10) = value1;
  return value1 + 1;
}
}   // namespace f4m_1421f6800

// @f4 0x1421f6b00
// Scaleform::GFx::MovieDataDef::LoadTaskData::BeginSWFLoading   gfx_moviedef.cpp:494
namespace f4m_1421f6b10 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    uint8_t pad51[0x97];
    int me8; // +0xe8
};

void GFx_MovieHeaderData_op_assign(void*);
void MovieDataDef_LoadTaskData_UpdateLoadState(void*, int, int);

void MovieDataDef_LoadTaskData_BeginSWFLoading(Object* apArg1)
{
    GFx_MovieHeaderData_op_assign(&apArg1->m50);
    MovieDataDef_LoadTaskData_UpdateLoadState(apArg1, apArg1->me8, 1);
}
}   // namespace f4m_1421f6b10

// @f4 0x1421f77b0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::ShapeMeshProvider *,Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>,Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider *>    sf_hash.h:414
namespace f4m_1421f77c0 {
// Scaleform::HashSetBase<...>::setRawCapacity
void Scaleform_HashSetBase_setRawCapacity(void* aSet, void* aMem, unsigned __int64 newCapacity);

struct ExpandTable  // src: PDB 1.10.155
{
    unsigned __int64 EntryCount;  // 0x00
    unsigned __int64 SizeMask;    // 0x08
};

struct ExpandHashSet  // src: PDB 1.10.155
{
    ExpandTable* pTable;  // 0x00
};

// Scaleform::HashSetBase<...>::CheckExpand  // src: PDB 1.10.155
void Scaleform_HashSetBase_CheckExpand(ExpandHashSet* aSet, void* aMem)
{
    ExpandTable* pTable = aSet->pTable;
    if (pTable == nullptr)
    {
        Scaleform_HashSetBase_setRawCapacity(aSet, aMem, 8);
        return;
    }
    unsigned __int64 sizeMask = pTable->SizeMask;
    if (5 * pTable->EntryCount > 4 * sizeMask + 4)
        Scaleform_HashSetBase_setRawCapacity(aSet, aMem, 2 * sizeMask + 2);
}
}   // namespace f4m_1421f77c0

// @f4 0x1421f7800
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourceHandle,Scaleform::GFx::ResourceId::HashOp>,Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::   sf_hash.h:414
namespace f4m_1421f7810 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_2(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_2(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_2(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_2(object, context, capacity * 2 + 2);
}
}   // namespace f4m_1421f7810

// @f4 0x1421f7850
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::StringLH,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >,Scaleform::HashNode<Scaleform::GFx::ResourceId,Scalefor   sf_hash.h:414
namespace f4m_1421f7860 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_3(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_3(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_3(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_3(object, context, capacity * 2 + 2);
}
}   // namespace f4m_1421f7860

// @f4 0x1421f78a0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>,Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>::NodeHashF,Scal   sf_hash.h:414
namespace f4m_1421f78b0 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_4(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_4(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_4(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_4(object, context, capacity * 2 + 2);
}
}   // namespace f4m_1421f78b0

// @f4 0x1421f78f0
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>::NodeHashF,Scalef   sf_hash.h:414
namespace f4m_1421f7900 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_5(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_5(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_5(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_5(object, context, capacity * 2 + 2);
}
}   // namespace f4m_1421f7900

// @f4 0x1421f7940
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::   sf_hash.h:414
namespace f4m_1421f7950 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_6(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_6(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_6(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_6(object, context, capacity * 2 + 2);
}
}   // namespace f4m_1421f7950

// @f4 0x1421f7990
// Scaleform::HashSetBase<Scaleform::String,Scaleform::String::NoCaseHashFunctor,Scaleform::String::NoCaseHashFunctor,Scaleform::AllocatorGH<Scaleform::String,2>,Scaleform::HashsetCachedEntry<Scaleform::   sf_hash.h:414
namespace f4m_1421f79a0 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_7(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_7(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_7(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_7(object, context, capacity * 2 + 2);
}
}   // namespace f4m_1421f79a0

// @f4 0x1421f79e0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::ShapeMeshProvider *,Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>,Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider *>    sf_hash.h:236
namespace f4m_1421f79f0 {
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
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
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct GlobalHeap
{
    static MemoryHeap& get() { return *Scaleform_Memory_pGlobalHeap; }
};

namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, class H> class HashsetCachedNodeEntry {};
template <class T> struct FixedSizeHash {};

class RefCountBase
{
public:
    virtual ~RefCountBase();
    virtual void AddRef();
    virtual void Release();
};

namespace Render {

class MeshProviderBase { public: virtual void Slot0(); char pad[8]; };

class ShapeMeshProvider : public MeshProviderBase, public RefCountBase
{
};

}

template <class T>
class Ptr
{
public:
    ~Ptr() throw()
    {
        if (pObject)
            pObject->Release();
    }
    T* pObject;
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF {};
    struct NodeAltHashF {};
    C First;
    U Second;
};

typedef HashNode<Render::ShapeMeshProvider*, Ptr<Render::ShapeMeshProvider>, FixedSizeHash<Render::ShapeMeshProvider*> > ProviderNode_1421f79f0;

struct SetEntry
{
    int64_t nextInChain;            // 0x00
    int64_t hashValue;              // 0x08
    ProviderNode_1421f79f0 value;   // 0x08
};

struct SetTable
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    SetEntry entries[1];            // 0x10
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    void Clear();

    SetTable* pTable;
};

// src: PC_PDB_2019 0x1421f79f0
template <>
void HashSetBase<ProviderNode_1421f79f0, ProviderNode_1421f79f0::NodeHashF, ProviderNode_1421f79f0::NodeAltHashF,
                 AllocatorLH<Render::ShapeMeshProvider*, 2>, HashsetCachedNodeEntry<ProviderNode_1421f79f0, ProviderNode_1421f79f0::NodeHashF> >::Clear()
{
    if (pTable)
    {
        uint64_t mask = pTable->sizeMask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            SetEntry& entry = pTable->entries[i];
            if (entry.nextInChain != -2)
            {
                entry.value.~HashNode();
                entry.nextInChain = -2;
            }
        }
        GlobalHeap::get().Free(pTable);
        pTable = 0;
    }
}

}
}   // namespace f4m_1421f79f0

// @f4 0x1421f7a70
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourceHandle,Scaleform::GFx::ResourceId::HashOp>,Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::   sf_hash.h:236
namespace f4m_1421f7a80 {
struct MemoryManager_1421f7e50;

class MemoryManager_1421f7a80 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

struct Slot_1421f7a80 {
    int64_t key;            
    uint64_t unk08;         
    uint32_t handle;        
    uint32_t unk24;         
    void* object;           
};

struct Table_1421f7a80 {
    uint64_t unk00;         
    uint64_t lastIndex;     
    Slot_1421f7a80 slots[1];    
};

class HandleManager_1421f7a80;
extern MemoryManager_1421f7e50* Scaleform_Memory_pGlobalHeap;

void GFx_Resource_Release(void* object);

void Scaleform_HashSetBase_Clear(Table_1421f7a80** self)
{
    Table_1421f7a80* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot_1421f7a80* slot = &(*self)->slots[index];
            if (slot->key != -2) {
                if (slot->handle == 0 && slot->object) {
                    GFx_Resource_Release(slot->object);
                }
                slot->key = -2;
            }
        }
        ((MemoryManager_1421f7a80*)Scaleform_Memory_pGlobalHeap)->unk60(*self);
        *self = 0;
    }
}
}   // namespace f4m_1421f7a80

// @f4 0x1421f7b00
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::StringLH,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >,Scaleform::HashNode<Scaleform::GFx::ResourceId,Scalefor   sf_hash.h:236
namespace f4m_1421f7b10 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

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
            void Release()
            {
                const long old = _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), -1);
                if (old - 1 == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        struct NoCaseHashFunctor
        {
        };

        ~String() { GetData()->Release(); }
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    template <class C, class HashF>
    struct StringLH_HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        StringLH First;
        C Second;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    template <class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        void Free()
        {
            Value.~C();
            NextInChain = -2;
        }

        SPInt NextInChain;
        UPInt HashValue;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        ~HashSetBase();
        void Clear();

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        Entry& E(UPInt index)
        {
            return *(((Entry*)(pTable + 1)) + index);
        }

        TableType* pTable;
    };

    namespace GFx
    {
        class ResourceId
        {
        public:
            unsigned Id;
        };
    }

    template <class C>
    class FixedSizeHash
    {
    };

    template <class C, class U, class HashF>
    struct HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        C First;
        U Second;
    };

    typedef HashNode<GFx::ResourceId, StringLH, FixedSizeHash<GFx::ResourceId> > NodeT;
    typedef HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorLH<GFx::ResourceId, 2>, HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> > HashT;

    // src: PC_PDB_2019 0x1421f7b10
    template <>
    void HashT::Clear()
    {
        if (pTable)
        {
            UPInt i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++)
            {
                HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF>* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            AllocatorLH<GFx::ResourceId, 2>::Free(pTable);
            pTable = 0;
        }
    }
}
}   // namespace f4m_1421f7b10

// @f4 0x1421f7ba0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>,Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>::NodeHashF,Scal   sf_hash.h:236
namespace f4m_1421f7bb0 {
// src: PC_PDB_2019 0x1421f7bb0

namespace Scaleform
{
    typedef uint64_t UPInt;
    typedef int64_t SPInt;

    class MemoryHeap
    {
    public:
        virtual void VirtualSlot00();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void VirtualSlot10();
        virtual void VirtualSlot11();
        virtual void Free(void* apMemory);
    };
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class Memory
    {
    public:
        static void Free(void* apMemory)
        {
            if (apMemory)
                Scaleform_Memory_pGlobalHeap->Free(apMemory);
        }
    };

    class String
    {
    public:
        struct DataDesc
        {
            UPInt Size;
            volatile long RefCount;

            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }
        };

        DataDesc* GetData() const
        {
            return reinterpret_cast<DataDesc*>(HeapTypeData & ~static_cast<UPInt>(3));
        }

        ~String()
        {
            GetData()->Release();
        }

        struct NoCaseHashFunctor
        {
        };

        UPInt HeapTypeData;
    };

    template <class C, class U, class HashF>
    struct HashNode
    {
        C First;
        U Second;

        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };
    };

    template <class T, int StatId>
    struct AllocatorGH
    {
        static void Free(void* apMemory)
        {
            Memory::Free(apMemory);
        }
    };

    template <class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        SPInt NextInChain;
        UPInt HashValue;
        C Value;

        bool IsEmpty() const
        {
            return NextInChain == -2;
        }

        void Clear()
        {
            Value.~C();
            NextInChain = -2;
        }
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        Entry& E(UPInt index)
        {
            return reinterpret_cast<Entry*>(pTable + 1)[index];
        }

        void Clear();

        TableType* pTable;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    void HashSetBase<C, HashF, AltHashF, Allocator, Entry>::Clear()
    {
        if (pTable)
        {
            UPInt i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++)
            {
                Entry* e = &E(i);
                if (!e->IsEmpty())
                    e->Clear();
            }
            Allocator::Free(pTable);
            pTable = NULL;
        }
    }

    typedef HashNode<String, bool, String::NoCaseHashFunctor> NoCaseBoolNode;
    template class HashSetBase<NoCaseBoolNode, NoCaseBoolNode::NodeHashF, NoCaseBoolNode::NodeAltHashF, AllocatorGH<bool, 2>,
        HashsetCachedNodeEntry<NoCaseBoolNode, NoCaseBoolNode::NodeHashF> >;
}
}   // namespace f4m_1421f7bb0

// @f4 0x1421f7c40
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>::NodeHashF,Scalef   sf_hash.h:236
namespace f4m_1421f7c50 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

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
            void Release()
            {
                const long old = _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), -1);
                if (old - 1 == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        struct NoCaseHashFunctor
        {
        };

        ~String() { GetData()->Release(); }
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    template <class C, class HashF>
    struct StringLH_HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        StringLH First;
        C Second;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    template <class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        void Free()
        {
            Value.~C();
            NextInChain = -2;
        }

        SPInt NextInChain;
        UPInt HashValue;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        ~HashSetBase();
        void Clear();

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        Entry& E(UPInt index)
        {
            return *(((Entry*)(pTable + 1)) + index);
        }

        TableType* pTable;
    };

    typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> NodeT;
    typedef HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorLH<unsigned int, 2>, HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> > HashT;

    // src: PC_PDB_2019 0x1421f7c50
    template <>
    void HashT::Clear()
    {
        if (pTable)
        {
            UPInt i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++)
            {
                HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF>* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            AllocatorLH<unsigned int, 2>::Free(pTable);
            pTable = 0;
        }
    }
}
}   // namespace f4m_1421f7c50

// @f4 0x1421f7d90
// Scaleform::HashSetBase<Scaleform::String,Scaleform::String::NoCaseHashFunctor,Scaleform::String::NoCaseHashFunctor,Scaleform::AllocatorGH<Scaleform::String,2>,Scaleform::HashsetCachedEntry<Scaleform::   sf_hash.h:236
namespace f4m_1421f7da0 {
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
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
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct GlobalHeap
{
    static MemoryHeap& get() { return *Scaleform_Memory_pGlobalHeap; }
};

struct StrData_1421f7da0
{
    uintptr_t size;
    long refCount;
    void Release()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            GlobalHeap::get().Free(this);
    }
};

struct Str_1421f7da0
{
    StrData_1421f7da0* GetData() const { return (StrData_1421f7da0*)(pData & ~(uintptr_t)3); }
    void Destroy() { GetData()->Release(); }
    uintptr_t pData;
};

struct Entry_1421f7da0
{
    bool IsEmpty() const { return nextInChain == (int64_t)-2; }
    void Clear() { value.Destroy(); nextInChain = (int64_t)-2; }
    int64_t nextInChain;
    uint64_t hashValue;
    Str_1421f7da0 value;
};

struct Table_1421f7da0
{
    uint64_t entryCount;
    uint64_t sizeMask;
    Entry_1421f7da0 entries[1];
};

class Set_1421f7da0
{
public:
    void Scaleform_HashSetBase_Clear_2();
    static void FreeTable(void* p)
    {
        if (p)
            GlobalHeap::get().Free(p);
    }

    Table_1421f7da0* pTable;
};

// src: PC_PDB_2019 0x1421f7da0
void Set_1421f7da0::Scaleform_HashSetBase_Clear_2()
{
    if (pTable)
    {
        uint64_t mask = pTable->sizeMask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            Entry_1421f7da0& e = pTable->entries[i];
            if (!e.IsEmpty())
                e.Clear();
        }
        FreeTable(pTable);
        pTable = 0;
    }
}
}   // namespace f4m_1421f7da0

// @f4 0x1421f7e40
// Scaleform::HashsetCachedEntry<Scaleform::String,Scaleform::String::NoCaseHashFunctor>::Clear   sf_hash.h:166
namespace f4m_1421f7e50 {
struct MemoryManagerVtbl_1421f7e50;

struct MemoryManager_1421f7e50
{
    MemoryManagerVtbl_1421f7e50* vtbl;
};

struct MemoryManagerVtbl_1421f7e50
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
    void (*unk60)(MemoryManager_1421f7e50* self, void* block);
};

struct RefCountedBlock_1421f7e50
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct SharedHandle_1421f7e50
{
    uint64_t unk00;
    uint64_t unk08;
    RefCountedBlock_1421f7e50* block;
};

extern MemoryManager_1421f7e50* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashsetCachedEntry_Clear(SharedHandle_1421f7e50* handle)
{
    RefCountedBlock_1421f7e50* block = (RefCountedBlock_1421f7e50*)((uintptr_t)handle->block & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&block->refCount) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vtbl->unk60(Scaleform_Memory_pGlobalHeap, block);
        handle->unk00 = 0xfffffffffffffffe;
    }
    else
    {
        handle->unk00 = 0xfffffffffffffffe;
    }
}
}   // namespace f4m_1421f7e50

// @f4 0x1421f7e80
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::ShapeMeshProvider *,Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>,Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshP   sf_hash.h:1244
namespace f4m_1421f7e90 {
typedef void (*Callback1V)(uint64_t);

void Scaleform_HashsetCachedNodeEntry_Clear(uint64_t *argument1)
{
  int64_t value1;

  value1 = argument1[3];
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 0x10)))((uint64_t)(value1 + 0x10));
  }
  *argument1 = 0xfffffffffffffffe;
  return;
}
}   // namespace f4m_1421f7e90

// @f4 0x1421f7eb0
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::StringLH,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >,Scaleform::HashNode<Scaleform::GFx::Resource   sf_hash.h:1244
namespace f4m_1421f7ec0 {
struct MemoryManagerVtbl_1421f7ec0;

struct MemoryManager_1421f7ec0
{
    MemoryManagerVtbl_1421f7ec0* vtbl;
};

struct MemoryManagerVtbl_1421f7ec0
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
    void (*unk60)(MemoryManager_1421f7ec0* self, void* block);
};

struct RefCountedBlock_1421f7ec0
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct SharedHandle_1421f7ec0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern MemoryManager_1421f7ec0* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashsetCachedNodeEntry_Clear_2(SharedHandle_1421f7ec0* handle)
{
    RefCountedBlock_1421f7ec0* block = (RefCountedBlock_1421f7ec0*)(handle->unk18 & 0xFFFFFFFFFFFFFFFCull);
    if (_InterlockedDecrement(&block->refCount) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vtbl->unk60(Scaleform_Memory_pGlobalHeap, block);
        handle->unk00 = 0xFFFFFFFFFFFFFFFEull;
    }
    else
    {
        handle->unk00 = 0xFFFFFFFFFFFFFFFEull;
    }
}
}   // namespace f4m_1421f7ec0

// @f4 0x1421f7ef0
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>,Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>::Nod   sf_hash.h:1244
namespace f4m_1421f7f00 {
struct MemoryManager_1421f7e50;

struct MemoryManagerVtbl_1421f7f00;

struct MemoryManager_1421f7f00
{
    MemoryManagerVtbl_1421f7f00* vtbl;
};

struct MemoryManagerVtbl_1421f7f00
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
    void (*unk60)(MemoryManager_1421f7f00* self, void* block);
};

struct RefCountedBlock_1421f7f00
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct SharedHandle_1421f7f00
{
    uint64_t unk00;
    uint64_t unk08;
    RefCountedBlock_1421f7f00* block;
};

extern MemoryManager_1421f7e50* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashsetCachedNodeEntry_Clear_3(SharedHandle_1421f7f00* handle)
{
    RefCountedBlock_1421f7f00* block = (RefCountedBlock_1421f7f00*)((uintptr_t)handle->block & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&block->refCount) == 0)
    {
        (*reinterpret_cast<MemoryManager_1421f7f00**>(&Scaleform_Memory_pGlobalHeap))->vtbl->unk60((*reinterpret_cast<MemoryManager_1421f7f00**>(&Scaleform_Memory_pGlobalHeap)), block);
        handle->unk00 = 0xfffffffffffffffe;
    }
    else
    {
        handle->unk00 = 0xfffffffffffffffe;
    }
}
}   // namespace f4m_1421f7f00

// @f4 0x1421f7f30
// Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>::NodeH   sf_hash.h:1244
namespace f4m_1421f7f40 {
struct MemoryManagerVtbl_1421f7f40;

struct MemoryManager_1421f7f40
{
    MemoryManagerVtbl_1421f7f40* vtbl;
};

struct MemoryManagerVtbl_1421f7f40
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
    void (*unk60)(MemoryManager_1421f7f40* self, void* block);
};

struct RefCountedBlock_1421f7f40
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct SharedHandle_1421f7f40
{
    uint64_t unk00;
    uint64_t unk08;
    RefCountedBlock_1421f7f40* block;
};

extern MemoryManager_1421f7f40* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashsetCachedNodeEntry_Clear_4(SharedHandle_1421f7f40* handle)
{
    RefCountedBlock_1421f7f40* block = (RefCountedBlock_1421f7f40*)((uintptr_t)handle->block & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&block->refCount) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vtbl->unk60(Scaleform_Memory_pGlobalHeap, block);
        handle->unk00 = 0xfffffffffffffffe;
    }
    else
    {
        handle->unk00 = 0xfffffffffffffffe;
    }
}
}   // namespace f4m_1421f7f40

// @f4 0x1421f7f70
// Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scalefor   sf_hash.h:1244
namespace f4m_1421f7f80 {
struct MemoryManager_1421f7e50;

struct RefBlock_1421f7f80 {
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct Holder_1421f7f80 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t taggedRef;
    uint32_t unk18;
    uint32_t unk1c;
    void* unk20;
};

extern MemoryManager_1421f7e50* Scaleform_Memory_pGlobalHeap;

void GFx_Resource_Release(void* p);

void Scaleform_HashsetCachedNodeEntry_Clear_5(Holder_1421f7f80* holder)
{
    if (holder->unk18 == 0 && holder->unk20 != 0)
        GFx_Resource_Release(holder->unk20);

    RefBlock_1421f7f80* block = (RefBlock_1421f7f80*)(holder->taggedRef & ~(uint64_t)3);
    if (_InterlockedDecrement(&block->refCount) == 0)
    {
        void* mgr = Scaleform_Memory_pGlobalHeap;
        void** vtable = *(void***)mgr;
        ((void (*)(void*))vtable[12])(mgr);
    }

    holder->unk00 = 0xfffffffffffffffe;
}
}   // namespace f4m_1421f7f80

// @f4 0x1421f7fc0
// Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourceHandle,Scaleform::GFx::ResourceId::HashOp>,Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::   sf_hash.h:1209
namespace f4m_1421f7fd0 {
struct RefCounted_1421f7fd0
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
};

void GFx_Resource_Release(void* ptr);

void Scaleform_HashsetNodeEntry_Clear(RefCounted_1421f7fd0* object)
{
    if (object->unk10 == 0)
    {
        void* ptr = object->unk18;
        if (ptr != 0)
            GFx_Resource_Release(ptr);
        object->unk00 = 0xfffffffffffffffe;
    }
    else
    {
        object->unk00 = 0xfffffffffffffffe;
    }
}
}   // namespace f4m_1421f7fd0

// @f4 0x1421f8050
// Scaleform::ConstructorMov<Scaleform::GFx::MovieDataDef::SceneInfo>::Construct   sf_allocator.h:326
namespace f4m_1421f8060 {
struct Source_1421f8060
{
    uint64_t unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
    uint64_t unk28;
    void* unk30;
};

struct Dest_1421f8060
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
};
void Scaleform_StringDH_CopyConstructHelper(void*,void*,void*);
void Scaleform_ArrayDataDH_Append(void* dest, void* src, void* count);

void Scaleform_ConstructorMov_Construct(Dest_1421f8060* dest, Source_1421f8060* source)
{
    if (dest == 0)
        return;

    Scaleform_StringDH_CopyConstructHelper((void*)dest, (void*)source, source->unk08);
    dest->unk10 = source->unk10;
    dest->unk14 = source->unk14;
    void** slot = &dest->unk18;
    slot[0] = 0;
    slot[1] = 0;
    slot[2] = 0;
    slot[3] = source->unk30;
    Scaleform_ArrayDataDH_Append(slot, source->unk18, source->unk20);
}
}   // namespace f4m_1421f8060

// @f4 0x1421f80b0
// Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl> >::Construct   sf_allocator.h:326
namespace f4m_1421f80c0 {
void GFx_Resource_AddRef(void* value);

struct ReferenceHolder
{
    void* unknown000;
};

void Scaleform_ConstructorMov_Construct_2(ReferenceHolder* object, ReferenceHolder* source)
{
    if (object == NULL)
        return;
    void* value = source->unknown000;
    if (value != NULL)
        GFx_Resource_AddRef(value);
    object->unknown000 = source->unknown000;
}
}   // namespace f4m_1421f80c0

// @f4 0x1421f8120
// Scaleform::ConstructorMov<Scaleform::GFx::MovieDataDef::FrameLabelInfo>::ConstructArray   sf_allocator.h:352
namespace f4m_1421f8130 {
void Scaleform_StringDH_CopyConstructHelper(void* dest, void* src, void* extra);

struct Item_1421f8130
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

void Scaleform_ConstructorMov_ConstructArray(Item_1421f8130* dest, uint64_t count, Item_1421f8130* src)
{
    for (uint64_t i = 0; i < count; ++i)
    {
        if (dest != 0)
        {
            Scaleform_StringDH_CopyConstructHelper(dest, src, *(void**)((uint8_t*)src + 8));
            dest->unk10 = src->unk10;
        }
        ++dest;
        ++src;
    }
}
}   // namespace f4m_1421f8130

// @f4 0x1421f8440
// Scaleform::GFx::MovieDataDef::CreateMovieFileKey   gfx_moviedef.cpp:1149
namespace f4m_1421f8450 {
struct MemoryManager_1421f7e50;

struct Result_1421f8450;
struct Arg1_1421f8450;
struct Arg2_1421f8450;
struct Arg3_1421f8450;
struct Arg4_1421f8450;
struct Allocator_1421f8450;

extern MemoryManager_1421f7e50* Scaleform_Memory_pGlobalHeap;
extern const char GFxMovieDataDefFileKeyInterface_Instance_f[];

void* GFx_GFxMovieDataDefFileKeyData_ctor(void* memory, Arg1_1421f8450* a1, Arg2_1421f8450* a2, Arg3_1421f8450* a3, Arg4_1421f8450* a4);
void GFx_ResourceKey_ctor(Result_1421f8450* result, const char* name, void* value);
void Scaleform_RefCountImpl_Release(void* value);

Result_1421f8450* GFx_MovieDataDef_CreateMovieFileKey(Result_1421f8450* result, Arg1_1421f8450* a1, Arg2_1421f8450* a2, Arg3_1421f8450* a3, Arg4_1421f8450* a4)
{
    Allocator_1421f8450* allocator = (*reinterpret_cast<Allocator_1421f8450**>(&Scaleform_Memory_pGlobalHeap));
    void* memory = (*(void* (__fastcall**)(Allocator_1421f8450*, int, int))(*reinterpret_cast<void***>(allocator) + 10))(allocator, 0x30, 0);
    void* value;
    if (memory)
        value = GFx_GFxMovieDataDefFileKeyData_ctor(memory, a1, a2, a3, a4);
    else
        value = 0;

    GFx_ResourceKey_ctor(result, GFxMovieDataDefFileKeyInterface_Instance_f, value);

    if (value)
        Scaleform_RefCountImpl_Release(value);

    return result;
}
}   // namespace f4m_1421f8450

// @f4 0x1421f84e0
// Scaleform::GFx::MovieDefImpl::CreateMovieKey   gfx_moviedef.cpp:2326
namespace f4m_1421f84f0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* vf10(int, int);
};

extern Object* Scaleform_Memory_pGlobalHeap;
extern unsigned char GFxMovieDefImplKeyInterface_Instance_f[];
void Scaleform_RefCountImpl_Release(void*);
void GFx_ResourceKey_ctor(void*, void*, void*);
void* GFx_GFxMovieDefImplKey_ctor(void*, void*, void*);

void* GFx_MovieDefImpl_CreateMovieKey(void* apArg1, void* apArg2, void* apArg3)
{
    void* result = Scaleform_Memory_pGlobalHeap->vf10(0 + 0x20, 0);
    void* value4;
    if (result != 0)
    {
        void* result2 = GFx_GFxMovieDefImplKey_ctor(result, apArg2, apArg3);
        value4 = result2;
    }
    else
    {
        value4 = 0;
    }
    GFx_ResourceKey_ctor(apArg1, GFxMovieDefImplKeyInterface_Instance_f, value4);
    if (value4 != 0)
    {
        Scaleform_RefCountImpl_Release(value4);
    }
    return apArg1;
}
}   // namespace f4m_1421f84f0

// @f4 0x1421f8560
// Scaleform::GFx::ResourceData::CreateResource   gfx_resourcehandle.h:452
namespace f4m_1421f8570 {
namespace Scaleform {

class MemoryHeap;

namespace GFx {

struct ResourceBindData;
class LoadStates;

class ResourceData {
public:
    class DataInterface {
    public:
        virtual ~DataInterface();
        virtual void AddRef(void* hdata) = 0;
        virtual void Release(void* hdata) = 0;
        virtual bool CreateResource(void* hdata, ResourceBindData* pbindData, LoadStates* plp, MemoryHeap* pheap) const = 0;
    };

    bool CreateResource(ResourceBindData* pbindData, LoadStates* plp, MemoryHeap* pheap) const;

    DataInterface* pInterface;
    void* hData;
};

// src: PC_PDB_2019 0x1421f8570
bool ResourceData::CreateResource(ResourceBindData* pbindData, LoadStates* plp, MemoryHeap* pheap) const {
    return pInterface ? pInterface->CreateResource(hData, pbindData, plp, pheap) : 0;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421f8570

// @f4 0x1421f85a0
// Scaleform::GFx::CharacterDef::DefPointTestLocal   gfx_characterdef.h:127
namespace f4m_1421f85b0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool GFx_CharacterDef_DefPointTestLocal()
{
    return false;
}
}   // namespace f4m_1421f85b0

// @f4 0x1421f85b0
// Scaleform::ConstructorMov<Scaleform::GFx::FontResource *>::Destruct   sf_allocator.h:359
namespace f4m_1421f85c0 {
// Empty stub: returns immediately without touching any state.
void Scaleform_ConstructorMov_Destruct() {
}
}   // namespace f4m_1421f85c0

// @f4 0x1421f85c0
// Scaleform::ConstructorMov<Scaleform::GFx::TimelineDef::Frame>::Destruct   sf_allocator.h:359
namespace f4m_1421f85d0 {
// Empty stub: returns immediately without touching any state.
void Scaleform_ConstructorMov_Destruct_2() {
}
}   // namespace f4m_1421f85d0

// @f4 0x1421f85d0
// Scaleform::ConstructorMov<Scaleform::GFx::MovieDataDef::SceneInfo>::Destruct   sf_allocator.h:359
namespace f4m_1421f85e0 {
// src: PC_PDB_2019 0x1421f85e0
class MemoryHeap {
public:
  virtual void VS0(); virtual void VS1(); virtual void VS2(); virtual void VS3(); virtual void VS4(); virtual void VS5();
  virtual void VS6(); virtual void VS7(); virtual void VS8(); virtual void VS9(); virtual void VS10(); virtual void VS11();
  virtual void Free(void* p);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ArrayDataBase_dtor(void* arr);
struct StrData { __int64 Size; long RefCount; };
struct SceneInfo { unsigned __int64 Name; unsigned __int64 Pad8; unsigned int Offset; unsigned int NumFrames; char Labels[16]; };
void Scaleform_ConstructorMov_Destruct_3(SceneInfo* self)
{
  Scaleform_ArrayDataBase_dtor(self->Labels);
  StrData* d = (StrData*)(self->Name & ~3ULL);
  if (_InterlockedDecrement(&d->RefCount) == 0)
    Scaleform_Memory_pGlobalHeap->Free(d);
}
}   // namespace f4m_1421f85e0

// @f4 0x1421f8720
// Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl> >::DestructArray   sf_allocator.h:365
namespace f4m_1421f8730 {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ConstructorMov
    {
        // Destroys the elements from the last to the first.
        // src: PC_PDB_2019 0x1421f8730
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    template<class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    namespace GFx
    {
        class Resource
        {
        public:
            virtual ~Resource();
            void Release();
        };
    }

    namespace GFx { 
    class MovieDefImpl : public GFx::Resource
    {
    };
    } 

    template void ConstructorMov<Ptr<GFx::MovieDefImpl> >::DestructArray(Ptr<GFx::MovieDefImpl>* p, UPInt count);
}
}   // namespace f4m_1421f8730

// @f4 0x1421f8770
// Scaleform::ConstructorMov<Scaleform::String>::DestructArray   sf_allocator.h:365
namespace f4m_1421f8780 {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void vfn00();
    virtual void vfn08();
    virtual void vfn10();
    virtual void vfn18();
    virtual void vfn20();
    virtual void vfn28();
    virtual void vfn30();
    virtual void vfn38();
    virtual void vfn40();
    virtual void vfn48();
    virtual void vfn50();
    virtual void vfn58();
    virtual void Free(void* ptr);
};

} // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class String {
public:
    struct DataDesc {
        unsigned __int64 Size;
        volatile long RefCount;
        char Data[1];

        void Release() {
            if (_InterlockedDecrement(&RefCount) == 0) {
                Scaleform_Memory_pGlobalHeap->Free(this);
            }
        }
    };

    union {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };

    DataDesc* GetData() const {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<unsigned __int64>(3));
    }

    ~String() {
        GetData()->Release();
    }
};

template <class T>
class ConstructorMov {
public:
    static void DestructArray(T* p, unsigned __int64 count);
};

// src: PC_PDB_2019 0x1421f8780
template <>
void ConstructorMov<String>::DestructArray(String* p, unsigned __int64 count) {
    p += count - 1;
    for (unsigned __int64 i = 0; i < count; ++i, --p) {
        p->~String();
    }
}

} // namespace Scaleform
}   // namespace f4m_1421f8780

// @f4 0x1421f87c0
// Scaleform::GFx::MovieDefImpl::DoesDirectlyImport   gfx_moviedef.cpp:2397
namespace f4m_1421f87d0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp, MovieDefImpl::DoesDirectlyImport
// src: PC_PDB_2019 0x1421f87d0
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct CRITICAL_SECTION {
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);

class Lock {
public:
    CRITICAL_SECTION cs;
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    class Locker {
    public:
        Lock* pLock;
        inline Locker(Lock* plock) { pLock = plock; pLock->DoLock(); }
        inline ~Locker() { pLock->Unlock(); }
    };
};

namespace GFx {

class MovieDefImpl;

template<class T> class Ptr
{
public:
    T* pObject;
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

template<class T, int Shift, class Policy> class ArrayLH
{
public:
    T*    Data;
    UPInt Size;
    UPInt Policy;
    UPInt GetSize() const { return Size; }
    T& operator[](UPInt i) const { return Data[i]; }
};

class ArrayDefaultPolicy {};

class MovieDefImpl
{
public:
    bool DoesDirectlyImport(const MovieDefImpl* import);

    class BindTaskData
    {
    public:
        char          Unused0[128];
        ArrayLH<Ptr<MovieDefImpl>, 264, ArrayDefaultPolicy> ImportSourceMovies;
        Lock          ImportSourceLock;
        char          Unused1[64];
    };
private:
    char                    pad0[56];
    Ptr<BindTaskData>       pBindData;
};

bool MovieDefImpl::DoesDirectlyImport(const MovieDefImpl* import)
{
    Lock::Locker loc(&pBindData->ImportSourceLock);

    for (UPInt i = 0; i < pBindData->ImportSourceMovies.GetSize(); i++)
    {
        MovieDefImpl* pdef = pBindData->ImportSourceMovies[i];
        if (pdef == import)
            return true;
    }
    return false;
}

}

}
}   // namespace f4m_1421f87d0

// @f4 0x1421f8a40
// Scaleform::GFx::GFxInitImportActions::Execute   gfx_moviedef.cpp:2839
namespace f4m_1421f8a50 {
extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);
}

struct LockLocker {
    void* pCS;
    LockLocker(void* cs) : pCS(cs) { EnterCriticalSection(pCS); }
    ~LockLocker() { LeaveCriticalSection(pCS); }
};

struct Leaf_1421f8a50 {
    char pad00[0x1E8];
    int Count1E8; // +0x1E8
};

struct Mid2_1421f8a50 {
    char pad00[0x40];
    Leaf_1421f8a50* pLeaf; // +0x40
};

struct Mid1_1421f8a50 {
    char pad00[0x18];
    Mid2_1421f8a50* pMid2; // +0x18
};

struct Target_1421f8a50 {
    char pad00[0x38];
    Mid1_1421f8a50* pMid1; // +0x38
};

struct Mgr_1421f8a50 {
    char pad00[0x80];
    Target_1421f8a50** Data; // +0x80
    unsigned __int64 Size;   // +0x88
    unsigned __int64 pad90;
    char CritSec[0x28];      // +0x98

    Target_1421f8a50* GetAt(unsigned int idx) {
        LockLocker lock(CritSec);
        if (idx >= Size) {
            return 0;
        }
        return Data[idx];
    }
};

struct Root_1421f8a50 {
    char pad00[0x38];
    Mgr_1421f8a50* pMgr; // +0x38
};

struct Movie_1421f8a50 {
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78();
    virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98();
    virtual void va0(); virtual void va8(); virtual void vb0(); virtual void vb8();
    virtual void vc0(); virtual void vc8(); virtual void vd0(); virtual void vd8();
    virtual void ve0(); virtual void ve8(); virtual void vf0(); virtual void vf8();
    virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118();
    virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138();
    virtual void v140(); virtual void v148(); virtual void v150(); virtual void v158();
    virtual void v160(); virtual void v168(); virtual void v170(); virtual void v178();
    virtual void v180(); virtual void v188(); virtual void v190(); virtual void v198();
    virtual void v1a0(); virtual void v1a8(); virtual void v1b0(); virtual void v1b8();
    virtual void v1c0(); virtual void v1c8(); virtual void v1d0(); virtual void v1d8();
    virtual void v1e0(); virtual void v1e8(); virtual void v1f0(); virtual void v1f8();
    virtual void v200(); virtual void v208();
    virtual Root_1421f8a50* GetRoot(); // +0x210
    virtual void v218(); virtual void v220(); virtual void v228(); virtual void v230();
    virtual void v238(); virtual void v240(); virtual void v248(); virtual void v250();
    virtual void v258(); virtual void v260(); virtual void v268(); virtual void v270();
    virtual void v278(); virtual void v280(); virtual void v288(); virtual void v290();
    virtual void v298(); virtual void v2a0(); virtual void v2a8(); virtual void v2b0();
    virtual void v2b8(); virtual void v2c0(); virtual void v2c8(); virtual void v2d0();
    virtual void v2d8(); virtual void v2e0(); virtual void v2e8(); virtual void v2f0();
    virtual void v2f8(); virtual void v300(); virtual void v308(); virtual void v310();
    virtual void v318(); virtual void v320(); virtual void v328(); virtual void v330();
    virtual void v338(); virtual void v340(); virtual void v348(); virtual void v350();
    virtual void v358(); virtual void v360(); virtual void v368(); virtual void v370();
    virtual void v378(); virtual void v380(); virtual void v388(); virtual void v390();
    virtual void v398(); virtual void v3a0(); virtual void v3a8(); virtual void v3b0();
    virtual void OnTarget(Target_1421f8a50* t); // +0x3b8
};

struct Action_1421f8a50 {
    void* pad00;
    unsigned int Idx; // +0x08

    void Execute_1421f8a50(Movie_1421f8a50* movie);
};

void Action_1421f8a50::Execute_1421f8a50(Movie_1421f8a50* movie) {
    Root_1421f8a50* root = movie->GetRoot();
    Target_1421f8a50* t = root->pMgr->GetAt(Idx);
    if (t && t->pMid1->pMid2->pLeaf->Count1E8 > 0) {
        movie->OnTarget(t);
    }
}
}   // namespace f4m_1421f8a50

// @f4 0x1421f8af0
// Scaleform::GFx::MovieBindProcess::Execute   gfx_moviedef.h:1651
namespace f4m_1421f8b00 {
extern uint64_t GFx_MovieBindProcess_BindNextFrame(uint64_t);

void GFx_MovieBindProcess_Execute(uint64_t argument1)
{
  int value1;

  do {
    value1 = (int)GFx_MovieBindProcess_BindNextFrame((uint64_t)(argument1));
  } while (value1 == 1);
  return;
}
}   // namespace f4m_1421f8b00

// @f4 0x1421f8b20
// Scaleform::GFx::GFxInitImportActions::ExecuteInContext   gfx_moviedef.cpp:2849
namespace f4m_1421f8b30 {
extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);
}

struct LockLocker {
    void* pCS;
    LockLocker(void* cs) : pCS(cs) { EnterCriticalSection(pCS); }
    ~LockLocker() { LeaveCriticalSection(pCS); }
};

struct Leaf_1421f8b30 {
    char pad00[0x1E8];
    int Count1E8; // +0x1E8
};

struct Mid2_1421f8b30 {
    char pad00[0x40];
    Leaf_1421f8b30* pLeaf; // +0x40
};

struct Mid1_1421f8b30 {
    char pad00[0x18];
    Mid2_1421f8b30* pMid2; // +0x18
};

struct Target_1421f8b30 {
    char pad00[0x38];
    Mid1_1421f8b30* pMid1; // +0x38
};

struct Mgr_1421f8b30 {
    char pad00[0x80];
    Target_1421f8b30** Data; // +0x80
    unsigned __int64 Size;   // +0x88
    unsigned __int64 pad90;
    char CritSec[0x28];      // +0x98

    Target_1421f8b30* GetAt(unsigned int idx) {
        LockLocker lock(CritSec);
        if (idx >= Size) {
            return 0;
        }
        return Data[idx];
    }
};

struct Root_1421f8b30 {
    char pad00[0x38];
    Mgr_1421f8b30* pMgr; // +0x38
};

struct Movie_1421f8b30 {
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78();
    virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98();
    virtual void va0(); virtual void va8(); virtual void vb0(); virtual void vb8();
    virtual void vc0(); virtual void vc8(); virtual void vd0(); virtual void vd8();
    virtual void ve0(); virtual void ve8(); virtual void vf0(); virtual void vf8();
    virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118();
    virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138();
    virtual void v140(); virtual void v148(); virtual void v150(); virtual void v158();
    virtual void v160(); virtual void v168(); virtual void v170(); virtual void v178();
    virtual void v180(); virtual void v188(); virtual void v190(); virtual void v198();
    virtual void v1a0(); virtual void v1a8(); virtual void v1b0(); virtual void v1b8();
    virtual void v1c0(); virtual void v1c8(); virtual void v1d0(); virtual void v1d8();
    virtual void v1e0(); virtual void v1e8(); virtual void v1f0(); virtual void v1f8();
    virtual void v200(); virtual void v208();
    virtual Target_1421f8b30* GetRoot(); // +0x210
    virtual void v218(); virtual void v220(); virtual void v228(); virtual void v230();
    virtual void v238(); virtual void v240(); virtual void v248(); virtual void v250();
    virtual void v258(); virtual void v260(); virtual void v268(); virtual void v270();
    virtual void v278(); virtual void v280(); virtual void v288(); virtual void v290();
    virtual void v298(); virtual void v2a0(); virtual void v2a8(); virtual void v2b0();
    virtual void v2b8(); virtual void v2c0(); virtual void v2c8(); virtual void v2d0();
    virtual void v2d8(); virtual void v2e0(); virtual void v2e8(); virtual void v2f0();
    virtual void v2f8(); virtual void v300(); virtual void v308(); virtual void v310();
    virtual void v318(); virtual void v320(); virtual void v328(); virtual void v330();
    virtual void v338(); virtual void v340(); virtual void v348(); virtual void v350();
    virtual void v358(); virtual void v360(); virtual void v368(); virtual void v370();
    virtual void v378(); virtual void v380(); virtual void v388(); virtual void v390();
    virtual void v398(); virtual void v3a0(); virtual void v3a8(); virtual void v3b0();
    virtual void OnTarget(Target_1421f8b30* t); // +0x3b8
};

struct Action_1421f8b30 {
    void* pad00;
    unsigned int Idx; // +0x08

    void Execute_1421f8b30(Movie_1421f8b30* movie, Root_1421f8b30* root, bool skipRoot);
};

void Action_1421f8b30::Execute_1421f8b30(Movie_1421f8b30* movie, Root_1421f8b30* root, bool skipRoot) {
    Target_1421f8b30* t = root->pMgr->GetAt(Idx);
    if (t && t->pMid1->pMid2->pLeaf->Count1E8 > 0) {
        if (!skipRoot || t != movie->GetRoot()) {
            movie->OnTarget(t);
        }
    }
}
}   // namespace f4m_1421f8b30

// @f4 0x1421f8be0
// Scaleform::GFx::MovieDataDef::LoadTaskData::ExportResource   gfx_moviedef.cpp:907
namespace f4m_1421f8bf0 {
namespace Scaleform {
class String;
}
void MovieDataDef_LoadTaskData_ExportResource(uint8_t *self,uint8_t *a1,uint64_t a3,uint8_t *a4);
namespace Scaleform {
class String {
public:
    static unsigned __int64 BernsteinHashFunctionCIS(void const *, unsigned __int64, unsigned __int64);
};
}

void Scaleform_HashSetBase_Set(uint8_t *, uint8_t *, uint8_t *);
int64_t Scaleform_HashSetBase_findIndexCore_5(uint8_t *, uint8_t *, uint64_t);
void Scaleform_StringHashLH_SetCaseInsensitive_2(uint8_t *, uint8_t *, uint8_t *);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(uint8_t *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(uint8_t *);

void MovieDataDef_LoadTaskData_ExportResource(uint8_t *self,uint8_t *a1,uint64_t a3,uint8_t *a4)
{
    uint64_t _Var1;
    int64_t v2;
    struct { uint8_t *v; } w_v3;
    uint8_t *this_00;
    uint8_t *home_8;
    struct { uint64_t f0; int64_t f1; } m_s28;

    w_v3.v = (uint8_t *)0x0;
    if (*(int *)(self + 0xe4) < 2) {
        w_v3.v = self;
        EnterCriticalSection((uint8_t *)(self + 0x148));
    }
    this_00 = (uint8_t *)(self + 0x180);
    Scaleform_StringHashLH_SetCaseInsensitive_2(this_00,a1,a4);
    home_8 = a1;
    if (*(int64_t *)this_00 != 0) {
        _Var1 = Scaleform::String::BernsteinHashFunctionCIS((void const *)((uint8_t *)((int64_t)(*(uint64_t *)a1 & 0xfffffffffffffffc) + 0xc)), *(uint64_t *)(*(uint64_t *)a1 & 0xfffffffffffffffc) & 0x7fffffffffffffff, 0x1505);
        v2 = Scaleform_HashSetBase_findIndexCore_5 ((uint8_t *)this_00,(uint8_t *)&home_8, *(uint64_t *)(*(int64_t *)this_00 + 8) & _Var1);
        if (v2 >= 0) goto LAB_1421f8c96;
    }
    this_00 = (uint8_t *)0x0;
    v2 = 0;
LAB_1421f8c96:
    m_s28.f1 = *(int64_t *)this_00 + (v2 * 5 + 4) * 8;
    m_s28.f0 = a3;
    Scaleform_HashSetBase_Set ((uint8_t *)(self + 0x188), (uint8_t *)(self + 0x188),(uint8_t *)&m_s28.f0);
    if (w_v3.v != (uint8_t *)0x0) {
        LeaveCriticalSection((uint8_t *)(w_v3.v + 0x148));
    }
    return;
}
}   // namespace f4m_1421f8bf0

// @f4 0x1421f8ce0
// Scaleform::Hash<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourceHandle,Scaleform::GFx::ResourceId::HashOp,Scaleform::AllocatorLH<Scaleform::GFx::ResourceId,2>,Scaleform::HashNode<Scaleform::GFx::Re   sf_hash.h:1387
namespace f4m_1421f8cf0 {
// Scaleform::Hash<GFx::ResourceId, GFx::ResourceHandle, GFx::ResourceId::HashOp, ...>::Find(const ResourceId& key) const
// src: PC_PDB_2019 0x1421f8cf0
struct ResourceId_1421f8cf0
{
    unsigned int Id;
};

// GFx::ResourceId::HashOp
struct HashOp_1421f8cf0
{
    unsigned __int64 operator()(const ResourceId_1421f8cf0& id) const
    {
        unsigned __int64 v = id.Id;
        return (v >> 8) ^ v;
    }
};

struct Table_1421f8cf0
{
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
};

struct Hash_1421f8cf0;

struct ConstIterator_1421f8cf0
{
    const Hash_1421f8cf0* pHash;
    __int64 Index;
    ConstIterator_1421f8cf0(const Hash_1421f8cf0* h, __int64 i) : pHash(h), Index(i) {}
};

struct Hash_1421f8cf0
{
    Table_1421f8cf0* pTable;
    __int64 Scaleform_HashSetBase_findIndexCore(const ResourceId_1421f8cf0& key, unsigned __int64 hashValue) const; // HashSetBase::findIndexCore

    __int64 findIndex(const ResourceId_1421f8cf0& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = HashOp_1421f8cf0()(key) & pTable->SizeMask;
        return Scaleform_HashSetBase_findIndexCore(key, hashValue);
    }
    ConstIterator_1421f8cf0 Scaleform_Hash_Find(const ResourceId_1421f8cf0& key) const;
};

ConstIterator_1421f8cf0 Hash_1421f8cf0::Scaleform_Hash_Find(const ResourceId_1421f8cf0& key) const
{
    __int64 index;
    const Hash_1421f8cf0* owner = this;
    if (!pTable || (index = Scaleform_HashSetBase_findIndexCore(key, HashOp_1421f8cf0()(key) & pTable->SizeMask)) < 0) {
        owner = 0;
        index = 0;
    }
    return ConstIterator_1421f8cf0(owner, index);
}
}   // namespace f4m_1421f8cf0

// @f4 0x1421f8d40
// Scaleform::StringHash<bool,Scaleform::AllocatorGH<bool,2> >::FindCaseInsensitive   sf_stringhash.h:69
namespace f4m_1421f8d50 {
__int64 Scaleform_String_BernsteinHashFunctionCIS(__int64, __int64, int);
__int64 Scaleform_HashSetBase_findIndexCore_3(__int64, __int64, __int64);

__int64 Scaleform_StringHash_FindCaseInsensitive(__int64 obj, __int64 obj2, __int64 obj3)
{
    __int64 ptr;
    __int64 value2;
    __int64 value3;
    __int64 value = obj3;
    if (*(__int64*)obj != 0) {
        ptr = (*(__int64*)obj3 & -4) + 12;
        value2 = Scaleform_String_BernsteinHashFunctionCIS(ptr, *(__int64*)((char*)ptr - 0xc) & 9223372036854775807, 5381);
        value3 = Scaleform_HashSetBase_findIndexCore_3(obj, (__int64)&value, *(__int64*)((char*)*(__int64*)obj + 8) & value2);
        if (value3 >= 0) {
            *(__int64*)((char*)obj2 + 8) = value3;
            *(__int64*)obj2 = obj;
            return obj2;
        }
    }
    *(__int64*)obj2 = 0;
    *(__int64*)((char*)obj2 + 8) = 0;
    return obj2;
}
}   // namespace f4m_1421f8d50

// @f4 0x1421f8dd0
// Scaleform::StringHashLH<unsigned int,2,Scaleform::String::NoCaseHashFunctor,Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>,Scaleform::HashsetCachedNodeEntry<Scaleform:   sf_stringhash.h:330
namespace f4m_1421f8de0 {
__int64 Scaleform_String_BernsteinHashFunctionCIS(__int64, __int64, int);
__int64 Scaleform_HashSetBase_findIndexCore_4(__int64, __int64, __int64);

__int64 Scaleform_StringHashLH_FindCaseInsensitive(__int64 obj, __int64 obj2, __int64 obj3)
{
    __int64 ptr;
    __int64 value2;
    __int64 value3;
    __int64 value = obj3;
    if (*(__int64*)obj != 0) {
        ptr = (*(__int64*)obj3 & -4) + 12;
        value2 = Scaleform_String_BernsteinHashFunctionCIS(ptr, *(__int64*)((char*)ptr - 0xc) & 9223372036854775807, 5381);
        value3 = Scaleform_HashSetBase_findIndexCore_4(obj, (__int64)&value, *(__int64*)((char*)*(__int64*)obj + 8) & value2);
        if (value3 >= 0) {
            *(__int64*)((char*)obj2 + 8) = value3;
            *(__int64*)obj2 = obj;
            return obj2;
        }
    }
    *(__int64*)obj2 = 0;
    *(__int64*)((char*)obj2 + 8) = 0;
    return obj2;
}
}   // namespace f4m_1421f8de0

// @f4 0x1421f8e60
// Scaleform::StringHashLH<Scaleform::GFx::ResourceHandle,2,Scaleform::String::NoCaseHashFunctor,Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>,Scalefor   sf_stringhash.h:330
namespace f4m_1421f8e70 {
// src: PC_PDB_2019 0x1421f8e70
// Scaleform StringHashLH<GFx::ResourceHandle>::FindCaseInsensitive: hashes the key case-insensitively and looks it
// up in the hash set; returns an iterator at the entry, or the end iterator when it is missing.

namespace Scaleform
{
class String
{
public:
    struct DataDesc
    {
        size_t GetSize() const { return Size & 0x7fffffffffffffffULL; }

        size_t Size;
        volatile int RefCount;
        char Data[1];
    };

    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(size_t)3); }
    size_t GetSize() const { return GetData()->GetSize(); }
    const char* ToCStr() const { return GetData()->Data; }

    static size_t BernsteinHashFunctionCIS(const void* pdataIn, size_t size, size_t seed = 5381);

    struct NoCaseKey
    {
        NoCaseKey(const String& key) : pStr(&key) {}

        const String* pStr;
    };

    struct NoCaseHashFunctor
    {
    };

    size_t HeapTypeBits;
};

namespace GFx
{
class ResourceHandle
{
public:
    void* pResource;
};
}

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
        template <class K>
        size_t operator()(const K& data) const
        {
            return String::BernsteinHashFunctionCIS(data.pStr->ToCStr(), data.pStr->GetSize());
        }
    };

    String First;
    C Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;

    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;
    };

    struct Iterator
    {
        Iterator(const SelfType* h, intptr_t i) : pHash(h), Index(i) {}

        const SelfType* pHash;
        intptr_t Index;
    };

    template <class K>
    Iterator FindAlt(const K& key)
    {
        intptr_t index = findIndexAlt(key);
        if (index >= 0)
            return Iterator(this, index);
        return Iterator(0, 0);
    }

    template <class K>
    intptr_t findIndexAlt(const K& key) const
    {
        if (pTable == 0)
            return -1;
        size_t hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

private:
    template <class K>
    intptr_t findIndexCore(const K& key, size_t hashValue) const;

    TableType* pTable;
};

template <class U, int SID, class HashF, class HashNode, class Entry>
class StringHashLH
{
public:
    typedef HashSetBase<HashNode, typename HashNode::NodeHashF, typename HashNode::NodeAltHashF, AllocatorLH<U, SID>,
                        Entry>
        Container;

    typename Container::Iterator FindCaseInsensitive(const String& key);

    Container mHash;
};

typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> ResourceHashNode1421f8e70;
typedef HashsetCachedNodeEntry<ResourceHashNode1421f8e70, ResourceHashNode1421f8e70::NodeHashF> ResourceHashEntry1421f8e70;
typedef StringHashLH<GFx::ResourceHandle, 2, String::NoCaseHashFunctor, ResourceHashNode1421f8e70,
                     ResourceHashEntry1421f8e70>
    ResourceStringHash1421f8e70;

template <>
ResourceStringHash1421f8e70::Container::Iterator ResourceStringHash1421f8e70::FindCaseInsensitive(const String& key)
{
    String::NoCaseKey ikey(key);
    return mHash.FindAlt(ikey);
}
}
}   // namespace f4m_1421f8e70

// @f4 0x1421f9160
// Scaleform::HashsetCachedEntry<Scaleform::String,Scaleform::String::NoCaseHashFunctor>::Free   sf_hash.h:172
namespace f4m_1421f9170 {
struct MemoryManagerVtbl_1421f9170;

struct MemoryManager_1421f9170
{
    MemoryManagerVtbl_1421f9170* vtbl;
};

struct MemoryManagerVtbl_1421f9170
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
    void (*unk60)(MemoryManager_1421f9170* self, void* block);
};

struct RefCountedBlock_1421f9170
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct SharedHandle_1421f9170
{
    uint64_t unk00;
    uint64_t unk08;
    RefCountedBlock_1421f9170* block;
};

extern MemoryManager_1421f9170* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashsetCachedEntry_Free(SharedHandle_1421f9170* handle)
{
    RefCountedBlock_1421f9170* block = (RefCountedBlock_1421f9170*)((uintptr_t)handle->block & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&block->refCount) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vtbl->unk60(Scaleform_Memory_pGlobalHeap, block);
        handle->unk00 = 0xfffffffffffffffe;
    }
    else
    {
        handle->unk00 = 0xfffffffffffffffe;
    }
}
}   // namespace f4m_1421f9170

// @f4 0x1421f91a0
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::ShapeMeshProvider *,Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>,Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshP   sf_hash.h:1250
namespace f4m_1421f91b0 {
typedef void (*Callback1V)(uint64_t);

void Scaleform_HashsetCachedNodeEntry_Free(uint64_t *argument1)
{
  int64_t value1;

  value1 = argument1[3];
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 0x10)))((uint64_t)(value1 + 0x10));
  }
  *argument1 = 0xfffffffffffffffe;
  return;
}
}   // namespace f4m_1421f91b0

// @f4 0x1421f91d0
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::StringLH,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >,Scaleform::HashNode<Scaleform::GFx::Resource   sf_hash.h:1250
namespace f4m_1421f91e0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct Object;
struct Object2;
struct Object3;

struct Object
{
    __int64 m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(Object2*);
};


extern Object3* Scaleform_Memory_pGlobalHeap;

// src: PC_PDB_2019 names a HashsetCachedNodeEntry<HashNode<String, bool, ...>>::Free here, but that layout keeps the
// string at +0x10 while this body frees one at +0x18 (a shared folded body), so the placeholder stays
void Scaleform_HashsetCachedNodeEntry_Free_2(Object* apArg1)
{
    Object2* sub = (Object2*)(((unsigned __int64)apArg1->m18) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub);
    }
    apArg1->m0 = -2;
}
}   // namespace f4m_1421f91e0

// @f4 0x1421f9210
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>,Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>::Nod   sf_hash.h:1250
namespace f4m_1421f9220 {
struct MemoryManager_1421f7e50;

struct MemoryManagerVtbl_1421f9220;

struct MemoryManager_1421f9220
{
    MemoryManagerVtbl_1421f9220* vtbl;
};

struct MemoryManagerVtbl_1421f9220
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
    void (*unk60)(MemoryManager_1421f9220* self, void* block);
};

struct RefCountedBlock_1421f9220
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct SharedHandle_1421f9220
{
    uint64_t unk00;
    uint64_t unk08;
    RefCountedBlock_1421f9220* block;
};

extern MemoryManager_1421f7e50* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashsetCachedNodeEntry_Free_3(SharedHandle_1421f9220* handle)
{
    RefCountedBlock_1421f9220* block = (RefCountedBlock_1421f9220*)((uintptr_t)handle->block & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&block->refCount) == 0)
    {
        (*reinterpret_cast<MemoryManager_1421f9220**>(&Scaleform_Memory_pGlobalHeap))->vtbl->unk60((*reinterpret_cast<MemoryManager_1421f9220**>(&Scaleform_Memory_pGlobalHeap)), block);
        handle->unk00 = 0xfffffffffffffffe;
    }
    else
    {
        handle->unk00 = 0xfffffffffffffffe;
    }
}
}   // namespace f4m_1421f9220

// @f4 0x1421f9250
// Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>::NodeH   sf_hash.h:1250
namespace f4m_1421f9260 {
struct MemoryManagerVtbl_1421f9260;

struct MemoryManager_1421f9260
{
    MemoryManagerVtbl_1421f9260* vtbl;
};

struct MemoryManagerVtbl_1421f9260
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
    void (*unk60)(MemoryManager_1421f9260* self, void* block);
};

struct RefCountedBlock_1421f9260
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct SharedHandle_1421f9260
{
    uint64_t unk00;
    uint64_t unk08;
    RefCountedBlock_1421f9260* block;
};

extern MemoryManager_1421f9260* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashsetCachedNodeEntry_Free_4(SharedHandle_1421f9260* handle)
{
    RefCountedBlock_1421f9260* block = (RefCountedBlock_1421f9260*)((uintptr_t)handle->block & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&block->refCount) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vtbl->unk60(Scaleform_Memory_pGlobalHeap, block);
        handle->unk00 = 0xfffffffffffffffe;
    }
    else
    {
        handle->unk00 = 0xfffffffffffffffe;
    }
}
}   // namespace f4m_1421f9260

// @f4 0x1421f9290
// Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scalefor   sf_hash.h:1250
namespace f4m_1421f92a0 {
// void Scaleform::HashsetCachedNodeEntry<StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor>, ...::NodeHashF>::Free()
// src: PC_PDB_2019 0x1421f92a0

namespace Scaleform { class MemoryHeap; }
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class MemoryHeap
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void Free(void* p) throw();
};


class String
{
public:
    struct DataDesc
    {
        unsigned __int64 Size;
        volatile long RefCount;
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                Scaleform_Memory_pGlobalHeap->Free(this); // Memory::pGlobalHeap
        }
    };
    union { DataDesc* pData; unsigned __int64 HeapTypeBits; };
    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(unsigned __int64)3); }
    ~String() { GetData()->Release(); }
};

namespace GFx {

class Resource
{
public:
    void Release() throw();
};

class ResourceHandle
{
public:
    enum HandleType { RH_Pointer, RH_Index };
    HandleType HType;
    Resource* pResource;
    ~ResourceHandle()
    {
        if (HType == RH_Pointer && pResource)
            pResource->Release();
    }
};

}

struct StringLH_HashNode_1421f92a0
{
    String First;
    GFx::ResourceHandle Second;
};

struct Entry_1421f92a0
{
    __int64 NextInChain;
    unsigned __int64 HashValue;
    StringLH_HashNode_1421f92a0 Value;
    void Scaleform_HashsetCachedNodeEntry_Free_5();
};

void Entry_1421f92a0::Scaleform_HashsetCachedNodeEntry_Free_5()
{
    Value.~StringLH_HashNode_1421f92a0();
    NextInChain = -2;
}

}
}   // namespace f4m_1421f92a0

// @f4 0x1421f92e0
// Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourceHandle,Scaleform::GFx::ResourceId::HashOp>,Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::   sf_hash.h:1215
namespace f4m_1421f92f0 {
struct RefCounted_1421f92f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
};

void GFx_Resource_Release(void* ptr);

void Scaleform_HashsetNodeEntry_Free(RefCounted_1421f92f0* object)
{
    if (object->unk10 == 0)
    {
        void* ptr = object->unk18;
        if (ptr != 0)
            GFx_Resource_Release(ptr);
        object->unk00 = 0xfffffffffffffffe;
    }
    else
    {
        object->unk00 = 0xfffffffffffffffe;
    }
}
}   // namespace f4m_1421f92f0

// @f4 0x1421f9330
// Scaleform::Hash<Scaleform::Render::ShapeMeshProvider *,Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>,Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider *>,Scaleform::AllocatorLH<Scal   sf_hash.h:1349
namespace f4m_1421f9340 {
struct BSTArrayData_1421f9340
{
    void* data;
    uint32_t capacity;
};

struct Container_1421f9340
{
    BSTArrayData_1421f9340 array;
};

int64_t Scaleform_HashSetBase_findIndexAlt_4(Container_1421f9340* container);

void* Scaleform_Hash_Get(Container_1421f9340* container)
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt_4(container);
    if (index >= 0)
    {
        void* pointer = (uint8_t*)container->array.data + ((index + 1) << 5);
        if (pointer != 0)
        {
            return (uint8_t*)pointer + 8;
        }
    }

    return 0;
}
}   // namespace f4m_1421f9340

// @f4 0x1421f9370
// Scaleform::Hash<Scaleform::GFx::ResourceId,Scaleform::StringLH,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>,Scaleform::AllocatorLH<Scaleform::GFx::ResourceId,2>,Scaleform::HashNode<Scaleform::   sf_hash.h:1349
namespace f4m_1421f9380 {
struct BSTArrayData_1421f9380
{
    void* data;
    uint32_t capacity;
};

struct Container_1421f9380
{
    BSTArrayData_1421f9380 array;
};

int64_t Scaleform_HashSetBase_findIndexAlt_5(Container_1421f9380* container);

void* Scaleform_Hash_Get_2(Container_1421f9380* container)
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt_5(container);
    if (index >= 0)
    {
        void* pointer = (uint8_t*)container->array.data + ((index + 1) << 5);
        if (pointer != 0)
        {
            return (uint8_t*)pointer + 8;
        }
    }

    return 0;
}
}   // namespace f4m_1421f9380

// @f4 0x1421f93b0
// Scaleform::GFx::StateBag::GetAS2Support   gfx_loader.h:1438
namespace f4m_1421f93c0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);

uint64_t * GFx_StateBag_GetAS2Support(int64_t *argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = ((Callback2R)(*(uint64_t *)(*argument1 + 0x18)))((uint64_t)(argument1), (uint64_t)(0x26));
  *argument2 = value1;
  return argument2;
}
}   // namespace f4m_1421f93c0

// @f4 0x1421f93d0
// Scaleform::GFx::StateBag::GetAS3Support   gfx_loader.h:1441
namespace f4m_1421f93e0 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(int);
};

struct Object2
{
    void* m0; // +0x0
};


void* GFx_StateBag_GetAS3Support(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(0x27);
    return apArg2;
}
}   // namespace f4m_1421f93e0

// @f4 0x1421f9490
// Scaleform::GFx::MovieDefImpl::GetBindDataHeap   gfx_moviedef.h:1428
namespace f4m_1421f94a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


void* GFx_MovieDefImpl_GetBindDataHeap(Object* apArg1)
{
    return apArg1->m38->m10;
}
}   // namespace f4m_1421f94a0

// @f4 0x1421f94a0
// Scaleform::GFx::MovieDefImpl::BindTaskData::GetBindState   gfx_moviedef.h:1347
namespace f4m_1421f94b0 {
// src: PC_PDB_2019 0x1421f94b0

namespace Scaleform
{
    namespace GFx
    {
        class MovieDefImpl
        {
        public:
            // The background binding task of a movie definition; only the bind state is read here.
            class BindTaskData
            {
            public:
                unsigned int GetBindState() const;

            private:
                uint8_t m_reserved[0xe0];
                volatile unsigned int BindState;
            };
        };

        // src: PC_PDB_2019 0x1421f94b0
        unsigned int MovieDefImpl::BindTaskData::GetBindState() const
        {
            return BindState;
        }
    }
}
}   // namespace f4m_1421f94b0

// @f4 0x1421f94b0
// Scaleform::GFx::MovieBindProcess::GetBindState   gfx_moviedef.h:1630
namespace f4m_1421f94c0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0xe0];
    int me0; // +0xe0
};


int GFx_MovieBindProcess_GetBindState(Object* apArg1)
{
    return apArg1->m38->me0;
}
}   // namespace f4m_1421f94c0

// @f4 0x1421f94c0
// Scaleform::GFx::MovieBindProcess::GetBindStateFlags   gfx_moviedef.h:1632
namespace f4m_1421f94d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0xe0];
    int me0; // +0xe0
};


int GFx_MovieBindProcess_GetBindStateFlags(Object* apArg1)
{
    return apArg1->m38->me0 & 0xfffffff0;
}
}   // namespace f4m_1421f94d0

// @f4 0x1421f94d0
// Scaleform::GFx::MovieBindProcess::GetBindStateType   gfx_moviedef.h:1631
namespace f4m_1421f94e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0xe0];
    int me0; // +0xe0
};


int GFx_MovieBindProcess_GetBindStateType(Object* apArg1)
{
    return apArg1->m38->me0 & 0xf;
}
}   // namespace f4m_1421f94e0

// @f4 0x1421f94e0
// Scaleform::GFx::MovieDefImpl::BindTaskData::GetBindUpdateSync   gfx_moviedef.h:1352
namespace f4m_1421f94f0 {
struct Object;

struct Object
{
    uint8_t pad0[0xe8];
    void* me8; // +0xe8
};


void* MovieDefImpl_BindTaskData_GetBindUpdateSync(Object* apArg1)
{
    return apArg1->me8;
}
}   // namespace f4m_1421f94f0

// @f4 0x1421f94f0
// Scaleform::GFx::CharacterDef::GetBoundsLocal   gfx_characterdef.h:131
namespace f4m_1421f9500 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* GFx_CharacterDef_GetBoundsLocal(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_1421f9500

// @f4 0x1421f9500
// Scaleform::HashsetCachedEntry<unsigned int,Scaleform::FixedSizeHash<unsigned int> >::GetCachedHash   sf_hash.h:162
namespace f4m_1421f9510 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_HashsetCachedEntry_GetCachedHash();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_HashsetCachedEntry_GetCachedHash()
{
    return form;
}
}   // namespace f4m_1421f9510

// @f4 0x1421f9510
// Scaleform::HashsetCachedEntry<Scaleform::String,Scaleform::String::NoCaseHashFunctor>::GetCachedHash   sf_hash.h:162
namespace f4m_1421f9520 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_HashsetCachedEntry_GetCachedHash_2();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_HashsetCachedEntry_GetCachedHash_2()
{
    return form;
}
}   // namespace f4m_1421f9520

// @f4 0x1421f9520
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::ShapeMeshProvider *,Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>,Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshP   sf_hash.h:1240
namespace f4m_1421f9530 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_HashsetCachedNodeEntry_GetCachedHash();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_HashsetCachedNodeEntry_GetCachedHash()
{
    return form;
}
}   // namespace f4m_1421f9530

// @f4 0x1421f9530
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::StringLH,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >,Scaleform::HashNode<Scaleform::GFx::Resource   sf_hash.h:1240
namespace f4m_1421f9540 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_HashsetCachedNodeEntry_GetCachedHash_2();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_HashsetCachedNodeEntry_GetCachedHash_2()
{
    return form;
}
}   // namespace f4m_1421f9540

// @f4 0x1421f9540
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>,Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>::Nod   sf_hash.h:1240
namespace f4m_1421f9550 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_HashsetCachedNodeEntry_GetCachedHash_3();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_HashsetCachedNodeEntry_GetCachedHash_3()
{
    return form;
}
}   // namespace f4m_1421f9550

// @f4 0x1421f9550
// Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>::NodeH   sf_hash.h:1240
namespace f4m_1421f9560 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_HashsetCachedNodeEntry_GetCachedHash_4();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_HashsetCachedNodeEntry_GetCachedHash_4()
{
    return form;
}
}   // namespace f4m_1421f9560

// @f4 0x1421f9560
// Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scalefor   sf_hash.h:1240
namespace f4m_1421f9570 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_HashsetCachedNodeEntry_GetCachedHash_5();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_HashsetCachedNodeEntry_GetCachedHash_5()
{
    return form;
}
}   // namespace f4m_1421f9570

// @f4 0x1421f9570
// Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourceHandle,Scaleform::GFx::ResourceId::HashOp>,Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::   sf_hash.h:1205
namespace f4m_1421f9580 {
struct UnkObject_1421f9580 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t value;   
};

uint64_t Scaleform_HashsetNodeEntry_GetCachedHash(UnkObject_1421f9580* obj, uint64_t mask)
{
    uint32_t value = obj->value;
    return ((uint64_t)value >> 8 ^ value) & mask;
}
}   // namespace f4m_1421f9580

// @f4 0x1421f9590
// Scaleform::ArrayDataBase<Scaleform::GFx::FontResource *,Scaleform::AllocatorGH<Scaleform::GFx::FontResource *,2>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_1421f95a0 {
// Scaleform_ArrayDataBase_GetCapacity: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1421f95a0

// @f4 0x1421f95a0
// Scaleform::ArrayDataBase<Scaleform::GFx::TimelineDef::Frame,Scaleform::AllocatorLH<Scaleform::GFx::TimelineDef::Frame,2>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_1421f95b0 {
// Scaleform_ArrayDataBase_GetCapacity_2: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity_2(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1421f95b0

// @f4 0x1421f95b0
// Scaleform::ArrayDataBase<Scaleform::GFx::MovieDataDef::SceneInfo,Scaleform::AllocatorLH<Scaleform::GFx::MovieDataDef::SceneInfo,2>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_1421f95c0 {
// Scaleform_ArrayDataBase_GetCapacity_3: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity_3(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1421f95c0

// @f4 0x1421f95c0
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,2>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_1421f95d0 {
// Scaleform_ArrayDataBase_GetCapacity_4: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity_4(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1421f95d0

// @f4 0x1421f95d0
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,264>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_1421f95e0 {
// Scaleform_ArrayDataBase_GetCapacity_5: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity_5(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1421f95e0

// @f4 0x1421f95e0
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,264>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_1421f95f0 {
// Scaleform_ArrayDataBase_GetCapacity_6: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity_6(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1421f95f0

// @f4 0x1421f95f0
// Scaleform::ArrayDataBase<Scaleform::String,Scaleform::AllocatorGH<Scaleform::String,2>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_1421f9600 {
// Scaleform_ArrayDataBase_GetCapacity_7: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity_7(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1421f9600

// @f4 0x1421f9600
// Scaleform::StringHashLH<unsigned int,2,Scaleform::String::NoCaseHashFunctor,Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>,Scaleform::HashsetCachedNodeEntry<Scaleform:   sf_stringhash.h:310
namespace f4m_1421f9610 {
// Scaleform::StringHashLH<unsigned int,2,String::NoCaseHashFunctor,...>::GetCaseInsensitive
// src: PC_PDB_2019 0x1421f9610
namespace Scaleform {

class String
{
public:
    struct DataDesc
    {
        unsigned __int64 Size;
        volatile int RefCount;
        char Data[1];
        unsigned __int64 GetSize() const { return Size & 0x7FFFFFFFFFFFFFFFull; }
    };
    unsigned __int64 HeapTypeBits;
    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(unsigned __int64)3); }
    const char* ToCStr() const { return GetData()->Data; }
    unsigned __int64 GetSize() const { return GetData()->GetSize(); }
    static unsigned __int64 BernsteinHashFunctionCIS(const void* pdataIn, unsigned __int64 size, unsigned __int64 seed = 5381);

    struct NoCaseKey
    {
        const String* pStr;
        NoCaseKey(const String& key) : pStr(&key) {}
    };
};

struct Node_1421f9610
{
    String First;
    unsigned int Second;
};

struct Entry_1421f9610
{
    __int64 NextInChain;
    unsigned __int64 HashValue;
    Node_1421f9610 Value;
};

struct TableType_1421f9610
{
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
    Entry_1421f9610 Entries[1];
};

struct HashSet_1421f9610
{
    TableType_1421f9610* pTable;

    __int64 Scaleform_HashSetBase_findIndexCore_4(const String::NoCaseKey& key, unsigned __int64 hashValue) const; // findIndexCore<NoCaseKey>

    __int64 findIndexAlt(const String::NoCaseKey& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 h = String::BernsteinHashFunctionCIS(key.pStr->ToCStr(), key.pStr->GetSize());
        unsigned __int64 mask = pTable->SizeMask;
        unsigned __int64 hashValue = mask & h;
        return Scaleform_HashSetBase_findIndexCore_4(key, hashValue);
    }
    const Node_1421f9610* GetAlt(const String::NoCaseKey& key) const
    {
        __int64 index = findIndexAlt(key);
        if (index >= 0)
            return &pTable->Entries[index].Value;
        return 0;
    }
};

struct StringHash_1421f9610
{
    HashSet_1421f9610 mHash;

    bool Scaleform_StringHashLH_GetCaseInsensitive(const String& key, unsigned int* pvalue) const
    {
        String::NoCaseKey ikey(key);
        const Node_1421f9610* p = mHash.GetAlt(ikey);
        if (p)
        {
            if (pvalue)
                *pvalue = p->Second;
            return true;
        }
        return false;
    }
};

bool (StringHash_1421f9610::*keep_1421f9610)(const String&, unsigned int*) const = &StringHash_1421f9610::Scaleform_StringHashLH_GetCaseInsensitive;

}
}   // namespace f4m_1421f9610

// @f4 0x1421f9690
// Scaleform::StringHashLH<Scaleform::GFx::ResourceHandle,2,Scaleform::String::NoCaseHashFunctor,Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>,Scalefor   sf_stringhash.h:310
namespace f4m_1421f96a0 {
namespace Scaleform {

namespace GFx {
class Resource { public: void AddRef(); void Release(); };
class ResourceHandle
{
public:
    enum HandleType { RH_Pointer = 0, RH_Index = 1 };
    ResourceHandle& operator=(const ResourceHandle& src)
    {
        if (src.HType == RH_Pointer && src.pResource)
            src.pResource->AddRef();
        if (HType == RH_Pointer && pResource)
            pResource->Release();
        HType = src.HType;
        pResource = src.pResource;
        return *this;
    }
    HandleType HType;
    union { unsigned BindIndex; Resource* pResource; };
};
}

class String
{
public:
    enum HeapType { HT_Global = 0, HT_Local = 1, HT_Dynamic = 2, HT_Mask = 3 };
    struct DataDesc
    {
        uint64_t GetSize() const { return Size & 0x7fffffffffffffffULL; }
        uint64_t Size;
        volatile int32_t RefCount;
        char Data[1];
    };
    struct NoCaseHashFunctor
    {
        uint64_t operator()(const String& data) const
        {
            uint64_t size = data.GetSize();
            return String::BernsteinHashFunctionCIS(data.ToCStr(), size);
        }
    };
    struct NoCaseKey { const String* pStr; };
    static uint64_t BernsteinHashFunctionCIS(const void* data, uint64_t size, uint64_t seed = 5381);
    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(uint64_t)HT_Mask); }
    const char* ToCStr() const { return GetData()->Data; }
    uint64_t GetSize() const { return GetData()->GetSize(); }
    union
    {
        DataDesc* pData;
        uint64_t HeapTypeBits;
    };
};

class StringLH : public String {};

template <class C, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF {};
    struct NodeAltHashF
    {
        uint64_t operator()(const String::NoCaseKey& key) const
        {
            uint64_t size = key.pStr->GetSize();
            return String::BernsteinHashFunctionCIS(key.pStr->ToCStr(), size);
        }
    };
    StringLH First;
    C Second;
};

template <class C, class H>
class HashsetCachedNodeEntry
{
public:
    int64_t NextInChain;
    uint64_t HashValue;
    C Value;
};

template <class C, int Id>
struct AllocatorLH {};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    struct EntryRef { int64_t NextInChain; uint64_t HashValue; C Value; };
    template <class K>
    const C* GetAlt(const K& key) const
    {
        int64_t index = findIndexAlt(key);
        if (index >= 0)
            return &((const EntryRef*)((const char*)pTable + 0x10))[index].Value;
        return 0;
    }

private:
    template <class K>
    int64_t findIndexAlt(const K& key) const;
    template <class K>
    int64_t findIndexCore(const K& key, uint64_t hashValue) const;

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
template <class K>
int64_t HashSetBase<C, HashF, AltHashF, Allocator, Entry>::findIndexAlt(const K& key) const
{
    if (!pTable)
        return -1;
    uint64_t size = key.pStr->GetSize();
    uint64_t hashValue = String::BernsteinHashFunctionCIS(key.pStr->ToCStr(), size);
    return findIndexCore(key, hashValue & pTable->SizeMask);
}

template <class C, int Id, class HashF, class Node, class Entry>
class StringHashLH
{
public:
    bool GetCaseInsensitive(const String& key, GFx::ResourceHandle* pvalue) const;
    HashSetBase<Node, typename Node::NodeHashF, typename Node::NodeAltHashF, AllocatorLH<C, Id>, Entry> mHash;
};

template <class C, int Id, class HashF, class Node, class Entry>
bool StringHashLH<C, Id, HashF, Node, Entry>::GetCaseInsensitive(const String& key, GFx::ResourceHandle* pvalue) const
{
    String::NoCaseKey ikey = { &key };
    const Node* p = mHash.GetAlt(ikey);
    if (p)
    {
        if (pvalue)
            *pvalue = p->Second;
        return true;
    }
    return false;
}

typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> Node;
// src: PC_PDB_2019 0x1421f96a0
template bool StringHashLH<GFx::ResourceHandle, 2, String::NoCaseHashFunctor, Node, HashsetCachedNodeEntry<Node, Node::NodeHashF> >::GetCaseInsensitive(const String&, GFx::ResourceHandle*) const;

}
}   // namespace f4m_1421f96a0

// @f4 0x1421f9bc0
// Scaleform::GFx::MovieDefImpl::GetExportedResourceIdByName   gfx_moviedef.cpp:2415
namespace f4m_1421f9bd0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421f9bd0
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class T>
class AtomicValueBase
{
public:
    T  Value;
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
};
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform {
inline int __cdecl SFstrcmp(const char* dest, const char* src)
{
    return strcmp(dest, src);
}
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        char    Data[1];
    };
    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    bool        operator == (const String& str) const
    {
        return (SFstrcmp(GetData()->Data, str.GetData()->Data)== 0);
    }
    struct NoCaseHashFunctor
    {
    };
};
class StringLH : public String
{
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry>    SelfType;
    struct ConstIterator
    {
        const C*    operator -> () const
        {
            return &pHash->E(Index).Value;
        }
        void    operator ++ ()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask &&
                    pHash->E(Index).IsEmpty())
                {
                    Index++;
                }
            }
        }
        bool    operator == (const ConstIterator& it) const
        {
            if (IsEnd() && it.IsEnd())
            {
                return true;
            }
            else
            {
                return (pHash == it.pHash) && (Index == it.Index);
            }
        }
        bool    operator != (const ConstIterator& it) const
        {
            return ! (*this == it);
        }
        bool    IsEnd() const
        {
            return (pHash == 0) ||
                (pHash->pTable == 0) ||
                (Index > (SPInt)pHash->pTable->SizeMask);
        }
    public:
        ConstIterator(const SelfType* h, SPInt index)
            : pHash(h), Index(index)
        { }
    protected:
        const SelfType* pHash;
        SPInt           Index;
    };
    struct Iterator : public ConstIterator
    {
    public:
        Iterator(const SelfType* h, SPInt index)
            : ConstIterator(h, index)
        { }
    };
    Iterator    Begin()
    {
        if (pTable == 0)
            return Iterator(0, 0);
        UPInt  i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
        {
            i0++;
        }
        return Iterator(this, i0);
    }
    Iterator        End()           { return Iterator(0, 0); }
private:
    const Entry& E(UPInt index) const
    {
        return *(((Entry*) (pTable + 1)) + index);
    }
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    C   First;
    U   Second;
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    SPInt NextInChain;
    UPInt HashValue;
    C     Value;
    bool    IsEmpty() const            { return NextInChain == -2;  }
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
public:
    Container   mHash;
public:
    typedef typename Container::ConstIterator   ConstIterator;
    typedef typename Container::Iterator        Iterator;
    inline Iterator        Begin()              { return mHash.Begin(); }
    inline Iterator        End()                { return mHash.End(); }
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform { namespace Render {
class Cxform
{
};
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
    UInt32    Id;
public:
    enum IdTypeConstants
    {
        IdType_Bit_IndexMask    = 0x0000FFFFu,
        IdType_Bit_TypeMask     = 0x0FFF0000u,
        IdType_Bit_SWF          = 0x00000,
        IdType_Bit_Static       = 0x10000,
        IdType_Bit_Export       = 0x20000,
        IdType_Bit_GenMask      = 0x30000,
        IdType_Bit_TypeShift    = 18,
        InvalidId               = (1 << IdType_Bit_TypeShift) | IdType_Bit_SWF
    };
    inline explicit ResourceId()                              { Id = InvalidId; }
    class HashOp
    {
    };
};
class FileTypeConstants
{
public:
    enum FileFormatType
    {
        File_Unopened,
        File_Unknown,
        File_SWF,
        File_GFX,
        File_JPEG   = 10,
        File_PNG    = 11,
        File_GIF    = 12,
        File_TGA    = 13,
        File_DDS    = 14,
        File_HDR    = 15,
        File_BMP    = 16,
        File_DIB    = 17,
        File_PFM    = 18,
        File_TIFF   = 19,
        File_WAVE   = 20,
        File_PVR    = 21,
        File_ETC    = 22,
        File_SIF    = 23,
        File_GXT    = 24,
        File_GTX    = 25,
        File_GNF    = 26,
        File_KTX    = 27,
        File_NextAvail,
        File_DDSBC       = 65533,
        File_MultiFormat = 65534,
        File_Original  = 65535
    };
};
class ResourceKey
{
public:
    typedef void*   KeyHandle;
    class KeyInterface
    {
    };
protected:
    KeyInterface* pKeyInterface;
    KeyHandle     hKeyData;
};
class ResourceLibBase : public RefCountBase<ResourceLibBase, Stat_Default_Mem>
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
private:
    AtomicInt<SInt32>  RefCount;
    ResourceLibBase* pLib;
public:
    virtual ~Resource();
};
class ResourceReport
{
public:
    virtual ~ResourceReport() ;
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
    ResourceId        Id;
};
class TimelineDef : public CharacterDef
{
};
}}
namespace Scaleform { namespace GFx {
class ResourceHandle
{
};
}}
namespace Scaleform {
template<class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };
};
template<class U, int SID = Stat_Default_Mem,
         class HashF = String::NoCaseHashFunctor,
         class HashNode = StringLH_HashNode<U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class StringHashLH
{
};
}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class FileOpenerBase : public State
{
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
struct ExporterInfo
{
    FileTypeConstants::FileFormatType Format;
    const char*     pPrefix;
    const char*     pSWFName;
    UInt16          Version;
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform {
namespace GFx {
class ExporterInfoImpl
{
    ExporterInfo SI;
    String Prefix;
    String SWFName;
public:
    Array<UInt32> CodeOffsets;
};
struct MovieHeaderData
{
    int                 Version;
    RectF               FrameRect;
    float               FPS;
    unsigned            FrameCount;
    unsigned            SWFFlags;
    ExporterInfoImpl    mExporterInfo;
};
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
};
class LoaderImpl : public RefCountBase<LoaderImpl, Stat_Default_Mem>, public StateBag, public LogBase<LoaderImpl>
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class Context
{
};
}}}
namespace Scaleform { namespace Render {
class StateData
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
class ImportData
{
};
struct ResourceDataNode
{
};
struct FontDataUseNode
{
};
struct FrameBindData
{
};
class DataAllocator
{
    struct Block
    {
    };
    UByte*          pCurrent;
    UPInt           BytesLeft;
    Block*          pAllocations;
    MemoryHeap*     pHeap;
};
class LoadUpdateSync : public RefCountBase<LoadUpdateSync, StatMD_Other_Mem>
{
};
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
public:
    ResourceKey         mResourceKey;
    enum MovieDataType
    {
        MT_Empty,
        MT_Flash,
        MT_Image
    };
    MovieDataType       MovieType;
    struct DefBindingData
    {
        AtomicPtr<FrameBindData>    pFrameData;
        FrameBindData*              pFrameDataLast;
        AtomicPtr<ImportData>       pImports;
        ImportData*                 pImportsLast;
        AtomicPtr<FontDataUseNode>  pFonts;
        FontDataUseNode*            pFontsLast;
        AtomicPtr<ResourceDataNode> pResourceNodes;
        ResourceDataNode*           pResourceNodesLast;
    };
    enum MovieLoadState
    {
        LS_Uninitialized,
        LS_LoadingFrames,
        LS_LoadFinished,
        LS_LoadCanceled,
        LS_LoadError
    };
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, StatMD_Other_Mem>
    {
    protected:
        DataAllocator        TagMemAllocator;
        class PathAllocator* pPathAllocator;
    };
    typedef HashUncachedLH<
        ResourceId, ResourceHandle, ResourceId::HashOp>  ResourceHash;
    class LoadTaskData : public LoadTaskDataBase
    {
        friend class MovieDefImpl;
        Ptr<MemoryHeap>     pImageHeap;
        StringLH            FileURL;
        MovieHeaderData     Header;
        unsigned            FileAttributes;
        UByte*              pMetadata;
        unsigned            MetadataSize;
        MovieLoadState      LoadState;
        unsigned            LoadingFrame;
        bool       LoadingCanceled;
        unsigned            TagCount;
        Ptr<LoadUpdateSync> pFrameUpdate;
        DefBindingData      BindData;
        unsigned            ResIndexCounter;
        mutable Lock        ResourceLock;
        Ptr<MovieDef>       pExtMovieDef;
        ResourceHash        Resources;
        StringHashLH<ResourceHandle>                                Exports;
        HashLH<ResourceId, StringLH, FixedSizeHash<ResourceId> >    InvExports;
    public:
        struct ResourceLocker
        {
            const LoadTaskData *pLoadData;
            ResourceLocker(const LoadTaskData* ploadData)
            {
                pLoadData = 0;
                if (ploadData->LoadState < LS_LoadFinished)
                {
                    pLoadData = ploadData;
                    pLoadData->ResourceLock.DoLock();
                }
            }
            ~ResourceLocker()
            {
                if (pLoadData)
                    pLoadData->ResourceLock.Unlock();
            }
        };
    };
    Ptr<LoadTaskData>  pData;
};
class  MovieDefBindStates : public RefCountBase<MovieDefBindStates, Stat_Default_Mem>
{
};
class MovieDefImpl : public MovieDef
{
public:
    Ptr<StateBagImpl>       pStateBag;
    Ptr<LoaderImpl>         pLoaderImpl;
    Ptr<MovieDefBindStates> pBindStates;
    class BindTaskData : public RefCountBase<BindTaskData, Stat_Default_Mem>
    {
        MemoryHeap*                 pHeap;
        Ptr<MovieDataDef>           pDataDef;
    public:
        MovieDataDef*       GetDataDef() const { return pDataDef; }
    };
    Ptr<BindTaskData>  pBindData;
    MovieDataDef*       GetDataDef() const          { return pBindData->GetDataDef(); }
    ResourceId              GetExportedResourceIdByName(const String& name) const;
};
}}
namespace Scaleform { namespace GFx {
ResourceId MovieDefImpl::GetExportedResourceIdByName(const String& name) const
{
    typedef HashLH<ResourceId, StringLH, FixedSizeHash<ResourceId> > THASH;
    MovieDataDef::LoadTaskData::ResourceLocker lock(GetDataDef()->pData);
    THASH::ConstIterator it = GetDataDef()->pData->InvExports.Begin();
    for(; it != GetDataDef()->pData->InvExports.End(); ++it)
    {
        if (it->Second == name)
            return it->First;
    }
    return ResourceId();
}
}}
}   // namespace f4m_1421f9bd0

// @f4 0x1421f9d60
// Scaleform::GFx::MovieDefImpl::GetExporterInfo   gfx_moviedef.h:1480
namespace f4m_1421f9d70 {
int * GFx_MovieDefImpl_GetExporterInfo(int64_t argument1)
{
  int *value1;

  value1 = (int *)(*(int64_t *)(*(int64_t *)(*(int64_t *)(argument1 + 0x38) + 0x18) + 0x40) + 0x80)
  ;
  if (*value1 == 0) {
    value1 = (int *)0x0;
  }
  return value1;
}
}   // namespace f4m_1421f9d70

// @f4 0x1421f9d80
// Scaleform::GFx::MovieDefImpl::GetFileAttributesA   gfx_moviedef.h:1491
namespace f4m_1421f9d90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x40];
    Object4* m40; // +0x40
};

struct Object4
{
    uint8_t pad0[0xd0];
    int md0; // +0xd0
};


int GFx_MovieDefImpl_GetFileAttributesA(Object* apArg1)
{
    return apArg1->m38->m18->m40->md0;
}
}   // namespace f4m_1421f9d90

// @f4 0x1421f9da0
// Scaleform::GFx::GFxMovieDataDefFileKeyInterface::GetFileURL   gfx_moviedef.cpp:1137
namespace f4m_1421f9db0 {
// src: PC_PDB_2019 0x1421f9db0

namespace Scaleform
{
namespace GFx
{

// The key's stored file data: the URL is kept as a tagged offset at +0x10,
// whose low two bits are flags.
struct MovieDataFileKeyData
{
    unsigned char m_reserved00[0x10];
    uintptr_t     m_urlOffset;   // 0x10
};

// Inherits its vtable from ResourceKey::KeyInterface.
class GFxMovieDataDefFileKeyInterface
{
public:
    virtual const char* GetFileURL(void* hdata) const;
};

const char* GFxMovieDataDefFileKeyInterface::GetFileURL(void* hdata) const
{
    const MovieDataFileKeyData* pData = (const MovieDataFileKeyData*)hdata;
    return (const char*)((pData->m_urlOffset & ~(uintptr_t)3) + 0xc);
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421f9db0

// @f4 0x1421f9db0
// Scaleform::GFx::ResourceKey::KeyInterface::GetFileURL   gfx_resource.h:275
namespace f4m_1421f9dc0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int ResourceKey_KeyInterface_GetFileURL();
};

int BGSActionData::ResourceKey_KeyInterface_GetFileURL() {
    return 0;
}
}   // namespace f4m_1421f9dc0

// @f4 0x1421f9dc0
// Scaleform::GFx::MovieDefImpl::GetFileURL   gfx_moviedef.h:1457
namespace f4m_1421f9dd0 {
// src: PC_PDB_2019 0x1421f9dd0

namespace Scaleform
{
namespace GFx
{
class MovieDefImpl
{
public:
    virtual const char* GetFileURL() const;
};
}
}

// The URL is a string handle reached through the movie's file objects; the
// character data starts after the handle's header. The class layout is not part
// of the shared headers.
const char* Scaleform::GFx::MovieDefImpl::GetFileURL() const
{
    unsigned long long handle = *(const unsigned long long*)((const char*)this + 0x38);
    handle = *(const unsigned long long*)((const char*)handle + 0x18);
    handle = *(const unsigned long long*)((const char*)handle + 0x40);
    handle = *(const unsigned long long*)((const char*)handle + 0x48);
    return (const char*)(handle & ~(unsigned long long)3) + 0xc;
}
}   // namespace f4m_1421f9dd0

// @f4 0x1421f9de0
// Scaleform::GFx::ConstShapeNoStyles::GetFillStyle   gfx_shapeswf.h:172
namespace f4m_1421f9df0 {
// Empty stub: returns immediately without touching any state.
void GFx_ConstShapeNoStyles_GetFillStyle() {
}
}   // namespace f4m_1421f9df0

// @f4 0x1421f9df0
// Scaleform::GFx::ConstShapeNoStyles::GetFillStyleCount   gfx_shapeswf.h:167
namespace f4m_1421f9e00 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int GFx_ConstShapeNoStyles_GetFillStyleCount();
};

int BGSActionData::GFx_ConstShapeNoStyles_GetFillStyleCount() {
    return 0;
}
}   // namespace f4m_1421f9e00

// @f4 0x1421f9e00
// Scaleform::GFx::MovieDataDef::LoadTaskData::GetFirstFont   gfx_moviedef.h:731
namespace f4m_1421f9e10 {
struct Object;

struct Object
{
    uint8_t pad0[0x120];
    void* m120; // +0x120
};


void* MovieDataDef_LoadTaskData_GetFirstFont(Object* apArg1)
{
    return apArg1->m120;
}
}   // namespace f4m_1421f9e10

// @f4 0x1421f9e10
// Scaleform::GFx::MovieDataDef::GetFirstFont   gfx_moviedef.h:908
namespace f4m_1421f9e20 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x120];
    void* m120; // +0x120
};


void* GFx_MovieDataDef_GetFirstFont(Object* apArg1)
{
    return apArg1->m40->m120;
}
}   // namespace f4m_1421f9e20

// @f4 0x1421f9e20
// Scaleform::GFx::MovieDataDef::LoadTaskData::GetFirstFrameBindData   gfx_moviedef.h:730
namespace f4m_1421f9e30 {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
};


void* MovieDataDef_LoadTaskData_GetFirstFrameBindData(Object* apArg1)
{
    return apArg1->m100;
}
}   // namespace f4m_1421f9e30

// @f4 0x1421f9e30
// Scaleform::GFx::MovieDataDef::LoadTaskData::GetFirstImport   gfx_moviedef.h:732
namespace f4m_1421f9e40 {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    void* m110; // +0x110
};


void* MovieDataDef_LoadTaskData_GetFirstImport(Object* apArg1)
{
    return apArg1->m110;
}
}   // namespace f4m_1421f9e40

// @f4 0x1421f9e40
// Scaleform::GFx::MovieDataDef::GetFirstImport   gfx_moviedef.h:909
namespace f4m_1421f9e50 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x110];
    void* m110; // +0x110
};


void* GFx_MovieDataDef_GetFirstImport(Object* apArg1)
{
    return apArg1->m40->m110;
}
}   // namespace f4m_1421f9e50

// @f4 0x1421f9e50
// Scaleform::GFx::GFxPlaceObjectUnpacked::GetFlags   gfx_moviedef.h:1803
namespace f4m_1421f9e60 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x72];
    unsigned short m72; // +0x72
};

struct Object2
{
    unsigned short m0; // +0x0
};


Object2* GFx_GFxPlaceObjectUnpacked_GetFlags(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m72;
    return apArg2;
}
}   // namespace f4m_1421f9e60

// @f4 0x1421f9e60
// Scaleform::GFx::MovieDataDef::LoadTaskData::GetFontData   gfx_moviedef.cpp:845
namespace f4m_1421f9e70 {
// src: PC_PDB_2019 0x1421f9e70
namespace Scaleform {
namespace Render { struct Font { char unk00[56]; }; }
namespace GFx { struct ResourceId { volatile unsigned long Id; }; }
}
struct FontNode {
    unsigned long Id;
    unsigned int unk04;
    Scaleform::Render::Font* pFont;
    void* unk10;
    FontNode* pNext;
};
struct LoadTaskDataStandIn { char unk00[0x120]; FontNode* pResources; };
Scaleform::Render::Font* MovieDataDef_LoadTaskData_GetFontData(LoadTaskDataStandIn* pThis, const Scaleform::GFx::ResourceId* __restrict rid)
{
    FontNode* p = pThis->pResources;
    while (p) {
        if (p->Id == rid->Id)
            return p->pFont;
        p = p->pNext;
    }
    return 0;
}
}   // namespace f4m_1421f9e70

// @f4 0x1421f9e90
// Scaleform::GFx::LoadStates::GetFontPackParams   gfx_moviedef.h:1124
namespace f4m_1421f9ea0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};


void* GFx_LoadStates_GetFontPackParams(Object* apArg1)
{
    return apArg1->m10->m38;
}
}   // namespace f4m_1421f9ea0

// @f4 0x1421fa3e0
// Scaleform::GFx::MovieDataDef::GetFrameCount   gfx_moviedef.h:866
namespace f4m_1421fa3f0 {
namespace Scaleform {

template <class C> class Ptr
{
public:
    C* pObject;
    C* operator->() const { return pObject; }
};

namespace GFx {

class MovieDataDef
{
public:
    // Load-time data shared by the movie definition; only the frame count is used here.
    class LoadTaskData
    {
    public:
        char         Unknown00[0x74];
        unsigned int FrameCount;     // offset 0x74
    };

    virtual ~MovieDataDef();
    virtual unsigned int GetFrameCount() const;

    char              Unknown08[0x38];
    Ptr<LoadTaskData> pData;         // offset 0x40
};

// src: PC_PDB_2019 0x1421fa3f0
// The frame count is read from the shared load data.
unsigned int MovieDataDef::GetFrameCount() const
{
    return pData->FrameCount;
}

} }
}   // namespace f4m_1421fa3f0

// @f4 0x1421fa3f0
// Scaleform::GFx::MovieDefImpl::GetFrameCount   gfx_moviedef.h:1450
namespace f4m_1421fa400 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
};


void GFx_MovieDefImpl_GetFrameCount(Object* apArg1)
{
    apArg1->m38->m18->vf10();
}
}   // namespace f4m_1421fa400

// @f4 0x1421fa490
// Scaleform::GFx::MovieDataDef::GetFrameLabel   gfx_moviedef.h:888
namespace f4m_1421fa4a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

void MovieDataDef_LoadTaskData_GetFrameLabel(void*);

void GFx_MovieDataDef_GetFrameLabel(Object* apArg1)
{
    MovieDataDef_LoadTaskData_GetFrameLabel(apArg1->m40);
}
}   // namespace f4m_1421fa4a0

// @f4 0x1421fa630
// Scaleform::GFx::MovieDataDef::GetFrameLabels   gfx_moviedef.h:893
namespace f4m_1421fa640 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

void MovieDataDef_LoadTaskData_GetFrameLabels(void*);

void GFx_MovieDataDef_GetFrameLabels(Object* apArg1)
{
    MovieDataDef_LoadTaskData_GetFrameLabels(apArg1->m40);
}
}   // namespace f4m_1421fa640

// @f4 0x1421fa640
// Scaleform::GFx::MovieDataDef::GetFrameRate   gfx_moviedef.h:852
namespace f4m_1421fa650 {
struct Inner_1421fa650
{
    uint8_t unk00[0x70];
    float value;                 
};

struct Outer_1421fa650
{
    uint8_t unk00[0x40];
    Inner_1421fa650* inner;      
};

float GFx_MovieDataDef_GetFrameRate(Outer_1421fa650* obj)
{
    return obj->inner->value;
}
}   // namespace f4m_1421fa650

// @f4 0x1421fa650
// Scaleform::GFx::MovieDefImpl::GetFrameRate   gfx_moviedef.h:1451
namespace f4m_1421fa660 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct FrameRateSource
{
    uint8_t unknown000[0x70];
    float frameRate;
};

struct MovieDefData
{
    uint8_t unknown000[0x40];
    FrameRateSource* source;
};

struct FrameRateHolder
{
    uint8_t unknown000[0x18];
    MovieDefData* data;
};

struct MovieDefImpl
{
    uint8_t unknown000[0x38];
    FrameRateHolder* holder;
};

float GFx_MovieDefImpl_GetFrameRate(const MovieDefImpl* object)
{
    FrameRateHolder* holder = object->holder;
    MovieDefData* data = holder->data;
    FrameRateSource* source = data->source;
    return source->frameRate;
}
}   // namespace f4m_1421fa660

// @f4 0x1421fa670
// Scaleform::GFx::MovieDataDef::GetFrameRect   gfx_moviedef.h:854
namespace f4m_1421fa680 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    int8_t pad0[0x40];
    Object2* m40; // +0x40
    Object3* GFx_MovieDataDef_GetFrameRect(Object3* __restrict apArg2);
};

struct Object2
{
    char pad0[0x60];
    float m60; // +0x60
    float m64; // +0x64
    float m68; // +0x68
    float m6c; // +0x6c
};

struct Object3
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
    float mc; // +0xc
};


Object3* Object::GFx_MovieDataDef_GetFrameRect(Object3* __restrict apArg2)
{
    Object2* __restrict value = this->m40;
    apArg2->m0 = this->m40->m60 * 0.05f;
    float value3 = value->m64;
    apArg2->m4 = 0.05f * value3;
    apArg2->m8 = (this->m40->m68 * 0.05f);
    auto t1 = value->m6c;
    apArg2->mc = t1 * 0.05f;
    return apArg2;
}
}   // namespace f4m_1421fa680

// @f4 0x1421fa6c0
// Scaleform::GFx::MovieDefImpl::GetFrameRect   gfx_moviedef.h:1452
namespace f4m_1421fa6d0 {
// virtual Scaleform::Render::Rect<float> Scaleform::GFx::MovieDefImpl::GetFrameRect() const
// src: PC_PDB_2019 0x1421fa6d0
namespace Scaleform {
namespace Render {
template <class T> class Rect
{
public:
    T x1, y1, x2, y2;
    Rect(T left, T top, T right, T bottom) : x1(left), y1(top), x2(right), y2(bottom) {}
};
}
namespace GFx {

inline float TwipsToPixels(float x) { return x * 0.05f; }
inline Render::Rect<float> TwipsToPixels(const Render::Rect<float>& r)
{
    return Render::Rect<float>(TwipsToPixels(r.x1), TwipsToPixels(r.y1), TwipsToPixels(r.x2), TwipsToPixels(r.y2));
}

class MovieDataDef
{
public:
    char pad[0x60];
    Render::Rect<float> FrameRect;
};

class MovieDataDefHolder
{
public:
    char pad[0x40];
    MovieDataDef* pData;
    const Render::Rect<float>& GetFrameRect() const { return pData->FrameRect; }
};

class BindData
{
public:
    char pad[0x18];
    MovieDataDefHolder* pDataDef;
};

class MovieDefImpl
{
public:
    virtual Render::Rect<float> GetFrameRect() const;
    char pad[0x30];
    BindData* pBindData;
};

// src: PC_PDB_2019 0x1421fa6d0
Render::Rect<float> MovieDefImpl::GetFrameRect() const
{
    return TwipsToPixels(pBindData->pDataDef->GetFrameRect());
}

}}
}   // namespace f4m_1421fa6d0

// @f4 0x1421fa710
// Scaleform::HashNode<Scaleform::Render::ShapeMeshProvider *,Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>,Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider *> >::GetHash   sf_hash.h:1160
namespace f4m_1421fa720 {
int64_t Scaleform_HashNode_GetHash(int64_t argument1)
{
  int64_t value1;
  int64_t value2;
  int64_t value3;

  value2 = 0x1505;
  value3 = 8;
  do {
    value1 = value3 + -1;
    value3 = value3 + -1;
    value2 = value2 * 0x1003f + (uint64_t)*(uint8_t *)(value1 + argument1);
  } while (value3 != 0);
  return value2;
}
}   // namespace f4m_1421fa720

// @f4 0x1421fa740
// Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourceHandle,Scaleform::GFx::ResourceId::HashOp>::GetHash   sf_hash.h:1160
namespace f4m_1421fa750 {
uint64_t Scaleform_HashNode_GetHash_2(uint32_t* value)
{
    uint32_t v = *value;
    return (uint64_t)v ^ ((uint64_t)v >> 8);
}
}   // namespace f4m_1421fa750

// @f4 0x1421fa750
// Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::StringLH,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >::GetHash   sf_hash.h:1160
namespace f4m_1421fa760 {
int64_t Scaleform_HashNode_GetHash_3(int64_t argument1)
{
  int64_t value1;
  int64_t value2;
  int64_t value3;

  value2 = 0x1505;
  value3 = 4;
  do {
    value1 = value3 + -1;
    value3 = value3 + -1;
    value2 = value2 * 0x1003f + (uint64_t)*(uint8_t *)(value1 + argument1);
  } while (value3 != 0);
  return value2;
}
}   // namespace f4m_1421fa760

// @f4 0x1421fa780
// Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>::GetHash   sf_hash.h:1160
namespace f4m_1421fa790 {
// src: PC_PDB_2019 0x1421fa790
namespace Scaleform
{

class String
{
public:
    static unsigned __int64 BernsteinHashFunctionCIS(void const* pdataIn, unsigned __int64 size,
                                                     unsigned __int64 seed);
};

// The header a tagged string pointer points at: the length word's top field is
// a flag, and the characters follow the header.
struct StringHeader
{
    unsigned __int64 m_lengthAndFlags; // 0x00
    unsigned int m_flags;              // 0x08
    char m_chars[1];                   // 0x0c
};

class StringLH_HashNode
{
public:
    unsigned __int64 GetHash() const;

private:
    char const* m_pData; // 0x00: pointer with the low bits tagged
};

// Hashes the node's string with the case-insensitive Bernstein function.
unsigned __int64 StringLH_HashNode::GetHash() const
{
    StringHeader const* pHeader = reinterpret_cast<StringHeader const*>(
        reinterpret_cast<uintptr_t>(m_pData) & ~static_cast<uintptr_t>(3));
    return String::BernsteinHashFunctionCIS(pHeader->m_chars,
                                            pHeader->m_lengthAndFlags & 0x7FFFFFFFFFFFFFFFULL, 5381);
}

} // namespace Scaleform
}   // namespace f4m_1421fa790

// @f4 0x1421fa7b0
// Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>::GetHash   sf_stringhash.h:150
namespace f4m_1421fa7c0 {
// src: PC_PDB_2019 0x1421fa7c0
namespace Scaleform
{

class String
{
public:
    static unsigned __int64 BernsteinHashFunctionCIS(void const* pdataIn, unsigned __int64 size,
                                                     unsigned __int64 seed);
};

// The header a tagged string pointer points at: the length word's top field is
// a flag, and the characters follow the header.
struct StringHeader
{
    unsigned __int64 m_lengthAndFlags; // 0x00
    unsigned int m_flags;              // 0x08
    char m_chars[1];                   // 0x0c
};

class StringLH_HashNode
{
public:
    unsigned __int64 Scaleform_StringLH_HashNode_GetHash() const;

private:
    char const* m_pData; // 0x00: pointer with the low bits tagged
};

// Hashes the node's string with the case-insensitive Bernstein function.
unsigned __int64 StringLH_HashNode::Scaleform_StringLH_HashNode_GetHash() const
{
    StringHeader const* pHeader = reinterpret_cast<StringHeader const*>(
        reinterpret_cast<uintptr_t>(m_pData) & ~static_cast<uintptr_t>(3));
    return String::BernsteinHashFunctionCIS(pHeader->m_chars,
                                            pHeader->m_lengthAndFlags & 0x7FFFFFFFFFFFFFFFULL, 5381);
}

} // namespace Scaleform
}   // namespace f4m_1421fa7c0

// @f4 0x1421fa7e0
// Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>::GetHash   sf_stringhash.h:150
namespace f4m_1421fa7f0 {
// src: PC_PDB_2019 0x1421fa7f0
namespace Scaleform
{

class String
{
public:
    static unsigned __int64 BernsteinHashFunctionCIS(void const* pdataIn, unsigned __int64 size,
                                                     unsigned __int64 seed);
};

// The header a tagged string pointer points at: the length word's top field is
// a flag, and the characters follow the header.
struct StringHeader
{
    unsigned __int64 m_lengthAndFlags; // 0x00
    unsigned int m_flags;              // 0x08
    char m_chars[1];                   // 0x0c
};

class StringLH_HashNode
{
public:
    unsigned __int64 Scaleform_StringLH_HashNode_GetHash_2() const;

private:
    char const* m_pData; // 0x00: pointer with the low bits tagged
};

// Hashes the node's string with the case-insensitive Bernstein function.
unsigned __int64 StringLH_HashNode::Scaleform_StringLH_HashNode_GetHash_2() const
{
    StringHeader const* pHeader = reinterpret_cast<StringHeader const*>(
        reinterpret_cast<uintptr_t>(m_pData) & ~static_cast<uintptr_t>(3));
    return String::BernsteinHashFunctionCIS(pHeader->m_chars,
                                            pHeader->m_lengthAndFlags & 0x7FFFFFFFFFFFFFFFULL, 5381);
}

} // namespace Scaleform
}   // namespace f4m_1421fa7f0

// @f4 0x1421fa810
// Scaleform::HashNode<Scaleform::Render::ShapeMeshProvider *,Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>,Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider *> >::NodeRef::GetHash   sf_hash.h:1141
namespace f4m_1421fa820 {
namespace Scaleform {
namespace GFx {
struct ResourceId {
    uint8_t data[8];
};
}
struct StringLH;
template<class T> struct FixedSizeHash;
template<class A, class B, class C> struct HashNode {
    struct NodeRef {
        const A* pFirst;
        const B* pSecond;
        unsigned __int64 GetHash() const;
    };
};
}

unsigned __int64 Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::StringLH,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >::NodeRef::GetHash() const
{
    int64_t index;
    uint64_t hash;
    index = 8;
    hash = 0x1505u;
    do {
        --index;
        hash = 0x1003f * hash + (((const uint8_t*)pFirst)[index]);
    } while (index);
    return hash;
}
}   // namespace f4m_1421fa820

// @f4 0x1421fa840
// Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourceHandle,Scaleform::GFx::ResourceId::HashOp>::NodeRef::GetHash   sf_hash.h:1141
namespace f4m_1421fa850 {
uint64_t HashNode_NodeRef_GetHash(uint32_t** handle)
{
    uint32_t value = **handle;
    return (value >> 8) ^ value;
}
}   // namespace f4m_1421fa850

// @f4 0x1421fa850
// Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::StringLH,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >::NodeRef::GetHash   sf_hash.h:1141
namespace f4m_1421fa860 {
struct StringStub
{
    const char* m_data;
};

// djb2-style hash over the four bytes of a string field (multiplier 0x1003f, seed 0x1505).
unsigned __int64 HashNode_NodeRef_GetHash_2(const StringStub& str)
{
    unsigned __int64 length = 4;
    unsigned __int64 hash = 0x1505;
    const char* data = str.m_data;
    do
    {
        --length;
        unsigned char ch = data[length];
        hash = hash * 0x1003f + ch;
    } while (length);
    return hash;
}
}   // namespace f4m_1421fa860

// @f4 0x1421fa880
// Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>::NodeRef::GetHash   sf_hash.h:1141
namespace f4m_1421fa890 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef long             SInt32;

    class String
    {
    public:
        // Set when GetLength() == GetSize() for this string.
        static const UPInt Flag_LengthIsSize = (UPInt)1 << (sizeof(UPInt) * 8 - 1);

        enum HeapType
        {
            HT_Global  = 0,
            HT_Local   = 1,
            HT_Dynamic = 2,
            HT_Mask    = 3
        };

        struct DataDesc
        {
            UPInt           Size;
            volatile SInt32 RefCount;
            char            Data[1];

            UPInt GetSize() const { return Size & ~(UPInt)String::Flag_LengthIsSize; }
        };

        // The heap type of the string lives in the low bits of the data pointer.
        union
        {
            DataDesc* pData;
            UPInt     HeapTypeBits;
        };

        DataDesc* GetData() const
        {
            union
            {
                DataDesc* pData;
                UPInt     HeapTypeBits;
            } desc;

            desc.pData = pData;
            desc.HeapTypeBits &= ~(UPInt)HT_Mask;
            return desc.pData;
        }

        const char* ToCStr() const  { return GetData()->Data; }
        UPInt       GetSize() const { return GetData()->GetSize(); }

        static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);

        struct NoCaseHashFunctor
        {
            UPInt operator()(const String& data) const
            {
                UPInt size = data.GetSize();
                return String::BernsteinHashFunctionCIS((const char*)data.ToCStr(), size);
            }
        };
    };

    template <class C, class U, class HashF>
    struct HashNode
    {
        typedef HashNode<C, U, HashF> SelfType;

        C First;
        U Second;

        struct NodeRef
        {
            const C* pFirst;
            const U* pSecond;

            NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) { }
            NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) { }

            // src: PC_PDB_2019 0x1421fa890
            UPInt GetHash() const { return HashF()(*pFirst); }
        };
    };

    template struct HashNode<String, bool, String::NoCaseHashFunctor>::NodeRef;
}
}   // namespace f4m_1421fa890

// @f4 0x1421fa8b0
// Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>::NodeRef::GetHash   sf_stringhash.h:131
namespace f4m_1421fa8c0 {
struct StringData_1421fa8c0 {
    volatile uint64_t info;
    uint16_t unk08;
    uint16_t unk08_hi;
    char text[0x1];
};

struct TaggedString_1421fa8c0 {
    volatile int64_t tagged;
    TaggedString_1421fa8c0(const TaggedString_1421fa8c0& rhs_) { tagged = rhs_.tagged; }
    TaggedString_1421fa8c0() {}
};

struct StringHolder_1421fa8c0 {
    TaggedString_1421fa8c0* value;
    uint64_t StringLH_HashNode_NodeRef_GetHash();
    __forceinline StringHolder_1421fa8c0& operator=(const StringHolder_1421fa8c0& rhs_) { value = rhs_.value; return *this; }
};

extern "C" uint64_t Scaleform_String_BernsteinHashFunctionCIS(const char* text, uint64_t info, int);

template<class T> inline T QLoad(const T& v) { return v; }

uint64_t StringHolder_1421fa8c0::StringLH_HashNode_NodeRef_GetHash()
{
    TaggedString_1421fa8c0* tagged;
    tagged = (&this->value)[0];
    union { StringData_1421fa8c0* data; unsigned char pad_1[8]; }; data = (StringData_1421fa8c0*)((QLoad(tagged->tagged)) & ~3ULL);
    return (uint64_t)(Scaleform_String_BernsteinHashFunctionCIS((&data->text)[0], (((&data->info))[0]) & 0x7fffffffffffffffULL, 0x1505));
}
}   // namespace f4m_1421fa8c0

// @f4 0x1421fa8e0
// Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>::NodeRef::GetHash   sf_stringhash.h:131
namespace f4m_1421fa8f0 {
struct StringData_1421fa8c0 {
    volatile uint64_t info;
    uint16_t unk08;
    uint16_t unk08_hi;
    char text[0x1];
};

struct TaggedString_1421fa8c0 {
    volatile int64_t tagged;
    TaggedString_1421fa8c0(const TaggedString_1421fa8c0& rhs_) { tagged = rhs_.tagged; }
    TaggedString_1421fa8c0() {}
};

struct StringHolder_1421fa8c0 {
    TaggedString_1421fa8c0* value;
    uint64_t StringLH_HashNode_NodeRef_GetHash_2();
    __forceinline StringHolder_1421fa8c0& operator=(const StringHolder_1421fa8c0& rhs_) { value = rhs_.value; return *this; }
};

extern "C" uint64_t Scaleform_String_BernsteinHashFunctionCIS(const char* text, uint64_t info, int);

template<class T> inline T QLoad(const T& v) { return v; }

uint64_t StringHolder_1421fa8c0::StringLH_HashNode_NodeRef_GetHash_2()
{
    TaggedString_1421fa8c0* tagged;
    tagged = (&this->value)[0];
    union { StringData_1421fa8c0* data; unsigned char pad_1[8]; }; data = (StringData_1421fa8c0*)((QLoad(tagged->tagged)) & ~3ULL);
    return (uint64_t)(Scaleform_String_BernsteinHashFunctionCIS((&data->text)[0], (((&data->info))[0]) & 0x7fffffffffffffffULL, 0x1505));
}
}   // namespace f4m_1421fa8f0

// @f4 0x1421fa910
// Scaleform::GFx::GFxMovieDataDefFileKeyData::GetHashCode   gfx_moviedef.cpp:1090
namespace f4m_1421fa920 {
struct HashState_1421fa920
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t dataPtr;   
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

uint64_t Scaleform_String_BernsteinHashFunction(const void* data, uint64_t length, uint32_t seed);

uint64_t GFx_GFxMovieDataDefFileKeyData_GetHashCode(HashState_1421fa920* state)
{
    uint64_t ptr = state->dataPtr & ~(uint64_t)3;
    uint64_t length = *(uint64_t*)ptr & 0x7fffffffffffffffULL;
    uint64_t hash = Scaleform_String_BernsteinHashFunction((const void*)(ptr + 0xc), length, 0x1505);

    uint64_t h = state->unk18;
    h ^= state->unk28;
    h >>= 7;
    h ^= state->unk20;
    h ^= state->unk18;
    h ^= state->unk28;
    h ^= hash;
    return h;
}
}   // namespace f4m_1421fa920

// @f4 0x1421fa970
// Scaleform::GFx::GFxMovieDataDefFileKeyInterface::GetHashCode   gfx_moviedef.cpp:1123
namespace f4m_1421fa980 {
struct HashSource_1421fa980
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

uint64_t Scaleform_String_BernsteinHashFunction(const void* data, uint64_t length, uint32_t seed);

uint64_t GFx_GFxMovieDataDefFileKeyInterface_GetHashCode(void* unused, HashSource_1421fa980* source)
{
    uint64_t* block = (uint64_t*)(source->unk10 & 0xfffffffffffffffcULL);
    uint64_t length = *block & 0x7fffffffffffffffULL;
    const void* data = (const uint8_t*)block + 0xc;

    uint64_t hash = Scaleform_String_BernsteinHashFunction(data, length, 0x1505);

    uint64_t result = source->unk18 ^ source->unk28;
    result >>= 7;
    result ^= source->unk20;
    result ^= source->unk18;
    result ^= source->unk28;
    result ^= hash;
    return result;
}
}   // namespace f4m_1421fa980

// @f4 0x1421fa9d0
// Scaleform::GFx::GFxMovieDefImplKey::GetHashCode   gfx_moviedef.cpp:2277
namespace f4m_1421fa9e0 {
uint64_t GFx_GFxMovieDefImplKey_GetHashCode(int64_t argument1)
{
  int64_t value1;

  value1 = *(int64_t *)(argument1 + 0x18);
  return *(uint64_t *)(argument1 + 0x10) ^
         ((*(uint64_t *)(argument1 + 0x10) ^ *(uint64_t *)(value1 + 0x10) ^
          *(uint64_t *)(value1 + 0x18) ^ *(uint64_t *)(value1 + 0x20) ^ *(uint64_t *)(value1 + 0x30)
          ^ *(uint64_t *)(value1 + 0x38) ^ *(uint64_t *)(value1 + 0x40) ^
         *(uint64_t *)(value1 + 0x48)) >> 7) ^ *(uint64_t *)(value1 + 0x10) ^
         *(uint64_t *)(value1 + 0x18) ^ *(uint64_t *)(value1 + 0x20) ^ *(uint64_t *)(value1 + 0x30)
         ^ *(uint64_t *)(value1 + 0x38) ^ *(uint64_t *)(value1 + 0x40) ^
         *(uint64_t *)(value1 + 0x48);
}
}   // namespace f4m_1421fa9e0

// @f4 0x1421faa40
// Scaleform::GFx::GFxMovieDefImplKeyInterface::GetHashCode   gfx_moviedef.cpp:2308
namespace f4m_1421faa50 {
uint64_t GFx_GFxMovieDefImplKeyInterface_GetHashCode(uint64_t argument1,int64_t argument2)
{
  int64_t value1;

  value1 = *(int64_t *)(argument2 + 0x18);
  return *(uint64_t *)(argument2 + 0x10) ^
         ((*(uint64_t *)(argument2 + 0x10) ^ *(uint64_t *)(value1 + 0x10) ^
          *(uint64_t *)(value1 + 0x18) ^ *(uint64_t *)(value1 + 0x20) ^ *(uint64_t *)(value1 + 0x30)
          ^ *(uint64_t *)(value1 + 0x38) ^ *(uint64_t *)(value1 + 0x40) ^
         *(uint64_t *)(value1 + 0x48)) >> 7) ^ *(uint64_t *)(value1 + 0x10) ^
         *(uint64_t *)(value1 + 0x18) ^ *(uint64_t *)(value1 + 0x20) ^ *(uint64_t *)(value1 + 0x30)
         ^ *(uint64_t *)(value1 + 0x38) ^ *(uint64_t *)(value1 + 0x40) ^
         *(uint64_t *)(value1 + 0x48);
}
}   // namespace f4m_1421faa50

// @f4 0x1421fab20
// Scaleform::GFx::MovieDefImpl::GetHeight   gfx_moviedef.h:1454
namespace f4m_1421fab30 {
struct Inner_1421fab30
{
    char pad00[0x64];
    float low;      
    char pad68[4];
    float high;     
};

struct Middle_1421fab30
{
    char pad00[0x40];
    Inner_1421fab30* inner;
};

struct Outer_1421fab30
{
    char pad00[0x18];
    Middle_1421fab30* middle;
};

struct Root_1421fab30
{
    char pad00[0x38];
    Outer_1421fab30* outer;
};

extern float DAT_142c54428;

float GFx_MovieDefImpl_GetHeight(Root_1421fab30* root)
{
    Inner_1421fab30* inner = root->outer->middle->inner;
    return ceilf((inner->high - inner->low) * DAT_142c54428);
}
}   // namespace f4m_1421fab30

// @f4 0x1421fab50
// Scaleform::GFx::MovieDataDef::LoadTaskData::GetImageHeap   gfx_moviedef.cpp:474
namespace f4m_1421fab60 {
namespace Scaleform {
class MemoryHeap {
public:
    struct HeapDesc {
        unsigned Flags;
        size_t MinAlign, Granularity, Reserve, Threshold, Limit, HeapId;
        void* Arena;
        HeapDesc() { Arena=0; Flags=4; MinAlign=32; Granularity=4096; Reserve=0; Threshold=~size_t(0); Limit=0; HeapId=5; }
    };
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&);
    virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Release();
};
namespace GFx { class MovieDataDef { public: class LoadTaskData {
    char loadState[0x38];
    MemoryHeap* pHeap;
    MemoryHeap* pImageHeap;
public:
    MemoryHeap* GetImageHeap();
}; };
// src: PC_PDB_2019 0x1421fab60
MemoryHeap* MovieDataDef::LoadTaskData::GetImageHeap() {
    if (!pImageHeap) {
        MemoryHeap::HeapDesc desc;
        MemoryHeap* heap = pHeap->CreateHeap("_Images", desc);
        if (pImageHeap) pImageHeap->Release();
        pImageHeap = heap;
    }
    return pImageHeap;
}
} }
}   // namespace f4m_1421fab60

// @f4 0x1421fabf0
// Scaleform::GFx::MovieDefImpl::GetImageHeap   gfx_moviedef.h:1429
namespace f4m_1421fac00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

void MovieDataDef_LoadTaskData_GetImageHeap(void*);

void GFx_MovieDefImpl_GetImageHeap(Object* apArg1)
{
    MovieDataDef_LoadTaskData_GetImageHeap(apArg1->m38->m18->m40);
}
}   // namespace f4m_1421fac00

// @f4 0x1421fac10
// Scaleform::GFx::MovieDefImpl::BindTaskData::GetImportSourceMovie   gfx_moviedef.cpp:1976
namespace f4m_1421fac20 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp, MovieDefImpl::BindTaskData::GetImportSourceMovie
// src: PC_PDB_2019 0x1421fac20
struct CRITICAL_SECTION {
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);

namespace Scaleform {

typedef unsigned __int64 UPInt;

class Lock {
public:
    CRITICAL_SECTION cs;
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    class Locker {
    public:
        Lock* pLock;
        inline Locker(Lock* plock) { pLock = plock; pLock->DoLock(); }
        inline ~Locker() { pLock->Unlock(); }
    };
};

namespace GFx {

class MovieDefImpl;

template<class T> class Ptr {
public:
    T* pObject;
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

template<class T, int Shift, class Policy> class ArrayLH {
public:
    T*    Data;
    UPInt Size;
    UPInt Policy;
    UPInt GetSize() const { return Size; }
    T& operator[](UPInt i) const { return Data[i]; }
};

class ArrayDefaultPolicy {};

class MovieDefImpl
{
public:
    class BindTaskData
    {
    public:
        MovieDefImpl* GetImportSourceMovie(unsigned importIndex);
    private:
        char          Unused0[128];
        ArrayLH<Ptr<MovieDefImpl>, 264, ArrayDefaultPolicy> ImportSourceMovies;
        Lock          ImportSourceLock;
        char          Unused1[64];
    };
};

MovieDefImpl* MovieDefImpl::BindTaskData::GetImportSourceMovie(unsigned importIndex)
{
    Lock::Locker loc(&ImportSourceLock);
    if (importIndex >= ImportSourceMovies.GetSize())
        return 0;
    return ImportSourceMovies[importIndex];
}

}

}
}   // namespace f4m_1421fac20

// @f4 0x1421fac70
// Scaleform::GFx::MovieDataDef::LoadTaskData::GetInitActionListSize   gfx_moviedef.cpp:1026
namespace f4m_1421fac80 {
struct CRITICAL_SECTION
{
    void* DebugInfo;                                        // +0x00
    long LockCount;                                         // +0x08
    long RecursionCount;                                    // +0x0C
    void* OwningThread;                                     // +0x10
    void* LockSemaphore;                                    // +0x18
    unsigned __int64 SpinCount;                             // +0x20
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

class CriticalSectionGuard
{
public:
    explicit CriticalSectionGuard(CRITICAL_SECTION& rLock) : m_pLock(&rLock) { EnterCriticalSection(m_pLock); }
    ~CriticalSectionGuard() { LeaveCriticalSection(m_pLock); }

private:
    CRITICAL_SECTION* m_pLock;
};

namespace Scaleform
{
namespace GFx
{
class MovieDataDef
{
public:
    class LoadTaskData
    {
    public:
        unsigned int GetInitActionListSize() const;

        unsigned char m_pad_0000[0x190];                    // +0x000
        mutable CRITICAL_SECTION m_Lock;                    // +0x190
        unsigned char m_pad_01B8[0x1D8 - 0x1B8];            // +0x1B8
        unsigned int m_uiInitActionListSize;                // +0x1D8
    };
};
}
}

// src: PC_PDB_2019 0x1421fac80
unsigned int Scaleform::GFx::MovieDataDef::LoadTaskData::GetInitActionListSize() const
{
    CriticalSectionGuard kGuard(m_Lock);

    return m_uiInitActionListSize;
}
}   // namespace f4m_1421fac80

// @f4 0x1421facb0
// Scaleform::GFx::MovieDataDef::LoadTaskData::GetInitActions   gfx_moviedef.cpp:1016
#pragma push_macro("WIN32_LEAN_AND_MEAN")
namespace f4m_1421facc0 {
#define WIN32_LEAN_AND_MEAN

namespace Scaleform {
    struct Lock {
        CRITICAL_SECTION cs;

        struct Locker {
            Locker(Lock* lock) throw() : pLock(lock) {
                EnterCriticalSection(&pLock->cs);
            }
            ~Locker() throw() {
                LeaveCriticalSection(&pLock->cs);
            }
            Lock* pLock;
        };
    };

    struct ArrayDefaultPolicy {};

    template <class T, int SID, class Policy>
    class ArrayLH {
    public:
        T* Data;
        uint64_t Size;
        uint64_t Capacity;
    };

    namespace GFx {
        class ExecuteTag;

        struct TimelineDef {
            struct Frame {
                Frame& operator=(const Frame& rhs) {
                    pTagPtrList = rhs.pTagPtrList;
                    TagCount = rhs.TagCount;
                    return *this;
                }
                ExecuteTag** pTagPtrList;
                unsigned int TagCount;
            };
        };

        class MovieDataDef {
        public:
            class LoadTaskData {
            public:
                bool GetInitActions(TimelineDef::Frame* pframe, int frameNumber) const;

                uint8_t pad0[400];
                mutable Lock PlaylistLock;
                ArrayLH<TimelineDef::Frame, 2, ArrayDefaultPolicy> Playlist;
                ArrayLH<TimelineDef::Frame, 2, ArrayDefaultPolicy> InitActionList;
            };
        };
    }
}

// src: PC_PDB_2019 0x1421facc0
bool Scaleform::GFx::MovieDataDef::LoadTaskData::GetInitActions(
    TimelineDef::Frame* pframe,
    int frameNumber) const
{
    Lock::Locker lock(&PlaylistLock);
    if (static_cast<unsigned int>(frameNumber) >= InitActionList.Size) {
        return false;
    }
    *pframe = InitActionList.Data[frameNumber];
    return true;
}
}   // namespace f4m_1421facc0
#pragma pop_macro("WIN32_LEAN_AND_MEAN")

// @f4 0x1421fad30
// Scaleform::GFx::MovieDataDef::GetInitActions   gfx_moviedef.h:926
namespace f4m_1421fad40 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

void MovieDataDef_LoadTaskData_GetInitActions(void*);

void GFx_MovieDataDef_GetInitActions(Object* apArg1)
{
    MovieDataDef_LoadTaskData_GetInitActions(apArg1->m40);
}
}   // namespace f4m_1421fad40

// @f4 0x1421fad40
// Scaleform::GFx::MovieDataDef::GetKey   gfx_moviedef.h:941
namespace f4m_1421fad50 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

void GFx_ResourceKey_ctor_2(void*, void*);

void* GFx_MovieDataDef_GetKey(Object* apArg1, void* apArg2)
{
    GFx_ResourceKey_ctor_2(apArg2, &apArg1->m28);
    return apArg2;
}
}   // namespace f4m_1421fad50

// @f4 0x1421fad60
// Scaleform::GFx::MovieDefImpl::GetKey   gfx_moviedef.h:1566
namespace f4m_1421fad70 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void GFx_MovieDefImpl_CreateMovieKey(void*, void*, void*);

void* GFx_MovieDefImpl_GetKey(Object* apArg1, void* apArg2)
{
    GFx_MovieDefImpl_CreateMovieKey(apArg2, apArg1->m38->m18, apArg1->m30);
    return apArg2;
}
}   // namespace f4m_1421fad70

// @f4 0x1421fadb0
// Scaleform::GFx::GFxMovieDataDefFileKeyInterface::GetKeyType   gfx_moviedef.cpp:1117
namespace f4m_1421fadc0 {
// src: PC_PDB_2019 0x1421fadc0

namespace Scaleform {
namespace GFx {
namespace ResourceKey {

enum KeyType {
    KEY_TYPE_2 = 2
};

} // namespace ResourceKey

class GFxMovieDefImplKeyInterface {
public:
    virtual ResourceKey::KeyType GetKeyType(void* hdata) const;
};

ResourceKey::KeyType GFxMovieDefImplKeyInterface::GetKeyType(void* hdata) const {
    return ResourceKey::KEY_TYPE_2;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421fadc0

// @f4 0x1421fadc0
// Scaleform::GFx::GFxMovieDefImplKeyInterface::GetKeyType   gfx_moviedef.cpp:2303
namespace f4m_1421fadd0 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int GFx_GFxMovieDefImplKeyInterface_GetKeyType()
{
    return 1;
}
}   // namespace f4m_1421fadd0

// @f4 0x1421fae60
// Scaleform::GFx::MovieDataDef::GetLabeledFrame   gfx_moviedef.h:884
namespace f4m_1421fae70 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

void MovieDataDef_LoadTaskData_GetLabeledFrame(void*);

void GFx_MovieDataDef_GetLabeledFrame(Object* apArg1)
{
    MovieDataDef_LoadTaskData_GetLabeledFrame(apArg1->m40);
}
}   // namespace f4m_1421fae70

// @f4 0x1421fae70
// Scaleform::GFx::MovieDefImpl::GetLoadDataHeap   gfx_moviedef.h:1427
namespace f4m_1421fae80 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x40];
    Object4* m40; // +0x40
};

struct Object4
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};


void* GFx_MovieDefImpl_GetLoadDataHeap(Object* apArg1)
{
    return apArg1->m38->m18->m40->m38;
}
}   // namespace f4m_1421fae80

// @f4 0x1421fae90
// Scaleform::GFx::MovieDefImpl::BindTaskData::GetLoadingFrame   gfx_moviedef.h:1364
namespace f4m_1421faea0 {
namespace Scaleform
{
    class MemoryHeap;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    template<class T>
    struct ArrayLHStandIn
    {
        T*     Data;
        size_t Size;
        size_t Capacity;
    };

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class Lock
    {
    public:
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
    };

    namespace GFx
    {
        class MovieDataDef;
        class LoadUpdateSync;

        class ResourceBinding
        {
        public:
            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
            uint64_t unk38;
            uint64_t unk40;
            uint64_t unk48;
        };

        class MovieDefImpl
        {
        public:
            class BindTaskData : public RefCountImplCore
            {
            public:
                unsigned GetLoadingFrame() const;

                MemoryHeap*                      pHeap;
                Ptr<MovieDataDef>                pDataDef;
                MovieDefImpl*                    pDefImpl_Unsafe;
                unsigned                         LoadFlags;
                ResourceBinding                  ResourceBinding;
                ArrayLHStandIn<Ptr<MovieDefImpl> > ImportSourceMovies;
                Lock                             ImportSourceLock;
                ArrayLHStandIn<Ptr<MovieDefImpl> > ResourceImports;
                void*                            BoundShapeMeshProviders;
                volatile unsigned                BindState;
                Ptr<LoadUpdateSync>              pBindUpdate;
                volatile unsigned                BindingFrame;
                volatile unsigned long           BytesLoaded;
                volatile bool                    BindingCanceled;
            };
        };

        // src: PC_PDB_2019 0x1421faea0
        unsigned MovieDefImpl::BindTaskData::GetLoadingFrame() const
        {
            return BindingFrame;
        }
    }
}
}   // namespace f4m_1421faea0

// @f4 0x1421faea0
// Scaleform::GFx::MovieDataDef::GetLoadingFrame   gfx_moviedef.h:858
namespace f4m_1421faeb0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0xe8];
    int me8; // +0xe8
};


int GFx_MovieDataDef_GetLoadingFrame(Object* apArg1)
{
    return apArg1->m40->me8;
}
}   // namespace f4m_1421faeb0

// @f4 0x1421faeb0
// Scaleform::GFx::MovieDefImpl::GetLoadingFrame   gfx_moviedef.h:1460
namespace f4m_1421faec0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0xf0];
    int mf0; // +0xf0
};


int GFx_MovieDefImpl_GetLoadingFrame(Object* apArg1)
{
    return apArg1->m38->mf0;
}
}   // namespace f4m_1421faec0

// @f4 0x1421faec0
// Scaleform::GFx::MovieDataDef::LoadTaskData::GetMetadata   gfx_moviedef.cpp:787
namespace f4m_1421faed0 {
uint32_t MovieDataDef_LoadTaskData_GetMetadata(int64_t argument1,int64_t argument2,uint32_t argument3)
{
  uint32_t value1;

  if (argument2 == 0) {
    return *(uint32_t *)(argument1 + 0xe0);
  }
  value1 = *(uint32_t *)(argument1 + 0xe0);
  if (argument3 < *(uint32_t *)(argument1 + 0xe0)) {
    value1 = argument3;
  }
  if (*(int64_t *)(argument1 + 0xd8) != 0) {
    memcpy((void *)(argument2), (const void *)(*(int64_t *)(argument1 + 0xd8)), (size_t)(value1));
  }
  return value1;
}
}   // namespace f4m_1421faed0

// @f4 0x1421faf10
// Scaleform::GFx::MovieDataDef::GetMetadata   gfx_moviedef.h:879
namespace f4m_1421faf20 {
uint32_t GFx_MovieDataDef_GetMetadata(int64_t argument1,int64_t argument2,uint32_t argument3)
{
  int64_t value1;
  uint32_t value2;

  value1 = *(int64_t *)(argument1 + 0x40);
  if (argument2 == 0) {
    return *(uint32_t *)(value1 + 0xe0);
  }
  value2 = *(uint32_t *)(value1 + 0xe0);
  if (argument3 < *(uint32_t *)(value1 + 0xe0)) {
    value2 = argument3;
  }
  if (*(int64_t *)(value1 + 0xd8) != 0) {
    memcpy((void *)(argument2), (const void *)(*(int64_t *)(value1 + 0xd8)), (size_t)(value2));
  }
  return value2;
}
}   // namespace f4m_1421faf20

// @f4 0x1421faf60
// Scaleform::GFx::MovieDefImpl::GetMetadata   gfx_moviedef.h:1490
namespace f4m_1421faf70 {
uint32_t GFx_MovieDefImpl_GetMetadata(int64_t argument1,int64_t argument2,uint32_t argument3)
{
  int64_t value1;
  uint32_t value2;

  value1 = *(int64_t *)(*(int64_t *)(*(int64_t *)(argument1 + 0x38) + 0x18) + 0x40);
  if (argument2 == 0) {
    return *(uint32_t *)(value1 + 0xe0);
  }
  value2 = *(uint32_t *)(value1 + 0xe0);
  if (argument3 < *(uint32_t *)(value1 + 0xe0)) {
    value2 = argument3;
  }
  if (*(int64_t *)(value1 + 0xd8) != 0) {
    memcpy((void *)(argument2), (const void *)(*(int64_t *)(value1 + 0xd8)), (size_t)(value2));
  }
  return value2;
}
}   // namespace f4m_1421faf70

// @f4 0x1421fafc0
// Scaleform::GFx::MovieDefImpl::GetMovieDataResource   gfx_moviedef.h:1430
namespace f4m_1421fafd0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};


void* GFx_MovieDefImpl_GetMovieDataResource(Object* apArg1)
{
    return apArg1->m38->m18;
}
}   // namespace f4m_1421fafd0

// @f4 0x1421fb040
// Scaleform::GFx::MovieDefImpl::GetNameOfExportedResource   gfx_moviedef.cpp:2410
namespace f4m_1421fb050 {
extern "C" {
extern void (__stdcall* imp_EnterCriticalSection)(void* criticalSection);
extern void (__stdcall* imp_LeaveCriticalSection)(void* criticalSection);
}

namespace Scaleform { namespace GFx { struct ResourceId; struct ExportTable; } }
int64_t Scaleform_HashSetBase_findIndexAlt_5(const Scaleform::GFx::ExportTable* exportsByResourceId, const Scaleform::GFx::ResourceId& rid);

namespace Scaleform {

struct String {
    void* pData;
};

namespace GFx {

struct ResourceId {
    uint32_t Id;

    ResourceId(const ResourceId& other) : Id(other.Id) {}
};

struct ExportEntry {
    int64_t nextInChain;
    String name;
    ResourceId id;
    uint32_t hashValue;
    uint64_t reserved;
};

struct ExportTable {
    ExportEntry* pTable;
};


struct ResourceLock {
    uint8_t criticalSection[0x28];
};

struct LoadTaskData {
    uint8_t unknown00[0xe4];
    int32_t loadState;
    uint8_t unknownE8[0x60];
    ResourceLock resourceLock;     // 0x148
    uint8_t unknown170[0x18];
    ExportTable exportsByResourceId; // 0x188

    const String* GetNameOfExportedResource(const ResourceId& rid) const
    {
        int64_t index = Scaleform_HashSetBase_findIndexAlt_5(&exportsByResourceId, rid);
        if (index >= 0) {
            ExportEntry* entry = &exportsByResourceId.pTable[index + 1];
            if (entry) {
                return &entry->name;
            }
        }
        return 0;
    }
};

struct ResourceLocker {
    LoadTaskData* pLockedData;

    void Enter(LoadTaskData* data)
    {
        pLockedData = 0;
        if (data->loadState < 2) {
            pLockedData = data;
            imp_EnterCriticalSection(&data->resourceLock);
        }
    }

    void Leave()
    {
        if (pLockedData) {
            imp_LeaveCriticalSection(&pLockedData->resourceLock);
        }
    }
};

struct MovieDataDef {
    uint8_t unknown00[0x40];
    LoadTaskData* pData;
};

struct MovieDefBindStates {
    uint8_t unknown00[0x18];
    MovieDataDef* pDataDef;
};

struct MovieDefImpl {
    uint8_t unknown00[0x38];
    MovieDefBindStates* pBindData;

    const String* GetNameOfExportedResource(ResourceId rid) const;
};

// src: PC_PDB_2019 0x1421fb050
const String* MovieDefImpl::GetNameOfExportedResource(ResourceId rid) const
{
    ResourceLocker locker;
    locker.Enter(pBindData->pDataDef->pData);
    const String* name = pBindData->pDataDef->pData->GetNameOfExportedResource(rid);
    locker.Leave();
    return name;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421fb050

// @f4 0x1421fb110
// Scaleform::GFx::MovieDataDef::LoadTaskData::GetPlaylist   gfx_moviedef.cpp:1002
namespace f4m_1421fb120 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* criticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* criticalSection);

namespace Scaleform {

class Lock
{
public:
    void DoLock() { EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(cs)); }
    void Unlock() { LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(cs)); }

    uint64_t cs[5];

    class Locker
    {
    public:
        Lock* pLock;
        Locker(Lock* lock) : pLock(lock) { pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }
    };
};

namespace GFx {

class ExecuteTag;

namespace TimelineDef {
struct Frame
{
    ExecuteTag** pTagPtrList;
    unsigned int TagCount;

    Frame(const Frame& other) : pTagPtrList(other.pTagPtrList), TagCount(other.TagCount) {}
};
}

namespace MovieDataDef {

enum MovieLoadState
{
    LS_Uninitialized,
    LS_LoadingFrames,
    LS_LoadFinished,
    LS_LoadCanceled,
    LS_LoadError
};

class LoadTaskData
{
public:
    TimelineDef::Frame const GetPlaylist(int frameNumber) const;

    uint8_t baseAndHeader[0xe4];
    MovieLoadState LoadState;
    uint8_t loadingFields[0x190 - 0xe8];
    mutable Lock PlaylistLock;
    TimelineDef::Frame* PlaylistData;
    uint64_t PlaylistSize;
    uint64_t PlaylistPolicy;
};

// src: PC_PDB_2019 0x1421fb120
TimelineDef::Frame const LoadTaskData::GetPlaylist(int frameNumber) const
{
    if (LoadState >= LS_LoadFinished)
        return PlaylistData[frameNumber];
    Lock::Locker guard(&PlaylistLock);
    return PlaylistData[frameNumber];
}

}
}
}
}   // namespace f4m_1421fb120

// @f4 0x1421fb1b0
// Scaleform::GFx::MovieDataDef::GetPlaylist   gfx_moviedef.h:923
namespace f4m_1421fb1c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

void MovieDataDef_LoadTaskData_GetPlaylist(void*, void*);

void* GFx_MovieDataDef_GetPlaylist(Object* apArg1, void* apArg2)
{
    MovieDataDef_LoadTaskData_GetPlaylist(apArg1->m40, apArg2);
    return apArg2;
}
}   // namespace f4m_1421fb1c0

// @f4 0x1421fb2b0
// Scaleform::GFx::CharacterDef::GetRectBoundsLocal   gfx_characterdef.h:134
namespace f4m_1421fb2c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* GFx_CharacterDef_GetRectBoundsLocal(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_1421fb2c0

// @f4 0x1421fb2c0
// Scaleform::GFx::LoadStates::GetRelativePath   gfx_moviedef.h:1134
namespace f4m_1421fb2d0 {
namespace Scaleform {

class String {
public:
    void* pData;
};

namespace GFx {

class LoadStates {
public:
    const String& GetRelativePath() const;   // src: PC_PDB_2019 0x1421fb2d0
private:
    char reserved[0x68];
    String RelativePath;
};

const String& LoadStates::GetRelativePath() const {
    return RelativePath;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421fb2d0

// @f4 0x1421fb5d0
// Scaleform::GFx::MovieDataDef::GetResourceHeap   gfx_moviedef.h:947
namespace f4m_1421fb5e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};


void* GFx_MovieDataDef_GetResourceHeap(Object* apArg1)
{
    return apArg1->m20->m38;
}
}   // namespace f4m_1421fb5e0

// @f4 0x1421fb5e0
// Scaleform::GFx::ResourceReport::GetResourceHeap   gfx_resource.h:490
namespace f4m_1421fb5f0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int GFx_ResourceReport_GetResourceHeap();
};

int BGSActionData::GFx_ResourceReport_GetResourceHeap() {
    return 0;
}
}   // namespace f4m_1421fb5f0

// @f4 0x1421fb5f0
// Scaleform::GFx::MovieDataDef::GetResourceName   gfx_moviedef.cpp:1159
namespace f4m_1421fb600 {
// addr: 0x1421fb600
// src: reasoned from disassembly and shared symbol map

namespace Scaleform {

    const char* GetShortFilename(const char* name);

    union DataDescUnion_1421fb600 {
        void* pData;
        unsigned __int64 HeapTypeBits;
    };

    struct DataDesc_1421fb600 {
        char pad[0xc];
        char Data[1];
    };

    class String final {
    public:
        String(const char* text);

        inline DataDesc_1421fb600* GetData() const
        {
            DataDescUnion_1421fb600 u;
            u.pData = pData;
            u.HeapTypeBits = (u.HeapTypeBits & ~(unsigned __int64)3);
            return (DataDesc_1421fb600*)u.pData;
        }

        const char* ToCStr() const { return GetData()->Data; }

        void* pData;
    };

    namespace GFx {

        struct LoadTaskData_1421fb600 {
            const char* GetFileURL() const { return FileURL.ToCStr(); }

            char pad[0x48];
            String FileURL;
        };

        class MovieDataDef_1421fb600 {
        public:
            virtual String GFx_MovieDataDef_GetResourceName() const;
            const char* GetFileURL() const { return pData->GetFileURL(); }

            char pad[0x18];
            LoadTaskData_1421fb600* pData;
        };

        String MovieDataDef_1421fb600::GFx_MovieDataDef_GetResourceName() const
        {
            return String(GetShortFilename(GetFileURL()));
        }

    }

}
}   // namespace f4m_1421fb600

// @f4 0x1421fb630
// Scaleform::GFx::ResourceReport::GetResourceName   gfx_resource.h:489
namespace f4m_1421fb640 {
void Scaleform_String_ctor_2(void*, void*);

void* GFx_ResourceReport_GetResourceName(void* apArg1, void* apArg2)
{
    Scaleform_String_ctor_2(apArg2, apArg2);
    return apArg2;
}
}   // namespace f4m_1421fb640

// @f4 0x1421fb650
// Scaleform::GFx::MovieDataDef::GetResourceReport   gfx_moviedef.h:945
namespace f4m_1421fb660 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};


void* GFx_MovieDataDef_GetResourceReport(Object* apArg1)
{
    if (apArg1 != 0)
    {
        return &apArg1->m20;
    }
    return 0;
}
}   // namespace f4m_1421fb660

// @f4 0x1421fb660
// Scaleform::GFx::MovieDataDef::GetResourceTypeCode   gfx_moviedef.h:942
namespace f4m_1421fb670 {
namespace Scaleform { namespace GFx {
class MovieDefImpl { public: virtual unsigned int GetResourceTypeCode() const; };
// src: PC_PDB_2019 0x1421fb670
unsigned int MovieDefImpl::GetResourceTypeCode() const { return 0x8000; }
} }
}   // namespace f4m_1421fb670

// @f4 0x1421fb670
// Scaleform::GFx::MovieDefImpl::GetResourceTypeCode   gfx_moviedef.h:1567
namespace f4m_1421fb680 {
namespace Scaleform { namespace GFx {
class MovieDefImpl { public: virtual unsigned int GFx_MovieDefImpl_GetResourceTypeCode() const; };
// src: PC_PDB_2019 0x1421fb680
unsigned int MovieDefImpl::GFx_MovieDefImpl_GetResourceTypeCode() const { return 0x300; }
} }
}   // namespace f4m_1421fb680

// @f4 0x1421fb680
// Scaleform::GFx::Resource::GetResourceUse   gfx_resource.h:470
namespace f4m_1421fb690 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual unsigned char vf2();
};


int GFx_Resource_GetResourceUse(Object* apArg1)
{
    return apArg1->vf2();
}
}   // namespace f4m_1421fb690

// @f4 0x1421fb6a0
// Scaleform::GFx::MovieDataDef::GetSWFFlags   gfx_moviedef.h:859
namespace f4m_1421fb6b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x78];
    int m78; // +0x78
};


int GFx_MovieDataDef_GetSWFFlags(Object* apArg1)
{
    return apArg1->m40->m78;
}
}   // namespace f4m_1421fb6b0

// @f4 0x1421fb6b0
// Scaleform::GFx::MovieDefImpl::GetSWFFlags   gfx_moviedef.h:1456
namespace f4m_1421fb6c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
};


void GFx_MovieDefImpl_GetSWFFlags(Object* apArg1)
{
    apArg1->m38->m18->vf17();
}
}   // namespace f4m_1421fb6c0

// @f4 0x1421fb6d0
// Scaleform::GFx::MovieDataDef::LoadTaskData::GetScene   gfx_moviedef.cpp:992
namespace f4m_1421fb6e0 {
struct Entry
{
    uint8_t unknown000[0x38];
};

struct ArrayData
{
    Entry* entries;
    uint64_t count;
};

struct Object
{
    uint8_t unknown000[0x200];
    ArrayData* data;
};

Entry* MovieDataDef_LoadTaskData_GetScene(Object* object, uint64_t index)
{
    ArrayData* data = object->data;
    if (data != NULL && index < data->count)
        return data->entries + index;
    return NULL;
}
}   // namespace f4m_1421fb6e0

// @f4 0x1421fb6f0
// Scaleform::GFx::MovieDataDef::LoadTaskData::GetScene   gfx_moviedef.cpp:973
namespace f4m_1421fb700 {
struct Entry
{
    uint8_t unknown000[0x38];
};

struct ArrayData
{
    Entry* entries;
    uint64_t count;
};

struct Object
{
    uint8_t unknown000[0x200];
    ArrayData* data;
};

Entry* MovieDataDef_LoadTaskData_GetScene_2(Object* object, uint64_t index)
{
    ArrayData* data = object->data;
    if (data != NULL && index < data->count)
        return data->entries + index;
    return NULL;
}
}   // namespace f4m_1421fb700

// @f4 0x1421fb710
// Scaleform::GFx::MovieDataDef::LoadTaskData::GetScenes   gfx_moviedef.cpp:997
namespace f4m_1421fb720 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x200];
    Object2* m200; // +0x200
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
};


void* MovieDataDef_LoadTaskData_GetScenes(Object* apArg1, Object3* apArg2)
{
    if (apArg1->m200 != 0)
    {
        apArg2->m0 = apArg1->m200->m8;
        return apArg1->m200->m0;
    }
    apArg2->m0 = 0;
    return 0;
}
}   // namespace f4m_1421fb720

// @f4 0x1421fb740
// Scaleform::GFx::MovieDataDef::LoadTaskData::GetScenes   gfx_moviedef.cpp:980
namespace f4m_1421fb750 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x200];
    Object2* m200; // +0x200
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
};


void* MovieDataDef_LoadTaskData_GetScenes_2(Object* apArg1, Object3* apArg2)
{
    if (apArg1->m200 != 0)
    {
        apArg2->m0 = apArg1->m200->m8;
        return apArg1->m200->m0;
    }
    apArg2->m0 = 0;
    return 0;
}
}   // namespace f4m_1421fb750

// @f4 0x1421fb8e0
// Scaleform::GFx::MovieDefImpl::GetStateBagImpl   gfx_moviedef.h:1486
namespace f4m_1421fb8f0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {

class StateBag
{
public:
    uint8_t unknown000[0x10];
};

class StateBagBase
{
public:
    uint8_t unknown000[0x10];
};

class StateBagImpl : public StateBagBase, public StateBag
{
};

class MovieDef
{
public:
    uint8_t unknown000[8];
};

class MovieDefImpl : public MovieDef
{
public:
    StateBagImpl* pStateBag;
};

}
}

Scaleform::GFx::StateBag* GFx_MovieDefImpl_GetStateBagImpl(const Scaleform::GFx::MovieDefImpl* object)
{
    Scaleform::GFx::StateBagImpl* stateBag = object->pStateBag;
    if (stateBag != NULL)
        return stateBag;
    return NULL;
}
}   // namespace f4m_1421fb8f0

// @f4 0x1421fb8f0
// Scaleform::GFx::MovieDataDef::GetStats   gfx_moviedef.h:948
namespace f4m_1421fb900 {
// Empty stub: returns immediately without touching any state.
void GFx_MovieDataDef_GetStats() {
}
}   // namespace f4m_1421fb900

// @f4 0x1421fb900
// Scaleform::GFx::ResourceReport::GetStats   gfx_resource.h:491
namespace f4m_1421fb910 {
// Empty stub: returns immediately without touching any state.
void GFx_ResourceReport_GetStats() {
}
}   // namespace f4m_1421fb910

// @f4 0x1421fb910
// Scaleform::GFx::ConstShapeNoStyles::GetStrokeStyle   gfx_shapeswf.h:179
namespace f4m_1421fb920 {
// Empty stub: returns immediately without touching any state.
void GFx_ConstShapeNoStyles_GetStrokeStyle() {
}
}   // namespace f4m_1421fb920

// @f4 0x1421fb920
// Scaleform::GFx::ConstShapeNoStyles::GetStrokeStyleCount   gfx_shapeswf.h:168
namespace f4m_1421fb930 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int GFx_ConstShapeNoStyles_GetStrokeStyleCount();
};

int BGSActionData::GFx_ConstShapeNoStyles_GetStrokeStyleCount() {
    return 0;
}
}   // namespace f4m_1421fb930

// @f4 0x1421fb930
// Scaleform::GFx::MovieDataDef::GetType   gfx_moviedef.h:804
namespace f4m_1421fb940 {
int GFx_MovieDataDef_GetType()
{
    return 2;
}
}   // namespace f4m_1421fb940

// @f4 0x1421fb940
// Scaleform::GFx::CharacterDef::GetVersion   gfx_characterdef.h:137
namespace f4m_1421fb950 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int GFx_CharacterDef_GetVersion();
};

int BGSActionData::GFx_CharacterDef_GetVersion() {
    return 0;
}
}   // namespace f4m_1421fb950

// @f4 0x1421fb950
// Scaleform::GFx::MovieDataDef::GetVersion   gfx_moviedef.h:857
namespace f4m_1421fb960 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x54];
    int m54; // +0x54
};


int GFx_MovieDataDef_GetVersion(Object* apArg1)
{
    return apArg1->m40->m54;
}
}   // namespace f4m_1421fb960

// @f4 0x1421fb960
// Scaleform::GFx::MovieDefImpl::GetVersion   gfx_moviedef.h:1455
namespace f4m_1421fb970 {
struct Inner_1421fb970
{
    void** vtable;
};

struct Middle_1421fb970
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Inner_1421fb970* inner;   
};

struct Outer_1421fb970
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    Middle_1421fb970* middle; 
};

void GFx_MovieDefImpl_GetVersion(Outer_1421fb970* outer)
{
    Inner_1421fb970* inner = outer->middle->inner;
    ((void (*)(Inner_1421fb970*))inner->vtable[9])(inner);
}
}   // namespace f4m_1421fb970

// @f4 0x1421fb970
// Scaleform::GFx::MovieDataDef::GetWidth   gfx_moviedef.h:855
namespace f4m_1421fb980 {
extern float DAT_142c54428;

struct Inner_1421fb980
{
    char pad00[0x60];
    float minValue;   
    char pad64[4];
    float maxValue;   
};

struct Object_1421fb980
{
    char pad00[0x40];
    Inner_1421fb980* inner;   
};

float GFx_MovieDataDef_GetWidth(Object_1421fb980* object)
{
    Inner_1421fb980* inner = object->inner;
    return ceilf((inner->maxValue - inner->minValue) * DAT_142c54428);
}
}   // namespace f4m_1421fb980

// @f4 0x1421fb990
// Scaleform::GFx::MovieDefImpl::GetWidth   gfx_moviedef.h:1453
namespace f4m_1421fb9a0 {
struct Inner_1421fb9a0
{
    char pad00[0x60];
    float low;
    char pad64[4];
    float high;
};

struct Mid_1421fb9a0
{
    char pad00[0x40];
    Inner_1421fb9a0* inner;
};

struct MidHolder_1421fb9a0
{
    char pad00[0x18];
    Mid_1421fb9a0* mid;
};

struct Outer_1421fb9a0
{
    char pad00[0x38];
    MidHolder_1421fb9a0* holder;
};

extern float DAT_142c54428;

float GFx_MovieDefImpl_GetWidth(Outer_1421fb9a0* outer)
{
    Inner_1421fb9a0* inner = outer->holder->mid->inner;
    float span = inner->high - inner->low;
    return ceilf(span * DAT_142c54428);
}
}   // namespace f4m_1421fb9a0

// @f4 0x1421fb9c0
// Scaleform::GFx::MovieDataDef::LoadTaskData::HasInitActions   gfx_moviedef.h:757
namespace f4m_1421fb9d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x1e8];
    int m1e8; // +0x1e8
};


bool MovieDataDef_LoadTaskData_HasInitActions(Object* apArg1)
{
    return (apArg1->m1e8 > 0);
}
}   // namespace f4m_1421fb9d0

// @f4 0x1421fb9d0
// Scaleform::GFx::MovieDataDef::HasInitActions   gfx_moviedef.h:925
namespace f4m_1421fb9e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x1e8];
    int m1e8; // +0x1e8
};


bool GFx_MovieDataDef_HasInitActions(Object* apArg1)
{
    return (apArg1->m40->m1e8 > 0);
}
}   // namespace f4m_1421fb9e0

// @f4 0x1421fb9e0
// Scaleform::GFx::MovieImpl::Init   gfx_playerimpl.h:598
namespace f4m_1421fb9f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
};


void GFx_MovieImpl_Init(Object* apArg1)
{
    apArg1->m18->vf17();
}
}   // namespace f4m_1421fb9f0

// @f4 0x1421fb9f0
// Scaleform::GFx::ButtonDef::InitEmptyButtonDef   gfx_buttondef.h:134
namespace f4m_1421fba00 {
// Empty stub: returns immediately without touching any state.
void GFx_ButtonDef_InitEmptyButtonDef() {
}
}   // namespace f4m_1421fba00

// @f4 0x1421fba00
// Scaleform::GFx::MovieDataDef::LoadTaskData::InitEmptyMovieDef   gfx_moviedef.cpp:373
namespace f4m_1421fba10 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void Scaleform_ArrayData_Resize(uint64_t, uint64_t);
extern void MovieDataDef_LoadTaskData_UpdateLoadState(uint64_t, uint64_t, uint64_t);

void MovieDataDef_LoadTaskData_InitEmptyMovieDef(int64_t argument1)
{
  EnterCriticalSection((void *)(argument1 + 400));
  Scaleform_ArrayData_Resize((uint64_t)(argument1 + 0x1b8), (uint64_t)(*(uint32_t *)(argument1 + 0x74)));
  Scaleform_ArrayData_Resize((uint64_t)(argument1 + 0x1d0), (uint64_t)(*(uint32_t *)(argument1 + 0x74)));
  *(uint32_t *)(argument1 + 0x1e8) = 0;
  LeaveCriticalSection((void *)(argument1 + 400));
  MovieDataDef_LoadTaskData_UpdateLoadState((uint64_t)(argument1), (uint64_t)(*(uint32_t *)(argument1 + 0x74)), (uint64_t)(2));
  return;
}
}   // namespace f4m_1421fba10

// @f4 0x1421fbf30
// Scaleform::GFx::GFxMovieDataDefFileKeyInterface::KeyEquals   gfx_moviedef.cpp:1129
namespace f4m_1421fbf40 {
// src: PDB 1.10.155

namespace Scaleform {
namespace GFx {

class GFxResourceKey
{
public:
    void* pKeyInterface;
    void* pKeyData;
};

// A string handle whose payload sits at +0xc behind two tag bits.
class String
{
public:
    const char* ToCStr() const
    {
        return (const char*)(((uintptr_t)pData & ~(uintptr_t)3) + 0xc);
    }

    const void* pData;
};

struct FileKey
{
    void* pUnk00;      // +0x00
    void* pUnk08;      // +0x08
    String Filename;   // +0x10
    uint64_t fileSize; // +0x18
    uint64_t unk20;    // +0x20
    uint64_t modTime;  // +0x28
};

class GFxMovieDataDefFileKeyInterface
{
public:
    bool KeyEquals(const FileKey* pkey, const GFxResourceKey& key) const;
};

bool GFxMovieDataDefFileKeyInterface::KeyEquals(const FileKey* pkey, const GFxResourceKey& key) const
{
    if (this != key.pKeyInterface)
        return false;
    const FileKey* pother = (const FileKey*)key.pKeyData;
    return pkey->fileSize == pother->fileSize &&
           pkey->modTime == pother->modTime &&
           pkey->unk20 == pother->unk20 &&
           strcmp(pkey->Filename.ToCStr(), pother->Filename.ToCStr()) == 0;
}

}
}
}   // namespace f4m_1421fbf40

// @f4 0x1421fbfa0
// Scaleform::GFx::GFxMovieDefImplKeyInterface::KeyEquals   gfx_moviedef.cpp:2313
namespace f4m_1421fbfb0 {
struct Node_1421fbfb0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

struct Object_1421fbfb0 {
    void* key;
    Node_1421fbfb0* node;
};

static inline bool InnerEqual_1421fbfb0(const Node_1421fbfb0* a, const Node_1421fbfb0* b)
{
    return a->unk10 == b->unk10
        && a->unk18 == b->unk18
        && a->unk20 == b->unk20
        && a->unk30 == b->unk30
        && a->unk38 == b->unk38
        && a->unk40 == b->unk40
        && a->unk48 == b->unk48;
}

bool GFx_GFxMovieDefImplKeyInterface_KeyEquals(void* key, Node_1421fbfb0* other, Object_1421fbfb0* pair)
{
    if (key != pair->key)
        return false;

    Node_1421fbfb0* node = pair->node;
    return other->unk10 == node->unk10
        && InnerEqual_1421fbfb0((Node_1421fbfb0*)other->unk18, (Node_1421fbfb0*)node->unk18);
}
}   // namespace f4m_1421fbfb0

// @f4 0x1421fc010
// Scaleform::AtomicOps<unsigned int>::Load_Acquire   sf_atomic.h:722
namespace f4m_1421fc020 {
// Scaleform_AtomicOps_Load_Acquire: reads a 32-bit value at the object's first field and
// returns it.
int Scaleform_AtomicOps_Load_Acquire(int* self)
{
    return *self;
}
}   // namespace f4m_1421fc020

// @f4 0x1421fc020
// Scaleform::AtomicOps<Scaleform::GFx::FontDataUseNode *>::Load_Acquire   sf_atomic.h:722
namespace f4m_1421fc030 {
struct Obj_1421fc030
{
    void* f;
};

void* Scaleform_AtomicOps_Load_Acquire_2(Obj_1421fc030* p)
{
    return p->f;
}
}   // namespace f4m_1421fc030

// @f4 0x1421fc030
// Scaleform::AtomicOps<Scaleform::GFx::FrameBindData *>::Load_Acquire   sf_atomic.h:722
namespace f4m_1421fc040 {
struct Obj_1421fc040
{
    void* f;
};

void* Scaleform_AtomicOps_Load_Acquire_3(Obj_1421fc040* p)
{
    return p->f;
}
}   // namespace f4m_1421fc040

// @f4 0x1421fc040
// Scaleform::AtomicOps<Scaleform::GFx::ResourceDataNode *>::Load_Acquire   sf_atomic.h:722
namespace f4m_1421fc050 {
struct Obj_1421fc050
{
    void* f;
    void* Scaleform_AtomicOps_Load_Acquire_4();
};

void* Obj_1421fc050::Scaleform_AtomicOps_Load_Acquire_4()
{
    return f;
}
}   // namespace f4m_1421fc050

// @f4 0x1421fc050
// Scaleform::AtomicOps<Scaleform::GFx::ImportData *>::Load_Acquire   sf_atomic.h:722
namespace f4m_1421fc060 {
struct Obj_1421fc060
{
    void* f;
};

void* Scaleform_AtomicOps_Load_Acquire_5(Obj_1421fc060* p)
{
    return p->f;
}
}   // namespace f4m_1421fc060

// @f4 0x1421fc060
// Scaleform::AtomicOpsRaw_DefImpl<Scaleform::AtomicOpsRaw_4ByteImpl>::Load_Acquire   sf_atomic.h:668
namespace f4m_1421fc070 {
// Scaleform_AtomicOpsRaw_DefImpl_Load_Acquire: reads a 32-bit value at the object's first field and
// returns it.
int Scaleform_AtomicOpsRaw_DefImpl_Load_Acquire(int* self)
{
    return *self;
}
}   // namespace f4m_1421fc070

// @f4 0x1421fc070
// Scaleform::AtomicValueBase<Scaleform::GFx::FontDataUseNode *>::Load_Acquire   sf_atomic.h:755
namespace f4m_1421fc080 {
struct Obj_1421fc080
{
    void* f;
    void* Scaleform_AtomicValueBase_Load_Acquire();
};

void* Obj_1421fc080::Scaleform_AtomicValueBase_Load_Acquire()
{
    return f;
}
}   // namespace f4m_1421fc080

// @f4 0x1421fc080
// Scaleform::AtomicValueBase<Scaleform::GFx::FrameBindData *>::Load_Acquire   sf_atomic.h:755
namespace f4m_1421fc090 {
namespace Scaleform {
namespace GFx {
struct FrameBindData;
}

// Atomic value holder; the stored pointer is read with acquire semantics.
// src: PC_PDB_2019 0x1421fc090
template <class T>
class AtomicValueBase {
public:
    T Load_Acquire() const { return Value; }

    T Value;
};

} // namespace Scaleform

template class Scaleform::AtomicValueBase<Scaleform::GFx::FrameBindData*>;
}   // namespace f4m_1421fc090

// @f4 0x1421fc090
// Scaleform::AtomicValueBase<Scaleform::GFx::ResourceDataNode *>::Load_Acquire   sf_atomic.h:755
namespace f4m_1421fc0a0 {
struct Obj_1421fc0a0
{
    void* f;
    void* Scaleform_AtomicValueBase_Load_Acquire_2();
};

void* Obj_1421fc0a0::Scaleform_AtomicValueBase_Load_Acquire_2()
{
    return f;
}
}   // namespace f4m_1421fc0a0

// @f4 0x1421fc0a0
// Scaleform::AtomicValueBase<Scaleform::GFx::ImportData *>::Load_Acquire   sf_atomic.h:755
namespace f4m_1421fc0b0 {
struct Obj_1421fc0b0
{
    void* f;
    void* Scaleform_AtomicValueBase_Load_Acquire_3();
};

void* Obj_1421fc0b0::Scaleform_AtomicValueBase_Load_Acquire_3()
{
    return f;
}
}   // namespace f4m_1421fc0b0

// @f4 0x1421fc0b0
// Scaleform::GFx::LogBase<Scaleform::GFx::Stream>::LogWarning   gfx_log.h:245
namespace f4m_1421fc0c0 {
class StreamLog
{
public:
    virtual void unknown000();
    virtual void unknown008(void* context, const char* format, va_list args);
};

struct LogContext
{
    uint32_t unknown000;
};

StreamLog* GFx_Stream_GetLog();

void GFx_LogBase_LogWarning(StreamLog* object, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    StreamLog* logger = GFx_Stream_GetLog();
    if (logger != NULL)
    {
        LogContext context;
        context.unknown000 = 0x21000;
        logger->unknown008(&context, format, args);
        va_end(args);
    }
}
}   // namespace f4m_1421fc0c0

// @f4 0x1421fc100
// Scaleform::GFx::MatchFileNames   gfx_moviedef.cpp:1281
namespace f4m_1421fc110 {
namespace Scaleform {

class String {
public:
    struct DataDesc {
        unsigned __int64 Size;
        volatile long RefCount;
        char Data[1];
    };
    union {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };

    DataDesc* GetData() const {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~3ull);
    }

    char operator[](unsigned __int64 index) const {
        return GetData()->Data[index];
    }
};

static inline int ToLowerAscii(char c) {
    int ch = c;
    if (ch >= 'A' && ch <= 'Z') {
        ch += 0x20;
    }
    return ch;
}

bool ComparePaths_1421fc110(const String& s1, const String& s2) {
    int i2 = static_cast<int>(s2.GetData()->Size) - 1;
    int i1 = static_cast<int>(s1.GetData()->Size) - 1;
    if ((i1 < 0 || i2 < 0) && i1 != i2) {
        return false;
    }
    while (i1 >= 0 && i2 >= 0) {
        char c1 = s1[i1];
        if (c1 == '\\' || c1 == '/') {
            char c2 = s2[i2];
            if (c2 == '\\' || c2 == '/') {
                return true;
            }
        }
        if (ToLowerAscii(c1) != ToLowerAscii(s2[i2])) {
            return false;
        }
        --i1;
        --i2;
    }
    if (i2 == i1) {
        return true;
    }
    char c = (i2 < i1) ? s1[i1] : s2[i2];
    return c == '\\' || c == '/';
}

}
}   // namespace f4m_1421fc110

// @f4 0x1421fc1f0
// Scaleform::Render::Font::MatchSubstituteFont   render_font.h:204
namespace f4m_1421fc200 {
namespace Scaleform {
class String { public: static int CompareNoCase(const char* a, const char* b); };
template <class C, int Stat>
class RefCountBase {
public:
    virtual ~RefCountBase();
    volatile int RefCount;
};
namespace Render {
class Font : public RefCountBase<Font, 75> {
public:
    enum { FF_Bold = 1, FF_Italic = 2, FF_BoldItalic = 3, FF_DeviceFont = 0x10, FF_CodePage_Mask = 0x300 };
    virtual const char* GetName() const;
    unsigned GetFontFlags() const { return FontFlags; }
    bool MatchFontFlags(unsigned matchFlags) const {
        unsigned matchMask = ((matchFlags & FF_CodePage_Mask) ? FF_CodePage_Mask : 0) | (matchFlags & FF_DeviceFont) | FF_BoldItalic;
        return ((FontFlags & matchMask) == (matchFlags & (FF_CodePage_Mask | FF_DeviceFont | FF_BoldItalic)));
    }
    bool MatchFont(const char* name, unsigned matchFlags) const {
        return MatchFontFlags(matchFlags) && !String::CompareNoCase(GetName(), name);
    }
    bool MatchSubstituteFont(Font* fd) const;
    float Ascent, Descent, Leading;   // 10
    unsigned FontFlags;               // 1c
};
}
}

// src: PC_PDB_2019 0x1421fc200
bool Scaleform::Render::Font::MatchSubstituteFont(Font* fd) const {
    unsigned matchFlags = fd->GetFontFlags() & (FF_CodePage_Mask | FF_BoldItalic);
    return MatchFont(fd->GetName(), matchFlags);
}
}   // namespace f4m_1421fc200

// @f4 0x1421fc290
// Scaleform::GFx::MovieDataDef::LoadTaskData::NotifyFrameUpdated   gfx_moviedef.cpp:747
namespace f4m_1421fc2a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xf8];
    Object2* mf8; // +0xf8
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x27];
    unsigned char m38; // +0x38
};

void Scaleform_Mutex_DoLock(void*);
void Scaleform_WaitCondition_NotifyAll(void*);
void Scaleform_Mutex_Unlock(void*);

void MovieDataDef_LoadTaskData_NotifyFrameUpdated(Object* apArg1)
{
    void* value2 = apArg1->mf8;
    if (apArg1->mf8 != 0)
    {
        Object2* value = apArg1->mf8;
        Scaleform_Mutex_DoLock(&apArg1->mf8->m10);
        Scaleform_WaitCondition_NotifyAll(&apArg1->mf8->m38);
        Scaleform_Mutex_Unlock(&value->m10);
        value2 = value;
    }
}
}   // namespace f4m_1421fc2a0

// @f4 0x1421fc320
// Scaleform::GFx::MovieBindProcess::OnAbandon   gfx_moviedef.h:1658
namespace f4m_1421fc330 {
struct Object_1421fc330 {
    uint8_t pad0[0x38];
    uint8_t* unk38;
};

void MovieDefImpl_BindTaskData_SetBindState(void* target, int mode);

void GFx_MovieBindProcess_OnAbandon(Object_1421fc330* self, uint8_t flag) {
    uint8_t* target = self->unk38;
    if (target == 0)
        return;
    if (flag) {
        target[0xf8] = 1;
        return;
    }
    MovieDefImpl_BindTaskData_SetBindState(target, 3);
}
}   // namespace f4m_1421fc330

// @f4 0x1421fc350
// Scaleform::GFx::MovieDataDef::LoadTaskData::OnMovieDataDefRelease   gfx_moviedef.cpp:365
namespace f4m_1421fc360 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {

class MovieDataDef
{
public:
    class LoadTaskData
    {
    public:
        uint8_t unknown000[0xe4];
        int32_t unknown0e4;
        uint8_t unknown0e8[4];
        uint8_t unknown0ec;
    };
};

}
}

void MovieDataDef_LoadTaskData_OnMovieDataDefRelease(Scaleform::GFx::MovieDataDef::LoadTaskData* object)
{
    if (object->unknown0e4 <= 1)
        object->unknown0ec = 1;
}
}   // namespace f4m_1421fc360

// @f4 0x1421fc370
// Scaleform::GFx::MovieDefImpl::BindTaskData::OnMovieDefRelease   gfx_moviedef.cpp:1899
namespace f4m_1421fc380 {
extern void (*imp_EnterCriticalSection)(void*);
extern void (*imp_LeaveCriticalSection)(void*);

void Scaleform_Mutex_DoLock(void* p);
void Scaleform_WaitCondition_NotifyAll(void* p);
void Scaleform_Mutex_Unlock(void* p);

struct Inner_1421fc380 {
    uint8_t unk00[0x40];
    void* unk40;
};

struct Object_1421fc380 {
    uint8_t unk00[0x18];
    Inner_1421fc380* unk18;
    uint64_t unk20;
    uint8_t unk28[0x20];
    CRITICAL_SECTION cs48;
    uint8_t unk70[0x8];
    uint64_t unk78;
    uint8_t unk80[0x18];
    CRITICAL_SECTION cs98;
    uint8_t unkC0[0x20];
    int32_t flagsE0;
    uint8_t unkE4[0x14];
    uint8_t flagF8;
};

void MovieDefImpl_BindTaskData_OnMovieDefRelease(Object_1421fc380* object)
{
    imp_EnterCriticalSection(&object->cs48);
    object->unk78 = 0;
    imp_LeaveCriticalSection(&object->cs48);

    imp_EnterCriticalSection(&object->cs98);
    object->unk20 = 0;
    imp_LeaveCriticalSection(&object->cs98);

    if ((object->flagsE0 & 0xf) <= 1)
        object->flagF8 = 1;

    Inner_1421fc380* inner = object->unk18;
    void* target = inner->unk40;
    void* block = *(void**)((uint8_t*)target + 0xf8);
    if (block) {
        Scaleform_Mutex_DoLock((uint8_t*)block + 0x10);
        Scaleform_WaitCondition_NotifyAll((uint8_t*)*(void**)((uint8_t*)target + 0xf8) + 0x38);
        Scaleform_Mutex_Unlock((uint8_t*)block + 0x10);
    }
}
}   // namespace f4m_1421fc380

// @f4 0x1421fc410
// Scaleform::GFx::DataAllocator::OverflowAlloc   gfx_moviedef.cpp:75
namespace f4m_1421fc420 {
// src: PC_PDB_2019 0x1421fc420
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp line 74 (DataAllocator::OverflowAlloc)
// Layout: GFx_MovieDef.h (DataAllocator, Block); Kernel/SF_Memory.h (MemoryHeap, SF_HEAP_ALLOC expands to a heap Alloc call)

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char UByte;

class MemoryHeap
{
public:
    virtual void Reserved0() { }
    virtual void Reserved1() { }
    virtual void Reserved2() { }
    virtual void Reserved3() { }
    virtual void Reserved4() { }
    virtual void Reserved5() { }
    virtual void Reserved6() { }
    virtual void Reserved7() { }
    virtual void Reserved8() { }
    virtual void Reserved9() { }
    virtual void* Alloc(UPInt size, unsigned tags);
};

namespace GFx {

class DataAllocator
{
    struct Block
    {
        Block*      pNext;
    };

    enum AllocConstants
    {
        BlockSize = 8192 - sizeof(Block*) - 8
    };

    UByte*          pCurrent;
    UPInt           BytesLeft;
    Block*          pAllocations;
    MemoryHeap*     pHeap;

    inline void* AllocIndividual(UPInt bytes);

public:
    void* OverflowAlloc(UPInt bytes);
};

inline void* DataAllocator::AllocIndividual(UPInt bytes)
{
    Block* pblock = (Block*) pHeap->Alloc(bytes + sizeof(Block), 0);
    if (!pblock)
        return 0;
    pblock->pNext = pAllocations;
    pAllocations = pblock;
    return pblock + 1;
}

void* DataAllocator::OverflowAlloc(UPInt bytes)
{
    if (bytes > BlockSize / 2)
        return AllocIndividual(bytes);

    if (bytes > BytesLeft)
    {
        Block* pblock = (Block*) pHeap->Alloc(BlockSize + sizeof(Block), 0);
        if (!pblock)
            return 0;
        pblock->pNext = pAllocations;
        pAllocations = pblock;
        pCurrent = (UByte*) (pblock + 1);
        BytesLeft = BlockSize;
    }

    void* pmem = pCurrent;
    pCurrent += bytes;
    BytesLeft -= bytes;

    return pmem;
}

} // namespace GFx

} // namespace Scaleform
}   // namespace f4m_1421fc420

// @f4 0x1421fc4e0
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,2>,Scaleform::ArrayDefaultPolicy> >::PushBack   sf_array.h:503
namespace f4m_1421fc4f0 {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_2(Object* object, Object* target, uint64_t count);
void GFx_Resource_AddRef(void* source);

void Scaleform_ArrayBase_PushBack(Object* object, void* const& source)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_2(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            GFx_Resource_AddRef(source);
        *last = source;
    }
}
}   // namespace f4m_1421fc4f0

// @f4 0x1421fc540
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,264>,Scaleform::ArrayDefaultPolicy> >::PushBa   sf_array.h:503
namespace f4m_1421fc550 {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_3(Object* object, Object* target, uint64_t count);
void GFx_Resource_AddRef(void* source);

void Scaleform_ArrayBase_PushBack_2(Object* object, void* const& source)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_3(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            GFx_Resource_AddRef(source);
        *last = source;
    }
}
}   // namespace f4m_1421fc550

// @f4 0x1421fc5a0
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,264>,Scaleform::ArrayDefaultPolicy> >::PushBa   sf_array.h:503
namespace f4m_1421fc5b0 {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct(Object* object, Object* target, uint64_t count);
void GFx_Resource_AddRef(void* source);

void Scaleform_ArrayBase_PushBack_3(Object* object, void* const& source)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            GFx_Resource_AddRef(source);
        *last = source;
    }
}
}   // namespace f4m_1421fc5b0

// @f4 0x1421fc600
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::String,Scaleform::AllocatorGH<Scaleform::String,2>,Scaleform::ArrayDefaultPolicy> >::PushBack   sf_array.h:503
namespace f4m_1421fc610 {
extern void Scaleform_String_ctor(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_4(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_4(int64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct_4((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + (argument1[1] + -1) * 8;
  if (value1 != 0) {
    Scaleform_String_ctor((uint64_t)(value1), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_1421fc610

// @f4 0x1421fc650
// Scaleform::ArrayData<Scaleform::GFx::FontResource *,Scaleform::AllocatorGH<Scaleform::GFx::FontResource *,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_1421fc660 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { class FontResource; }

    template<class T, int SID>
    struct AllocatorGH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421fc660
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<GFx::FontResource*, AllocatorGH<GFx::FontResource*, 2>, ArrayDefaultPolicy>::PushBack(GFx::FontResource* const& val);
}
}   // namespace f4m_1421fc660

// @f4 0x1421fc6d0
// Scaleform::ArrayData<Scaleform::GFx::MovieDataDef::SceneInfo,Scaleform::AllocatorLH<Scaleform::GFx::MovieDataDef::SceneInfo,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_1421fc6e0 {
// Scaleform types (not in shared headers; Q5 flagged, accepted)

namespace Scaleform {

template <class T, uint32_t N>
struct AllocatorLH {
    T stackData[N];
    T* pHeap;
};

struct ArrayDefaultPolicy {
    uint64_t Capacity;
};

template <class T, class Allocator, class Policy>
struct ArrayDataBase {
    T* Data;
    uint64_t Size;
    Allocator Allocator_;
    Policy Policy_;
};

template <class T, class Allocator, class Policy>
struct ArrayData : ArrayDataBase<T, Allocator, Policy> {
    void PushBack(const T& val);
};

struct AllocatorDHBase {
    void* pHeap;
};

template <class T, uint32_t N>
struct AllocatorDH : AllocatorDHBase {
    T stackData[N];
};

// ArrayDataDH - the inner data of ArrayDH (32 bytes total)
template <class T, class Pol>
struct ArrayDataDH {
    T* Data;
    uint64_t Size;
    Pol Policy;
    void* pHeap;
};

template <class T, uint32_t N, class Pol>
struct ArrayDH {
    ArrayDataDH<T, Pol> Data;
};

struct StringDH {
    uint16_t* Data;
    void* pHeap;
};

namespace GFx {

namespace MovieDataDef {

struct FrameLabelInfo {
    uint16_t* Name;
    unsigned int Frame;
};

struct SceneInfo {
    StringDH Name;
    unsigned int Offset;
    unsigned int NumFrames;
    ArrayDH<FrameLabelInfo, 2, ArrayDefaultPolicy> Labels;
};

} // namespace MovieDataDef

} // namespace GFx

} // namespace Scaleform

// External declarations (callees by FUN_ address)
void __fastcall Scaleform_ArrayDataBase_ResizeNoConstruct_5(
    Scaleform::ArrayDataBase<Scaleform::GFx::MovieDataDef::SceneInfo,
        Scaleform::AllocatorLH<Scaleform::GFx::MovieDataDef::SceneInfo, 2>,
        Scaleform::ArrayDefaultPolicy>* pThis,
    void* pArr,
    uint64_t newSize);

void __fastcall Scaleform_StringDH_CopyConstructHelper(
    Scaleform::StringDH* dst,
    const Scaleform::StringDH* src,
    void* heap);

void __fastcall Scaleform_ArrayDataDH_Append(
    Scaleform::ArrayDataDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,
        Scaleform::ArrayDefaultPolicy>* pThis,
    void* srcData,
    uint64_t srcSize);

// PushBack implementation
template <>
void Scaleform::ArrayData<
    Scaleform::GFx::MovieDataDef::SceneInfo,
    Scaleform::AllocatorLH<Scaleform::GFx::MovieDataDef::SceneInfo, 2>,
    Scaleform::ArrayDefaultPolicy>::PushBack(
    const Scaleform::GFx::MovieDataDef::SceneInfo& val) // src: PC_PDB_2019 0x1421fc6e0
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_5(this, this, this->Size + 1);

    Scaleform::GFx::MovieDataDef::SceneInfo* pNew =
        &this->Data[this->Size - 1];

    if (pNew != nullptr) {
        Scaleform_StringDH_CopyConstructHelper(&pNew->Name, &val.Name, val.Name.pHeap);
        pNew->Offset = val.Offset;
        pNew->NumFrames = val.NumFrames;
        Scaleform::ArrayDataDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,
            Scaleform::ArrayDefaultPolicy>* pLabels = &pNew->Labels.Data;
        pLabels->Data = nullptr;
        pLabels->Size = 0;
        pLabels->Policy.Capacity = 0;
        pLabels->pHeap = val.Labels.Data.pHeap;
        Scaleform_ArrayDataDH_Append(pLabels, val.Labels.Data.Data, val.Labels.Data.Size);
    }
}
}   // namespace f4m_1421fc6e0

// @f4 0x1421fc750
// Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_1421fc760 {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_2(Object* object, Object* target, uint64_t count);
void GFx_Resource_AddRef(void* source);

void Scaleform_ArrayData_PushBack(Object* object, void* const& source)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_2(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            GFx_Resource_AddRef(source);
        *last = source;
    }
}
}   // namespace f4m_1421fc760

// @f4 0x1421fc7b0
// Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,264>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_1421fc7c0 {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_3(Object* object, Object* target, uint64_t count);
void GFx_Resource_AddRef(void* source);

void Scaleform_ArrayData_PushBack_2(Object* object, void* const& source)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_3(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            GFx_Resource_AddRef(source);
        *last = source;
    }
}
}   // namespace f4m_1421fc7c0

// @f4 0x1421fc810
// Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,264>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_1421fc820 {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct(Object* object, Object* target, uint64_t count);
void GFx_Resource_AddRef(void* source);

void Scaleform_ArrayData_PushBack_3(Object* object, void* const& source)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            GFx_Resource_AddRef(source);
        *last = source;
    }
}
}   // namespace f4m_1421fc820

// @f4 0x1421fc870
// Scaleform::ArrayData<Scaleform::String,Scaleform::AllocatorGH<Scaleform::String,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_1421fc880 {
extern void Scaleform_String_ctor(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_4(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_4(int64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct_4((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + (argument1[1] + -1) * 8;
  if (value1 != 0) {
    Scaleform_String_ctor((uint64_t)(value1), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_1421fc880

// @f4 0x1421fcc90
// Scaleform::GFx::GFxMovieDataDefFileKeyInterface::Release   gfx_moviedef.cpp:1111
namespace f4m_1421fcca0 {
void Scaleform_RefCountImpl_Release(void*, void*);

void GFx_GFxMovieDataDefFileKeyInterface_Release(void* apArg1, void* apArg2)
{
    Scaleform_RefCountImpl_Release(apArg2, apArg2);
}
}   // namespace f4m_1421fcca0

// @f4 0x1421fcca0
// Scaleform::GFx::GFxMovieDefImplKeyInterface::Release   gfx_moviedef.cpp:2299
namespace f4m_1421fccb0 {
void Scaleform_RefCountImpl_Release(void*, void*);

void GFx_GFxMovieDefImplKeyInterface_Release(void* apArg1, void* apArg2)
{
    Scaleform_RefCountImpl_Release(apArg2, apArg2);
}
}   // namespace f4m_1421fccb0

// @f4 0x1421fccb0
// Scaleform::GFx::LoadProcess::ReportProgress   gfx_loadprocess.h:509
namespace f4m_1421fccc0 {
struct String
{
    void* m0;
    int m8;
    int mc;
    int m10;
    int m14;
};

struct TagInfo
{
    int m0;
    int m4;
    int m8;
    int mc;
};

struct Object5
{
    uint8_t pad0[0x8];
    volatile long m8;
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(Object5*);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

extern "C" String* Scaleform_String_ctor(String*, const String*, const TagInfo*, bool);

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(String*, bool);
};

struct Object2
{
    uint8_t pad0[0x28];
    Object4* m28;
};

struct LoadProcess
{
    uint8_t pad0[0x18];
    Object2* m18;

    void GFx_LoadProcess_ReportProgress(const String& fileURL, const TagInfo& tagInfo, bool calledFromDefSprite);
};

void LoadProcess::GFx_LoadProcess_ReportProgress(const String& fileURL, const TagInfo& tagInfo, bool calledFromDefSprite)
{
    Object4* pBindProcess = this->m18->m28;
    if (pBindProcess == 0)
        return;

    String str;
    int tag8 = tagInfo.m8;
    int tag12 = tagInfo.mc;
    int tag4 = tagInfo.m4;
    int tag0 = tagInfo.m0;

    Scaleform_String_ctor(&str, &fileURL, &tagInfo, calledFromDefSprite);
    str.m8 = tag0;
    str.mc = tag4;
    str.m10 = tag8;
    str.m14 = tag12;

    pBindProcess->vf2(&str, calledFromDefSprite);

    Object5* ref = (Object5*)(((uintptr_t)str.m0) & ~(uintptr_t)3);
    if (_InterlockedDecrement(&ref->m8) == 0)
        Scaleform_Memory_pGlobalHeap->vf12(ref);
}
}   // namespace f4m_1421fccc0

// @f4 0x1421fcd90
// Scaleform::ArrayDataBase<Scaleform::GFx::FontResource *,Scaleform::AllocatorGH<Scaleform::GFx::FontResource *,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1421fcda0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
class FontResource;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421fcda0
template <>
void ArrayDataBase<Scaleform::GFx::FontResource*, AllocatorGH<Scaleform::GFx::FontResource*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::GFx::FontResource*, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::FontResource**)Allocator::Realloc(Data, sizeof(Scaleform::GFx::FontResource*) * newCapacity);
        } else {
            Data = (Scaleform::GFx::FontResource**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::FontResource*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1421fcda0

// @f4 0x1421fce30
// Scaleform::ArrayDataBase<Scaleform::GFx::TimelineDef::Frame,Scaleform::AllocatorLH<Scaleform::GFx::TimelineDef::Frame,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1421fce40 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
class ExecuteTag;

class TimelineDef
{
public:
    struct Frame
    {
        Scaleform::GFx::ExecuteTag** pTagPtrList;
        unsigned int TagCount;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421fce40
template <>
void ArrayDataBase<Scaleform::GFx::TimelineDef::Frame, AllocatorLH<Scaleform::GFx::TimelineDef::Frame, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::TimelineDef::Frame, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::TimelineDef::Frame*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::TimelineDef::Frame) * newCapacity);
        } else {
            Data = (Scaleform::GFx::TimelineDef::Frame*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::TimelineDef::Frame) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1421fce40

// @f4 0x1421fced0
// Scaleform::ArrayDataBase<Scaleform::GFx::MovieDataDef::SceneInfo,Scaleform::AllocatorLH<Scaleform::GFx::MovieDataDef::SceneInfo,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1421fcee0 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

}

namespace Scaleform { namespace GFx { namespace MovieDataDef { struct SceneInfo { char pad[56]; }; }}}
namespace Scaleform {

// src: PC_PDB_2019 0x1421fcee0
template void ArrayDataBase<GFx::MovieDataDef::SceneInfo, AllocatorLH<GFx::MovieDataDef::SceneInfo, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity);

}
}   // namespace f4m_1421fcee0

// @f4 0x1421fcf70
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1421fcf80 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace GFx {
class MovieDefImpl;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421fcf80
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1421fcf80

// @f4 0x1421fd010
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,264>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1421fd020 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace GFx {
class MovieDefImpl;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421fd020
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 264>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 264> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1421fd020

// @f4 0x1421fd0b0
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,264>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1421fd0c0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace GFx {
class MovieDefImpl;
}
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421fd0c0
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, AllocatorLH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 264>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 264> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1421fd0c0

// @f4 0x1421fd150
// Scaleform::ArrayDataBase<Scaleform::String,Scaleform::AllocatorGH<Scaleform::String,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1421fd160 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

}

namespace Scaleform { class String { char pad[8]; }; }
namespace Scaleform {

// src: PC_PDB_2019 0x1421fd160
template void ArrayDataBase<String, AllocatorGH<String, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity);

}
}   // namespace f4m_1421fd160

// @f4 0x1421fd1f0
// Scaleform::AutoPtr<Scaleform::ArrayLH<Scaleform::GFx::MovieDataDef::SceneInfo,2,Scaleform::ArrayDefaultPolicy> >::Reset   sf_autoptr.h:74
namespace f4m_1421fd200 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_ConstructorMov_DestructArray(uint64_t, uint64_t);

void Scaleform_AutoPtr_Reset(int64_t *argument1,uint64_t *argument2,char argument3)
{
  uint64_t *value1;

  value1 = (uint64_t *)*argument1;
  if (value1 != argument2) {
    if ((value1 != (uint64_t *)0x0) && ((char)argument1[1] != '\0')) {
      *(uint8_t *)(argument1 + 1) = 0;
      Scaleform_ConstructorMov_DestructArray((uint64_t)(*value1), (uint64_t)(value1[1]));
      ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(*value1));
      ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value1));
    }
    *argument1 = (int64_t)argument2;
  }
  if ((argument2 == (uint64_t *)0x0) || (argument3 == '\0')) {
    *(uint8_t *)(argument1 + 1) = 0;
  }
  else {
    *(uint8_t *)(argument1 + 1) = 1;
  }
  return;
}
}   // namespace f4m_1421fd200

// @f4 0x1421fd290
// Scaleform::ArrayData<Scaleform::GFx::TimelineDef::Frame,Scaleform::AllocatorLH<Scaleform::GFx::TimelineDef::Frame,2>,Scaleform::ArrayDefaultPolicy>::Resize   sf_array.h:234
namespace f4m_1421fd2a0 {
namespace Scaleform
{
namespace GFx
{
namespace TimelineDef
{
struct Frame
{
    void* pTagPtrList;
    unsigned int TagCount;
};
}
}

template <class T, int N>
struct AllocatorLH
{
};

struct ArrayDefaultPolicy
{
};

template <class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

template <class T, class A, class P>
struct ArrayData : ArrayDataBase<T, A, P>
{
    void Resize(unsigned __int64 newSize);
};
}

// src: PC_PDB_2019 0x1421fd2a0
void Scaleform::ArrayData<Scaleform::GFx::TimelineDef::Frame, Scaleform::AllocatorLH<Scaleform::GFx::TimelineDef::Frame, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64 newSize)
{
    unsigned __int64 oldSize = this->Size;
    if (newSize < oldSize)
    {
        if (newSize < (this->Capacity >> 1))
        {
            this->Reserve(this, newSize);
        }
    }
    else if (newSize > this->Capacity)
    {
        this->Reserve(this, newSize + (newSize >> 2));
    }
    this->Size = newSize;
    if (newSize > oldSize)
    {
        Scaleform::GFx::TimelineDef::Frame* frame = this->Data + oldSize;
        unsigned __int64 count = newSize - oldSize;
        if (count != 0)
        {
            do
            {
                if (frame)
                {
                    frame->pTagPtrList = 0;
                    frame->TagCount = 0;
                }
                ++frame;
                --count;
            } while (count != 0);
        }
    }
}
}   // namespace f4m_1421fd2a0

// @f4 0x1421fd320
// Scaleform::ArrayDataBase<Scaleform::GFx::FontResource *,Scaleform::AllocatorGH<Scaleform::GFx::FontResource *,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_1421fd330 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void Scaleform_ArrayDataBase_Reserve(ArrData* self, void* heap, uint64_t newCap);

void target_1421fd330(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1421fd330

// @f4 0x1421fd380
// Scaleform::ArrayDataBase<Scaleform::GFx::TimelineDef::Frame,Scaleform::AllocatorLH<Scaleform::GFx::TimelineDef::Frame,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_1421fd390 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void Scaleform_ArrayDataBase_Reserve_2(ArrData* self, void* heap, uint64_t newCap);

void target_1421fd390(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_2(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_2(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1421fd390

// @f4 0x1421fd3e0
// Scaleform::ArrayDataBase<Scaleform::GFx::MovieDataDef::SceneInfo,Scaleform::AllocatorLH<Scaleform::GFx::MovieDataDef::SceneInfo,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_1421fd3f0 {
namespace Scaleform {

typedef size_t UPInt;

template <class T> class ConstructorMov {
public:
    static void DestructArray(T* p, UPInt count);
};

template <class T, int SID> struct AllocatorLH : ConstructorMov<T> {};

struct ArrayDefaultPolicy {
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity; // +0x00
};

namespace GFx {
class MovieDataDef {
public:
    struct SceneInfo {
        void* Name;        // +0x00
        uint32_t Offset;   // +0x08
        uint32_t NumFrames; // +0x0C
        void* Labels;      // +0x10
        UPInt LabelCount;  // +0x18
        UPInt LabelPolicy; // +0x20
        void* unk28;       // +0x28
        void* unk30;       // +0x30
    };
};
} // namespace GFx

template <class T, class Allocator, class SizePolicy> struct ArrayDataBase {
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;           // +0x00
    UPInt Size;        // +0x08
    SizePolicy Policy; // +0x10
};

// Changes the element count without constructing new elements: destroys the cut-off tail (shrinking the buffer when it
// drops below half its capacity) or grows the capacity by a quarter beyond the new size.
template <>
void ArrayDataBase<GFx::MovieDataDef::SceneInfo, AllocatorLH<GFx::MovieDataDef::SceneInfo, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(
    const void* pheapAddr, UPInt newSize) // src: PC_PDB_2019 0x1421fd3f0
{
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        AllocatorLH<GFx::MovieDataDef::SceneInfo, 2>::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1)) {
            Reserve(pheapAddr, newSize);
        }
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

} // namespace Scaleform
}   // namespace f4m_1421fd3f0

// @f4 0x1421fd480
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_1421fd490 {
namespace Scaleform
{
namespace GFx
{
class Resource
{
public:
    __declspec(nothrow) void Release();
};

class MovieDefImpl : public Resource {};
}

template <class T>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

private:
    T* pObject;
};

template <class T, int Stat>
struct AllocatorGH
{
    static void DestructArray(T* first, size_t count)
    {
        uintptr_t last = reinterpret_cast<uintptr_t>(first) + (count - 1) * sizeof(T);
        for (; count; last -= sizeof(T), --count)
            reinterpret_cast<T*>(last)->~T();
    }
};

struct ArrayDefaultPolicy
{
    size_t Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    __declspec(nothrow) void Reserve(const void* pheapAddr, size_t capacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

    T* Data;
    size_t Size;
    SizePolicy Policy;
};

typedef Ptr<GFx::MovieDefImpl> MovieDefPtr;

// src: PC_PDB_2019 0x1421fd490
template <>
void ArrayDataBase<MovieDefPtr, AllocatorGH<MovieDefPtr, 2>, ArrayDefaultPolicy>::
    ResizeNoConstruct(const void* pheapAddr, size_t newSize)
{
    if (newSize < Size)
    {
        AllocatorGH<MovieDefPtr, 2>::DestructArray(Data + newSize, Size - newSize);
        if (newSize < Policy.Capacity / 2)
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize / 4 + newSize);
    }
    Size = newSize;
}
}
}   // namespace f4m_1421fd490

// @f4 0x1421fd530
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,264>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_1421fd540 {
namespace Scaleform
{
	typedef unsigned __int64 UPInt;

	struct ArrayDefaultPolicy
	{
		UPInt GetCapacity() const { return Capacity; }

		UPInt Capacity;
	};

	template <class T, int SID>
	struct AllocatorGH
	{
		static void DestructArray(T* prange, UPInt count)
		{
			prange += count - 1;
			for (UPInt i = 0; i < count; ++i, --prange)
			{
				prange->~T();
			}
		}
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase
	{
		typedef T ValueType;

		void Reserve(const void* pheapAddr, UPInt newCapacity);

		void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

		ValueType* Data;
		UPInt Size;
		SizePolicy Policy;
	};

	namespace GFx
	{
		class Resource
		{
		public:
			void Release();
		};

		class MovieDefImpl : public Resource
		{
		};
	}

	template <class C>
	class Ptr
	{
	public:
		~Ptr()
		{
			if (pObject)
			{
				pObject->Release();
			}
		}

		C* pObject;
	};
}

// src: PC_PDB_2019 0x1421fd540
template <class T, class Allocator, class SizePolicy>
void Scaleform::ArrayDataBase<T, Allocator, SizePolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
	UPInt oldSize = Size;
	if (newSize < oldSize)
	{
		Allocator::DestructArray(Data + newSize, oldSize - newSize);
		if (newSize < (Policy.GetCapacity() >> 1))
		{
			Reserve(pheapAddr, newSize);
		}
	}
	else if (newSize > Policy.GetCapacity())
	{
		Reserve(pheapAddr, newSize + (newSize >> 2));
	}
	Size = newSize;
}

template void Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 264>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
}   // namespace f4m_1421fd540

// @f4 0x1421fd5e0
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,264>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_1421fd5f0 {
namespace Scaleform
{
namespace GFx
{
class Resource
{
public:
    __declspec(nothrow) void Release();
};

class MovieDefImpl : public Resource {};
}

template <class T>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

private:
    T* pObject;
};

template <class T, int Stat>
struct AllocatorLH
{
    static void DestructArray(T* first, size_t count)
    {
        uintptr_t last = reinterpret_cast<uintptr_t>(first) + (count - 1) * sizeof(T);
        for (; count; last -= sizeof(T), --count)
            reinterpret_cast<T*>(last)->~T();
    }
};

struct ArrayDefaultPolicy
{
    size_t Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    __declspec(nothrow) void Reserve(const void* pheapAddr, size_t capacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

    T* Data;
    size_t Size;
    SizePolicy Policy;
};

typedef Ptr<GFx::MovieDefImpl> MovieDefPtr;

// src: PC_PDB_2019 0x1421fd5f0
template <>
void ArrayDataBase<MovieDefPtr, AllocatorLH<MovieDefPtr, 264>, ArrayDefaultPolicy>::
    ResizeNoConstruct(const void* pheapAddr, size_t newSize)
{
    if (newSize < Size)
    {
        AllocatorLH<MovieDefPtr, 264>::DestructArray(Data + newSize, Size - newSize);
        if (newSize < Policy.Capacity / 2)
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize / 4 + newSize);
    }
    Size = newSize;
}
}
}   // namespace f4m_1421fd5f0

// @f4 0x1421fd690
// Scaleform::ArrayDataBase<Scaleform::String,Scaleform::AllocatorGH<Scaleform::String,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_1421fd6a0 {
// src: PC_PDB_2019 0x1421fd6a0 (function name, parameter names)
// src: PDB 1.10.155 (class templates, structs, members and layout of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class MemoryHeap, the virtual Free slot; the earlier slots are the heap's own)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t id, void* sysAlloc) = 0;
        virtual void DestroyArena(size_t id) = 0;
        virtual bool ArenaIsEmpty(size_t id) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
        virtual void SetLimitHandler(void* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const void* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const void* info) = 0;
        virtual void* Realloc(void* p, size_t newSize) = 0;
        virtual void Free(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (the atomic operation templates, written after the Scaleform GFx 4.3 source)
    struct AtomicOpsRawBase
    {
    };

    struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
    {
        typedef long T;
        static long ExchangeAdd_NoSync(volatile long* p, long val) { return _InterlockedExchangeAdd(p, val); }
    };

    template <class Impl>
    struct AtomicOpsRaw_DefImpl : public Impl
    {
    };

    template <int Width>
    struct AtomicOpsRaw
    {
    };

    template <>
    struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
    {
    };

    template <class Elem>
    class AtomicOps
    {
        typedef AtomicOpsRaw<sizeof(Elem)> Ops;
        typedef typename Ops::T T;
        typedef volatile typename Ops::T* PT;
        union C2T_union
        {
            Elem c;
            T t;
        };

    public:
        static Elem ExchangeAdd_NoSync(volatile Elem* p, Elem val)
        {
            C2T_union u;
            u.c = val;
            u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t);
            return u.c;
        }
    };

    // src: PDB 1.10.155 (class String, DataDesc with RefCount, GetData, destructor)
    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;
            volatile long RefCount;
            char Data[1];

            void Release()
            {
                if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }
        };

        String(const String& src) : HeapTypeBits(src.HeapTypeBits) { AtomicOps<long>::ExchangeAdd_NoSync(&GetData()->RefCount, 1); }
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(size_t)3); }

        size_t HeapTypeBits;
    };

    // src: PDB 1.10.155 (struct, the array policy: the capacity member)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}
        size_t GetMinCapacity() const { return 0; }
        size_t GetGranularity() const { return 4; }
        bool NeverShrinking() const { return 0; }
        size_t GetCapacity() const { return Capacity; }
        void SetCapacity(size_t c) { Capacity = c; }

    private:
        size_t Capacity;
    };

    // src: PDB 1.10.155 (struct, the allocation info passed to the heap: the statistics id)
    struct AllocInfo
    {
        AllocInfo() : StatId(0) {}
        AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId) {}
        AllocInfo(const AllocInfo& src) : StatId(src.StatId) {}

        unsigned StatId;
    };

    // The library's Memory class wraps the global heap; its pointer has no name in the shared map.
    class Memory
    {
    public:
        static void* Alloc(size_t size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
        static void* Realloc(void* p, size_t newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    // src: PDB 1.10.155 (allocator class template, the global-heap array allocator)
    template <int id>
    class AllocatorBaseGH
    {
    public:
        static void* Alloc(const void*, size_t size, const char*, unsigned) { return Memory::Alloc(size, AllocInfo(id, 0, 0)); }
        static void* Realloc(void* p, size_t newSize, const char*, unsigned) { return Memory::Realloc(p, newSize); }
        static void Free(void* p)
        {
            if (p)
                Memory::Free(p);
        }
    };

    template <class Elem, int id>
    struct AllocatorGH : public AllocatorBaseGH<id>
    {
        static void DestructArray(Elem* pdata, size_t count)
        {
            pdata += count - 1;
            for (size_t i = 0; i < count; ++i, --pdata)
                pdata->~Elem();
        }

        static bool IsMovable() { return true; }
        static void Construct(void* p, const Elem& source) { ::new (p) Elem(source); }
        static void Destruct(Elem* p) { p->~Elem(); }
    };

    // src: PDB 1.10.155 (class template, members Data, Size, Policy; GetCapacity, Reserve, ResizeNoConstruct)
    template <class Elem, class Alloc, class Pol>
    class ArrayDataBase
    {
    public:
        size_t GetCapacity() const { return Policy.GetCapacity(); }
        void Reserve(const void* pheapAddr, size_t newCapacity)
        {
            if (Policy.NeverShrinking() && newCapacity < GetCapacity())
                return;
            if (newCapacity < Policy.GetMinCapacity())
                newCapacity = Policy.GetMinCapacity();

            if (newCapacity == 0)
            {
                if (Data)
                {
                    Alloc::Free(Data);
                    Data = 0;
                }
                Policy.SetCapacity(0);
            }
            else
            {
                size_t gran = Policy.GetGranularity();
                newCapacity = (newCapacity + gran - 1) / gran * gran;
                if (Data)
                {
                    if (Alloc::IsMovable())
                    {
                        Data = (Elem*)Alloc::Realloc(Data, sizeof(Elem) * newCapacity, 0, 0);
                    }
                    else
                    {
                        Elem* newData = (Elem*)Alloc::Alloc(pheapAddr, sizeof(Elem) * newCapacity, 0, 0);
                        size_t i, s;
                        s = (Size < newCapacity) ? Size : newCapacity;
                        for (i = 0; i < s; ++i)
                        {
                            Alloc::Construct(&newData[i], Data[i]);
                            Alloc::Destruct(&Data[i]);
                        }
                        for (i = s; i < Size; ++i)
                            Alloc::Destruct(&Data[i]);
                        Alloc::Free(Data);
                        Data = newData;
                    }
                }
                else
                {
                    Data = (Elem*)Alloc::Alloc(pheapAddr, sizeof(Elem) * newCapacity, 0, 0);
                }
                Policy.SetCapacity(newCapacity);
            }
        }
        void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

        Elem* Data;
        size_t Size;
        Pol Policy;
    };

    // The target is an explicit specialization of the array base's member for this instance.
    template <>
    void ArrayDataBase<String, AllocatorGH<String, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, size_t newSize)
    {
        size_t oldSize = Size;

        if (newSize < oldSize)
        {
            AllocatorGH<String, 2>::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
            {
                Reserve(pheapAddr, newSize);
            }
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
}
}   // namespace f4m_1421fd6a0

// @f4 0x1421fdd90
// Scaleform::Hash<Scaleform::Render::ShapeMeshProvider *,Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>,Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider *>,Scaleform::AllocatorLH<Scal   sf_hash.h:1295
namespace f4m_1421fdda0 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void Scaleform_HashSetBase_Set_3(void*, void*, void*);

void Scaleform_Hash_Set(void* apArg1, void* apArg2, void* apArg3)
{
    StackObj20 tmp;
    tmp.m8 = apArg3;
    tmp.m0 = apArg2;
    Scaleform_HashSetBase_Set_3(apArg1, apArg1, &tmp);
}
}   // namespace f4m_1421fdda0

// @f4 0x1421fddb0
// Scaleform::Hash<Scaleform::GFx::ResourceId,Scaleform::StringLH,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId>,Scaleform::AllocatorLH<Scaleform::GFx::ResourceId,2>,Scaleform::HashNode<Scaleform::   sf_hash.h:1295
namespace f4m_1421fddc0 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void Scaleform_HashSetBase_Set(void*, void*, void*);

void Scaleform_Hash_Set_2(void* apArg1, void* apArg2, void* apArg3)
{
    StackObj20 tmp;
    tmp.m8 = apArg3;
    tmp.m0 = apArg2;
    Scaleform_HashSetBase_Set(apArg1, apArg1, &tmp);
}
}   // namespace f4m_1421fddc0

// @f4 0x1421fdde0
// Scaleform::GFx::MovieDefImpl::BindTaskData::SetBindState   gfx_moviedef.cpp:1928
namespace f4m_1421fddf0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
class Mutex
{
public:
    uint8_t unknown000[0x10];
    void DoLock();
    void Unlock();
};

class WaitCondition
{
public:
    void NotifyAll();
};
}

struct TaskSystem
{
    uint8_t unknown000[0x10];
    Scaleform::Mutex mutex;
    uint8_t unknown020[0x18];
    Scaleform::WaitCondition condition;
};

struct BindTaskData
{
    uint8_t unknown000[0xe0];
    uint32_t bindState;
    TaskSystem* taskSystem;
};

void MovieDefImpl_BindTaskData_SetBindState(BindTaskData* object, unsigned int state)
{
    TaskSystem* taskSystem = object->taskSystem;
    if (taskSystem)
    {
        taskSystem->mutex.DoLock();
        object->bindState = state;
        object->taskSystem->condition.NotifyAll();
        taskSystem->mutex.Unlock();
    }
    else
        object->bindState = state;
}
}   // namespace f4m_1421fddf0

// @f4 0x1421fded0
// Scaleform::StringHash<bool,Scaleform::AllocatorGH<bool,2> >::SetCaseInsensitive   sf_stringhash.h:77
namespace f4m_1421fdee0 {
struct StringData_1421fdee0 {
    uint64_t header;
    uint32_t unk08;
    char data[1];
};

struct StringRef_1421fdee0 {
    uintptr_t tagged;
};

struct KeyValue_1421fdee0 {
    const StringRef_1421fdee0* key;
    const uint8_t* value;
};

struct Table_1421fdee0 {
    uint64_t unk00;
    int64_t indexMask;
    uint8_t unk10[0x18];
    uint8_t entries[1];
};

struct Container_1421fdee0 {
    Table_1421fdee0* table;
};

extern "C" uint64_t Scaleform_String_BernsteinHashFunctionCIS(const void* text, uint64_t length, uint32_t seed);
extern "C" int64_t Scaleform_HashSetBase_findIndexCore_3(Container_1421fdee0* container, const StringRef_1421fdee0* const* key, uint64_t maskedHash);
extern "C" void Scaleform_HashSetBase_add_4(Container_1421fdee0* container, Container_1421fdee0* context, const KeyValue_1421fdee0* pair, uint64_t hash);

static inline uint64_t Hash_1421fdee0(const StringRef_1421fdee0* ref)
{
    StringData_1421fdee0* data = (StringData_1421fdee0*)(ref->tagged & ~3);
    const char* text = data->data;
    uint64_t length = data->header & 0x7fffffffffffffff;
    return Scaleform_String_BernsteinHashFunctionCIS(text, length, 0x1505);
}

void Scaleform_StringHash_SetCaseInsensitive(Container_1421fdee0* container, const StringRef_1421fdee0* key, const uint8_t* value)
{
    const StringRef_1421fdee0* keySlot = key;
    if (container->table != 0) {
        uint64_t hash = Hash_1421fdee0(key);
        int64_t index = Scaleform_HashSetBase_findIndexCore_3(container, &keySlot, container->table->indexMask & hash);
        if (index >= 0 && container->table != 0 && index <= container->table->indexMask) {
            container->table->entries[index * 0x20] = *value;
            return;
        }
    }
    KeyValue_1421fdee0 pair;
    pair.key = key;
    pair.value = value;
    StringData_1421fdee0* __restrict data = (StringData_1421fdee0*)(key->tagged & ~3);
    uint64_t hash = Scaleform_String_BernsteinHashFunctionCIS(data->data, data->header & 0x7fffffffffffffff, 5381);
    Scaleform_HashSetBase_add_4(container, container, &pair, hash);
}
}   // namespace f4m_1421fdee0

// @f4 0x1421fdfb0
// Scaleform::StringHashLH<unsigned int,2,Scaleform::String::NoCaseHashFunctor,Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>,Scaleform::HashsetCachedNodeEntry<Scaleform:   sf_stringhash.h:338
namespace f4m_1421fdfc0 {
namespace Scaleform {

class String { // src: PC_PDB_2019 0x1421fdfc0
public:
    struct NoCaseHashFunctor {};
    struct NoCaseKey {
        const String& Key;

        explicit NoCaseKey(const String& key) : Key(key) {}
    };

    static size_t BernsteinHashFunctionCIS(const void* data, size_t size, size_t seed);

    const char* ToCStr() const { return GetData()->Data; }
    size_t GetSize() const { return GetData()->Size & INT64_MAX; }

    // src: reasoned from the string size, character data, and heap tag.
    struct DataDesc {
        size_t Size;
        int32_t RefCount;
        char Data[1];
    };

    const DataDesc* GetData() const
    {
        return reinterpret_cast<const DataDesc*>(HeapTypeBits & ~uintptr_t(3));
    }

private:
    union {
        DataDesc* pData;
        uintptr_t HeapTypeBits;
    };
};

// src: PC_PDB_2019 0x1421fdfc0
template <class T, class HashF>
struct StringLH_HashNode {
    struct NodeHashF {};
    struct NodeAltHashF {};

    struct NodeRef {
        const String& Key;
        const T& Value;

        NodeRef(const String& key, const T& value) : Key(key), Value(value) {}
    };

    String Key;
    T Value;
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    ptrdiff_t NextInChain; // src: reasoned from the cached hash entry layout.
    size_t HashValue;
    T Value;
};

template <class T, int SID>
struct AllocatorLH;

template <class T, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    bool SetAlt(const String::NoCaseKey& key, const unsigned int& value)
    {
        if (pTable) {
            size_t hash = String::BernsteinHashFunctionCIS(key.Key.ToCStr(), key.Key.GetSize(), 5381);
            ptrdiff_t index = findIndexCore(key, hash & pTable->SizeMask);
            if (index >= 0 && pTable && index <= static_cast<ptrdiff_t>(pTable->SizeMask)) {
                pTable->Entries[index].Value.Value = value;
                return true;
            }
        }
        return false;
    }

    void Add(void* heap, const typename T::NodeRef& node, size_t hash)
    {
        add(heap, node, hash);
    }

private:
    // src: reasoned from the hash mask and entry layout.
    struct TableType {
        size_t EntryCount;
        size_t SizeMask;
        Entry Entries[1];
    };

    TableType* pTable;

    template <class K>
    ptrdiff_t findIndexCore(const K& key, size_t bucket) const;

    template <class Ref>
    void add(void* heap, const Ref& node, size_t hash);
};

template <class T, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<T, HashF, AltHashF, Allocator, Entry> {};

template <class T, int SID, class HashF, class Node, class Entry>
class StringHashLH {
public:
    void SetCaseInsensitive(const String& key, const T& value);

private:
    HashSet<Node, typename Node::NodeHashF, typename Node::NodeAltHashF, AllocatorLH<T, SID>, Entry> mHash;
};

typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> UIntHashNode;

// src: PC_PDB_2019 0x1421fdfc0
template <>
void StringHashLH<unsigned int, 2, String::NoCaseHashFunctor, UIntHashNode,
    HashsetCachedNodeEntry<UIntHashNode, UIntHashNode::NodeHashF> >::
    SetCaseInsensitive(const String& key, const unsigned int& value)
{
    String::NoCaseKey lookupKey(key);
    if (!mHash.SetAlt(lookupKey, value)) {
        const String::DataDesc* data = key.GetData();
        mHash.Add(this, UIntHashNode::NodeRef(key, value),
            String::BernsteinHashFunctionCIS(data->Data, data->Size & INT64_MAX, 5381));
    }
}

} // namespace Scaleform
}   // namespace f4m_1421fdfc0

// @f4 0x1421fe090
// Scaleform::StringHashLH<Scaleform::GFx::ResourceHandle,2,Scaleform::String::NoCaseHashFunctor,Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>,Scalefor   sf_stringhash.h:338
namespace f4m_1421fe0a0 {
namespace Scaleform {

class String
{
public:
    struct DataDesc
    {
        unsigned __int64 Size;
        unsigned int       Reserved;
        char               Text[1];
    };

    struct NoCaseHashFunctor
    {
    };

    DataDesc* pData;

    static unsigned __int64 BernsteinHashFunctionCIS(const void* text, unsigned __int64 length, unsigned __int64 seed);
};

namespace GFx {

class Resource
{
public:
    void AddRef();
    void Release();
};

struct ResourceHandle
{
    enum HandleType
    {
        RH_Pointer = 0
    };

    HandleType    HType;
    unsigned int  pad4;
    Resource*     pResource;
};

} // namespace GFx

} // namespace Scaleform

struct StringLHHashNodeRef
{
    const Scaleform::String*              pFirst;
    const Scaleform::GFx::ResourceHandle* pSecond;

    StringLHHashNodeRef(const Scaleform::String* first, const Scaleform::GFx::ResourceHandle* second)
        : pFirst(first), pSecond(second)
    {
    }
};

struct StringLHHashTable
{
    void*           p0;
    __int64         SizeMask;
    unsigned char   pad10[0x18];

    struct Node
    {
        unsigned int              HType;
        unsigned int              pad4;
        Scaleform::GFx::Resource* pResource;
        unsigned char             rest[0x18];
    } Nodes[1];
};

struct StringLHHashSet
{
    StringLHHashTable* pTable;
};

__int64 Scaleform_HashSetBase_findIndexCore_5(void*, const void*, unsigned __int64);
void    Scaleform_HashSetBase_add_6(void*, void*, const StringLHHashNodeRef&, unsigned __int64);

// src: PC_PDB_2019 0x1421fe0a0
void Scaleform_StringHashLH_SetCaseInsensitive_2(StringLHHashSet* hashSet, const Scaleform::String& key, const Scaleform::GFx::ResourceHandle& value)
{
    const Scaleform::String* hashKey = &key;

    if (hashSet->pTable != nullptr)
    {
        const Scaleform::String::DataDesc* desc =
            (const Scaleform::String::DataDesc*)((unsigned __int64)key.pData & ~(unsigned __int64)3);
        unsigned __int64 hash =
            Scaleform::String::BernsteinHashFunctionCIS(desc->Text, desc->Size & 0x7fffffffffffffff, 0x1505);
        __int64 index = Scaleform_HashSetBase_findIndexCore_5(hashSet, &hashKey, hash & hashSet->pTable->SizeMask);

        if (index >= 0 && hashSet->pTable != nullptr && index <= hashSet->pTable->SizeMask)
        {
            StringLHHashTable* table = hashSet->pTable;
            StringLHHashTable::Node* node = &table->Nodes[index];

            if (value.HType == Scaleform::GFx::ResourceHandle::RH_Pointer)
            {
                Scaleform::GFx::Resource* resource = value.pResource;
                if (resource != nullptr)
                    resource->AddRef();
            }
            if (node->HType == Scaleform::GFx::ResourceHandle::RH_Pointer)
            {
                Scaleform::GFx::Resource* oldResource = node->pResource;
                if (oldResource != nullptr)
                    oldResource->Release();
            }
            node->HType = value.HType;
            node->pResource = value.pResource;
            return;
        }
    }

    const Scaleform::String::DataDesc* desc =
        (const Scaleform::String::DataDesc*)((unsigned __int64)key.pData & ~(unsigned __int64)3);
    Scaleform_HashSetBase_add_6(hashSet, hashSet, StringLHHashNodeRef(&key, &value),
                  Scaleform::String::BernsteinHashFunctionCIS(desc->Text, desc->Size & 0x7fffffffffffffff, 0x1505));
}
}   // namespace f4m_1421fe0a0

// @f4 0x1421fe350
// Scaleform::GFx::MovieDataDef::LoadTaskData::SetMetadata   gfx_moviedef.cpp:799
namespace f4m_1421fe360 {
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);

void MovieDataDef_LoadTaskData_SetMetadata(int64_t argument1,uint64_t argument2,uint32_t argument3)
{
  int64_t value1;

  value1 = ((Callback3R)(*(uint64_t *)(**(int64_t **)(argument1 + 0x38) + 0x50)))((uint64_t)(*(int64_t **)(argument1 + 0x38)), (uint64_t)(argument3), (uint64_t)(0));
  *(int64_t *)(argument1 + 0xd8) = value1;
  if (value1 != 0) {
    *(uint32_t *)(argument1 + 0xe0) = argument3;
    memcpy((void *)(value1), (const void *)(argument2), (size_t)(argument3));
  }
  return;
}
}   // namespace f4m_1421fe360

// @f4 0x1421fe3d0
// Scaleform::GFx::ResourceBinding::SetOwnerDefImpl   gfx_resourcehandle.h:261
namespace f4m_1421fe3e0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);

void GFx_ResourceBinding_SetOwnerDefImpl(int64_t argument1,uint64_t argument2)
{
  EnterCriticalSection((void *)(argument1 + 0x18));
  *(uint64_t *)(argument1 + 0x48) = argument2;
                     LeaveCriticalSection((void *)(argument1 + 0x18));
  return;
}
}   // namespace f4m_1421fe3e0

// @f4 0x1421fe410
// Scaleform::GFx::MovieDefImpl::BindTaskData::SetResourceBindData   gfx_moviedef.cpp:2205
namespace f4m_1421fe420 {
namespace Scaleform {
namespace GFx {

class Resource
{
public:
    void AddRef();
    void Release();
};

struct ResourceDataNode
{
    char pad0[16];
    unsigned int BindIndex;
    char pad1[8];
};

struct ResourceBinding;

struct ResourceBindData
{
    Resource* pResource;
    ResourceBinding* pBinding;
};

struct ResourceBinding
{
    void SetBindData(unsigned int index, const ResourceBindData& bd);
};

class MovieDefImpl
{
public:
    class BindTaskData
    {
        char pad0[48];
        ResourceBinding mBinding;

    public:
        bool SetResourceBindData(ResourceDataNode* presnode, Resource* pres);
    };
};

// src: PC_PDB_2019 0x1421fe420
bool MovieDefImpl::BindTaskData::SetResourceBindData(ResourceDataNode* presnode, Resource* pres)
{
    ResourceBindData bd;
    bd.pResource = 0;
    bd.pBinding = &mBinding;
    if (pres)
        pres->AddRef();
    Resource* old = bd.pResource;
    if (old)
        old->Release();
    bd.pResource = pres;
    mBinding.SetBindData(presnode->BindIndex, bd);
    if (bd.pResource)
        bd.pResource->Release();
    return true;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421fe420

// @f4 0x1421fe660
// Scaleform::GFx::MovieDataDef::TranslateNumberToFrameString   gfx_moviedef.cpp:256
namespace f4m_1421fe670 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421fe670
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef long                SInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class T>
class AtomicValueBase
{
};
class Lock
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
}}
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
}}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
public:
    struct NoCaseHashFunctor
    {
    };
};
class StringLH : public String
{
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry>    SelfType;
    struct ConstIterator
    {
        const C*    operator -> () const
        {
            return &pHash->E(Index).Value;
        }
        void    operator ++ ()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask &&
                    pHash->E(Index).IsEmpty())
                {
                    Index++;
                }
            }
        }
        bool    operator == (const ConstIterator& it) const
        {
            if (IsEnd() && it.IsEnd())
            {
                return true;
            }
            else
            {
                return (pHash == it.pHash) && (Index == it.Index);
            }
        }
        bool    operator != (const ConstIterator& it) const
        {
            return ! (*this == it);
        }
        bool    IsEnd() const
        {
            return (pHash == 0) ||
                (pHash->pTable == 0) ||
                (Index > (SPInt)pHash->pTable->SizeMask);
        }
    public:
        ConstIterator(const SelfType* h, SPInt index)
            : pHash(h), Index(index)
        { }
    protected:
        const SelfType* pHash;
        SPInt           Index;
    };
    struct Iterator : public ConstIterator
    {
    public:
        Iterator(const SelfType* h, SPInt index)
            : ConstIterator(h, index)
        { }
    };
    Iterator    Begin()
    {
        if (pTable == 0)
            return Iterator(0, 0);
        UPInt  i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
        {
            i0++;
        }
        return Iterator(this, i0);
    }
    Iterator        End()           { return Iterator(0, 0); }
    ConstIterator   Begin() const   { return const_cast<SelfType*>(this)->Begin();     }
    ConstIterator   End() const     { return const_cast<SelfType*>(this)->End();   }
private:
    const Entry& E(UPInt index) const
    {
        return *(((Entry*) (pTable + 1)) + index);
    }
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    SPInt NextInChain;
    UPInt HashValue;
    C     Value;
    bool    IsEmpty() const            { return NextInChain == -2;  }
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
class ResourceReport
{
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
};
class TimelineDef : public CharacterDef
{
};
}}
namespace Scaleform {
template<class U, class HashF>
struct StringLH_HashNode
{
    StringLH   First;
    U          Second;
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class U, int SID = Stat_Default_Mem,
         class HashF = String::NoCaseHashFunctor,
         class HashNode = StringLH_HashNode<U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class StringHashLH
{
public:
    typedef AllocatorLH<U, SID>                               Allocator;
    typedef typename HashNode::NodeHashF                      HashNodeF;
    typedef HashSet<HashNode, HashNodeF,
                     typename HashNode::NodeAltHashF,
                     Allocator, Entry >                       Container;
    Container   mHash;
public:
    typedef typename Container::ConstIterator   ConstIterator;
    inline ConstIterator   Begin() const        { return mHash.Begin(); }
    inline ConstIterator   End() const          { return mHash.End();   }
};
}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
}}}
namespace Scaleform {
namespace GFx {
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
public:
    static const String* TranslateNumberToFrameString(const  StringHashLH<unsigned> &namedFrames,
        unsigned frameNumber, unsigned* exactFrameNumberForLabel = 0);
};
}}
namespace Scaleform { namespace GFx {
const String* MovieDataDef::TranslateNumberToFrameString(
    const  StringHashLH<unsigned> &namedFrames,
    unsigned frameNumber, unsigned* exactFrameNumberForLabel)
{
    StringHashLH<unsigned>::ConstIterator it = namedFrames.Begin();
    unsigned exctFrame = 0;
    const String* frameName = 0;
    for (; it != namedFrames.End(); ++it)
    {
        if (frameNumber >= it->Second && it->Second >= exctFrame)
        {
            exctFrame = it->Second;
            frameName = &it->First;
        }
    }
    if (exactFrameNumberForLabel)
        *exactFrameNumberForLabel = exctFrame;
    return frameName;
}
}}
}   // namespace f4m_1421fe670

// @f4 0x1421fe750
// Scaleform::GFx::GFxPlaceObjectUnpacked::Unpack   gfx_moviedef.h:1796
namespace f4m_1421fe760 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x70];
    void* m70; // +0x70
    void* m78; // +0x78
    int m80; // +0x80
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void GFx_CharPosInfo_op_assign(void*, void*);

void GFx_GFxPlaceObjectUnpacked_Unpack(Object2* apArg1, Object* apArg2)
{
    apArg2->m78 = 0;
    apArg2->m70 = 0;
    apArg2->m80 = 0;
    GFx_CharPosInfo_op_assign(apArg2, &apArg1->m10);
}
}   // namespace f4m_1421fe760

// @f4 0x1421fe770
// Scaleform::GFx::MovieDefImpl::BindTaskData::UpdateBindingFrame   gfx_moviedef.cpp:1966
namespace f4m_1421fe780 {
struct Object;

struct Object
{
    uint8_t pad0[0xf0];
    int mf0; // +0xf0
    int mf4; // +0xf4
};


void MovieDefImpl_BindTaskData_UpdateBindingFrame(Object* apArg1, int apArg2, int apArg3)
{
    apArg1->mf4 = apArg3;
    apArg1->mf0 = apArg2;
}
}   // namespace f4m_1421fe780

// @f4 0x1421fe780
// Scaleform::GFx::MovieDataDef::LoadTaskData::UpdateLoadState   gfx_moviedef.cpp:726
namespace f4m_1421fe790 {
// src: PC_PDB_2019 0x1421fe790 (declaration types; members are read and written at byte offsets)

void Scaleform_Mutex_DoLock(uint8_t*);
void Scaleform_WaitCondition_NotifyAll(uint8_t*);
void Scaleform_Mutex_Unlock(uint8_t*);

void MovieDataDef_LoadTaskData_UpdateLoadState(uint8_t* self, uint32_t a1, int32_t a2)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    t0 = *(uint64_t*)(self + 0xf8);
    if ((t0 != (uint64_t)0)) {
        Scaleform_Mutex_DoLock((uint8_t*)(t0 + (uint64_t)0x10));
        t1 = *(uint64_t*)(self + 0xf8);
        *(uint32_t*)(self + 0xe8) = a1;
        *(uint32_t*)(self + 0xe4) = (uint32_t)a2;
        Scaleform_WaitCondition_NotifyAll((uint8_t*)(t1 + (uint64_t)0x38));
        Scaleform_Mutex_Unlock((uint8_t*)(t0 + (uint64_t)0x10));
        v0 = t0;
    } else {
        *(uint32_t*)(self + 0xe8) = a1;
        *(uint32_t*)(self + 0xe4) = (uint32_t)a2;
        v0 = (uint64_t)0;
    }
}
}   // namespace f4m_1421fe790

// @f4 0x1421fe810
// `Scaleform::GFx::MovieBindProcess::FinishBinding'::`5'::ImagePackVisitor::Visit   gfx_moviedef.cpp:1744
namespace f4m_1421fe820 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual __int64 Unk_04(__int64);
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02(__int64, __int64);
};

extern unsigned char DAT_142eca830[];
extern unsigned char DAT_142eca840[];
__int64 Scaleform_HashSetBase_findIndex(__int64, __int64);
__int64 strstr(__int64, __int64);

void f_5_ImagePackVisitor_Visit(__int64 obj, __int64 unused, __int64 value, __int64 unused2, __int64 value2)
{
    __int64 value3;
    __int64 ptr;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    unsigned char flag;
    unsigned char flag2;
    value3 = ((VObject*)*(__int64*)((char*)obj + 8))->Unk_04(value);
    ptr = *(__int64*)((char*)obj + 0x10);
    value4 = Scaleform_HashSetBase_findIndex(ptr, value3 + 16);
    if (value4 >= 0) {
        value5 = value4 + (value4 << 1);
        value4 = *(__int64*)ptr;
        value6 = value4 + ((value5 + 4) << 3);
    } else {
        value6 = 0;
    }
    flag = value6 == 0;
    if (value2 != 0) {
        value4 = strstr(value2, (__int64)DAT_142eca830);
        if (value4 == 0) {
            value4 = strstr(value2, (__int64)DAT_142eca840);
            if (value4 == 0) goto done;
        }
        flag2 = 1;
        goto done2;
    }
    done:
    flag2 = 0;
    done2:
    if (flag == 0) {
        if (flag2 == 0) goto done3;
    }
    ((VObject2*)*(__int64*)((char*)obj + 8))->Unk_02(value, value2);
    done3:
    return;
}
}   // namespace f4m_1421fe820

// @f4 0x1421ff100
// Scaleform::GFx::MovieDefImpl::WaitForFrame   gfx_moviedef.h:1477
namespace f4m_1421ff110 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

void MovieDataDef_LoadTaskData_WaitForFrame(void*);

void GFx_MovieDefImpl_WaitForFrame(Object* apArg1)
{
    MovieDataDef_LoadTaskData_WaitForFrame(apArg1->m38->m18->m40);
}
}   // namespace f4m_1421ff110

// @f4 0x1421ff2c0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::ShapeMeshProvider *,Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>,Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider *>    sf_hash.h:829
namespace f4m_1421ff2d0 {
// src: PC_PDB_2019 0x1421ff2d0

namespace Scaleform {

typedef unsigned __int64 UPInt;

template <class T, int SID>
struct AllocatorLH {};

struct PrimBase_1421ff2d0 {
    virtual void prim0();
    void* primPad;
};
struct RefBase_1421ff2d0 {
    virtual void unk0();
    virtual void unk8();
    virtual void Release();
};

namespace Render {
class ShapeMeshProvider : public PrimBase_1421ff2d0, public RefBase_1421ff2d0 {};
}

template <class T>
class Ptr {
public:
    T* pObject;
    Ptr() : pObject(0) {}
    Ptr(T* p) : pObject(p) {}
    ~Ptr() { if (pObject) pObject->Release(); }
};

template <class C>
class FixedSizeHash {
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }
    UPInt operator()(const C& data) const
    {
        const unsigned char* p = (const unsigned char*)&data;
        return SDBM_Hash(p, sizeof(C));
    }
};

template <class C, class U, class H>
struct HashNode {
    C First;
    U Second;

    inline UPInt GetHash() const { return H()(First); }

    struct NodeHashF
    {
        UPInt operator()(const C& data) const { return H()(data); }
    };
    struct NodeAltHashF
    {
        UPInt operator()(const C& data) const { return H()(data); }
    };
};

template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    __int64 NextInChain;
    UPInt HashValue;
    C Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~C(); NextInChain = -2; }
};

namespace Alg {
    unsigned char UpperBit(UPInt);
}

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        UPInt EntryCount;
        UPInt SizeMask;
        // Entry array follows this structure in memory.
    };

    TableType* pTable;

    HashSetBase() {}

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void Clear();

private:
    template <class K>
    void add(void* pheap, const K& value, UPInt hash);

    void setRawCapacity(void* pheapAddr, UPInt newSize);
};

extern "C" void* const Scaleform_Memory_pGlobalHeap;

} // namespace Scaleform

typedef Scaleform::Render::ShapeMeshProvider ShapeMeshProvider;
typedef Scaleform::Ptr<ShapeMeshProvider> PtrSMP;
typedef Scaleform::HashNode<ShapeMeshProvider*, PtrSMP, Scaleform::FixedSizeHash<ShapeMeshProvider*> > Node;
typedef Node::NodeHashF NodeHashF;
typedef Node::NodeAltHashF NodeAltHashF;
typedef Scaleform::HashsetCachedNodeEntry<Node, NodeHashF> Entry;
typedef Scaleform::HashSetBase<Node, NodeHashF, NodeAltHashF,
                               Scaleform::AllocatorLH<ShapeMeshProvider*, 2>, Entry> HashSet;
typedef HashSet::TableType TableType;
typedef Scaleform::UPInt UPInt;

struct AllocInfo { int Id; };

extern "C" void Scaleform_HashSetBase_add_12(void* pThis, void* pheap, void const* value, UPInt hash);

void HashSet::setRawCapacity(void* pheapAddr, UPInt newSize)
{
    if (newSize == 0)
    {
        Clear();
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform::Alg::UpperBit(newSize - 1) + 1;
        newSize = (UPInt)1 << bits;
    }

    HashSet newHash;
    AllocInfo info;
    info.Id = 2;
    newHash.pTable = 0;
    void** vtbl = *(void***)Scaleform::Scaleform_Memory_pGlobalHeap;
    newHash.pTable = (TableType*)
        ((void* (__fastcall*)(void*, void*, UPInt, AllocInfo*))vtbl[0x70 / 8])
            (Scaleform::Scaleform_Memory_pGlobalHeap, pheapAddr,
             sizeof(TableType) + sizeof(Entry) * newSize, &info);

    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    UPInt i, n;
    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;
    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            Entry* e = &E(i);
            if (e->IsEmpty() == false)
            {
                Scaleform_HashSetBase_add_12(&newHash, pheapAddr, &e->Value, NodeHashF()(e->Value.First));
                e->Clear();
            }
        }
        void** vt2 = *(void***)Scaleform::Scaleform_Memory_pGlobalHeap;
        ((void (__fastcall*)(void*, void*))vt2[0x60 / 8])(Scaleform::Scaleform_Memory_pGlobalHeap, pTable);
    }
    pTable = newHash.pTable;
    newHash.pTable = 0;
}
}   // namespace f4m_1421ff2d0

// @f4 0x1421ff440
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::ResourceHandle,Scaleform::GFx::ResourceId::HashOp>,Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::GFx::   sf_hash.h:829
namespace f4m_1421ff450 {
struct AllocInfo {
    uint32_t StatId;
};

class MemoryHeap {
public:
    virtual void v00() = 0;
    virtual void v08() = 0;
    virtual void v10() = 0;
    virtual void v18() = 0;
    virtual void v20() = 0;
    virtual void v28() = 0;
    virtual void v30() = 0;
    virtual void v38() = 0;
    virtual void v40() = 0;
    virtual void v48() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0; // +0x50
    virtual void v58() = 0;
    virtual void Free(void* ptr) = 0; // +0x60
    virtual void v68() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0; // +0x70
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Alg {
    uint8_t __cdecl UpperBit(uint64_t val);
}

struct StringDataDesc {
    uint64_t Size;
    volatile long RefCount;
    char Data[1];
};

class String {
public:
    uintptr_t HeapTypeBits;

    __forceinline StringDataDesc* GetData() const {
        return reinterpret_cast<StringDataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }
    __forceinline const char* ToCStr() const { return GetData()->Data; }

    __forceinline ~String() {
        StringDataDesc* p = GetData();
        if (_InterlockedDecrement(&p->RefCount) == 0) {
            Scaleform_Memory_pGlobalHeap->Free(p);
        }
    }

    static uint64_t __cdecl BernsteinHashFunction(const void* pdataIn, uint64_t size, uint64_t seed);
    static uint64_t __cdecl BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);

    struct NoCaseHashFunctor {
        __forceinline uint64_t operator()(const String& s) const {
            StringDataDesc* d = s.GetData();
            return String::BernsteinHashFunctionCIS(d->Data, d->Size & 0x7fffffffffffffffULL, 5381);
        }
    };
};

class StringLH : public String {};

template <class T, int SID>
struct AllocatorLH {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    uint64_t operator()(const T& data) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    HashSetBase() : pTable(0) {}

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key) {
        uint64_t hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);

    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

template <class T, int SID>
struct AllocatorDH {};

template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline ~Ptr() {
        if (pObject) {
            pObject->Release();
        }
    }
};

class RefCountNTSImpl {
public:
    void Release() const;
};

namespace GFx {
class Resource {
public:
    void Release();
};
class ResourceHandle {
public:
    uint32_t HType;
    uint32_t unk04;
    Resource* pResource;
    __forceinline ~ResourceHandle() {
        if (HType == 0 && pResource) {
            pResource->Release();
        }
    }
};
class ResourceId {
public:
    uint32_t Id;
    class HashOp {
    public:
        __forceinline uint64_t operator()(const ResourceId& id) const {
            return (id.Id >> 8) ^ id.Id;
        }
    };
};
}

typedef HashNode<GFx::ResourceId, GFx::ResourceHandle, GFx::ResourceId::HashOp> ValT;
typedef HashsetNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<GFx::ResourceId, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ff450
template <>
void TargetHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    AllocInfo info;
    info.StatId = 2;
    TargetHashSet newHash;
    newHash.pTable = static_cast<TableType*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(pTable);
    }

    pTable = newHash.pTable;
}
}
}   // namespace f4m_1421ff450

// @f4 0x1421ff5a0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::StringLH,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >,Scaleform::HashNode<Scaleform::GFx::ResourceId,Scalefor   sf_hash.h:829
namespace f4m_1421ff5b0 {
// src: PC_PDB_2019 0x1421ff5b0
// Scaleform/GFx/GFx_MovieDef.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(void* pheap, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheap)->Alloc(size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C, class HashF>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}


namespace Scaleform
{
    class String
    {
    public:
        enum FlagConstants
        {
            HeapTypeMask = 3
        };

        struct DataDesc
        {
            void Release()
            {
                if (_InterlockedDecrement((long*)&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            volatile int RefCount;
            char Data[1];
        };

        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~UPInt(HeapTypeMask)); }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    namespace GFx
    {
        class ResourceId
        {
        public:
            unsigned int Id;
        };
    }
}

typedef Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::StringLH, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> > NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ResourceId, 2>,
                               Scaleform::HashsetCachedNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;

template <>
void HashSetType::setRawCapacity(void* pheapAddr, Scaleform::UPInt newSize)
{
    if (newSize == 0)
    {
        Clear();
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform::Alg::UpperBit(newSize - 1) + 1;
        newSize = Scaleform::UPInt(1) << bits;
    }

    SelfType newHash;
    newHash.pTable = (TableType*)AllocatorType::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryType) * newSize);

    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    Scaleform::UPInt i, n;

    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;

    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            EntryType* e = &E(i);
            if (e->IsEmpty() == false)
            {
                newHash.Add(pheapAddr, e->Value);
                e->Clear();
            }
        }

        AllocatorType::Free(pTable);
    }

    pTable = newHash.pTable;
    newHash.pTable = 0;
}
}   // namespace f4m_1421ff5b0

// @f4 0x1421ff720
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>,Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>::NodeHashF,Scal   sf_hash.h:829
namespace f4m_1421ff730 {
struct AllocInfo {
    uint32_t StatId;
};

class MemoryHeap {
public:
    virtual void v00() = 0;
    virtual void v08() = 0;
    virtual void v10() = 0;
    virtual void v18() = 0;
    virtual void v20() = 0;
    virtual void v28() = 0;
    virtual void v30() = 0;
    virtual void v38() = 0;
    virtual void v40() = 0;
    virtual void v48() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0; // +0x50
    virtual void v58() = 0;
    virtual void Free(void* ptr) = 0; // +0x60
    virtual void v68() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0; // +0x70
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Alg {
    uint8_t __cdecl UpperBit(uint64_t val);
}

struct StringDataDesc {
    uint64_t Size;
    volatile long RefCount;
    char Data[1];
};

class String {
public:
    uintptr_t HeapTypeBits;

    __forceinline StringDataDesc* GetData() const {
        return reinterpret_cast<StringDataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }
    __forceinline const char* ToCStr() const { return GetData()->Data; }

    __forceinline ~String() {
        StringDataDesc* p = GetData();
        if (_InterlockedDecrement(&p->RefCount) == 0) {
            Scaleform_Memory_pGlobalHeap->Free(p);
        }
    }

    static uint64_t __cdecl BernsteinHashFunction(const void* pdataIn, uint64_t size, uint64_t seed);
    static uint64_t __cdecl BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);

    struct NoCaseHashFunctor {
        __forceinline uint64_t operator()(const String& s) const {
            StringDataDesc* d = s.GetData();
            return String::BernsteinHashFunctionCIS(d->Data, d->Size & 0x7fffffffffffffffULL, 5381);
        }
    };
};

class StringLH : public String {};

template <class T, int SID>
struct AllocatorLH {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    uint64_t operator()(const T& data) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    HashSetBase() : pTable(0) {}

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key) {
        uint64_t hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);

    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

typedef HashNode<String, bool, String::NoCaseHashFunctor> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorGH<bool, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ff730
template <>
void TargetHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    AllocInfo info;
    info.StatId = 2;
    TargetHashSet newHash;
    newHash.pTable = static_cast<TableType*>(Scaleform_Memory_pGlobalHeap->Alloc(sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        if (pTable) { Scaleform_Memory_pGlobalHeap->Free(pTable); }
    }

    pTable = newHash.pTable;
}
}
}   // namespace f4m_1421ff730

// @f4 0x1421ff8b0
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>::NodeHashF,Scalef   sf_hash.h:829
namespace f4m_1421ff8c0 {
struct AllocInfo {
    uint32_t StatId;
};

class MemoryHeap {
public:
    virtual void v00() = 0;
    virtual void v08() = 0;
    virtual void v10() = 0;
    virtual void v18() = 0;
    virtual void v20() = 0;
    virtual void v28() = 0;
    virtual void v30() = 0;
    virtual void v38() = 0;
    virtual void v40() = 0;
    virtual void v48() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0; // +0x50
    virtual void v58() = 0;
    virtual void Free(void* ptr) = 0; // +0x60
    virtual void v68() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0; // +0x70
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Alg {
    uint8_t __cdecl UpperBit(uint64_t val);
}

struct StringDataDesc {
    uint64_t Size;
    volatile long RefCount;
    char Data[1];
};

class String {
public:
    uintptr_t HeapTypeBits;

    __forceinline StringDataDesc* GetData() const {
        return reinterpret_cast<StringDataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }
    __forceinline const char* ToCStr() const { return GetData()->Data; }

    __forceinline ~String() {
        StringDataDesc* p = GetData();
        if (_InterlockedDecrement(&p->RefCount) == 0) {
            Scaleform_Memory_pGlobalHeap->Free(p);
        }
    }

    static uint64_t __cdecl BernsteinHashFunction(const void* pdataIn, uint64_t size, uint64_t seed);
    static uint64_t __cdecl BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);

    struct NoCaseHashFunctor {
        __forceinline uint64_t operator()(const String& s) const {
            StringDataDesc* d = s.GetData();
            return String::BernsteinHashFunctionCIS(d->Data, d->Size & 0x7fffffffffffffffULL, 5381);
        }
    };
};

class StringLH : public String {};

template <class T, int SID>
struct AllocatorLH {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    uint64_t operator()(const T& data) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    HashSetBase() : pTable(0) {}

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key) {
        uint64_t hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);

    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

typedef StringLH_HashNode<uint32_t, String::NoCaseHashFunctor> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<uint32_t, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ff8c0
template <>
void TargetHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    AllocInfo info;
    info.StatId = 2;
    TargetHashSet newHash;
    newHash.pTable = static_cast<TableType*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(pTable);
    }

    pTable = newHash.pTable;
}
}
}   // namespace f4m_1421ff8c0

// @f4 0x1421ffbe0
// Scaleform::HashSetBase<Scaleform::String,Scaleform::String::NoCaseHashFunctor,Scaleform::String::NoCaseHashFunctor,Scaleform::AllocatorGH<Scaleform::String,2>,Scaleform::HashsetCachedEntry<Scaleform::   sf_hash.h:829
namespace f4m_1421ffbf0 {
struct AllocInfo {
    uint32_t StatId;
};

class MemoryHeap {
public:
    virtual void v00() = 0;
    virtual void v08() = 0;
    virtual void v10() = 0;
    virtual void v18() = 0;
    virtual void v20() = 0;
    virtual void v28() = 0;
    virtual void v30() = 0;
    virtual void v38() = 0;
    virtual void v40() = 0;
    virtual void v48() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0; // +0x50
    virtual void v58() = 0;
    virtual void Free(void* ptr) = 0; // +0x60
    virtual void v68() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0; // +0x70
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Alg {
    uint8_t __cdecl UpperBit(uint64_t val);
}

struct StringDataDesc {
    uint64_t Size;
    volatile long RefCount;
    char Data[1];
};

class String {
public:
    uintptr_t HeapTypeBits;

    __forceinline StringDataDesc* GetData() const {
        return reinterpret_cast<StringDataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }
    __forceinline const char* ToCStr() const { return GetData()->Data; }

    __forceinline ~String() {
        StringDataDesc* p = GetData();
        if (_InterlockedDecrement(&p->RefCount) == 0) {
            Scaleform_Memory_pGlobalHeap->Free(p);
        }
    }

    static uint64_t __cdecl BernsteinHashFunction(const void* pdataIn, uint64_t size, uint64_t seed);
    static uint64_t __cdecl BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);

    struct NoCaseHashFunctor {
        __forceinline uint64_t operator()(const String& s) const {
            StringDataDesc* d = s.GetData();
            return String::BernsteinHashFunctionCIS(d->Data, d->Size & 0x7fffffffffffffffULL, 5381);
        }
    };
};

class StringLH : public String {};

template <class T, int SID>
struct AllocatorLH {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    uint64_t operator()(const T& data) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    HashSetBase() : pTable(0) {}

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key) {
        uint64_t hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);

    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

typedef String ValT;
typedef String::NoCaseHashFunctor HashT;
typedef HashsetCachedEntry<ValT, HashT> EntryT;
typedef HashSetBase<ValT, HashT, HashT, AllocatorGH<String, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ffbf0
template <>
void TargetHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    AllocInfo info;
    info.StatId = 2;
    TargetHashSet newHash;
    newHash.pTable = static_cast<TableType*>(Scaleform_Memory_pGlobalHeap->Alloc(sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        if (pTable) { Scaleform_Memory_pGlobalHeap->Free(pTable); }
    }

    pTable = newHash.pTable;
}
}
}   // namespace f4m_1421ffbf0

// @f4 0x142b1af80
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_allocator.h:352
namespace f4m_142b1af90 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Render_Matrix3x4_Identity;

// Sets the global matrix to identity.
void init_Identity()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.entry[0][0] = 1.0f;
    Render_Matrix3x4_Identity.entry[1][1] = 1.0f;
    Render_Matrix3x4_Identity.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b1af90

// @f4 0x142b1afc0
// Scaleform::GFx::`dynamic initializer for 'GFxMovieDataDefFileKeyInterface_Instance''   gfx_moviedef.cpp:1145
namespace f4m_142b1afd0 {
void Scaleform_GFx_destroy_GFxMovieDataDefFileKeyInterface_Instance();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void Scaleform_GFx_init_GFxMovieDataDefFileKeyInterface_Instance()
{
    atexit_f(Scaleform_GFx_destroy_GFxMovieDataDefFileKeyInterface_Instance);
}
}   // namespace f4m_142b1afd0

// @f4 0x142b1afd0
// Scaleform::GFx::`dynamic initializer for 'GFxMovieDefImplKeyInterface_Instance''   gfx_moviedef.cpp:2321
namespace f4m_142b1afe0 {
void Scaleform_GFx_destroy_GFxMovieDefImplKeyInterface_Instance();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void Scaleform_GFx_init_GFxMovieDefImplKeyInterface_Instance()
{
    atexit_f(Scaleform_GFx_destroy_GFxMovieDefImplKeyInterface_Instance);
}
}   // namespace f4m_142b1afe0

// @f4 0x142c016f0
// Scaleform::GFx::`dynamic atexit destructor for 'GFxMovieDataDefFileKeyInterface_Instance''
namespace f4m_142c01700 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142eca020;
extern void* GFxMovieDataDefFileKeyInterface_Instance_f;

void Scaleform_GFx_destroy_GFxMovieDataDefFileKeyInterface_Instance()
{
    GFxMovieDataDefFileKeyInterface_Instance_f = &DAT_142eca020;
}
}   // namespace f4m_142c01700

// @f4 0x142c01700
// Scaleform::GFx::`dynamic atexit destructor for 'GFxMovieDefImplKeyInterface_Instance''
namespace f4m_142c01710 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142eca020;
extern void* GFxMovieDefImplKeyInterface_Instance_f;

void Scaleform_GFx_destroy_GFxMovieDefImplKeyInterface_Instance()
{
    GFxMovieDefImplKeyInterface_Instance_f = &DAT_142eca020;
}
}   // namespace f4m_142c01710
