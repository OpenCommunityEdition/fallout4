#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141935b20
// hkTypeManager::Type::findTerminal   hktypemanager.cpp:88
namespace f4m_141935b30 {
struct hkTypeManager
{
    enum SubType : int
    {
        SUB_TYPE_INVALID = 0x0,
        SUB_TYPE_VOID = 0x1,
        SUB_TYPE_BYTE = 0x2,
        SUB_TYPE_REAL = 0x3,
        SUB_TYPE_INT = 0x4,
        SUB_TYPE_CSTRING = 0x5,
        SUB_TYPE_CLASS = 0x6,
        SUB_TYPE_POINTER = 0x7,
        SUB_TYPE_ARRAY = 0x8,
        SUB_TYPE_TUPLE = 0x9,
        SUB_TYPE_COUNT_OF = 0xA,
    };

    struct Type
    {
        SubType m_subType;  // offset 0
        Type* m_parent;     // offset 8
        union
        {
            const char* m_name;
            int m_size;
        } m_extra;          // offset 16

        Type* findTerminal();
    };
};

// Returns the last type in the parent chain (the terminal ancestor).
hkTypeManager::Type* hkTypeManager::Type::findTerminal()  // src: PC_PDB_2019 0x141935b30
{
    Type* terminal = this;
    for (Type* parent = m_parent; parent != nullptr; parent = parent->m_parent)
        terminal = parent;
    return terminal;
}
}   // namespace f4m_141935b30

// @f4 0x141935b50
// hkTypeManager::Type::getTupleSize   hktypemanager.cpp:21
namespace f4m_141935b60 {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0xc];
    int m10; // +0x10
};


int hkTypeManager_Type_getTupleSize(Object* apArg1)
{
    if (apArg1->m0 == 9)
    {
        return apArg1->m10;
    }
    return -1;
}
}   // namespace f4m_141935b60

// @f4 0x141935b70
// hkTypeManager::Type::getTypeName   hktypemanager.cpp:26
namespace f4m_141935b80 {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0xc];
    void* m10; // +0x10
};


void* hkTypeManager_Type_getTypeName(Object* apArg1)
{
    if (apArg1->m0 == 6)
    {
        return apArg1->m10;
    }
    return 0;
}
}   // namespace f4m_141935b80

// @f4 0x141935b90
// hkTypeManager::Type::calcHash   hktypemanager.cpp:65
namespace f4m_141935ba0 {
int hkTypeManager_Type_calcHash();

int hkTypeManager_Type_calcHash_2()
{
    int result = hkTypeManager_Type_calcHash();
    return (result == -1 ? 0x7af1f32a : result);
}
}   // namespace f4m_141935ba0

// @f4 0x141935bb0
// hkTypeManager::Type::asText   hktypemanager.cpp:132
namespace f4m_141935bc0 {
void hkTypeManager_Type_asText();

void hkTypeManager_Type_asText_2(void)
{
    hkTypeManager_Type_asText();
    return;
}
}   // namespace f4m_141935bc0

// @f4 0x141935ca0
// hkTypeManager::Type::isEqual   hktypemanager.cpp:205
namespace f4m_141935cb0 {
struct Object;

struct Object
{
    unsigned char m0; // +0x0
};

void hkTypeManager_Type_isEqual(void*, void*, void*);

void* hkTypeManager_Type_isEqual_2(void* apArg1, Object* apArg2, void* apArg3)
{
    if (apArg3 == apArg1)
    {
        apArg2->m0 = 1;
        return apArg2;
    }
    hkTypeManager_Type_isEqual(apArg2, apArg1, apArg3);
    return apArg2;
}
}   // namespace f4m_141935cb0

// @f4 0x141935ce0
// hkTypeManager::Type::asText   hktypemanager.cpp:98
namespace f4m_141935cf0 {
struct StringBuilder_141935cf0;

StringBuilder_141935cf0* hkOstream_op_shift_left(StringBuilder_141935cf0* builder, const char* text);
StringBuilder_141935cf0* hkOstream_op_shift_left_2(StringBuilder_141935cf0* builder, uint32_t value);

extern char DAT_142c4c164[];
extern char DAT_142c4c124[];
extern char DAT_142c4be78[];
extern char DAT_142c9c16c[];
extern char DAT_142db9554[];
extern char DAT_142db9558[];

struct TypeNode_141935cf0 {
    int32_t type;                          
    uint32_t unk04;                        
    TypeNode_141935cf0* next;              
    uint32_t value;                        
};

const char* hkTypeManager_Type_getTypeName(TypeNode_141935cf0* node);

void hkTypeManager_Type_asText(TypeNode_141935cf0* node, StringBuilder_141935cf0* builder)
{
    if (!node)
        return;

    do {
        switch (node->type) {
        case 0:
            hkOstream_op_shift_left(builder, DAT_142c4c164);
            break;
        case 1:
            hkOstream_op_shift_left(builder, "void");
            break;
        case 2:
            hkOstream_op_shift_left(builder, "byte");
            break;
        case 3:
            hkOstream_op_shift_left(builder, "real");
            break;
        case 4:
            hkOstream_op_shift_left(builder, DAT_142c4c124);
            break;
        case 5:
            hkOstream_op_shift_left(builder, "cstring");
            break;
        case 6: {
            const char* name = hkTypeManager_Type_getTypeName(node);
            if (name) {
                name = hkTypeManager_Type_getTypeName(node);
                hkOstream_op_shift_left(hkOstream_op_shift_left(builder, "class "), name);
            } else {
                hkOstream_op_shift_left(builder, "homogeneous/variant class");
            }
            break;
        }
        case 7:
            hkOstream_op_shift_left(builder, DAT_142c4be78);
            break;
        case 8:
            hkOstream_op_shift_left(builder, DAT_142c9c16c);
            break;
        case 9:
            hkOstream_op_shift_left(hkOstream_op_shift_left_2(hkOstream_op_shift_left(builder, DAT_142db9554), node->value), DAT_142db9558);
            break;
        }
        node = node->next;
    } while (node);
}
}   // namespace f4m_141935cf0

// @f4 0x141935e50
// hkTypeManager::Type::getTypePath   hktypemanager.cpp:149
namespace f4m_141935e60 {
struct EntryArray_14193c860;

struct PtrArray_141935e60 {
    void** data;        
    uint32_t unk08;     
    uint32_t unk0c;     
};

struct ListNode_141935e60 {
    uint64_t unk00;     
    ListNode_141935e60* next;  
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*, EntryArray_14193c860*, uint32_t);

void hkTypeManager_Type_getTypePath(ListNode_141935e60* node, PtrArray_141935e60* array)
{
    array->unk08 = 0;
    while (node != 0) {
        if (array->unk08 == (array->unk0c & 0x3fffffff))
            hkArrayUtil_reserveMore(reinterpret_cast<uint32_t*>(&hkContainerHeapAllocator_s_alloc), reinterpret_cast<EntryArray_14193c860*>(array), 8);

        array->data[(int64_t)(int32_t)array->unk08] = node;
        array->unk08++;
        node = node->next;
    }
}
}   // namespace f4m_141935e60

// @f4 0x141935ec0
// hkTypeManager::Type::_calcHash   hktypemanager.cpp:31
namespace f4m_141935ed0 {
struct ChainNode_141935ed0 {
    uint32_t unk00;                      
    uint32_t unk04;                      
    ChainNode_141935ed0* next;           
    uint32_t unk10;                      
};

uint32_t hkTypeManager_Type_calcHash(ChainNode_141935ed0* node)
{
    uint32_t hash = 0;
    do
    {
        hash = _rotl(hash, 1);
        uint32_t kind = node->unk00;
        hash ^= kind * 0x9e3779b1u;
        switch (kind)
        {
        case 6:
            hash ^= (uint32_t)(uintptr_t)node;
            break;
        case 9:
            hash ^= node->unk10;
            break;
        }
        node = node->next;
    } while (node != 0);
    return hash;
}
}   // namespace f4m_141935ed0

// @f4 0x141935f10
// hkTypeManager::Type::_equals   hktypemanager.cpp:72
namespace f4m_141935f20 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    int m10; // +0x10
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    int m10; // +0x10
};

struct Object3
{
    unsigned char m0; // +0x0
};


Object3* hkTypeManager_Type_equals(Object* apArg1, Object3* apArg2, Object2* apArg3)
{
    if (apArg1->m0 == apArg3->m0 && (void*)apArg1->m8 == (void*)apArg3->m8)
    {
        if (apArg1->m0 != 6)
        {
            if (apArg1->m0 != 9)
            {
                apArg2->m0 = 1;
                return apArg2;
            }
            apArg2->m0 = (apArg1->m10 == apArg3->m10);
            return apArg2;
        }
        apArg2->m0 = ((void*)(*(void**)&apArg1->m10) == (void*)(*(void**)&apArg3->m10));
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_141935f20

// @f4 0x141935f70
// hkTypeManager::Type::_isEqual   hktypemanager.cpp:159
namespace f4m_141935f80 {
// hkTypeManager::Type::_isEqual
// src: PC_PDB_2019 0x141935f80

class hkTypeManager {
public:
    enum SubType {
        SUB_TYPE_CLASS = 6,
        SUB_TYPE_TUPLE = 9
    };

    struct Type {
        SubType m_subType;  // 00
        Type* m_parent;     // 08

    protected:
        static hkBool __cdecl _isEqual(const Type* a, const Type* b);
    };
};

int hkTypeManager_Type_getTupleSize(const hkTypeManager::Type* type);
const char* hkTypeManager_Type_getTypeName(const hkTypeManager::Type* type);

hkBool hkTypeManager::Type::_isEqual(const Type* a, const Type* b)
{
    while (a && b) {
        if (a->m_subType != b->m_subType) {
            return false;
        }
        switch (a->m_subType) {
        case SUB_TYPE_CLASS: {
            const char* nameA = hkTypeManager_Type_getTypeName(a);
            const char* nameB = hkTypeManager_Type_getTypeName(b);
            if (nameA == 0 || nameB == 0) {
                return true;
            }
            if (hkString::strCmp(nameA, nameB) != 0) {
                return false;
            }
            break;
        }
        case SUB_TYPE_TUPLE: {
            if (hkTypeManager_Type_getTupleSize(a) != hkTypeManager_Type_getTupleSize(b)) {
                return false;
            }
            break;
        }
        default:
            break;
        }
        a = a->m_parent;
        b = b->m_parent;
    }
    return a == 0 && b == 0;
}
}   // namespace f4m_141935f80

// @f4 0x141936040
// hkTypeManager::addClass   hktypemanager.cpp:470
namespace f4m_141936050 {
// src: PC_PDB_2019 0x141936050
// Havok/Common/Serialize/TypeManager/hkTypeManager.cpp

class Dummy;
struct hkStringMapOperations;

// The class-name map: an opaque handle plus the hash/value pairs stored in it.
template <class OPS, class ALLOC>
struct hkCachedHashMap
{
    Dummy* findKey(unsigned __int64 key) const;
    hkBool isValid(Dummy* dummy) const;
    unsigned __int64 getKey(Dummy* dummy) const;
    void insert(unsigned __int64 key, unsigned __int64 value);
    char m_storage[0x18];
};

// Replaces the value held at an existing map handle.
void hkCachedHashMap_setValue(hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>* map,
                   Dummy* dummy, void* value);

template <class KEY>
struct hkMultiMapOperations
{
};

template <class KEY, class VALUE, class OPS, class ALLOC>
struct hkMultiMap
{
    void insert(KEY key, VALUE value);
    char m_storage[0x10];
};

// A pool of fixed-size type records: a free chain, then a bump-allocated block.
struct hkFreeList
{
    friend struct hkTypeManager;

    void* m_freeChain;              // +0x00
    unsigned __int64 m_itemSize;    // +0x08
    char m_gap0[8];                 // +0x10
    void* m_current;                // +0x18
    char m_gap1[0x20];              // +0x20
    void* m_next;                   // +0x40
    void* m_end;                    // +0x48
    char m_gap2[0x18];              // +0x50
    unsigned __int64 m_count;       // +0x68

protected:
    void* addSpace();
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct hkTypeManager
{
    struct Type
    {
        int m_subType;              // +0x00
        Type* m_parent;             // +0x08
        const char* m_name;         // +0x10
        unsigned int calcHash() const;
    };

    Type* getClass(const char* clsName) const;
    Type* addClass(const char* clsName);

    char m_gap0[0x10];
    Type* m_homogenousClass;                                        // +0x10
    Type* m_builtInTypes[10];                                       // +0x18
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_classMap; // +0x68
    hkMultiMap<unsigned __int64, unsigned __int64,
               hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator> m_typeMultiMap; // +0x80
    hkFreeList m_typeFreeList;                                      // +0x90
};

hkTypeManager::Type* hkTypeManager::addClass(char const* clsName)
{
    Type* type = getClass(clsName);
    if (type)
    {
        return type;
    }

    hkFreeList& freeList = m_typeFreeList;
    if (freeList.m_freeChain)
    {
        --freeList.m_count;
        type = static_cast<Type*>(freeList.m_freeChain);
        freeList.m_freeChain = *static_cast<void**>(static_cast<void*>(type));
    }
    else
    {
        void* slot = freeList.m_next;
        if (slot >= freeList.m_end)
        {
            slot = freeList.addSpace();
        }
        else
        {
            --freeList.m_count;
            freeList.m_next = static_cast<char*>(slot) + freeList.m_itemSize;
        }
        type = static_cast<Type*>(slot);
    }

    type->m_subType = 6;
    type->m_parent = 0;

    typedef hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> ClassMap;
    Dummy* dummy = m_classMap.findKey(reinterpret_cast<unsigned __int64>(clsName));
    hkBool valid = m_classMap.isValid(dummy);
    const char* name;
    if (!valid)
    {
        name = hkString::strDup(clsName, hkContainerHeapAllocator_s_alloc);
        m_classMap.insert(reinterpret_cast<unsigned __int64>(name),
                          reinterpret_cast<unsigned __int64>(type));
    }
    else
    {
        name = reinterpret_cast<const char*>(m_classMap.getKey(dummy));
        hkCachedHashMap_setValue(&m_classMap, dummy, type);
    }

    type->m_name = name;
    m_typeMultiMap.insert(static_cast<unsigned __int64>(type->calcHash()),
                          reinterpret_cast<unsigned __int64>(type));
    return type;
}
}   // namespace f4m_141936050

// @f4 0x141936160
// hkTypeManager::renameClass   hktypemanager.cpp:307
namespace f4m_141936170 {
// src: PC_PDB_2019 0x141936170 (declaration types; members are read and written at byte offsets)

extern uint8_t hkContainerHeapAllocator_s_alloc[];
uint64_t hkCachedHashMap_getKey(uint8_t*, uint8_t*);
uint8_t* hkString_strDup(uint8_t*, uint8_t*);
uint8_t* hkCachedHashMap_findKey(uint8_t*, uint64_t);
uint8_t* hkTypeManager_getClass(uint8_t*, uint8_t*);
void hkString_strFree(uint8_t*, uint8_t*);
void hkCachedHashMap_insert(uint8_t*, uint64_t, uint64_t);
void hkCachedHashMap_isValid(uint8_t*, uint8_t*, uint8_t*);
void hkCachedHashMap_remove(uint8_t*, uint8_t*);
void hkCachedHashMap_setValue(uint8_t*, uint8_t*, uint8_t*);

void hkTypeManager_renameClass(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t h20;
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* v4;
    uint8_t* v5;
    uint8_t* v6;
    uint8_t* v7;
    uint8_t* r0;
    uint8_t* r1;
    uint8_t* r2;
    uint64_t r3;
    uint8_t* r4;
    uint8_t* r5;
    uint64_t r6;
    r0 = hkTypeManager_getClass(self, a1);
    if (((uint64_t)r0 != (uint64_t)0)) {
        r1 = hkTypeManager_getClass(self, a2);
        if (((uint64_t)r1 == (uint64_t)0)) {
            r2 = hkCachedHashMap_findKey((self + 0x68), (uint64_t)a1);
            hkCachedHashMap_isValid((self + 0x68), (uint8_t*)&h20, r2);
            if ((h20 != (uint8_t)0x0)) {
                r3 = hkCachedHashMap_getKey((self + 0x68), r2);
                hkString_strFree((uint8_t*)r3, hkContainerHeapAllocator_s_alloc);
                hkCachedHashMap_remove((self + 0x68), r2);
            }
            r4 = hkCachedHashMap_findKey((self + 0x68), (uint64_t)a2);
            hkCachedHashMap_isValid((self + 0x68), (uint8_t*)&h20, r4);
            if ((h20 == (uint8_t)0x0)) {
                r5 = hkString_strDup(a2, hkContainerHeapAllocator_s_alloc);
                hkCachedHashMap_insert((self + 0x68), (uint64_t)r5, (uint64_t)r0);
                v0 = r5;
            } else {
                r6 = hkCachedHashMap_getKey((self + 0x68), r4);
                hkCachedHashMap_setValue((self + 0x68), r4, r0);
                v0 = (uint8_t*)r6;
            }
            *(uint64_t*)(r0 + 0x10) = (uint64_t)v0;
            v1 = r4;
            v2 = v0;
            v3 = (self + 0x68);
        } else {
            v1 = a1;
            v2 = a2;
            v3 = self;
        }
        v4 = v1;
        v5 = v2;
        v6 = v3;
        v7 = r0;
    } else {
        v4 = a1;
        v5 = a2;
        v6 = self;
        v7 = 0;
    }
}
}   // namespace f4m_141936170

// @f4 0x141936280
// hkTypeManager::findTypesUsingClass   hktypemanager.cpp:289
namespace f4m_141936290 {
// src: PC_PDB_2019 0x141936290
// hkTypeManager::findTypesUsingClass
// Havok/Common/Serialize/TypeManager/hkTypeManager.cpp

class hkTypeManager : public hkReferencedObject
{
public:
    struct Type
    {
        int m_subType;          // +0x00
        Type* m_parent;         // +0x08
        void* m_extra;          // +0x10
        Type* findTerminal();
    };

    Type* m_homogenousClass;                                // +0x10
    Type* m_builtInTypes[10];                               // +0x18 .. +0x68
    char m_classMap[24];                                    // +0x68 .. +0x80
    hkPointerMap<unsigned int, Type*> m_typeMultiMap;       // +0x80

    void findTypesUsingClass(Type* clsType,
                             hkArray<Type*, hkContainerHeapAllocator>& types);
};

void hkTypeManager::findTypesUsingClass(Type* clsType,
                                        hkArray<Type*, hkContainerHeapAllocator>& types)
{
    types.clear();

    hkPointerMap<unsigned int, Type*>::Iterator it = m_typeMultiMap.getIterator();
    while (m_typeMultiMap.isValid(it))
    {
        Type* t = m_typeMultiMap.getValue(it);
        if (t->findTerminal() == clsType)
        {
            types.pushBack(t);
        }
        it = m_typeMultiMap.getNext(it);
    }
}
}   // namespace f4m_141936290

// @f4 0x1419363b0
// hkTypeManager::removeClass   hktypemanager.cpp:329
namespace f4m_1419363c0 {
// hkTypeManager::removeClass  // src: PC_PDB_2019 0x1419363c0
//
// The Havok serialization type manager keeps one record per registered type: the record is indexed by the type's hash in
// a multimap and the class name is indexed in a string map. Removing a class detaches every type that belongs to it,
// drops the class name from the string map and releases the two working arrays.
// The declarations below are the layouts this unit works with.

// src: Havok Content Tools 2012.1.0
typedef unsigned int hkUint32;
typedef unsigned __int64 hkUint64;

class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator() {}
	virtual void* blockAlloc( int numBytes ) = 0;
	virtual void blockFree( void* p, int numBytes ) = 0;
	virtual void* bufAlloc( int& reqSize, int alignment ) = 0;
	virtual void bufFree( void* p, int numBytes ) = 0;
	virtual void* bufRealloc( void* p, int numBytes, int& newSize ) = 0;
};

struct hkContainerHeapAllocator
{
	// The heap allocator of the serialization containers.  // src: PC_PDB_2019 0x142dbcf68 (vtable)
	class Allocator : public hkMemoryAllocator
	{
	public:
		void* blockAlloc( int numBytes );
		void blockFree( void* p, int numBytes );
		void* bufAlloc( int& reqSize, int alignment );
		void bufFree( void* p, int numBytes );
		void* bufRealloc( void* p, int numBytes, int& newSize );
	};

	static hkMemoryAllocator& getAllocator();
};

// The one allocator the serialization containers share.  // src: PC_PDB_2019 0x14382a4d0
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::getAllocator()
{
	return hkContainerHeapAllocator_s_alloc;
}

// The result code of an operation that can run out of memory.
struct hkResult
{
	enum Result
	{
		RESULT_OK,
		RESULT_FAILURE
	};

	hkResult( Result r = RESULT_OK ) : m_result( r ) {}
	hkResult( const hkResult& r ) : m_result( r.m_result ) {}
	hkResult& operator=( const hkResult& r )
	{
		m_result = r.m_result;
		return *this;
	}

	Result m_result;
};

// A boolean that Havok passes by value.
class hkBool
{
public:
	hkBool() : m_bool( 0 ) {}
	hkBool( bool b ) : m_bool( b ) {}
	hkBool( const hkBool& b ) : m_bool( b.m_bool ) {}

	operator bool() const { return m_bool != 0; }

	unsigned char m_bool;
};

// The element a hash map hands out in place of a key.
class Dummy;

// The larger of two values.
template <typename T>
T hkMax( T a, T b )
{
	return a < b ? b : a;
}

class hkArrayUtil
{
public:
	static hkResult _reserve( hkMemoryAllocator& allocator, void* array, int numElements, int sizeElem );
};

namespace hkString
{
	void strFree( char* str, hkMemoryAllocator& allocator );
}

// The operations of a map whose keys are the addresses of stored strings.
struct hkStringMapOperations
{
	typedef hkUint64 Key;
};

template <typename KEY>
struct hkMultiMapOperations
{
};

// The map keyed by class name: keys are text the map owns, addressed as integers.
template <typename OPS, typename ALLOCATOR>
class hkCachedHashMap
{
public:
	Dummy* findKey( typename OPS::Key key ) const;
	hkUint64 getKey( Dummy* key ) const;
	hkBool isValid( Dummy* key ) const;
	void remove( Dummy* key );

	void* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// A map from a hash to the types that carry it.
template <typename KEY, typename VALUE, typename OPS, typename ALLOCATOR>
class hkMultiMap
{
public:
	hkResult remove( KEY key, VALUE value );

	void* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// A plain block of elements; this unit hands the block back itself instead of running a destructor.
template <typename T, typename ALLOCATOR>
class hkArray
{
public:
	int getSize() const { return m_size; }

	void setSize( int numElements )
	{
		int capacity = m_capacityAndFlags & 0x3fffffff;
		int needed = hkMax( numElements, capacity * 2 );
		if ( capacity < numElements )
		{
			hkArrayUtil::_reserve( ALLOCATOR::getAllocator(), this, needed, sizeof( T ) );
		}
		m_size = numElements;
	}

	T& operator[]( int i ) { return m_data[i]; }

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// The parent class of every reference-counted Havok object.
class hkReferencedObject
{
public:
	virtual ~hkReferencedObject() {}

	unsigned short m_memSizeAndFlags;
	short m_referenceCount;
};

// A string-keyed map that keeps the text of its keys.
template <typename VALUE, typename ALLOCATOR>
class hkStorageStringMap : public hkCachedHashMap<hkStringMapOperations, ALLOCATOR>
{
public:
	void* m_keyStorage;
};

// The element the type records are allocated from.
class hkFreeList
{
public:
	void* m_freeList;
	int m_elementSize;
	int m_numElements;
	int m_maxElements;
	int m_alignment;
	void* m_blocks;
	void* m_allocator;
};

class hkTypeManager : public hkReferencedObject
{
public:
	// A registered type: what the tag describes, the class it belongs to, and the name or object the tag refers to.
	struct Type
	{
		hkUint32 m_subType;
		Type* m_parent;
		union
		{
			void* m_pointer;
			hkUint64 m_data;
		} m_extra;

		hkUint32 calcHash() const;
	};

	void removeClass( Type* clsType );
	void findTypesUsingClass( Type* clsType, hkArray<Type*, hkContainerHeapAllocator>& types );

	Type* m_homogenousClass;
	Type* m_builtInTypes[10];
	hkStorageStringMap<Type*, hkContainerHeapAllocator> m_classMap;
	hkMultiMap<hkUint64, hkUint64, hkMultiMapOperations<hkUint64>, hkContainerHeapAllocator> m_typeMultiMap;
	hkFreeList m_typeFreeList;
};

// hkTypeManager::Type::getTypeName  // src: PC_PDB_2019 0x141935b80
const char* hkTypeManager_Type_getTypeName( hkTypeManager::Type* clsType );

void hkTypeManager::removeClass( Type* clsType )
{
	const char* typeName = hkTypeManager_Type_getTypeName( clsType );

	// The two working arrays of one removal: the types that belong to the class, and the hash of each of them.
	struct WorkingArrays
	{
		hkArray<Type*, hkContainerHeapAllocator> types;
		hkArray<hkUint32, hkContainerHeapAllocator> hashes;
	};

	WorkingArrays arrays;
	hkArray<Type*, hkContainerHeapAllocator>& types = arrays.types;
	hkArray<hkUint32, hkContainerHeapAllocator>& hashes = arrays.hashes;

	types.m_data = 0;
	types.m_size = 0;
	types.m_capacityAndFlags = 0x80000000;
	findTypesUsingClass( clsType, types );

	hashes.m_data = 0;
	hashes.m_size = 0;
	hashes.m_capacityAndFlags = 0x80000000;
	hashes.setSize( types.getSize() );

	for ( int i = 0; i < types.getSize(); ++i )
	{
		hashes.m_data[i] = types.m_data[i]->calcHash();
	}

	for ( int i = 0; i < types.getSize(); ++i )
	{
		Type* type = types[i];
		m_typeMultiMap.remove( hashes[i], (hkUint64)type );
		type->m_subType = 0;
		type->m_parent = 0;
	}

	Dummy* key = m_classMap.findKey( (hkUint64)typeName );
	{
		hkBool validResult = m_classMap.isValid( key );
		if ( validResult.m_bool )
		{
			hkString::strFree( (char*)m_classMap.getKey( key ), hkContainerHeapAllocator::getAllocator() );
			m_classMap.remove( key );
		}
	}

	hashes.m_size = 0;
	if ( hashes.m_capacityAndFlags >= 0 )
	{
		hkContainerHeapAllocator::getAllocator().bufFree( hashes.m_data, ( hashes.m_capacityAndFlags & 0x3fffffff ) * sizeof( hkUint32 ) );
	}
	hashes.m_data = 0;
	hashes.m_capacityAndFlags = 0x80000000;

	types.m_size = 0;
	if ( types.m_capacityAndFlags >= 0 )
	{
		hkContainerHeapAllocator::getAllocator().bufFree( types.m_data, ( types.m_capacityAndFlags & 0x3fffffff ) * sizeof( Type* ) );
	}
	types.m_data = 0;
	types.m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1419363c0

// @f4 0x1419365c0
// hkTypeManager::getClass   hktypemanager.cpp:465
namespace f4m_1419365d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x68];
    unsigned char m68; // +0x68
};

void hkCachedHashMap_getWithDefault(void*, void*, int);

void hkTypeManager_getClass(Object* apArg1, void* apArg2)
{
    hkCachedHashMap_getWithDefault(&apArg1->m68, apArg2, 0);
}
}   // namespace f4m_1419365d0

// @f4 0x1419367e0
// hkTypeManager::garbageCollect   hktypemanager.cpp:377
namespace f4m_1419367f0 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];

class hkMemoryAllocator
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void bufFree(void* p, int numBytes);
};

struct hkFreeListBlock
{
    hkFreeListBlock* m_next;
};

class hkFreeList
{
public:
    hkFreeListBlock* m_freeBlocks;
    uint8_t pad08[0x60];
    uint64_t m_numObjects;
};

extern "C" void hkFreeList_walkMemory(hkFreeList* list, void (__fastcall* callback)(void*, uint64_t, bool, int, void*), bool reverse, void* userData);
extern "C" int hkFreeList_findGarbage(hkFreeList* list);
extern "C" int hkFreeList_freeAllFreeBlocks(hkFreeList* list);
extern "C" void freeListCallback(void* block, uint64_t size, bool isFree, int flags, void* array);

class hkReferencedObject
{
public:
    uint8_t pad00[0x10];
};

class hkTypeManager : public hkReferencedObject
{
public:
    void* m_homogenousClass;
    void* m_builtInTypes[10];
    uint8_t pad68[0x40];
    hkFreeList m_typeFreeList;

    void garbageCollect();
};

struct hkGarbageArray
{
    hkFreeListBlock** m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1419367f0
void hkTypeManager::garbageCollect()
{
    hkGarbageArray array;
    array.m_data = nullptr;
    array.m_size = 0;
    array.m_capacityAndFlags = (int)0x80000000;

    hkFreeList* list = (hkFreeList*)((uint8_t*)this + 0x90);
    hkFreeList_walkMemory(list, freeListCallback, false, &array);

    int index = 0;
    if (array.m_size > 0)
    {
        do
        {
            hkFreeListBlock* block = array.m_data[index];
            ++index;
            ++list->m_numObjects;
            block->m_next = list->m_freeBlocks;
            list->m_freeBlocks = block;
        } while (index < array.m_size);
    }

    hkFreeList_findGarbage(list);
    hkFreeList_freeAllFreeBlocks(list);

    int capacityAndFlags = array.m_capacityAndFlags;
    array.m_size = 0;
    if (capacityAndFlags >= 0)
    {
        reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(array.m_data, (capacityAndFlags & 0x3fffffff) * 8);
    }
}
}   // namespace f4m_1419367f0

// @f4 0x1419368b0
// hkTypeManager::makePointer   hktypemanager.cpp:390
namespace f4m_1419368c0 {
struct StackObj20
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
};

void hkTypeManager_addType(void*, void*);

void hkTypeManager_makePointer(void* apArg1, void* apArg2)
{
    StackObj20 tmp;
    tmp.m8 = apArg2;
    tmp.m0 = 7;
    tmp.m10 = 0;
    hkTypeManager_addType(apArg1, &tmp);
}
}   // namespace f4m_1419368c0

// @f4 0x1419368e0
// hkTypeManager::makeArray   hktypemanager.cpp:402
namespace f4m_1419368f0 {
// Havok type-system types. The shared headers do not declare them.
// src: PC_PDB_2019 0x1419368f0

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    unsigned int m_memSizeAndRefCount; // 0x08
};

class hkTypeManager : public hkReferencedObject
{
public:
    struct Type
    {
        int m_subType;             // 0x00
        Type* m_parent;            // 0x08
        unsigned long long m_extra; // 0x10
    };

    Type* makeArray(Type* parent);
    Type* _addType(const Type& type);
};

hkTypeManager::Type* hkTypeManager::makeArray(Type* parent)
{
    Type type;
    type.m_parent = parent;
    type.m_subType = 8;
    return _addType(type);
}
}   // namespace f4m_1419368f0

// @f4 0x141936910
// hkTypeManager::makeTuple   hktypemanager.cpp:413
namespace f4m_141936920 {
struct StackObj20
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    int m10; // +0x10
};

void hkTypeManager_addType(void*, void*, int);

void hkTypeManager_makeTuple(void* apArg1, void* apArg2, int apArg3)
{
    StackObj20 tmp;
    tmp.m8 = apArg2;
    tmp.m0 = 9;
    tmp.m10 = apArg3;
    hkTypeManager_addType(apArg1, &tmp, apArg3);
}
}   // namespace f4m_141936920

// @f4 0x141936960
// hkTypeManager::getClassPointer   hktypemanager.cpp:551
namespace f4m_141936970 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkTypeManager
{
public:
    struct Type;

    Type* addClass(const char* name);
    Type* makePointer(Type* type);
    Type* hkTypeManager_getClassPointer(const char* name);
};

hkTypeManager::Type* hkTypeManager::hkTypeManager_getClassPointer(const char* name)
{
    return makePointer(addClass(name));
}
}   // namespace f4m_141936970

// @f4 0x141936990
// hkTypeManager::replaceParent   hktypemanager.cpp:493
namespace f4m_1419369a0 {
class hkTypeManager
{
public:
    enum SubType
    {
        SUB_PTR = 7,
        SUB_ARRAY = 8,
        SUB_TUPLE = 9
    };
    struct Type
    {
        SubType m_subType;
        Type* m_parent;
    };

    Type* makePointer(Type* parent);
    Type* makeArray(Type* parent);
    Type* makeTuple(Type* parent, int size);
    Type* replaceParent(Type* typeIn, Type* parent);
};

int hkTypeManager_Type_getTupleSize(hkTypeManager::Type* type);

// src: PC_PDB_2019 0x1419369a0
hkTypeManager::Type* hkTypeManager::replaceParent(Type* typeIn, Type* parent)
{
    if (typeIn->m_parent == parent)
        return typeIn;
    switch (typeIn->m_subType)
    {
    case SUB_PTR:
        return makePointer(parent);
    case SUB_ARRAY:
        return makeArray(parent);
    case SUB_TUPLE:
        return makeTuple(parent, hkTypeManager_Type_getTupleSize(typeIn));
    }
    return 0;
}
}   // namespace f4m_1419369a0

// @f4 0x141936b40
// hkTypeManager::parseTypeExpression   hktypemanager.cpp:642
namespace f4m_141936b50 {
class hkTypeManager : public hkReferencedObject {
public:
    struct Type;
    enum SubType { Invalid, Void, Byte, Real, Integer, String };
    Type *m_homogenousClass;
    Type *m_builtInTypes[10];
    Type *makePointer(Type *);
    Type *makeArray(Type *);
    Type *makeTuple(Type *, int);
    Type *addClass(const char *);
    Type *parseTypeExpression(const char *typeExpression);
};

// src: PC_PDB_2019 0x141936b50
hkTypeManager::Type *hkTypeManager::parseTypeExpression(const char *typeExpression)
{
    switch (*typeExpression) {
    case '!': return m_builtInTypes[Invalid];
    case 'v': return m_builtInTypes[Void];
    case 'b': return m_builtInTypes[Byte];
    case 'r': return m_builtInTypes[Real];
    case 'i': return m_builtInTypes[Integer];
    case 's': return m_builtInTypes[String];
    case '*': return makePointer(parseTypeExpression(typeExpression + 1));
    case '[': return makeArray(parseTypeExpression(typeExpression + 2));
    case '{': {
        const char *start = typeExpression + 1;
        const char *end = start;
        while (*end >= '0' && *end <= '9')
            ++end;
        int length = static_cast<int>(end - start);
        char buffer[10];
        if (length <= 0 || length >= static_cast<int>(sizeof(buffer)) || *end != '}')
            return 0;
        hkString::strNcpy(buffer, start, length);
        buffer[length] = 0;
        int count = hkString::atoi(buffer, 0);
        return makeTuple(parseTypeExpression(end + 1), count);
    }
    case 'C': {
        const char *start = typeExpression + 1;
        const char *end = start;
        while ((*end >= 'a' && *end <= 'z') || (*end >= 'A' && *end <= 'Z') ||
               (*end >= '0' && *end <= '9') || *end == ':' || *end == '_')
            ++end;
        int length = static_cast<int>(end - start);
        char buffer[128];
        if (length <= 0 || length >= static_cast<int>(sizeof(buffer)) || *end != ';')
            return 0;
        hkString::strNcpy(buffer, start, length);
        buffer[length] = 0;
        return addClass(buffer);
    }
    default:
        return 0;
    }
}
}   // namespace f4m_141936b50

// @f4 0x141936e00
// hkTypeManager::appendTypeExpression   hktypemanager.cpp:619
namespace f4m_141936e10 {
struct Node_141937230;

struct Node_141936e10
{
    int32_t type;
    Node_141936e10* next;
};

struct Builder_141936e10;

extern const char DAT_142c4c164;
extern const char DAT_142dd7fe4;
extern const char DAT_142dd7fe8;
extern const char DAT_142c4bf28;
extern const char DAT_142dd7fec;
extern const char DAT_142ce0210;
extern const char DAT_142dbf4ac;
extern const char DAT_142d26914;
extern const char DAT_142c4be78;
extern const char DAT_142c9c16c;
extern const char DAT_142db9554;
extern const char DAT_142db9558;

Builder_141936e10* hkOstream_op_shift_left(Builder_141936e10* builder, const char* text);
Builder_141936e10* hkOstream_op_shift_left_2(Builder_141936e10* builder, uint32_t value);
const char* hkTypeManager_Type_getTypeName(Node_141936e10* node);
int hkTypeManager_Type_getTupleSize(Node_141937230*);

void hkTypeManager_appendTypeExpression(Node_141936e10* node, Builder_141936e10* builder)
{
    if (!node)
        return;

    do
    {
        switch (node->type)
        {
        case 0:
            hkOstream_op_shift_left(builder, &DAT_142c4c164);
            break;
        case 1:
            hkOstream_op_shift_left(builder, &DAT_142dd7fe4);
            break;
        case 2:
            hkOstream_op_shift_left(builder, &DAT_142dd7fe8);
            break;
        case 3:
            hkOstream_op_shift_left(builder, &DAT_142c4bf28);
            break;
        case 4:
            hkOstream_op_shift_left(builder, &DAT_142dd7fec);
            break;
        case 5:
            hkOstream_op_shift_left(builder, &DAT_142ce0210);
            break;
        case 6:
        {
            const char* name = hkTypeManager_Type_getTypeName(node);
            Builder_141936e10* result = hkOstream_op_shift_left(builder, &DAT_142dbf4ac);
            result = hkOstream_op_shift_left(result, name);
            hkOstream_op_shift_left(result, &DAT_142d26914);
            break;
        }
        case 7:
            hkOstream_op_shift_left(builder, &DAT_142c4be78);
            break;
        case 8:
            hkOstream_op_shift_left(builder, &DAT_142c9c16c);
            break;
        case 9:
        {
            uint32_t value = hkTypeManager_Type_getTupleSize((Node_141937230*)node);
            Builder_141936e10* result = hkOstream_op_shift_left(builder, &DAT_142db9554);
            result = hkOstream_op_shift_left_2(result, value);
            hkOstream_op_shift_left(result, &DAT_142db9558);
            break;
        }
        }
        node = node->next;
    } while (node);
}
}   // namespace f4m_141936e10

// @f4 0x141936f70
// hkTypeManager::getType   hktypemanager.cpp:725
namespace f4m_141936f80 {
// src: PC_PDB_2019 0x141936f80
namespace hkLegacyType {
    enum Type {
        TYPE_VOID = 0,
        TYPE_BOOL = 1,
        TYPE_INT = 2,
        TYPE_REAL = 3,
        TYPE_CSTRING = 4,
        TYPE_VECTOR4 = 5,
        TYPE_QUATERNION = 6,
        TYPE_MATRIX3 = 7,
        TYPE_TRANSFORM = 8,
        TYPE_OBJECT_PTR = 9,
        TYPE_OBJECT = 10,
        FLAG_ARRAY = 0x10,
        FLAG_TUPLE = 0x20
    };
}

class hkTypeManager {
public:
    struct Type {
        int m_dummy;
    };

    Type* addClass(const char* className);
    Type* makePointer(Type* type);
    Type* makeArray(Type* type);
    Type* makeTuple(Type* type, int size);
    Type* getType(hkLegacyType::Type legacyType, const char* className, int tupleSize);

    void* m_vtbl;
    void* m_memSizeAndFlags;
    Type* m_structBase;
    void* m_reserved;
    Type* m_voidType;
    Type* m_boolType;
    Type* m_realType;
    Type* m_intType;
    Type* m_cstringType;
};

hkTypeManager::Type* hkTypeManager::getType(hkLegacyType::Type legacyType, const char* className, int tupleSize) {
    Type* type = 0;
    switch (legacyType & 0xf) {
        case 0:
            type = m_voidType;
            break;
        case 1:
            type = m_boolType;
            break;
        case 2:
            type = m_intType;
            break;
        case 3:
            type = m_realType;
            break;
        case 10:
            type = m_cstringType;
            break;
        case 4:
            type = makeTuple(m_realType, 4);
            break;
        case 5:
            type = makeTuple(m_realType, 8);
            break;
        case 6:
            type = makeTuple(m_realType, 12);
            break;
        case 7:
            type = makeTuple(m_realType, 16);
            break;
        case 8:
            if (className) {
                type = makePointer(addClass(className));
            } else {
                type = makePointer(m_structBase);
            }
            break;
        case 9:
            type = className ? addClass(className) : m_structBase;
            break;
        default:
            return 0;
    }

    if (type) {
        if (legacyType & 0x10) {
            return makeArray(type);
        }
        if (legacyType & 0x20) {
            return makeTuple(type, tupleSize);
        }
        return type;
    }
    return 0;
}
}   // namespace f4m_141936f80

// @f4 0x141937100
// hkTypeManager::getTerminalLegacyType   hktypemanager.cpp:804
namespace f4m_141937110 {
// src: PC_PDB_2019 0x141937110

extern "C" const char* hkTypeManager_Type_getTypeName(void* type);
extern "C" int hkTypeManager_Type_getTupleSize(void* type);

struct Type {
    int m_subType;
    unsigned char pad04[4];
    Type* m_parent;
    unsigned char extra[8];
};

int hkTypeManager_getTerminalLegacyType(Type* type, const char** classNameOut)
{
    *classNameOut = 0;
    switch (type->m_subType) {
    case 1:
    case 8:
        return 0;
    case 2:
        return 1;
    case 4:
        return 2;
    case 3:
        return 3;
    case 5:
        return 10;
    case 6:
        *classNameOut = hkTypeManager_Type_getTypeName(type);
        return 9;
    case 7:
        if (type->m_parent->m_subType != 6) {
            break;
        }
        *classNameOut = hkTypeManager_Type_getTypeName(type->m_parent);
        return 8;
    case 9:
        if (type->m_parent->m_subType != 3) {
            break;
        }
        switch (hkTypeManager_Type_getTupleSize(type)) {
        case 4: return 4;
        case 8: return 5;
        case 12: return 6;
        case 16: return 7;
        }
        break;
    }
    return 0;
}
}   // namespace f4m_141937110

// @f4 0x141937220
// hkTypeManager::getLegacyType   hktypemanager.cpp:853
namespace f4m_141937230 {
struct Node_141937230
{
    uint32_t kind;        
    uint32_t unk04;
    void* child;          
    uint32_t subKind;     
};

int hkTypeManager_getTerminalLegacyType(void* node, void** out);
int hkTypeManager_Type_getTupleSize(Node_141937230* node);

int hkTypeManager_getLegacyType(Node_141937230* node, void** out, uint32_t* outKind)
{
    *out = 0;
    *outKind = 0;

    switch (node->kind)
    {
    case 9:
    {
        Node_141937230* child = (Node_141937230*)node->child;
        if (child->kind == 3)
        {
            uint32_t mask = node->subKind - 4;
            if ((mask & 0xfffffff3) == 0)
                return hkTypeManager_getTerminalLegacyType(node, out);
        }
        break;
    }
    case 8:
    {
        int inner = hkTypeManager_getTerminalLegacyType(node->child, out);
        return inner | 0x10;
    }
    default:
        return hkTypeManager_getTerminalLegacyType(node, out);
    }

    int result = hkTypeManager_Type_getTupleSize(node);
    *outKind = result;
    int inner = hkTypeManager_getTerminalLegacyType(node->child, out);
    return inner | 0x20;
}
}   // namespace f4m_141937230

// @f4 0x141937420
// hkTypeManager::~hkTypeManager   hktypemanager.cpp:246
namespace f4m_141937430 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x60];
    unsigned char m68; // +0x68
    uint8_t pad69[0x17];
    unsigned char m80; // +0x80
    uint8_t pad81[0xf];
    unsigned char m90; // +0x90
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142dd7f98[];
void hkCachedHashMap_dtor(void*);
void hkStorageStringMap_clear(void*);
void hkFreeList_freeAllMemory(void*);
void hkMultiMap_dtor(void*);

void* hkTypeManager_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142dd7f98;
    hkFreeList_freeAllMemory(&apArg1->m90);
    hkMultiMap_dtor(&apArg1->m80);
    hkStorageStringMap_clear(&apArg1->m68);
    hkCachedHashMap_dtor(&apArg1->m68);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141937430

// @f4 0x141937480
// hkTypeManager::_addBuiltIn   hktypemanager.cpp:250
namespace f4m_141937490 {
struct Key_141937490
{
    int index;                 
    uint64_t unk08;            
    uint64_t unk10;            
};

struct Container_141937490
{
    uint64_t unk00;            
    uint64_t unk08;            
    uint64_t unk10;            
    void* items[1];            
};

void* hkTypeManager_addType(void* self, Key_141937490* key);

void* hkTypeManager_addBuiltIn(Container_141937490* self, int index)
{
    Key_141937490 key;
    key.index = index;
    key.unk08 = 0;
    key.unk10 = 0;

    void* result = hkTypeManager_addType(self, &key);
    self->items[index] = result;
    return result;
}
}   // namespace f4m_141937490

// @f4 0x1419376a0
// _freeListCallback   hktypemanager.cpp:364
namespace f4m_1419376b0 {
struct EntryArray_14193c860;

struct PtrArray_1419376b0 {
    void** data;        
    uint32_t size;      
    uint32_t capacityBits; 
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,EntryArray_14193c860*,uint32_t);

void freeListCallback(int* flag, void* unused, uint8_t enabled, void* unused2, PtrArray_1419376b0* array)
{
    if (!enabled)
        return;

    if (*flag != 0)
        return;

    if (array->size == (array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (EntryArray_14193c860*)array, 8);

    array->data[(int64_t)(int32_t)array->size] = flag;
    array->size++;
}
}   // namespace f4m_1419376b0

// @f4 0x141937810
// hkPointerMultiMap<unsigned int,hkTypeManager::Type *>::hkPointerMultiMap<unsigned int,hkTypeManager::Type *>   hkpointermultimap.h:78
namespace f4m_141937820 {
void hkMultiMap_ctor(void*);

void* hkPointerMultiMap_ctor(void* apArg1)
{
    hkMultiMap_ctor(apArg1);
    return apArg1;
}
}   // namespace f4m_141937820

// @f4 0x141937830
// hkStorageStringMap<hkTypeManager::Type *,hkContainerHeapAllocator>::hkStorageStringMap<hkTypeManager::Type *,hkContainerHeapAllocator>
namespace f4m_141937840 {
// src: PC_PDB_2019 0x141937840

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

class hkTypeManager
{
public:
    struct Type
    {
    };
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

template class hkStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>;
}   // namespace f4m_141937840

// @f4 0x141937850
// hkStringMap<hkTypeManager::Type *,hkContainerHeapAllocator>::hkStringMap<hkTypeManager::Type *,hkContainerHeapAllocator>   hkstringmap.h:48
namespace f4m_141937860 {
struct hkContainerHeapAllocator;
struct hkStringMapOperations {
};

template <typename Operations, typename Allocator>
class hkCachedHashMap {
public:
    hkCachedHashMap(Operations ops = Operations());
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

class hkTypeManager {
public:
    class Type;
};

template <typename V, typename Allocator>
class hkStringMap {
public:
    hkStringMap();
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// src: PC_PDB_2019 0x141937860
template <>
hkStringMap<hkTypeManager::Type*, hkContainerHeapAllocator>::hkStringMap() {
}
}   // namespace f4m_141937860

// @f4 0x141937870
// hkArray<hkTypeManager::Type *,hkContainerHeapAllocator>::~hkArray<hkTypeManager::Type *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141937880 {
// src: PC_PDB_2019 0x140060630 (twin 0x141937880)

struct hkMemoryAllocator_141937880 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141937880 {
    uint64_t f;
};

template <typename T>
struct hkArray_141937880 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141937880*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141937880<Elem_141937880>;
}   // namespace f4m_141937880

// @f4 0x1419378e0
// hkInplaceArray<hkTypeManager::Type *,16,hkContainerHeapAllocator>::~hkInplaceArray<hkTypeManager::Type *,16,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_1419378f0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419378f0)

struct hkMemoryAllocator_1419378f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1419378f0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419378f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419378f0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419378f0<Elem_1419378f0>;
}   // namespace f4m_1419378f0

// @f4 0x141937950
// hkStorageStringMap<hkTypeManager::Type *,hkContainerHeapAllocator>::~hkStorageStringMap<hkTypeManager::Type *,hkContainerHeapAllocator>   hkstoragestringmap.h:25
namespace f4m_141937960 {
void hkCachedHashMap_dtor(void*);
void hkStorageStringMap_clear(void*);

void hkStorageStringMap_dtor(void* apArg1)
{
    hkStorageStringMap_clear(apArg1);
    hkCachedHashMap_dtor(apArg1);
}
}   // namespace f4m_141937960

// @f4 0x141937990
// hkTypeManager::operator delete   hktypemanager.h:103
namespace f4m_1419379a0 {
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

void hkTypeManager_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419379a0

// @f4 0x1419379f0
// hkTypeManager::`scalar deleting destructor'
namespace f4m_141937a00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkTypeManager_dtor(void* self);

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

hkObj* target_141937a00(hkObj* self, uint32_t flags) {
    hkTypeManager_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x100 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141937a00

// @f4 0x141937a70
// hkArrayBase<hkTypeManager::Type *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141937a80 {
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
}   // namespace f4m_141937a80

// @f4 0x141937ad0
// hkArrayBase<hkTypeManager::Type *>::_pushBack   hkarray.inl:274
namespace f4m_141937ae0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

namespace hkTypeManager { struct Type; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141937ae0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkTypeManager::Type*>::_pushBack(hkMemoryAllocator& alloc, hkTypeManager::Type* const& t);
}   // namespace f4m_141937ae0

// @f4 0x141937b80
// hkStorageStringMap<hkTypeManager::Type *,hkContainerHeapAllocator>::clear   hkstoragestringmap.h:85
namespace f4m_141937b90 {
class hkMemoryAllocator;

// Heap allocator instance used by hkContainerHeapAllocator.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

namespace hkString {
void strFree(char* s, hkMemoryAllocator& alloc);
}

class hkBool {
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    operator bool() const { return m_bool != 0; }

    char m_bool;
};

class Dummy;

struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};

template <class Operations, class Allocator> class hkCachedHashMap {
public:
    Dummy* getIterator() const;
    hkBool isValid(Dummy* it) const;
    unsigned __int64 getKey(Dummy* it) const;
    Dummy* getNext(Dummy* it) const;
    void clear();

    void* m_elem;      // +0x00
    int m_numElems;    // +0x08
    int m_hashMod;     // +0x0C
};

template <class V, class Allocator> class hkStringMap {
public:
    Dummy* getIterator() const { return m_map.getIterator(); }
    Dummy* getNext(Dummy* it) const { return m_map.getNext(it); }
    hkBool isValid(Dummy* it) const { return m_map.isValid(it); }
    void clear() { m_map.clear(); }

    hkCachedHashMap<hkStringMapOperations, Allocator> m_map; // +0x00
};

template <class V, class Allocator> class hkStorageStringMap : public hkStringMap<V, Allocator> {
public:
    void clear();
};

struct hkTypeManager {
    struct Type;
};

// Frees every stored key string, then empties the underlying map.
template <>
void hkStorageStringMap<hkTypeManager::Type*, hkContainerHeapAllocator>::clear()
// src: PC_PDB_2019 0x141937b90
{
    typedef hkStringMap<hkTypeManager::Type*, hkContainerHeapAllocator> StringMap;
    for (Dummy* it = StringMap::getIterator(); StringMap::isValid(it); it = StringMap::getNext(it)) {
        hkString::strFree(reinterpret_cast<char*>(m_map.getKey(it)), hkContainerHeapAllocator_s_alloc);
    }
    StringMap::clear();
}
}   // namespace f4m_141937b90

// @f4 0x141937c20
// hkArray<hkTypeManager::Type *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141937c30 {
// src: PC_PDB_2019 0x140060630 (twin 0x141937c30)

struct hkMemoryAllocator_141937c30 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141937c30 {
    uint64_t f;
};

template <typename T>
struct hkArray_141937c30 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141937c30*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141937c30<Elem_141937c30>;
}   // namespace f4m_141937c30

// @f4 0x141937cc0
// hkFreeList::garbageCollect   hkfreelist.inl:124
namespace f4m_141937cd0 {
void hkFreeList_findGarbage(void*);
void hkFreeList_freeAllFreeBlocks(void*);

void hkFreeList_garbageCollect(void* apArg1)
{
    hkFreeList_findGarbage(apArg1);
    hkFreeList_freeAllFreeBlocks(apArg1);
}
}   // namespace f4m_141937cd0

// @f4 0x141937f20
// hkStorageStringMap<hkTypeManager::Type *,hkContainerHeapAllocator>::insert   hkstoragestringmap.h:33
namespace f4m_141937f30 {
extern char hkContainerHeapAllocator_s_alloc;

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

typedef hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> StringHashMap_141937f30;

// src: PC_PDB_2019 0x141654ea0
namespace hkString {
char* strDup(const char* src, hkMemoryAllocator& alloc);
}

void hkCachedHashMap_setValue(StringHashMap_141937f30* map, Dummy* it, unsigned __int64 val);

struct Type_141937f30;

// A string-keyed map: thin typed wrappers over the shared hash map.
struct StringMap_141937f30 {
    Dummy* findKey(const char* key) const { return map.findKey((unsigned __int64)key); }
    hkBool isValid(Dummy* it) const { return map.isValid(it); }
    const char* getKey(Dummy* it) const { return (const char*)map.getKey(it); }
    void setValue(Dummy* it, Type_141937f30* val) { hkCachedHashMap_setValue(&map, it, (unsigned __int64)val); }
    void insert(const char* key, Type_141937f30* val) { map.insert((unsigned __int64)key, (unsigned __int64)val); }

    StringHashMap_141937f30 map;
};

// A string map that owns copies of its keys.
struct StorageStringMap_141937f30 : StringMap_141937f30 {
};

// Sets the value stored under key, copying the key when it is new, and returns the stored key.
const char* hkStorageStringMap_insert(StorageStringMap_141937f30* self, const char* key, Type_141937f30* val)
{
    Dummy* it = self->findKey(key);
    if (!self->isValid(it))
    {
        key = hkString::strDup(key, *(hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc);
        self->insert(key, val);
    }
    else
    {
        key = self->getKey(it);
        self->setValue(it, val);
    }
    return key;
}
}   // namespace f4m_141937f30

// @f4 0x141938000
// hkStringMap<hkTypeManager::Type *,hkContainerHeapAllocator>::isValid   hkstringmap.h:161
namespace f4m_141938010 {
void hkCachedHashMap_isValid(void*, void*);

void* hkStringMap_isValid(void* apArg1, void* apArg2)
{
    hkCachedHashMap_isValid(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141938010

// @f4 0x141938030
// hkArray<hkTypeManager::Type *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141938040 {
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
}   // namespace f4m_141938040

// @f4 0x141938090
// hkPointerMultiMap<unsigned int,hkTypeManager::Type *>::remove   hkpointermultimap.h:168
namespace f4m_1419380a0 {
struct hkResult {
    int m_enum;
};

struct hkTypeManager {
    struct Type;
};

template <typename T>
struct hkMultiMapOperations {};

struct hkContainerHeapAllocator {};

template <typename K, typename V, typename Ops = hkMultiMapOperations<K>, typename Alloc = hkContainerHeapAllocator>
class hkMultiMap {
public:
    hkResult remove(K key, V val);
};

template <typename K, typename V>
class hkPointerMultiMap {
public:
    hkResult remove(K key, V val);

    hkMultiMap<uint64_t, uint64_t> m_map;
};

// src: PC_PDB_2019 0x1419380a0
template <typename K, typename V>
hkResult hkPointerMultiMap<K, V>::remove(K key, V val) {
    return m_map.remove(static_cast<uint64_t>(key), reinterpret_cast<uint64_t>(val));
}

template hkResult hkPointerMultiMap<unsigned int, hkTypeManager::Type*>::remove(unsigned int key, hkTypeManager::Type* val);
}   // namespace f4m_1419380a0

// @f4 0x1419380b0
// hkStorageStringMap<hkTypeManager::Type *,hkContainerHeapAllocator>::remove   hkstoragestringmap.h:73
namespace f4m_1419380c0 {
class Dummy;
class hkMemoryAllocator;
struct hkStringMapOperations {};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;     // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

namespace hkString
{
    void strFree(char* s, hkMemoryAllocator& a);
}

struct hkResult
{
    enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
    hkResult(hkResultEnum e) : m_enum(e) {}
    hkResultEnum m_enum;
};
namespace hkTypeManager { struct Type; }

template <typename Ops, typename Alloc>
class hkCachedHashMap
{
public:
    void clear();
    Dummy* getIterator() const;
    Dummy* getNext(Dummy* it) const;
    uint64_t getKey(Dummy* it) const;
    Dummy* findKey(uint64_t key) const;
    void remove(Dummy* it);
    hkBool isValid(Dummy* it) const;
    char data[24];
};

template <typename V, typename Alloc>
class hkStringMap
{
public:
    typedef Dummy* Iterator;
    Iterator getIterator() const { return m_map.getIterator(); }
    const char* getKey(Iterator i) const { return (const char*)m_map.getKey(i); }
    Iterator getNext(Iterator i) const { return m_map.getNext(i); }
    hkBool isValid(Iterator i) const { return m_map.isValid(i); }
    void clear() { m_map.clear(); }
    Iterator findKey(const char* key) const { return m_map.findKey((uint64_t)key); }
    void remove(Iterator i) { m_map.remove(i); }

    hkCachedHashMap<hkStringMapOperations, Alloc> m_map;
};

template <typename V, typename Alloc>
class hkStorageStringMap : public hkStringMap<V, Alloc>
{
public:
    hkResult remove(const char* key);
};

// src: PC_PDB_2019 0x1419380c0
template <typename V, typename Alloc>
hkResult hkStorageStringMap<V, Alloc>::remove(const char* key)
{
    typename hkStringMap<V, Alloc>::Iterator i = this->findKey(key);
    if (this->isValid(i))
    {
        hkString::strFree(const_cast<char*>(this->getKey(i)), hkContainerHeapAllocator().get());
        hkStringMap<V, Alloc>::remove(i);
        return hkResult::HK_SUCCESS;
    }
    return hkResult::HK_FAILURE;
}

template hkResult hkStorageStringMap<hkTypeManager::Type*, hkContainerHeapAllocator>::remove(const char*);
}   // namespace f4m_1419380c0

// @f4 0x141938140
// hkStorageStringMap<hkTypeManager::Type *,hkContainerHeapAllocator>::remove   hkstoragestringmap.h:65
namespace f4m_141938150 {
extern char hkContainerHeapAllocator_s_alloc;

void* hkCachedHashMap_getKey();
void hkString_strFree(void* self, const char* name);
void hkCachedHashMap_remove(void* self, void* arg);

struct Object_141938150
{
    void* unk00;
};

void hkStorageStringMap_remove(Object_141938150* self, void* arg)
{
    void* result = hkCachedHashMap_getKey();
    hkString_strFree(result, &hkContainerHeapAllocator_s_alloc);
    hkCachedHashMap_remove(self, arg);
}
}   // namespace f4m_141938150
