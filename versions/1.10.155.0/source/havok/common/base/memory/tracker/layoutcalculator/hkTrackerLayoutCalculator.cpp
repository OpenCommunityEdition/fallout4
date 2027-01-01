#include "f4_common.h"
#include <atomic>
#include <cstdint>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141abccf0
// hkTrackerLayoutCalculator::addHandler   hktrackerlayoutcalculator.cpp:268
namespace f4m_141abcd00 {
// hkTrackerLayoutCalculator::addHandler
// src: PC_PDB_2019 0x141abcd00

struct hkStringMapOperations;

template <typename Operations, typename Allocator>
class hkCachedHashMap {
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator it) const;
    hkUlong getValue(Iterator it) const;
    hkUlong getKey(Iterator it) const;
    void insert(hkUlong key, hkUlong val);
};

// hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::setValue
void hkCachedHashMap_setValue(hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>* map, class Dummy* it, hkUlong val);

namespace hkString {
char* __cdecl strDup(const char* src, hkMemoryAllocator& alloc);
}

// A string map that owns copies of its keys.
template <typename V>
class hkStorageStringMap {
public:
    typedef hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> Map;
    typedef Map::Iterator Iterator;

    Iterator findKey(const char* key) const { return m_map.findKey(hkUlong(key)); }
    hkBool isValid(Iterator it) const { return m_map.isValid(it); }
    V getValue(Iterator it) const { return V(m_map.getValue(it)); }

    __forceinline void insert(const char* key, V val)
    {
        Iterator it = findKey(key);
        if (!isValid(it)) {
            const char* k = hkString::strDup(key, hkContainerHeapAllocator::s_alloc);
            m_map.insert(hkUlong(k), hkUlong(val));
        } else {
            const char* k = reinterpret_cast<const char*>(m_map.getKey(it));
            hkCachedHashMap_setValue(&m_map, it, hkUlong(val));
        }
    }

    Map m_map;
};

class hkTrackerLayoutHandler : public hkReferencedObject {
};

class hkTrackerLayoutCalculator : public hkReferencedObject {
public:
    void addHandler(const char* name, hkTrackerLayoutHandler* handler);

protected:
    hkUint8 m_pad10[0x28];
    hkStorageStringMap<hkTrackerLayoutHandler*> m_handlers;  // 38
};

void hkTrackerLayoutCalculator::addHandler(const char* name, hkTrackerLayoutHandler* handler)
{
    hkStorageStringMap<hkTrackerLayoutHandler*>::Iterator it = m_handlers.findKey(name);
    if (m_handlers.isValid(it)) {
        m_handlers.getValue(it)->removeReference();
    }
    handler->addReference();
    m_handlers.insert(name, handler);
}
}   // namespace f4m_141abcd00

// @f4 0x141abcf00
// hkTrackerLayoutCalculator::getLayout   hktrackerlayoutcalculator.cpp:309
namespace f4m_141abcf10 {
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern uint64_t hkMapBase_getWithDefault(uint64_t, uint64_t, uint64_t);
extern void hkMapBase_insert(uint64_t, uint64_t, uint64_t, uint64_t);
extern uint64_t hkTrackerLayoutCalculator_createClassLayout(uint64_t, uint64_t);

int64_t hkTrackerLayoutCalculator_getLayout(int64_t argument1,uint64_t argument2)
{
  int64_t value1;

  value1 = hkMapBase_getWithDefault((uint64_t)(argument1 + 0x10), (uint64_t)(argument2), (uint64_t)(0));
  if (value1 == 0) {
    value1 = hkTrackerLayoutCalculator_createClassLayout((uint64_t)(argument1), (uint64_t)(argument2));
    if (value1 != 0) {
      hkMapBase_insert((uint64_t)(argument1 + 0x10), (uint64_t)(hkContainerHeapAllocator_s_alloc), (uint64_t)(argument2), (uint64_t)(value1));
    }
  }
  return value1;
}
}   // namespace f4m_141abcf10

// @f4 0x141abcf70
// hkTrackerLayoutCalculator::setLayout   hktrackerlayoutcalculator.cpp:292
namespace f4m_141abcf80 {
class hkTrackerTypeTreeNode;

// Havok 2014.1 hkTrackerLayoutCalculator.h
class hkTrackerTypeLayout : public hkReferencedObject
{
};

// Havok 2014.1 hkTrackerLayoutCalculator.h
class hkTrackerLayoutCalculator : public hkReferencedObject
{
	public:
		typedef hkTrackerTypeTreeNode Node;

		void setLayout(const Node*, const hkTrackerTypeLayout* layout);

	protected:
		hkPointerMap<const Node*, const hkTrackerTypeLayout*> m_layoutMap;
};

// src: PC_PDB_2019 0x141abcf80
void hkTrackerLayoutCalculator::setLayout(const Node* node, const hkTrackerTypeLayout* layout)
{
	hkPointerMap<const Node*, const hkTrackerTypeLayout*>::Iterator iter = m_layoutMap.findKey(node);
	if (m_layoutMap.isValid(iter))
	{
		const hkTrackerTypeLayout* old = m_layoutMap.getValue(iter);
		old->removeReference();
	}
	layout->addReference();
	m_layoutMap.insert(node, layout);
}
}   // namespace f4m_141abcf80

// @f4 0x141abd040
// hkTrackerLayoutCalculator::getReferences   hktrackerlayoutcalculator.cpp:538
namespace f4m_141abd050 {
class hkTrackerTypeTreeNode;

struct hkTrackerLayoutBlock
{
    const hkTrackerTypeTreeNode* m_type;    // 0x00
    const void* m_start;                    // 0x08
    uint64_t m_size;                        // 0x10
    int m_arraySize;                        // 0x18
};

struct hkContainerTempAllocator;
template <class T, class A>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkTrackerLayoutCalculator
{
public:
    void getReferences(hkTrackerLayoutBlock* block, hkArray<const hkTrackerLayoutBlock*, hkContainerTempAllocator>& newBlocks);
    void getReferencesRecursive(hkTrackerLayoutBlock* block, const void* start, const hkTrackerTypeTreeNode* type, hkArray<const hkTrackerLayoutBlock*, hkContainerTempAllocator>& newBlocks);
    uint64_t calcTypeSize(const hkTrackerTypeTreeNode* type);
};

// src: PC_PDB_2019 0x141abd050
void hkTrackerLayoutCalculator::getReferences(hkTrackerLayoutBlock* block, hkArray<const hkTrackerLayoutBlock*, hkContainerTempAllocator>& newBlocks)
{
    if (block->m_arraySize > 1)
    {
        uint64_t size = calcTypeSize(block->m_type);
        const char* cur = (const char*)block->m_start;
        for (int i = 0; i < block->m_arraySize; ++i)
        {
            getReferencesRecursive(block, cur, block->m_type, newBlocks);
            cur += size;
        }
    }
    else
    {
        getReferencesRecursive(block, block->m_start, block->m_type, newBlocks);
    }
}
}   // namespace f4m_141abd050

// @f4 0x141abd340
// hkTrackerLayoutCalculator::clear   hktrackerlayoutcalculator.cpp:244
namespace f4m_141abd350 {
class hkTrackerTypeTreeNode;

// Havok 2014.1 hkTrackerTypeTreeCache.h
class hkTrackerTypeTreeCache : public hkReferencedObject
{
};

// Havok 2014.1 hkStringMap.h
struct hkStringMapOperations
{
};

// Havok 2014.1 hkCachedHashMap.h
template <typename Operations, typename Allocator>
class hkCachedHashMap
{
	public:

		typedef class Dummy* Iterator;

		Iterator getIterator() const;
		hkUlong getKey( Iterator i ) const;
		hkUlong getValue( Iterator i ) const;
		Iterator getNext( Iterator i ) const;
		hkBool isValid( Iterator i ) const;
		void clear();

	protected:

		struct Elem
		{
			hkUlong hash;
			hkUlong key;
			hkUlong value;
		};

		Elem* m_elem;
		int m_numElems;
		int m_hashMod;
		Operations m_ops;
};

// Havok 2014.1 hkStringMap.h
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
	public:

		typedef typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator Iterator;

		Iterator getIterator() const
		{
			return m_map.getIterator();
		}

		V getValue( Iterator i ) const
		{
			return (V)m_map.getValue(i);
		}

		Iterator getNext( Iterator i ) const
		{
			return m_map.getNext(i);
		}

		hkBool isValid( Iterator i ) const
		{
			return m_map.isValid(i);
		}

		void clear()
		{
			m_map.clear();
		}

	protected:

		hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// Havok 2014.1 hkStorageStringMap.h
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStorageStringMap : public hkStringMap<V, Allocator>
{
	public:

		typedef typename hkStringMap<V>::Iterator Iterator;

		void clear()
		{
			for( Iterator it = hkStringMap<V,Allocator>::getIterator(); hkStringMap<V,Allocator>::isValid(it); it = hkStringMap<V,Allocator>::getNext(it) )
			{
				char* k = (char*)this->m_map.getKey(it);
				hkString::strFree( k, Allocator().get(this) );
			}
			hkStringMap<V,Allocator>::clear();
		}
};

// Havok 2014.1 hkTrackerLayoutCalculator.h
class hkTrackerTypeLayout : public hkReferencedObject
{
};

// Havok 2014.1 hkTrackerLayoutCalculator.h
class hkTrackerLayoutHandler : public hkReferencedObject
{
};

// Havok 2014.1 hkTrackerLayoutCalculator.h
class hkTrackerLayoutCalculator : public hkReferencedObject
{
	public:

		typedef hkTrackerTypeTreeNode Node;

		void clear();

	protected:

		hkPointerMap<const Node*, const hkTrackerTypeLayout*> m_layoutMap;
		hkPointerMap<const Node*, int> m_reportedType;

		hkRefPtr<hkTrackerTypeTreeCache> m_typeCache;
		hkStorageStringMap<hkTrackerLayoutHandler*> m_handlers;

		hkPointerMap<const Node*, hk_size_t> m_sizeMap;
};

// src: PC_PDB_2019 0x141abd350
void hkTrackerLayoutCalculator::clear()
{
	{
		hkStorageStringMap<hkTrackerLayoutHandler*>::Iterator iter = m_handlers.getIterator();
		for (; m_handlers.isValid(iter); iter = m_handlers.getNext(iter))
		{
			hkTrackerLayoutHandler* handler = m_handlers.getValue(iter);
			handler->removeReference();
		}
		m_handlers.clear();
	}
	{
		hkPointerMap<const Node*, const hkTrackerTypeLayout*>::Iterator iter = m_layoutMap.getIterator();
		for (; m_layoutMap.isValid(iter); iter = m_layoutMap.getNext(iter))
		{
			const hkTrackerTypeLayout* layout = m_layoutMap.getValue(iter);
			layout->removeReference();
		}
		m_layoutMap.clear();
	}
}
}   // namespace f4m_141abd350

// @f4 0x141abd530
// hkTrackerLayoutCalculator::calcTypeSize   hktrackerlayoutcalculator.cpp:596
namespace f4m_141abd540 {
struct hkSubString {
    const char* m_start;
    const char* m_end;
};

struct hkTrackerLayoutTypeInfo {
    hk_size_t m_size;
    hk_size_t m_alignment;
};

class hkTrackerTypeTreeNode {
public:
    enum Type {
        TYPE_CLASS = 3,
        TYPE_NAMED = 16,
        TYPE_STRUCT = 18,
        TYPE_ARRAY = 19,
    };
    Type m_type;
    hkSubString m_name;
    int m_dimension;
    const hkTrackerTypeTreeNode* m_contains;
};

class hkTrackerLayoutCalculator;

class hkTrackerLayoutHandler {
public:
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual hk_size_t getSize(const hkTrackerTypeTreeNode* type, hkTrackerLayoutCalculator* calc) = 0;
};

class hkTrackerLayoutCalculator {
public:
    char pad[0x50];
    hkMapBase<hkUint64, hkUint64> m_sizeMap;

    static hk_size_t calcBasicSize(hkTrackerTypeTreeNode::Type type);
    hkTrackerLayoutHandler* getHandler(const hkSubString& name) const;
    hkResult calcTypeInfo(const hkTrackerTypeTreeNode* type, hkTrackerLayoutTypeInfo& info);
protected:
    hk_size_t _calcTypeSizeFromMember(const hkTrackerTypeTreeNode* type);
public:
    hk_size_t hkTrackerLayoutCalculator_calcTypeSize(const hkTrackerTypeTreeNode* type);
};

hk_size_t hkTrackerLayoutCalculator::hkTrackerLayoutCalculator_calcTypeSize(const hkTrackerTypeTreeNode* type) {
    hk_size_t size = calcBasicSize(type->m_type);
    if (size) {
        return size;
    }
    size = m_sizeMap.getWithDefault((hkUint64)type, 0);
    if (size) {
        return size;
    }
    switch (type->m_type) {
        case hkTrackerTypeTreeNode::TYPE_ARRAY:
            return hkTrackerLayoutCalculator_calcTypeSize(type->m_contains) * type->m_dimension;
        case hkTrackerTypeTreeNode::TYPE_CLASS:
        case hkTrackerTypeTreeNode::TYPE_NAMED:
        case hkTrackerTypeTreeNode::TYPE_STRUCT: {
            hkTrackerLayoutHandler* handler = getHandler(type->m_name);
            if (handler) {
                size = handler->getSize(type, this);
                m_sizeMap.insert(hkContainerHeapAllocator::s_alloc, (hkUint64)type, size);
                return size;
            }
            hkTrackerLayoutTypeInfo info;
            hkResult res = calcTypeInfo(type, info);
            if (res == HK_SUCCESS) {
                return info.m_size;
            }
            size = _calcTypeSizeFromMember(type);
            if (size) {
                m_sizeMap.insert(hkContainerHeapAllocator::s_alloc, (hkUint64)type, size);
                return size;
            }
            return 0;
        }
        default:
            return 0;
    }
}
}   // namespace f4m_141abd540

// @f4 0x141abd660
// hkTrackerLayoutCalculator::setTypeSize   hktrackerlayoutcalculator.cpp:591
namespace f4m_141abd670 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_insert(void*, void*, void*, void*);

void hkTrackerLayoutCalculator_setTypeSize(Object* apArg1, void* apArg2, void* apArg3)
{
    hkMapBase_insert(&apArg1->m50, hkContainerHeapAllocator_s_alloc, apArg2, apArg3);
}
}   // namespace f4m_141abd670

// @f4 0x141abd680
// hkTrackerLayoutCalculator::calcMembers   hktrackerlayoutcalculator.cpp:656
namespace f4m_141abd690 {
class hkTrackerTypeTreeNode {
public:
  enum Type {
    Pointer = 1,
    Reference,
    ClassTemplate,
    Named = 16,
    Class = 18,
    Array
  };
  Type m_type;
  const char *m_nameStart;
  const char *m_nameEnd;
  int m_dimension;
  const hkTrackerTypeTreeNode *m_contains;
};

class hkTrackerTypeLayout : public hkReferencedObject {
public:
  struct Member {
    const hkTrackerTypeTreeNode *m_type;
    unsigned short m_offset, m_size;
    const char *m_name;
    int m_flags;
  };
  const hkTrackerTypeTreeNode *m_type;
  hkArray<Member> m_members;
};

class hkTrackerLayoutCalculator {
public:
  const hkTrackerTypeLayout *getLayout(const hkTrackerTypeTreeNode *);
  hk_size_t calcTypeSize(const hkTrackerTypeTreeNode *);
  void calcMembers(const hkTrackerTypeTreeNode *, hk_size_t,
                   hkArray<hkTrackerTypeLayout::Member> &, int, int);
};

// src: PC_PDB_2019 0x141abd690
void hkTrackerLayoutCalculator::calcMembers(
    const hkTrackerTypeTreeNode *type, hk_size_t size,
    hkArray<hkTrackerTypeLayout::Member> &membersOut, int baseIndex,
    int flags) {
  if (!type) {
    hkTrackerTypeLayout::Member &member = membersOut.expandOne();
    member.m_name = 0;
    member.m_offset = (unsigned short)baseIndex;
    member.m_type = 0;
    member.m_size = (unsigned short)size;
    member.m_flags = flags;
    return;
  }
  switch (type->m_type) {
  case hkTrackerTypeTreeNode::Named:
  case hkTrackerTypeTreeNode::Class:
  case hkTrackerTypeTreeNode::ClassTemplate:
    if (const hkTrackerTypeLayout *layout = getLayout(type)) {
      for (int i = 0; i < layout->m_members.getSize(); ++i) {
        const hkTrackerTypeLayout::Member &member = layout->m_members[i];
        calcMembers(member.m_type, member.m_size, membersOut,
                    baseIndex + member.m_offset, flags | member.m_flags);
      }
    }
    break;
  case hkTrackerTypeTreeNode::Pointer:
  case hkTrackerTypeTreeNode::Reference: {
    hkTrackerTypeLayout::Member &member = membersOut.expandOne();
    member.m_name = 0;
    member.m_offset = (unsigned short)baseIndex;
    member.m_type = type;
    member.m_size = sizeof(void *);
    member.m_flags = flags;
    break;
  }
  case hkTrackerTypeTreeNode::Array: {
    const int count = type->m_dimension;
    const hkTrackerTypeTreeNode *element = type->m_contains;
    const hk_size_t stride = calcTypeSize(element);
    if (stride >= sizeof(void *)) {
      int offset = baseIndex;
      for (int i = 0; i < count; ++i) {
        calcMembers(element, stride, membersOut, offset, flags);
        offset += (int)stride;
      }
    }
    break;
  }
  }
}
}   // namespace f4m_141abd690

// @f4 0x141abd8d0
// hkTrackerLayoutCalculator::calcMemberNames   hktrackerlayoutcalculator.cpp:832
namespace f4m_141abd8e0 {
// src: PC_PDB_2019 0x141abd8e0

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;

struct hkContainerTempAllocator {
    static inline hkMemoryAllocator& get() {
        return hkContainerTempAllocator_s_alloc;
    }
};

struct hkContainerHeapAllocator {};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray {};

class hkStringBuf {
public:
    char* m_string;
    int m_length;
    int m_capacityAndFlags;
    char m_realBuf[128];

    enum {
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    inline hkStringBuf() {
        m_string = m_realBuf;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG | 128;
        m_length = 1;
        m_realBuf[0] = 0;
    }

    inline ~hkStringBuf() {
        m_length = 0;
        if (m_capacityAndFlags >= 0) {
            hkContainerTempAllocator::get().bufFree(m_string, m_capacityAndFlags & 0x3fffffff);
        }
        m_string = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
};

class hkTrackerTypeTreeNode;

class hkTrackerLayoutCalculator {
public:
    void calcMemberNames(
        hkTrackerTypeTreeNode const* type,
        hkArray<char, hkContainerHeapAllocator>& buffer,
        hkArray<int, hkContainerHeapAllocator>& namesOffset) throw();

protected:
    void _calcMemberNames(
        hkTrackerTypeTreeNode const* type,
        hkStringBuf& baseName,
        hkArray<char, hkContainerHeapAllocator>& buffer,
        hkArray<int, hkContainerHeapAllocator>& namesOffset) throw();
};

void hkTrackerLayoutCalculator::calcMemberNames(
    hkTrackerTypeTreeNode const* type,
    hkArray<char, hkContainerHeapAllocator>& buffer,
    hkArray<int, hkContainerHeapAllocator>& namesOffset) throw()
{
    hkStringBuf baseName;
    _calcMemberNames(type, baseName, buffer, namesOffset);
}
}   // namespace f4m_141abd8e0

// @f4 0x141abdbe0
// hkTrackerLayoutCalculator::calcTypeInfo   hktrackerlayoutcalculator.cpp:365
namespace f4m_141abdbf0 {
// Havok 2014.1 hkSubString.h
struct hkSubString
{
	const char* m_start;
	const char* m_end;
};

// Havok 2014.1 hkTrackerTypeTreeNode.h
class hkTrackerTypeTreeNode
{
	public:
		enum Type
		{
			TYPE_UNKNOWN,
			TYPE_POINTER,
			TYPE_REFERENCE,
			TYPE_CLASS_TEMPLATE,
			TYPE_INT8,
			TYPE_INT16,
			TYPE_INT32,
			TYPE_INT64,
			TYPE_UINT8,
			TYPE_UINT16,
			TYPE_UINT32,
			TYPE_UINT64,
			TYPE_FLOAT32,
			TYPE_FLOAT64,
			TYPE_BOOL,
			TYPE_VOID,
			TYPE_NAMED,
			TYPE_ENUM,
			TYPE_CLASS,
			TYPE_ARRAY,
			TYPE_INT_VALUE,
			TYPE_END,
		};

		Type m_type;
		hkSubString m_name;
		int m_dimension;
		mutable const hkTrackerTypeTreeNode* m_contains;
		mutable const hkTrackerTypeTreeNode* m_next;
};

// Havok 2014.1 hkMemoryTracker.h
class hkMemoryTracker
{
	public:
		struct TypeDefinition
		{
			enum Type
			{
				TYPE_BASIC,
				TYPE_CLASS,
				TYPE_SCAN,
			};
			const char* m_typeName;
			const char* m_library;
			hkUint16 m_size;
			hkUint8 m_alignment;
			hkUint8 m_type;
		};

		const TypeDefinition* findTypeDefinition(const hkSubString& name);
		static hkMemoryTracker& __cdecl getInstance();
};

// Havok 2014.1 hkTrackerLayoutCalculator.h
class hkTrackerTypeLayout : public hkReferencedObject
{
	public:
		typedef hkTrackerTypeTreeNode Node;

		struct Member
		{
			const Node* m_type;
			hkUint16 m_offset;
			hkUint16 m_size;
			const char* m_name;
			int m_flags;
		};

		const Node* m_type;
		hkArray<Member> m_members;
		hkArray<char> m_nameBuffer;
		hkUint8 m_alignment;
		hkUint16 m_size;
		hkBool m_isVirtual;
		hkBool m_fullScan;
};

// Havok 2014.1 hkTrackerLayoutCalculator.h
struct hkTrackerLayoutTypeInfo
{
	hk_size_t m_size;
	int m_alignment;
};

// Havok 2014.1 hkTrackerLayoutCalculator.h
class hkTrackerLayoutCalculator : public hkReferencedObject
{
	public:
		typedef hkTrackerTypeTreeNode Node;

		const hkTrackerTypeLayout* getLayout(const Node* node);
		hkResult calcTypeInfo(const Node* type, hkTrackerLayoutTypeInfo& typeInfo);
		static hk_size_t __cdecl calcBasicAlignment(Node::Type);
		static hk_size_t __cdecl calcBasicSize(Node::Type type);

	protected:
		const hkTrackerTypeLayout* _getLayout(const Node* type) const { return m_layoutMap.getWithDefault(type, 0); }

		hkPointerMap<const Node*, const hkTrackerTypeLayout*> m_layoutMap;
};

// src: PC_PDB_2019 0x141abdbf0
hkResult hkTrackerLayoutCalculator::calcTypeInfo(const Node* type, hkTrackerLayoutTypeInfo& typeInfo)
{
	switch (type->m_type)
	{
		case Node::TYPE_POINTER:
		case Node::TYPE_REFERENCE:
		{
			typeInfo.m_size = calcBasicSize(type->m_type);
			typeInfo.m_alignment = int(calcBasicAlignment(type->m_type));
			return HK_SUCCESS;
		}
		case Node::TYPE_ARRAY:
		{
			hkResult res = calcTypeInfo(type->m_contains, typeInfo);
			if (res == HK_FAILURE)
			{
				return HK_FAILURE;
			}
			typeInfo.m_size *= type->m_dimension;
			return HK_SUCCESS;
		}
		case Node::TYPE_NAMED:
		case Node::TYPE_CLASS:
		{
			const hkTrackerTypeLayout* layout = _getLayout(type);
			if (!layout)
			{
				hkMemoryTracker& tracker = hkMemoryTracker::getInstance();
				const hkMemoryTracker::TypeDefinition* typeDef = tracker.findTypeDefinition(type->m_name);
				if (typeDef && typeDef->m_type == hkMemoryTracker::TypeDefinition::TYPE_BASIC)
				{
					typeInfo.m_size = typeDef->m_size;
					typeInfo.m_alignment = typeDef->m_alignment;
					return HK_SUCCESS;
				}
				layout = getLayout(type);
				if (!layout)
				{
					return HK_FAILURE;
				}
			}
			typeInfo.m_size = layout->m_size;
			typeInfo.m_alignment = layout->m_alignment;
			return HK_SUCCESS;
		}
		case Node::TYPE_ENUM:
		{
			hkMemoryTracker& tracker = hkMemoryTracker::getInstance();
				const hkMemoryTracker::TypeDefinition* typeDef = tracker.findTypeDefinition(type->m_name);
			if (typeDef)
			{
				typeInfo.m_size = typeDef->m_size;
				typeInfo.m_alignment = typeDef->m_alignment;
				return HK_SUCCESS;
			}
			return HK_FAILURE;
		}
		case Node::TYPE_CLASS_TEMPLATE:
		{
			return HK_FAILURE;
		}
		default:
		{
			break;
		}
	}
	const hk_size_t size = calcBasicSize(type->m_type);
	typeInfo.m_size = size;
	typeInfo.m_alignment = int(calcBasicAlignment(type->m_type));
	if (size > 0 && typeInfo.m_alignment > 0)
	{
		return HK_SUCCESS;
	}
	return HK_FAILURE;
}
}   // namespace f4m_141abdbf0

// @f4 0x141abdda0
// hkTrackerLayoutCalculator::isDerived   hktrackerlayoutcalculator.cpp:120
namespace f4m_141abddb0 {
extern uint64_t hkSubString_op_equals(uint64_t, uint64_t, uint64_t);
extern uint64_t hkSubString_op_equals_2(uint64_t, uint64_t, uint64_t);
extern uint64_t hkMemoryTracker_findClassDefinition(uint64_t, uint64_t);
extern uint64_t hkMemoryTracker_findClassDefinition_2(uint64_t, uint64_t);
extern uint64_t hkMemoryTracker_getInstance(void);

uint8_t * hkTrackerLayoutCalculator_isDerived(uint64_t argument1,uint8_t *argument2,uint64_t argument3,uint64_t argument4)
{
  char *value1;
  uint64_t value2;
  int64_t value3;
  uint8_t buffer18 [16];

  value1 = (char *)hkSubString_op_equals_2((uint64_t)(argument3), (uint64_t)(buffer18), (uint64_t)(argument4));
  if (*value1 != '\0') {
    *argument2 = 1;
    return argument2;
  }
  value2 = hkMemoryTracker_getInstance();
  for (value3 = hkMemoryTracker_findClassDefinition((uint64_t)(value2), (uint64_t)(argument3));
      (value3 != 0 && (value3 = *(int64_t *)(value3 + 0x20), value3 != 0));
      value3 = hkMemoryTracker_findClassDefinition_2((uint64_t)(value2), (uint64_t)(value3))) {
    value1 = (char *)hkSubString_op_equals((uint64_t)(argument4), (uint64_t)(buffer18), (uint64_t)(value3));
    if (*value1 != '\0') {
      *argument2 = 1;
      return argument2;
    }
  }
  *argument2 = 0;
  return argument2;
}
}   // namespace f4m_141abddb0

// @f4 0x141abe650
// hkTrackerLayoutCalculator::calcBasicAlignment   hktrackerlayoutcalculator.cpp:344
namespace f4m_141abe660 {
class hkTrackerTypeTreeNode
{
public:
	enum Type {};
};

class hkTrackerLayoutCalculator
{
public:
	static unsigned __int64 calcBasicAlignment(hkTrackerTypeTreeNode::Type type);
};

// src: PC_PDB_2019 0x141abe660
unsigned __int64 hkTrackerLayoutCalculator::calcBasicAlignment(hkTrackerTypeTreeNode::Type type)
{
	switch (type) {
	case 4:
	case 8:
	case 14:
		return 1;
	case 5:
	case 9:
		return 2;
	case 6:
	case 10:
	case 12:
		return 4;
	case 1:
	case 2:
	case 7:
	case 11:
	case 13:
		return 8;
	default:
		return 0;
	}
}
}   // namespace f4m_141abe660

// @f4 0x141abe6d0
// hkTrackerLayoutCalculator::calcBasicSize   hktrackerlayoutcalculator.cpp:323
namespace f4m_141abe6e0 {
// src: PC_PDB_2019 0x141abe6e0

class hkTrackerTypeTreeNode {
public:
    enum Type {
        TYPE_UNKNOWN = 0,
        TYPE_POINTER = 1,
        TYPE_REFERENCE = 2,
        TYPE_NAMED = 3,
        TYPE_INT8 = 4,
        TYPE_INT16 = 5,
        TYPE_INT32 = 6,
        TYPE_INT64 = 7,
        TYPE_UINT8 = 8,
        TYPE_UINT16 = 9,
        TYPE_UINT32 = 10,
        TYPE_UINT64 = 11,
        TYPE_FLOAT32 = 12,
        TYPE_FLOAT64 = 13,
        TYPE_BOOL = 14
    };
};

class hkTrackerLayoutCalculator {
public:
    static unsigned __int64 calcBasicSize(hkTrackerTypeTreeNode::Type type);
};

unsigned __int64 hkTrackerLayoutCalculator::calcBasicSize(hkTrackerTypeTreeNode::Type type)
{
    switch (type) {
    case hkTrackerTypeTreeNode::TYPE_INT8:
    case hkTrackerTypeTreeNode::TYPE_UINT8:
    case hkTrackerTypeTreeNode::TYPE_BOOL:
        return 1;
    case hkTrackerTypeTreeNode::TYPE_INT16:
    case hkTrackerTypeTreeNode::TYPE_UINT16:
        return 2;
    case hkTrackerTypeTreeNode::TYPE_INT32:
    case hkTrackerTypeTreeNode::TYPE_UINT32:
    case hkTrackerTypeTreeNode::TYPE_FLOAT32:
        return 4;
    case hkTrackerTypeTreeNode::TYPE_POINTER:
    case hkTrackerTypeTreeNode::TYPE_REFERENCE:
    case hkTrackerTypeTreeNode::TYPE_INT64:
    case hkTrackerTypeTreeNode::TYPE_UINT64:
    case hkTrackerTypeTreeNode::TYPE_FLOAT64:
        return 8;
    default:
        return 0;
    }
}
}   // namespace f4m_141abe6e0

// @f4 0x141abea30
// hkTrackerLayoutCalculator::_calcTypeSizeFromMember   hktrackerlayoutcalculator.cpp:557
namespace f4m_141abea40 {
class hkTrackerTypeTreeNode;
class hkTrackerTypeTreeCache;

class hkMemoryTracker {
public:
    struct Member {
        unsigned short m_flags;
        unsigned short m_size;
        unsigned int m_pad;
        const char* m_typeName;
        char m_rest[0x10];
    };

    struct TypeDefinition {
        char m_head[0x13];
        unsigned char m_type;
        char m_pad[4];
        const Member* m_members;
        char m_gap[0x8];
        unsigned short m_numMembers;
    };

    static hkMemoryTracker& __cdecl getInstance() throw();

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
    virtual hk_size_t getAllTypeDefinitions(const TypeDefinition** out) throw();
};

class hkTrackerTypeTreeParser {
public:
    static const hkTrackerTypeTreeNode* __cdecl parseType(const char* name, hkTrackerTypeTreeCache& cache) throw();
};

class hkTrackerLayoutCalculator : public hkReferencedObject {
public:
    unsigned __int64 _calcTypeSizeFromMember(const hkTrackerTypeTreeNode* type) throw();

    char m_pad[0x20];
    hkRefPtr<hkTrackerTypeTreeCache> m_typeCache;
    char m_rest[0x28];
};

// src: PC_PDB_2019 0x141abea40
unsigned __int64 hkTrackerLayoutCalculator::_calcTypeSizeFromMember(const hkTrackerTypeTreeNode* type) throw()
{
    hkMemoryTracker& tracker = hkMemoryTracker::getInstance();
    int numTypes = (int)tracker.getAllTypeDefinitions(0);
    hkArray<const hkMemoryTracker::TypeDefinition*, hkContainerHeapAllocator> types;
    types.setSize(numTypes);
    tracker.getAllTypeDefinitions(types.begin());

    for (int i = 0; i < types.getSize(); ++i) {
        const hkMemoryTracker::TypeDefinition* def = types[i];
        if (def->m_type == 1) {
            for (int j = 0; j < def->m_numMembers; ++j) {
                const hkMemoryTracker::Member& member = def->m_members[j];
                const hkTrackerTypeTreeNode* memberType =
                    hkTrackerTypeTreeParser::parseType(member.m_typeName, *m_typeCache);
                if (type == memberType)
                    return member.m_size;
            }
        }
    }
    return 0;
}
}   // namespace f4m_141abea40

// @f4 0x141abebb0
// hkTrackerLayoutCalculator::_calcMemberNames   hktrackerlayoutcalculator.cpp:762
namespace f4m_141abebc0 {
// src: PC_PDB_2019 0x141abebc0
// hkTrackerLayoutCalculator::_calcMemberNames

struct hkContainerHeapAllocator { char m_reserved; };

template <typename T, typename A>
class hkArray { char m_data[16]; };

class hkTrackerTypeTreeNode
{
public:
    enum Type
    {
        TYPE_UNKNOWN,
        TYPE_POINTER,
        TYPE_REFERENCE,
        TYPE_CLASS_TEMPLATE,
        TYPE_INT8,
        TYPE_INT16,
        TYPE_INT32,
        TYPE_INT64,
        TYPE_UINT8,
        TYPE_UINT16,
        TYPE_UINT32,
        TYPE_UINT64,
        TYPE_FLOAT32,
        TYPE_FLOAT64,
        TYPE_BOOL,
        TYPE_VOID,
        TYPE_NAMED,
        TYPE_ENUM,
        TYPE_CLASS,
        TYPE_ARRAY,
        TYPE_INT_VALUE,
        TYPE_END
    };
    Type m_type;                              // 0
    char m_pad0[4];                           // 4
    const char* m_name;                       // 8
    int m_nameLength;                         // 16
    char m_pad1[4];                           // 20
    int m_dimension;                          // 24
    char m_pad2[4];                           // 28
    const hkTrackerTypeTreeNode* m_contains;  // 32
    const hkTrackerTypeTreeNode* m_next;      // 40
};

class hkTrackerTypeLayout;

class hkStringBuf
{
public:
    char* m_data;                             // 0
    int m_length;                             // 8
    int m_capacity;                           // 12
    char m_inline[128];                       // 16

    void appendPrintf(const char* fmt, ...);
    void chompEnd(int n);
    void append(const char* s, int n);
};

class hkTrackerTypeLayout
{
public:
    struct Member
    {
        const hkTrackerTypeTreeNode* m_type;  // 0
        unsigned short m_offset;              // 8
        unsigned short m_size;                // 10
        const char* m_name;                   // 16
        int m_flags;                          // 20
        char m_pad[4];                        // 24
    };
    char m_base[16];                          // 0: hkReferencedObject
    const hkTrackerTypeTreeNode* m_type;      // 16
    Member* m_members;                        // 24
    int m_membersCount;                       // 32
    char m_rest[100];
};

class hkTrackerLayoutCalculator
{
public:
    const hkTrackerTypeLayout* getLayout(const hkTrackerTypeTreeNode* t);
    unsigned long long calcTypeSize(const hkTrackerTypeTreeNode* t);

protected:
    void _calcMemberNames(const hkTrackerTypeTreeNode* type, hkStringBuf& baseName,
                          hkArray<char, hkContainerHeapAllocator>& buffer,
                          hkArray<int, hkContainerHeapAllocator>& namesOffset);
};

extern "C" {
    void concatMemberName(const char* name, int index, hkStringBuf* baseName);
    void addName(hkStringBuf* baseName, hkArray<char, hkContainerHeapAllocator>* buffer,
                       hkArray<int, hkContainerHeapAllocator>* namesOffset);
}

void hkTrackerLayoutCalculator::_calcMemberNames(const hkTrackerTypeTreeNode* type, hkStringBuf& baseName,
                                                 hkArray<char, hkContainerHeapAllocator>& buffer,
                                                 hkArray<int, hkContainerHeapAllocator>& namesOffset)
{
    if (type == 0)
    {
        addName(&baseName, &buffer, &namesOffset);
        return;
    }

    switch (type->m_type)
    {
    case hkTrackerTypeTreeNode::TYPE_CLASS_TEMPLATE:
    case hkTrackerTypeTreeNode::TYPE_NAMED:
    case hkTrackerTypeTreeNode::TYPE_CLASS:
        {
            const hkTrackerTypeLayout* layout = getLayout(type);
            if (layout)
            {
                for (int i = 0; i < layout->m_membersCount; ++i)
                {
                    const hkTrackerTypeLayout::Member& member = layout->m_members[i];
                    const int oldLength = baseName.m_length;
                    concatMemberName(member.m_name, i, &baseName);
                    _calcMemberNames(member.m_type, baseName, buffer, namesOffset);
                    baseName.chompEnd(baseName.m_length - oldLength);
                }
            }
            break;
        }
    case hkTrackerTypeTreeNode::TYPE_POINTER:
    case hkTrackerTypeTreeNode::TYPE_REFERENCE:
        addName(&baseName, &buffer, &namesOffset);
        break;
    case hkTrackerTypeTreeNode::TYPE_ARRAY:
        {
            const int dimension = type->m_dimension;
            const hkTrackerTypeTreeNode* contained = type->m_contains;
            if (calcTypeSize(contained) >= 8)
            {
                for (int i = 0; i < dimension; ++i)
                {
                    const int oldLength = baseName.m_length;
                    baseName.append("[", -1);
                    baseName.appendPrintf("%i", i);
                    baseName.append("]", -1);
                    _calcMemberNames(contained, baseName, buffer, namesOffset);
                    baseName.chompEnd(baseName.m_length - oldLength);
                }
            }
            break;
        }
    default:
        break;
    }
}
}   // namespace f4m_141abebc0

// @f4 0x141abedc0
// _concatMemberName   hktrackerlayoutcalculator.cpp:728
namespace f4m_141abedd0 {
extern char DAT_142c4bb84;
extern char DAT_142e07c60;

void hkStringBuf_append(void* str, const char* text, int length);
void hkStringBuf_appendPrintf(void* str, const char* format, int value);
int hkString_strLen(const char* str);

void concatMemberName(void* str, int value, void* source)
{
    int length = *reinterpret_cast<int*>(reinterpret_cast<char*>(source) + 8) - 1;
    if (length > 0)
        hkStringBuf_append(source, &DAT_142c4bb84, -1);

    const char* text = static_cast<const char*>(str);
    if (text != 0)
    {
        int textLength = hkString_strLen(text);
        const char* end = text + textLength - 1;
        while (end >= text && *end != ':')
            --end;
        hkStringBuf_append(source, end + 1, -1);
    }
    else
    {
        hkStringBuf_appendPrintf(source, &DAT_142e07c60, value);
    }
}
}   // namespace f4m_141abedd0

// @f4 0x141abee70
// _addName   hktrackerlayoutcalculator.cpp:751
namespace f4m_141abee80 {
// hkString's byte copy (dst, src, n) at 0x1416550a0 (the symbol map names that address memSet).
void hkString_memCpy(void* apDst, const void* apSrc, int aiBytes);

// src: inferred 0x141abee80 (hkTrackerLayoutCalculator.cpp, no symbol): appends a NUL-terminated name to a string
// pool and records its start offset.
void addName(const hkArray<char, hkContainerHeapAllocator>& arName, hkArray<char, hkContainerHeapAllocator>& arPool,
                   hkArray<int, hkContainerHeapAllocator>& arOffsets)
{
    arOffsets.pushBack(arPool.getSize());
    const int iSize = arName.getSize();
    char* pDst = arPool.expandBy(iSize);
    hkString_memCpy(pDst, arName.begin(), arName.getSize() - 1);
    arPool[arPool.getSize() - 1] = 0;
}
}   // namespace f4m_141abee80

// @f4 0x141abf1c0
// hkStorageStringMap<hkTrackerLayoutHandler *,hkContainerHeapAllocator>::hkStorageStringMap<hkTrackerLayoutHandler *,hkContainerHeapAllocator>
namespace f4m_141abf1d0 {
// src: PC_PDB_2019 0x141abf1d0

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

class hkTrackerLayoutHandler
{
};

template<class Ops, class Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
};

template<class T, class Alloc>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStringMap();
};

template<class T, class Alloc>
hkStringMap<T, Alloc>::hkStringMap()
    : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations())
{
}

template class hkStringMap<hkTrackerLayoutHandler*, hkContainerHeapAllocator>;
}   // namespace f4m_141abf1d0

// @f4 0x141abf1e0
// hkStringMap<hkTrackerLayoutHandler *,hkContainerHeapAllocator>::hkStringMap<hkTrackerLayoutHandler *,hkContainerHeapAllocator>   hkstringmap.h:48
namespace f4m_141abf1f0 {
class hkStringMapOperations
{
};

void hkCachedHashMap_ctor(void* pThis, hkStringMapOperations operations);

void* hkStringMap_ctor(void* pThis)
{
    hkCachedHashMap_ctor(pThis, hkStringMapOperations());
    return pThis;
}
}   // namespace f4m_141abf1f0

// @f4 0x141abf3f0
// hkArray<hkMemoryTracker::TypeDefinition const *,hkContainerHeapAllocator>::~hkArray<hkMemoryTracker::TypeDefinition const *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141abf400 {
// src: PC_PDB_2019 0x140060630 (twin 0x141abf400)

struct hkMemoryAllocator_141abf400 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141abf400 {
    uint64_t f;
};

template <typename T>
struct hkArray_141abf400 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141abf400*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141abf400<Elem_141abf400>;
}   // namespace f4m_141abf400

// @f4 0x141abf450
// hkArray<hkTrackerLayoutBlock const *,hkContainerTempAllocator>::~hkArray<hkTrackerLayoutBlock const *,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_141abf460 {
// src: PC_PDB_2019 0x140060630 (twin 0x141abf460)

struct hkMemoryAllocator_141abf460 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_141abf460 {
    uint64_t f;
};

template <typename T>
struct hkArray_141abf460 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141abf460*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141abf460<Elem_141abf460>;
}   // namespace f4m_141abf460

// @f4 0x141abf4b0
// hkArray<hkTrackerTypeLayout::Member,hkContainerHeapAllocator>::~hkArray<hkTrackerTypeLayout::Member,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141abf4c0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141abf4c0)

struct hkMemoryAllocator_141abf4c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141abf4c0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141abf4c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141abf4c0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141abf4c0<Elem_141abf4c0>;
}   // namespace f4m_141abf4c0

// @f4 0x141abf540
// hkPointerMap<hkTrackerTypeTreeNode const *,hkTrackerTypeLayout const *,hkContainerHeapAllocator>::~hkPointerMap<hkTrackerTypeTreeNode const *,hkTrackerTypeLayout const *,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_141abf550 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_141abf550

// @f4 0x141abf570
// hkPointerMap<hkTrackerTypeTreeNode const *,unsigned __int64,hkContainerHeapAllocator>::~hkPointerMap<hkTrackerTypeTreeNode const *,unsigned __int64,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_141abf580 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor_2(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_141abf580

// @f4 0x141abf5a0
// hkRefPtr<hkTrackerTypeTreeCache>::~hkRefPtr<hkTrackerTypeTreeCache>   hkrefptr.inl:61
namespace f4m_141abf5b0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141abf5b0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141abf5b0();
};

hkRefPtr_141abf5b0::~hkRefPtr_141abf5b0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141abf5b0

// @f4 0x141abf600
// hkStorageStringMap<hkTrackerLayoutHandler *,hkContainerHeapAllocator>::~hkStorageStringMap<hkTrackerLayoutHandler *,hkContainerHeapAllocator>   hkstoragestringmap.h:25
namespace f4m_141abf610 {
void hkCachedHashMap_dtor(void*);
void hkStorageStringMap_clear(void*);

void hkStorageStringMap_dtor(void* apArg1)
{
    hkStorageStringMap_clear(apArg1);
    hkCachedHashMap_dtor(apArg1);
}
}   // namespace f4m_141abf610

// @f4 0x141abf790
// hkTrackerArrayLayoutHandler::operator new   hktrackerarraylayouthandler.h:18
namespace f4m_141abf7a0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkTrackerArrayLayoutHandler_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141abf7a0

// @f4 0x141abf7c0
// hkTrackerEnumLayoutHandler::operator new   hktrackerenumlayouthandler.h:23
namespace f4m_141abf7d0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkTrackerEnumLayoutHandler_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141abf7d0

// @f4 0x141abf7f0
// hkTrackerFlagsLayoutHandler::operator new   hktrackerflagslayouthandler.h:23
namespace f4m_141abf800 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkTrackerFlagsLayoutHandler_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141abf800

// @f4 0x141abf820
// hkTrackerJobQueueDynamicDataLayoutHandler::operator new   hktrackerjobqueuelayouthandler.h:39
namespace f4m_141abf830 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkTrackerJobQueueDynamicDataLayoutHandler_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141abf830

// @f4 0x141abf850
// hkTrackerJobQueueLayoutHandler::operator new   hktrackerjobqueuelayouthandler.h:22
namespace f4m_141abf860 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkTrackerJobQueueLayoutHandler_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141abf860

// @f4 0x141abf880
// hkTrackerPadSpuLayoutHandler::operator new   hktrackerpadspulayouthandler.h:18
namespace f4m_141abf890 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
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
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t m_pad;
};
class hkTrackerPadSpuLayoutHandler : public hkReferencedObject {
public:
    static void* operator new(size_t nbytes);
public:
    static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x141abf890 (HK_DECLARE_CLASS_ALLOCATOR new)
void* hkTrackerPadSpuLayoutHandler::operator new(size_t nbytes) {
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141abf890

// @f4 0x141abf8b0
// hkTrackerPointerMapLayoutHandler::operator new   hktrackerpointermaplayouthandler.h:18
namespace f4m_141abf8c0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkTrackerPointerMapLayoutHandler_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141abf8c0

// @f4 0x141abf8e0
// hkTrackerQueueLayoutHandler::operator new   hktrackerqueuelayouthandler.h:18
namespace f4m_141abf8f0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkTrackerQueueLayoutHandler_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141abf8f0

// @f4 0x141abf910
// hkTrackerRefPtrLayoutHandler::operator new   hktrackerrefptrlayouthandler.h:18
namespace f4m_141abf920 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// Havok's allocator interface: slot 0 is the destructor, slot 1 allocates a block.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
};

// Each thread's allocators; heap() serves the class allocators of Havok objects.
class hkMemoryRouter {
public:
    hkMemoryAllocator& heap() { return *m_heap; }

    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

    char m_stackAndTemp[0x58];
    hkMemoryAllocator* m_heap;

    // s_memoryRouter: the thread-local slot that holds each thread's router
    static unsigned long hkMemoryRouter_s_memoryRouter;
};

class hkTrackerLayoutHandler {
public:
    virtual ~hkTrackerLayoutHandler();

    int m_referenceCount;
};

class hkTrackerSetLayoutHandler : public hkTrackerLayoutHandler {
public:
    static void* operator new(size_t nbytes);
};

// The class allocator: blocks come from the heap of the calling thread's router.
// src: PC_PDB_2019 0x141abf920
void* hkTrackerSetLayoutHandler::operator new(size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141abf920

// @f4 0x141abf940
// hkTrackerSetLayoutHandler::operator new   hktrackersetlayouthandler.h:18
namespace f4m_141abf950 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkTrackerSetLayoutHandler_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141abf950

// @f4 0x141abf970
// hkTrackerStringMapLayoutHandler::operator new   hktrackerstringmaplayouthandler.h:18
namespace f4m_141abf980 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkTrackerStringMapLayoutHandler_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141abf980

// @f4 0x141abf9a0
// hkTrackerStringPtrLayoutHandler::operator new   hktrackerstringptrlayouthandler.h:18
namespace f4m_141abf9b0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkTrackerStringPtrLayoutHandler_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141abf9b0

// @f4 0x141abf9d0
// hkTrackerTypeLayout::operator new   hktrackerlayoutcalculator.h:19
namespace f4m_141abf9e0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkTrackerTypeLayout_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141abf9e0

// @f4 0x141abfa00
// hkTrackerArrayLayoutHandler::operator delete   hktrackerarraylayouthandler.h:18
namespace f4m_141abfa10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkTrackerArrayLayoutHandler_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141abfa10

// @f4 0x141abfa50
// hkTrackerEnumLayoutHandler::operator delete   hktrackerenumlayouthandler.h:23
namespace f4m_141abfa60 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkTrackerEnumLayoutHandler_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141abfa60

// @f4 0x141abfaa0
// hkTrackerFlagsLayoutHandler::operator delete   hktrackerflagslayouthandler.h:23
namespace f4m_141abfab0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkTrackerFlagsLayoutHandler_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141abfab0

// @f4 0x141abfaf0
// hkTrackerJobQueueDynamicDataLayoutHandler::operator delete   hktrackerjobqueuelayouthandler.h:39
namespace f4m_141abfb00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkTrackerJobQueueDynamicDataLayoutHandler_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141abfb00

// @f4 0x141abfb40
// hkTrackerJobQueueLayoutHandler::operator delete   hktrackerjobqueuelayouthandler.h:22
namespace f4m_141abfb50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkTrackerJobQueueLayoutHandler_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141abfb50

// @f4 0x141abfb90
// hkTrackerLayoutCalculator::operator delete   hktrackerlayoutcalculator.h:107
namespace f4m_141abfba0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkTrackerLayoutCalculator_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141abfba0

// @f4 0x141abfbe0
// hkTrackerLayoutHandler::operator delete   hktrackerlayoutcalculator.h:90
namespace f4m_141abfbf0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkTrackerLayoutHandler_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141abfbf0

// @f4 0x141abfc30
// hkTrackerPadSpuLayoutHandler::operator delete   hktrackerpadspulayouthandler.h:18
namespace f4m_141abfc40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkTrackerPadSpuLayoutHandler_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141abfc40

// @f4 0x141abfc80
// hkTrackerPointerMapLayoutHandler::operator delete   hktrackerpointermaplayouthandler.h:18
namespace f4m_141abfc90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkTrackerPointerMapLayoutHandler_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141abfc90

// @f4 0x141abfcd0
// hkTrackerQueueLayoutHandler::operator delete   hktrackerqueuelayouthandler.h:18
namespace f4m_141abfce0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkTrackerQueueLayoutHandler_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141abfce0

// @f4 0x141abfd20
// hkTrackerRefPtrLayoutHandler::operator delete   hktrackerrefptrlayouthandler.h:18
namespace f4m_141abfd30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkTrackerRefPtrLayoutHandler_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141abfd30

// @f4 0x141abfd70
// hkTrackerSetLayoutHandler::operator delete   hktrackersetlayouthandler.h:18
namespace f4m_141abfd80 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkTrackerSetLayoutHandler_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141abfd80

// @f4 0x141abfdc0
// hkTrackerStringMapLayoutHandler::operator delete   hktrackerstringmaplayouthandler.h:18
namespace f4m_141abfdd0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkTrackerStringMapLayoutHandler_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141abfdd0

// @f4 0x141abfe10
// hkTrackerStringPtrLayoutHandler::operator delete   hktrackerstringptrlayouthandler.h:18
namespace f4m_141abfe20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkTrackerStringPtrLayoutHandler_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141abfe20

// @f4 0x141abfe60
// hkTrackerTypeLayout::operator delete   hktrackerlayoutcalculator.h:19
namespace f4m_141abfe70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkTrackerTypeLayout_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141abfe70

// @f4 0x141abfef0
// hkTrackerArrayLayoutHandler::`scalar deleting destructor'
namespace f4m_141abff00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141abff00(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141abff00

// @f4 0x141abff50
// hkTrackerEnumLayoutHandler::`scalar deleting destructor'
namespace f4m_141abff60 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141abff60(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141abff60

// @f4 0x141abffb0
// hkTrackerFlagsLayoutHandler::`scalar deleting destructor'
namespace f4m_141abffc0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141abffc0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141abffc0

// @f4 0x141ac0010
// hkTrackerJobQueueDynamicDataLayoutHandler::`scalar deleting destructor'
namespace f4m_141ac0020 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141ac0020(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ac0020

// @f4 0x141ac0070
// hkTrackerJobQueueLayoutHandler::`scalar deleting destructor'
namespace f4m_141ac0080 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141ac0080(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ac0080

// @f4 0x141ac00d0
// hkTrackerLayoutCalculator::`scalar deleting destructor'
namespace f4m_141ac00e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkTrackerLayoutCalculator_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141ac00e0(hkObj* self, uint32_t flags) {
    hkTrackerLayoutCalculator_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ac00e0

// @f4 0x141ac0130
// hkTrackerLayoutHandler::`scalar deleting destructor'
namespace f4m_141ac0140 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141ac0140(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ac0140

// @f4 0x141ac0190
// hkTrackerPadSpuLayoutHandler::`scalar deleting destructor'
namespace f4m_141ac01a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141ac01a0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ac01a0

// @f4 0x141ac01f0
// hkTrackerPointerMapLayoutHandler::`scalar deleting destructor'
namespace f4m_141ac0200 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141ac0200(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ac0200

// @f4 0x141ac0250
// hkTrackerQueueLayoutHandler::`scalar deleting destructor'
namespace f4m_141ac0260 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141ac0260(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ac0260

// @f4 0x141ac02b0
// hkTrackerRefPtrLayoutHandler::`scalar deleting destructor'
namespace f4m_141ac02c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141ac02c0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ac02c0

// @f4 0x141ac0310
// hkTrackerSetLayoutHandler::`scalar deleting destructor'
namespace f4m_141ac0320 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141ac0320(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ac0320

// @f4 0x141ac0370
// hkTrackerStringMapLayoutHandler::`scalar deleting destructor'
namespace f4m_141ac0380 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141ac0380(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ac0380

// @f4 0x141ac03d0
// hkTrackerStringPtrLayoutHandler::`scalar deleting destructor'
namespace f4m_141ac03e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141ac03e0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ac03e0

// @f4 0x141ac0430
// hkTrackerTypeLayout::`scalar deleting destructor'
namespace f4m_141ac0440 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkTrackerTypeLayout_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141ac0440(hkObj* self, uint32_t flags) {
    hkTrackerTypeLayout_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ac0440

// @f4 0x141ac04b0
// hkArrayBase<hkTrackerLayoutBlock const *>::_append   hkarray.inl:406
namespace f4m_141ac04c0 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }
};

struct hkTrackerLayoutBlock;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // src: PC_PDB_2019 0x141ac04c0
    void _append(hkMemoryAllocator& alloc, const T* a, int numtoinsert)
    {
        const int newsize = m_size + numtoinsert;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkArrayUtil::copy<T>(m_data + m_size, a, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<const hkTrackerLayoutBlock*>::_append(hkMemoryAllocator& alloc, const hkTrackerLayoutBlock* const* a, int numtoinsert);
}   // namespace f4m_141ac04c0

// @f4 0x141ac0550
// hkArrayBase<hkMemoryTracker::TypeDefinition const *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141ac0560 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141ac0560

// @f4 0x141ac05b0
// hkArrayBase<hkTrackerLayoutBlock const *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141ac05c0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate_2(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141ac05c0

// @f4 0x141ac0610
// hkArrayBase<hkTrackerTypeLayout::Member>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141ac0620 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141ac0620)

struct hkMemoryAllocator_141ac0620 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141ac0620 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_141ac0620 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141ac0620& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141ac0620<Elem_141ac0620>;
}   // namespace f4m_141ac0620

// @f4 0x141ac0670
// hkArrayBase<hkTrackerTypeLayout::Member>::_expandOne   hkarray.inl:361
namespace f4m_141ac0680 {
struct EntryArray_141ac0a70;

struct Object_141ac0680
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct EntryArray_141ac0680
{
    Object_141ac0680* data;
    int32_t size;
    uint32_t flags;
};
void hkArrayUtil_reserveMore(void*, EntryArray_141ac0a70*, uint32_t);

Object_141ac0680* hkArrayBase_expandOne(EntryArray_141ac0680* array, void* lock)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, reinterpret_cast<EntryArray_141ac0a70*>(array), 0x20);

    return array->data + array->size++;
}
}   // namespace f4m_141ac0680

// @f4 0x141ac06d0
// hkArrayBase<void const *>::_pushBack   hkarray.inl:274
namespace f4m_141ac06e0 {
class hkMemoryAllocator;

// src: PC_PDB_2019 (hkArrayUtil::_reserveMore)
struct hkArrayUtil
{
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

// Copy-constructs n elements in place (Havok's hkArrayUtil::construct).
template <class T>
inline void hkConstructElements(T* p, int n, const T& t)
{
	for (int i = 0; i < n; ++i)
		p[i] = t;
}

// src: PC_PDB_2019 (hkArrayBase<T>: data, size, capacity and flags)
template <class T>
class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3fffffff };

	void _pushBack(hkMemoryAllocator& alloc, const T& e);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141ac06e0
template <class T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& e)
{
	if (m_size == (m_capacityAndFlags & CAPACITY_MASK))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	hkConstructElements(m_data + m_size, 1, e);
	m_size++;
}

template void hkArrayBase<const void*>::_pushBack(hkMemoryAllocator& alloc, const void* const& e);
}   // namespace f4m_141ac06e0

// @f4 0x141ac0720
// hkArrayBase<hkMemoryTracker::TypeDefinition const *>::_reserve   hkarray.inl:76
namespace f4m_141ac0730 {
struct HashSlot_141ac0730
{
    uint32_t value;
};

struct HashTable_141ac0730
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_141ac0730* slot, void* key, HashTable_141ac0730* table, int capacity, int mode);

HashSlot_141ac0730* hkArrayBase_reserve(HashTable_141ac0730* table, HashSlot_141ac0730* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141ac0730

// @f4 0x141ac0770
// hkArrayBase<hkTrackerLayoutBlock const *>::_reserve   hkarray.inl:76
namespace f4m_141ac0780 {
struct HashSlot_141ac0730;
struct HashTable_141ac0730;

struct HashSlot_141ac0780
{
    uint32_t value;
};

struct HashTable_141ac0780
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141ac0730*,void*,HashTable_141ac0730*,int,int);

HashSlot_141ac0780* hkArrayBase_reserve_2(HashTable_141ac0780* table, HashSlot_141ac0780* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141ac0730*)slot, key, (HashTable_141ac0730*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141ac0780

// @f4 0x141ac07c0
// hkArrayBase<hkMemoryTracker::TypeDefinition const *>::_setSize   hkarray.inl:310
namespace f4m_141ac07d0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141ac07d0 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141ac07d0
template <>
void hkArrayBase<Elem_141ac07d0>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141ac07d0)));
    }
    m_size = n;
}
}   // namespace f4m_141ac07d0

// @f4 0x141ac08a0
// hkStorageStringMap<hkTrackerLayoutHandler *,hkContainerHeapAllocator>::clear   hkstoragestringmap.h:85
namespace f4m_141ac08b0 {
typedef unsigned __int64 hkUlong;

class hkBool {
public:
    hkBool() {}
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    operator bool() const { return m_bool != 0; }

    char m_bool;
};

class hkMemoryAllocator;
class hkTrackerLayoutHandler;
class Dummy;

struct hkContainerHeapAllocator {};
struct hkStringMapOperations {};

namespace hkString {
void strFree(char* s, hkMemoryAllocator& a);
}

// hkContainerHeapAllocator::s_alloc (RTTI: hkContainerHeapAllocator::Allocator); the keys are freed with it.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <class Operations, class Allocator>
class hkCachedHashMap {
public:
    typedef Dummy* Iterator;

    Iterator getIterator() const;
    hkBool isValid(Iterator i) const;
    hkUlong getKey(Iterator i) const;
    Iterator getNext(Iterator i) const;
    void clear();

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template <class V, class Allocator>
class hkStringMap {
public:
    typedef typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator Iterator;

    Iterator getIterator() const { return m_map.getIterator(); }
    hkBool isValid(Iterator i) const { return m_map.isValid(i); }
    char* getKey(Iterator i) const { return reinterpret_cast<char*>(m_map.getKey(i)); }
    Iterator getNext(Iterator i) const { return m_map.getNext(i); }
    void clear() { m_map.clear(); }

    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

template <class V, class Allocator>
class hkStorageStringMap : public hkStringMap<V, Allocator> {
public:
    void clear();
};

// src: PC_PDB_2019 0x141ac08b0
template <>
void hkStorageStringMap<hkTrackerLayoutHandler*, hkContainerHeapAllocator>::clear() {
    for (Iterator it = this->getIterator(); this->isValid(it); it = this->getNext(it)) {
        hkString::strFree(this->getKey(it), hkContainerHeapAllocator_s_alloc);
    }
    hkStringMap<hkTrackerLayoutHandler*, hkContainerHeapAllocator>::clear();
}
}   // namespace f4m_141ac08b0

// @f4 0x141ac0940
// hkArray<hkMemoryTracker::TypeDefinition const *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141ac0950 {
// src: PC_PDB_2019 0x140060630 (twin 0x141ac0950)

struct hkMemoryAllocator_141ac0950 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141ac0950 {
    uint64_t f;
};

template <typename T>
struct hkArray_141ac0950 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141ac0950*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141ac0950<Elem_141ac0950>;
}   // namespace f4m_141ac0950

// @f4 0x141ac09a0
// hkArray<hkTrackerLayoutBlock const *,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141ac09b0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141ac09b0)

struct hkMemoryAllocator_141ac09b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_141ac09b0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141ac09b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141ac09b0*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141ac09b0<Elem_141ac09b0>;
}   // namespace f4m_141ac09b0

// @f4 0x141ac0a00
// hkArray<hkTrackerTypeLayout::Member,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141ac0a10 {
// src: PC_PDB_2019 0x140060630 (twin 0x141ac0a10)

struct hkMemoryAllocator_141ac0a10 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141ac0a10 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141ac0a10 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141ac0a10*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141ac0a10<Elem_141ac0a10>;
}   // namespace f4m_141ac0a10

// @f4 0x141ac0a60
// hkArray<hkTrackerTypeLayout::Member,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_141ac0a70 {
struct Entry_141ac0a70
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct EntryArray_141ac0a70
{
    Entry_141ac0a70* data;
    int32_t size;
    uint32_t flags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, EntryArray_141ac0a70* array, uint32_t count);

Entry_141ac0a70* hkArray_expandOne(EntryArray_141ac0a70* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x20);

    return array->data + array->size++;
}
}   // namespace f4m_141ac0a70

// @f4 0x141ac0c30
// hkPointerMap<hkTrackerTypeTreeNode const *,int,hkContainerHeapAllocator>::hasKey   hkpointermap.h:179
namespace f4m_141ac0c40 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object2
{
    unsigned char m0; // +0x0
};

int hkMapBase_findKey(void*, void*, void*);

void* hkPointerMap_hasKey(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg2->m0 = (hkMapBase_findKey(apArg1, apArg3, apArg3) <= apArg1->mc);
    return apArg2;
}
}   // namespace f4m_141ac0c40

// @f4 0x141ac0ca0
// hkStorageStringMap<hkTrackerLayoutHandler *,hkContainerHeapAllocator>::insert   hkstoragestringmap.h:33
namespace f4m_141ac0cb0 {
extern uint32_t hkContainerHeapAllocator_s_alloc;

// src: PC_PDB_2019 0x1417c8ad0
class Dummy;

// src: PC_PDB_2019 0x141654ea0
class hkMemoryAllocator;

// src: PC_PDB_2019 hkBool
class hkBool {
public:
    operator bool() const { return m_bool != 0; }

private:
    char m_bool;
};

// src: PC_PDB_2019 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
struct hkStringMapOperations {
};

// src: PC_PDB_2019 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
struct hkContainerHeapAllocator;

// src: PC_PDB_2019 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
template <class Operations, class Allocator>
class hkCachedHashMap {
public:
    struct Elem;

    // src: PC_PDB_2019 0x1417c8ee0
    void insert(unsigned __int64 key, unsigned __int64 val);
    // src: PC_PDB_2019 0x1417c8ad0
    Dummy* findKey(unsigned __int64 key) const;
    // src: PC_PDB_2019 0x1417c8d60
    unsigned __int64 getKey(Dummy* it) const;
    // src: PC_PDB_2019 0x1417c90b0
    hkBool isValid(Dummy* it) const;

    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_ops;
};

typedef hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> StringHashMap_141ac0cb0;

// src: PC_PDB_2019 0x141654ea0
namespace hkString {
char* strDup(const char* src, hkMemoryAllocator& alloc);
}

void hkCachedHashMap_setValue(StringHashMap_141ac0cb0* map, Dummy* it, unsigned __int64 val);

struct Type_141ac0cb0;

// A string-keyed map: thin typed wrappers over the shared hash map.
struct StringMap_141ac0cb0 {
    Dummy* findKey(const char* key) const { return map.findKey((unsigned __int64)key); }
    hkBool isValid(Dummy* it) const { return map.isValid(it); }
    const char* getKey(Dummy* it) const { return (const char*)map.getKey(it); }
    void setValue(Dummy* it, Type_141ac0cb0* val) { hkCachedHashMap_setValue(&map, it, (unsigned __int64)val); }
    void insert(const char* key, Type_141ac0cb0* val) { map.insert((unsigned __int64)key, (unsigned __int64)val); }

    StringHashMap_141ac0cb0 map;
};

// A string map that owns copies of its keys.
struct StorageStringMap_141ac0cb0 : StringMap_141ac0cb0 {
};

// Sets the value stored under key, copying the key when it is new, and returns the stored key.
const char* hkStorageStringMap_insert(StorageStringMap_141ac0cb0* self, const char* key, Type_141ac0cb0* val)
{
    Dummy* it = self->findKey(key);
    if (!self->isValid(it))
    {
        key = hkString::strDup(key, *(hkMemoryAllocator*)reinterpret_cast<char*>(&hkContainerHeapAllocator_s_alloc));
        self->insert(key, val);
    }
    else
    {
        key = self->getKey(it);
        self->setValue(it, val);
    }
    return key;
}
}   // namespace f4m_141ac0cb0

// @f4 0x141ac0d60
// hkStringMap<hkTrackerLayoutHandler *,hkContainerHeapAllocator>::isValid   hkstringmap.h:161
namespace f4m_141ac0d70 {
void hkCachedHashMap_isValid(void*, void*);

void* hkStringMap_isValid(void* apArg1, void* apArg2)
{
    hkCachedHashMap_isValid(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141ac0d70

// @f4 0x141ac0d80
// hkArray<void const *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141ac0d90 {
// hkArray_pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack(const uint64_t& t);
}   // namespace f4m_141ac0d90

// @f4 0x141ac0de0
// hkArray<hkMemoryTracker::TypeDefinition const *,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141ac0df0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141ac0df0 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_141ac0df0 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141ac0df0
template <>
void hkArray<Elem_141ac0df0, Alloc_141ac0df0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141ac0df0::get(), this, newCap, static_cast<int>(sizeof(Elem_141ac0df0)));
    }
    m_size = n;
}
}   // namespace f4m_141ac0df0
