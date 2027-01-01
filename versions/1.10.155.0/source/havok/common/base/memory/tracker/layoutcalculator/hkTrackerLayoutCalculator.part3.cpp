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
