#include "f4_common.h"
#include <string.h>
#include <intrin.h>

// @f4 0x1422e4130
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<Scaleform::GFx::FontMap::MapEntry,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<Scaleform::GFx::FontMap::MapEntry,Scaleform::St   sf_hash.h:263
namespace f4m_1422e4140 {
// src: PC_PDB_2019 0x1422e4140
//
// Hash set insert for the font-name map: hashes the entry's name case-insensitively, looks the entry
// up through the cached-hash table, rewrites the value in place when present and otherwise adds it.

namespace Scaleform
{

class String
{
public:
	static unsigned __int64 BernsteinHashFunctionCIS(void const* pdataIn, unsigned __int64 size,
													 unsigned __int64 seed = 5381);

	void operator=(const String& src);

	struct DataDesc
	{
		unsigned __int64 Size;	// 0x00
		int RefCount;			// 0x08
		char Data[1];			// 0x0C

		unsigned __int64 GetSize() const
		{
			return Size & ~(unsigned __int64(1) << (sizeof(unsigned __int64) * 8 - 1));
		}
	};

	union DataDescUnion
	{
		DataDesc* pData;
		unsigned __int64 HeapTypeBits;
	};

	DataDesc* GetData() const
	{
		DataDescUnion u;
		u.pData = pData;
		u.HeapTypeBits = (u.HeapTypeBits & ~(unsigned __int64)3);
		return u.pData;
	}

	unsigned __int64 GetSize() const
	{
		return GetData()->GetSize();
	}

	operator const char*() const
	{
		return GetData()->Data;
	}

	// Case-insensitive hash functor used by the string-keyed tables.
	struct NoCaseHashFunctor
	{
		unsigned __int64 operator()(const String& data) const
		{
			unsigned __int64 size = data.GetSize();
			return String::BernsteinHashFunctionCIS((const char*)data, size);
		}
	};

	union
	{
		DataDesc* pData;		// 0x00
		unsigned __int64 HeapTypeBits;
	};
};

class StringLH : public String
{
public:
	void operator=(const String& src)
	{
		String::operator=(src);
	}
};

namespace GFx
{

class FontMap
{
public:
	enum MapFontFlags
	{
		MFF_Original = 0x0000
	};

	class MapEntry
	{
	public:
		String Name;			// 0x00
		float ScaleFactor;		// 0x08
		MapFontFlags Flags;		// 0x0C

		MapEntry& operator=(const MapEntry& src)
		{
			Name = src.Name;
			ScaleFactor = src.ScaleFactor;
			Flags = src.Flags;
			return *this;
		}
	};
};

}	// namespace GFx

template <class U, class HashF>
struct StringLH_HashNode
{
	StringLH First;	// 0x00
	U Second;		// 0x08

	struct NodeRef
	{
		const String* pFirst;	// 0x00
		const U* pSecond;		// 0x08

		NodeRef(const String& f, const U& s) : pFirst(&f), pSecond(&s) { }
		NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) { }

		unsigned __int64 GetHash() const
		{
			return HashF()(*pFirst);
		}

		operator const String&() const
		{
			return *pFirst;
		}
	};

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
	};

	void operator=(const NodeRef& src)
	{
		First = *src.pFirst;
		Second = *src.pSecond;
	}
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
	int NextInChain;			// 0x00
	unsigned __int64 HashValue;	// 0x08
	C Value;					// 0x10
};

template <class T, int SID>
struct AllocatorLH
{
};

typedef StringLH_HashNode<GFx::FontMap::MapEntry, String::NoCaseHashFunctor> FontMapNode;
typedef FontMapNode::NodeHashF FontMapNodeHash;
typedef FontMapNode::NodeAltHashF FontMapNodeAltHash;
typedef AllocatorLH<GFx::FontMap::MapEntry, 2> FontMapAllocator;
typedef HashsetCachedNodeEntry<FontMapNode, FontMapNodeHash> FontMapEntry;

template <class HashNode, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase;

// The font-name table: nodes keyed by their String and holding the map entry.
template <>
class HashSetBase<FontMapNode, FontMapNodeHash, FontMapNodeAltHash, FontMapAllocator, FontMapEntry>
{
public:
	struct TableType
	{
		unsigned __int64 EntryCount;	// 0x00
		unsigned __int64 SizeMask;		// 0x08
	};

	template <class CRef>
	void Set(void* pmemAddr, const CRef& key);

private:
	template <class K>
	__int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

	template <class K>
	void add(void* pmemAddr, const K& key, unsigned __int64 hashValue);

	FontMapEntry& E(unsigned __int64 index)
	{
		return *(((FontMapEntry*)(pTable + 1)) + index);
	}

public:
	TableType* pTable;	// 0x00
};

template <>
void HashSetBase<FontMapNode, FontMapNodeHash, FontMapNodeAltHash, FontMapAllocator, FontMapEntry>::
	Set<FontMapNode::NodeRef>(void* pmemAddr, const FontMapNode::NodeRef& key)
{
	unsigned __int64 hashValue = FontMapNodeHash()(key);
	TableType* table = pTable;
	__int64 index = -1;
	if (table != NULL)
		index = findIndexCore(key, hashValue & table->SizeMask);
	if (index >= 0)
		((FontMapEntry*)(table + 1))[index].Value = key;
	else
		add(pmemAddr, key, hashValue);
}

}	// namespace Scaleform
}   // namespace f4m_1422e4140

// @f4 0x1422e4740
// Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<Scaleform::GFx::FontMap::MapEntry,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<Scaleform::GFx::FontMap::MapEntry,Sc   sf_hash.h:1234
namespace f4m_1422e4750 {
// src: PC_PDB_2019 0x1422e4750
// Scaleform hash-set cached entry for a case-insensitive StringLH -> FontMap entry node: stores the chain link and
// copies the node (the cached hash value is filled in by the caller).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

    String() {}
    String(const String& src);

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
class FontMap
{
public:
    struct MapEntry
    {
        String FontName;
        unsigned int Flags;
        unsigned int ScaleFactorBits;
    };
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

typedef StringLH_HashNode<GFx::FontMap::MapEntry, String::NoCaseHashFunctor> StringLHMapEntryNode;

template <>
HashsetCachedNodeEntry<StringLHMapEntryNode, StringLHMapEntryNode::NodeHashF>::HashsetCachedNodeEntry(
    const StringLHMapEntryNode& key, __int64 next)
    : NextInChain(next), Value(key)
{
}
}
}   // namespace f4m_1422e4750

// @f4 0x1422e4790
// Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<Scaleform::GFx::FontMap::MapEntry,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<Scaleform::GFx::FontMap::MapEntry,Sc   sf_hash.h:1236
namespace f4m_1422e47a0 {
// src: PC_PDB_2019 0x1422e47a0
// Scaleform hash-set cached entry for a case-insensitive StringLH -> FontMap entry node, built from a node
// reference: stores the chain link and copies the referenced key and value (the cached hash value is filled in by the
// caller).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

    String() {}
    String(const String& src);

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
class FontMap
{
public:
    struct MapEntry
    {
        String FontName;
        unsigned int Flags;
        unsigned int ScaleFactorBits;
    };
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

typedef StringLH_HashNode<GFx::FontMap::MapEntry, String::NoCaseHashFunctor> StringLHMapEntryNode;

template <>
HashsetCachedNodeEntry<StringLHMapEntryNode, StringLHMapEntryNode::NodeHashF>::HashsetCachedNodeEntry(
    const StringLHMapEntryNode::NodeRef& keyRef, __int64 next)
    : NextInChain(next), Value(keyRef)
{
}
}
}   // namespace f4m_1422e47a0

// @f4 0x1422e47f0
// Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<Scaleform::GFx::FontMap::MapEntry,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<Scaleform::GFx::FontMap::MapEntry,Sc   sf_hash.h:1232
namespace f4m_1422e4800 {
// src: PC_PDB_2019 0x1422e4800
// Scaleform hash-set cached entry for a case-insensitive StringLH -> FontMap entry node: copy constructor (chain link, cached hash
// value and node).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

    String() {}
    String(const String& src);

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
class FontMap
{
public:
    struct MapEntry
    {
        String FontName;
        unsigned int Flags;
        unsigned int ScaleFactorBits;
    };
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

typedef StringLH_HashNode<GFx::FontMap::MapEntry, String::NoCaseHashFunctor> StringLHMapEntryNode;

template <>
HashsetCachedNodeEntry<StringLHMapEntryNode, StringLHMapEntryNode::NodeHashF>::HashsetCachedNodeEntry(
    const HashsetCachedNodeEntry& e)
    : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value)
{
}
}
}   // namespace f4m_1422e4800

// @f4 0x1422e4860
// Scaleform::StringLH_HashNode<Scaleform::GFx::FontMap::MapEntry,Scaleform::String::NoCaseHashFunctor>::StringLH_HashNode<Scaleform::GFx::FontMap::MapEntry,Scaleform::String::NoCaseHashFunctor>   sf_stringhash.h:137
namespace f4m_1422e4870 {
// src: PC_PDB_2019 0x1422e4870
// Copying a hash node copies the string handle and then the entry name and its two words.

namespace Scaleform
{
	class String
	{
	public:
		class NoCaseHashFunctor
		{
		};

		String() {}                     // no code: the handle is set by the helpers
		String(const String& src);      // 0x142122aa0

		void* m_pHandle;                // 0x0
	};

	class StringLH
	{
	public:
		StringLH() {}
		StringLH(const StringLH& src) { CopyConstructHelper(src.m_String); }

	private:
		void CopyConstructHelper(const String& src);    // 0x142124880

		String m_String;                // 0x0
	};

	namespace GFx
	{
		class FontMap
		{
		public:
			class MapEntry
			{
			public:
				String m_Name;          // 0x0
				unsigned int m_uiUnk8;  // 0x8
				unsigned int m_uiUnkC;  // 0xc
			};
		};
	}

	template <class K, class H>
	class StringLH_HashNode
	{
	public:
		StringLH_HashNode(const StringLH_HashNode& src);

		StringLH First;                 // 0x0
		K Second;                       // 0x8
	};

	template <>
	StringLH_HashNode<GFx::FontMap::MapEntry, String::NoCaseHashFunctor>::StringLH_HashNode(
		const StringLH_HashNode<GFx::FontMap::MapEntry, String::NoCaseHashFunctor>& src)
		: First(src.First)
		, Second(src.Second)
	{
	}
}
}   // namespace f4m_1422e4870

// @f4 0x1422e48b0
// Scaleform::StringLH_HashNode<Scaleform::GFx::FontMap::MapEntry,Scaleform::String::NoCaseHashFunctor>::StringLH_HashNode<Scaleform::GFx::FontMap::MapEntry,Scaleform::String::NoCaseHashFunctor>   sf_stringhash.h:138
namespace f4m_1422e48c0 {
// src: PC_PDB_2019 0x1422e48c0
// Same node as 0x1422e4870, built from a pair of pointers to its two members.

namespace Scaleform
{
	class String
	{
	public:
		class NoCaseHashFunctor
		{
		};

		String() {}                     // no code: the handle is set by the helpers
		String(const String& src);      // 0x142122aa0

		void* m_pHandle;                // 0x0
	};

	class StringLH
	{
	public:
		StringLH() {}
		StringLH(const StringLH& src) { CopyConstructHelper(src.m_String); }
		StringLH(const String& src) { CopyConstructHelper(src); }

	private:
		void CopyConstructHelper(const String& src);    // 0x142124880

		String m_String;                // 0x0
	};

	namespace GFx
	{
		class FontMap
		{
		public:
			class MapEntry
			{
			public:
				String m_Name;          // 0x0
				unsigned int m_uiUnk8;  // 0x8
				unsigned int m_uiUnkC;  // 0xc
			};
		};
	}

	template <class K, class H>
	class StringLH_HashNode
	{
	public:
		class NodeRef
		{
		public:
			const String* pFirst;       // 0x0
			const K* pSecond;           // 0x8
		};

		StringLH_HashNode(const StringLH_HashNode& src);
		StringLH_HashNode(const NodeRef& src);

		StringLH First;                 // 0x0
		K Second;                       // 0x8
	};

	template <>
	StringLH_HashNode<GFx::FontMap::MapEntry, String::NoCaseHashFunctor>::StringLH_HashNode(
		const NodeRef& src)
		: First(*src.pFirst)
		, Second(*src.pSecond)
	{
	}
}
}   // namespace f4m_1422e48c0

// @f4 0x1422e4980
// Scaleform::GFx::FontMap::MapEntry::MapEntry   gfx_loader.h:921
namespace f4m_1422e4990 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
};

void Scaleform_String_ctor(void*, void*);

void* FontMap_MapEntry_ctor(Object2* apArg1, Object* apArg2)
{
    Scaleform_String_ctor(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    apArg1->mc = apArg2->mc;
    return apArg1;
}
}   // namespace f4m_1422e4990

// @f4 0x1422e49b0
// Scaleform::GFx::FontMap::MapEntry::MapEntry   gfx_loader.h:920
namespace f4m_1422e49c0 {
namespace Scaleform {

class String {
public:
    String(const String& src);

    void* pData;
};

namespace GFx {

class FontMap {
public:
    enum MapFontFlags {
        MFF_Original = 0x0010,
        MFF_NoAutoFit = 0x0020
    };

    class MapEntry {
    public:
        MapEntry(const String& name, MapFontFlags flags, float scaleFactor);

        String Name;
        float ScaleFactor;
        MapFontFlags Flags;
    };
};

// src: PC_PDB_2019 0x1422e49c0
FontMap::MapEntry::MapEntry(const String& name, MapFontFlags flags, float scaleFactor)
    : Name(name), ScaleFactor(scaleFactor), Flags(flags) {}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422e49c0

// @f4 0x1422e4b20
// Scaleform::GFx::FontMap::~FontMap   gfx_fontmap.cpp:40
namespace f4m_1422e4b30 {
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
extern unsigned char DAT_142eb8ff8[];
extern unsigned char DAT_142ee80f0[];
void Scaleform_RefCountImplCore_dtor(Object*);
void Scaleform_HashSetBase_dtor(void*);

void GFx_FontMap_dtor(Object* apArg1)
{
    void* value = apArg1->m18;
    apArg1->m0 = DAT_142ee80f0;
    if (value != 0)
    {
        Scaleform_HashSetBase_dtor(value);
        Scaleform_Memory_pGlobalHeap->vf12(value);
    }
    apArg1->m0 = DAT_142eb8ff8;
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace f4m_1422e4b30

// @f4 0x1422e4b90
// Scaleform::StringLH_HashNode<Scaleform::GFx::FontMap::MapEntry,Scaleform::String::NoCaseHashFunctor>::operator=
namespace f4m_1422e4ba0 {
namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

    void operator=(String const& rOther);

    void* m_pNode;                                          // +0x00
};

class StringLH : public String
{
};

namespace GFx
{
namespace FontMap
{
class MapEntry
{
public:
    String m_name;                                          // +0x00
    unsigned int m_uiIndex;                                 // +0x08
    unsigned int m_uiFlags;                                 // +0x0C
};
}
}

template <class Value, class HashFunctor>
struct StringLH_HashNode
{
    StringLH_HashNode& operator=(StringLH_HashNode const& rOther);

    String First;                                           // +0x00
    Value Second;                                           // +0x08
};
}

// src: PC_PDB_2019 0x1422e4ba0
Scaleform::StringLH_HashNode<Scaleform::GFx::FontMap::MapEntry, Scaleform::String::NoCaseHashFunctor>&
Scaleform::StringLH_HashNode<Scaleform::GFx::FontMap::MapEntry, Scaleform::String::NoCaseHashFunctor>::operator=(
    StringLH_HashNode const& rOther)
{
    First = rOther.First;
    Second = rOther.Second;

    return *this;
}
}   // namespace f4m_1422e4ba0

// @f4 0x1422e4be0
// Scaleform::StringLH_HashNode<Scaleform::GFx::FontMap::MapEntry,Scaleform::String::NoCaseHashFunctor>::operator=   sf_stringhash.h:139
namespace f4m_1422e4bf0 {
extern void Scaleform_String_op_assign(uint64_t, uint64_t);

void Scaleform_StringLH_HashNode_op_assign(int64_t argument1,uint64_t *argument2)
{
  int64_t value1;

  Scaleform_String_op_assign((uint64_t)(argument1), (uint64_t)(*argument2));
  value1 = argument2[1];
  Scaleform_String_op_assign((uint64_t)(argument1 + 8), (uint64_t)(value1));
  *(uint32_t *)(argument1 + 0x10) = *(uint32_t *)(value1 + 8);
  *(uint32_t *)(argument1 + 0x14) = *(uint32_t *)(value1 + 0xc);
  return;
}
}   // namespace f4m_1422e4bf0

// @f4 0x1422e4c20
// Scaleform::GFx::FontMap::MapEntry::operator=   gfx_loader.h:923
namespace f4m_1422e4c30 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
};

void Scaleform_String_op_assign(void*, void*);

void* FontMap_MapEntry_op_assign(Object2* apArg1, Object* apArg2)
{
    Scaleform_String_op_assign(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    apArg1->mc = apArg2->mc;
    return apArg1;
}
}   // namespace f4m_1422e4c30

// @f4 0x1422e4cd0
// Scaleform::GFx::FontMap::`scalar deleting destructor'
namespace f4m_1422e4ce0 {
extern void* DAT_142ee80f0;
extern void* DAT_142eb8ff8;
extern void* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetBase_dtor(void* state);
void Scaleform_RefCountImplCore_dtor(void* state);

struct State_1422e4ce0
{
    void* vtable;              
    uint64_t unk08;
    uint64_t unk10;
    void* child;               
};

State_1422e4ce0* GFx_FontMap_scalar_deleting_destructor(State_1422e4ce0* state, int flags)
{
    void* child = state->child;
    state->vtable = &DAT_142ee80f0;
    if (child != 0)
    {
        Scaleform_HashSetBase_dtor(child);
        void* manager = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *reinterpret_cast<void***>(manager);
        reinterpret_cast<void (*)(void*, void*)>(vtbl[0x60 / 8])(manager, child);
    }
    state->vtable = &DAT_142eb8ff8;
    Scaleform_RefCountImplCore_dtor(state);
    if (flags & 1)
    {
        void* manager = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *reinterpret_cast<void***>(manager);
        reinterpret_cast<void (*)(void*, void*)>(vtbl[0x60 / 8])(manager, state);
    }
    return state;
}
}   // namespace f4m_1422e4ce0

// @f4 0x1422e4d50
// Scaleform::GFx::FontMapImpl::`scalar deleting destructor'
namespace f4m_1422e4d60 {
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
void Scaleform_HashSetBase_dtor(void*, int);

void* GFx_FontMapImpl_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_HashSetBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422e4d60
