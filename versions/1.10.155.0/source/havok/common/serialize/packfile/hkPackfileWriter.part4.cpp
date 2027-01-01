#include "f4_common.h"
#include <string.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <intrin.h>
#include <windows.h>
#include <stdint.h>

// @f4 0x1417c67f0
// hkPackfileWriter::setContentsWithRegistry   hkpackfilewriter.cpp:52
namespace f4m_1417c6800 {
// src: PC_PDB_2019 0x1417c6800
// hkPackfileWriter::setContentsWithRegistry (Havok/Common/Serialize/Packfile/hkPackfileWriter.cpp): adds the
// top-level object (using its exact class when it has a vtable) and remembers the pending-write indices of
// the contents pointer and of its class.

// src: Havok (hkBool)
class hkBool
{
public:
    hkBool() {}
    operator bool() const { return m_bool != 0; }

    char m_bool;
};

// src: PC_PDB_2019 (hkClass, reduced)
class hkClass
{
public:
    hkBool hasVtable() const;
};

// src: PC_PDB_2019 (hkVtableClassRegistry, reduced)
class hkVtableClassRegistry
{
public:
    virtual ~hkVtableClassRegistry();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual const hkClass* getClassFromVirtualInstance(const void* obj) const;   // 06
};

// src: PC_PDB_2019 (hkBuiltinTypeRegistry, reduced)
class hkBuiltinTypeRegistry
{
public:
    virtual ~hkBuiltinTypeRegistry();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual hkVtableClassRegistry* getVtableClassRegistry();   // 06
};

extern hkBuiltinTypeRegistry* hkSingleton_s_instance;   // hkSingleton<hkBuiltinTypeRegistry>::s_instance
extern const char* hkPackfileWriter_SECTION_TAG_DATA;              // hkPackfileWriter section tag for data

// src: PC_PDB_2019 (hkMapOperations, hkMapBase)
template <class KEY>
struct hkMapOperations
{
};

template <class KEY, class VAL, class OPS>
class hkMapBase
{
public:
    VAL getWithDefault(KEY key, VAL def) const;

    void* m_elem;            // 00
    int m_numElems;          // 08
    int m_hashMod;           // 0C
};

// src: PC_PDB_2019 (hkPointerMap, reduced to its map)
template <class K, class V>
class hkPointerMap
{
public:
    V getWithDefault(K key, V def) const
    {
        return (V)m_map.getWithDefault((unsigned __int64)key, (unsigned __int64)def);
    }

    hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > m_map;   // 00
};

// src: PC_PDB_2019 (hkPackfileWriter, reduced)
class hkPackfileWriter
{
public:
    class AddObjectListener;

    virtual ~hkPackfileWriter();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void setContentsWithRegistry(const void* pointer, const hkClass& klass, const hkVtableClassRegistry* classRegistry, AddObjectListener* addListener);

protected:
    void addObject(const void* pointer, const hkClass& klass, const hkVtableClassRegistry* classRegistry, AddObjectListener* addListener, const char* sectionTag);

public:
    unsigned int m_memSizeAndRefCount;              // 08
    char unk10[0x20 - 0x10];
    hkPointerMap<const void*, int> m_knownObjects;  // 20
    char unk30[0xb0 - 0x30];
    int m_contentsPtrPWIndex;                       // B0
    int m_contentsClassPWIndex;                     // B4
};

void hkPackfileWriter::setContentsWithRegistry(const void* pointer, const hkClass& klass, const hkVtableClassRegistry* classRegistry, AddObjectListener* addListener)
{
    const hkVtableClassRegistry* registry = classRegistry ? classRegistry : hkSingleton_s_instance->getVtableClassRegistry();
    const hkClass* k = klass.hasVtable() ? registry->getClassFromVirtualInstance(pointer) : &klass;

    addObject(pointer, *k, classRegistry, addListener, hkPackfileWriter_SECTION_TAG_DATA);
    m_contentsPtrPWIndex = m_knownObjects.getWithDefault(pointer, -1);
    m_contentsClassPWIndex = m_knownObjects.getWithDefault(k, -1);
}
}   // namespace f4m_1417c6800

// @f4 0x1417c68c0
// hkPackfileWriter::setContents   hkpackfilewriter.cpp:69
namespace f4m_1417c68d0 {
// src: PC_PDB_2019 0x1417c68d0
// hkPackfileWriter::setContents

class hkClass;
class hkVtableClassRegistry;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void calcContentStatistics(void* gatherer, const hkClass* klass) const;
    virtual void* slot3();
};

class hkBuiltinTypeRegistry;
extern "C" hkBuiltinTypeRegistry* hkSingleton_s_instance;

class hkBuiltinTypeRegistry : public hkReferencedObject
{
public:
    static hkBuiltinTypeRegistry& getInstance()
    {
        return *hkSingleton_s_instance;
    }
    virtual void* getTypeInfoRegistry();
    virtual void* getClassNameRegistry();
    virtual hkVtableClassRegistry* getVtableClassRegistry();
};

class hkPackfileWriter : public hkReferencedObject
{
public:
    class AddObjectListener
    {
    public:
        virtual ~AddObjectListener();
    };

    virtual void setContentsWithRegistry(void const* object, hkClass const& klass, hkVtableClassRegistry const* registry, AddObjectListener* addListen);
    virtual void setContents(void const* object, hkClass const& klass, AddObjectListener* addListen);
};

void hkPackfileWriter::setContents(void const* object, hkClass const& klass, hkPackfileWriter::AddObjectListener* addListen)
{
    setContentsWithRegistry(object, klass, hkBuiltinTypeRegistry::getInstance().getVtableClassRegistry(), addListen);
}
}   // namespace f4m_1417c68d0

// @f4 0x1417c6930
// hkPackfileWriter::addImport   hkpackfilewriter.cpp:74
namespace f4m_1417c6940 {
class hkMemoryAllocator
{
public:
    virtual void Slot0();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator singleton

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    uint16_t m_referenceCount;      // 0x08
    uint16_t m_memSizeAndFlags;     // 0x0a
};

template <class K> struct hkMapOperations {};

template <class K, class V, class Ops>
class hkMapBase
{
public:
    V getWithDefault(K key, V def) const;
    unsigned int insert(hkMemoryAllocator& alloc, K key, V val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template <class K, class V, class A>
class hkPointerMap : public hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >
{
public:
    V getWithDefault(K key, V def) const
    {
        return (V)hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >::getWithDefault((unsigned __int64)key, (unsigned __int64)def);
    }
    void insert(K key, V val)
    {
        hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >::insert(A::get(), (unsigned __int64)key, (unsigned __int64)val);
    }
};

struct PendingWrite
{
    char pad00[0x20];
    int m_pointerIndex;         // 0x20
    char pad24[4];
};

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkPackfileWriter : public hkReferencedObject
{
public:
    virtual void vf4();
    virtual void vf5();
    virtual void addImport(const void* object, const char* id);

    hkArray<PendingWrite> m_pendingWrites;                                           // 0x10
    hkPointerMap<const void*, int, hkContainerHeapAllocator> m_knownObjects;         // 0x20
    hkPointerMap<const void*, const char*, hkContainerHeapAllocator> m_imports;      // 0x30
};

// src: PC_PDB_2019 0x1417c6940
void hkPackfileWriter::addImport(const void* object, const char* id)
{
    int index = m_knownObjects.getWithDefault(object, -1);
    if (index >= 0)
        m_pendingWrites.m_data[index].m_pointerIndex = -2;
    m_knownObjects.insert(object, -2);
    m_imports.insert(object, id);
}
}   // namespace f4m_1417c6940

// @f4 0x1417c69c0
// hkPackfileWriter::addExport   hkpackfilewriter.cpp:85
namespace f4m_1417c69d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_insert(void*, void*, void*, void*);

void hkPackfileWriter_addExport(Object* apArg1, void* apArg2, void* apArg3)
{
    hkMapBase_insert(&apArg1->m40, hkContainerHeapAllocator_s_alloc, apArg2, apArg3);
}
}   // namespace f4m_1417c69d0

// @f4 0x1417c69e0
// hkPackfileWriter::addSection   hkpackfilewriter.cpp:285
namespace f4m_1417c69f0 {
void hkPackfileWriter_sectionTagToIndex();

void hkPackfileWriter_addSection(void)
{
    hkPackfileWriter_sectionTagToIndex();
    return;
}
}   // namespace f4m_1417c69f0

// @f4 0x1417c69f0
// hkPackfileWriter::setSectionForPointer   hkpackfilewriter.cpp:290
namespace f4m_1417c6a00 {
extern uint8_t hkContainerHeapAllocator_s_alloc;

struct Object_1417c6a00
{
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
    uint64_t unk58;   
    uint64_t unk60;   
    uint64_t unk68;   
    uint64_t unk70;   
    uint64_t unk78;   
    uint64_t unk80;   
    uint64_t unk88;   
    uint64_t unk90;   
    uint64_t unk98;   
    uint64_t unkA0;   
    uint64_t unkA8;   
    uint64_t unkB0;   
    uint64_t unkB8;   
    uint64_t unkC0;   
};

uint32_t hkPackfileWriter_sectionTagToIndex(Object_1417c6a00* self, void* arg);
void hkMapBase_insert(void* self, void* data, void* arg, uint32_t value);

void hkPackfileWriter_setSectionForPointer(Object_1417c6a00* self, void* arg2, void* arg3)
{
    uint32_t value = hkPackfileWriter_sectionTagToIndex(self, arg3);
    hkMapBase_insert(&self->unkC0, &hkContainerHeapAllocator_s_alloc, arg2, value);
}
}   // namespace f4m_1417c6a00

// @f4 0x1417c6a40
// hkPackfileWriter::setSectionForClass   hkpackfilewriter.cpp:295
namespace f4m_1417c6a50 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void* hkClass_getName(void*);
int hkPackfileWriter_sectionTagToIndex(void*, void*, void*);
void hkCachedHashMap_insert(void*, void*, int);

void hkPackfileWriter_setSectionForClass(Object* apArg1, void* apArg2, void* apArg3)
{
    int result = hkPackfileWriter_sectionTagToIndex(apArg1, apArg3, apArg3);
    void* result2 = hkClass_getName(apArg2);
    hkCachedHashMap_insert(&apArg1->md0, result2, result);
}
}   // namespace f4m_1417c6a50

// @f4 0x1417c6a90
// hkPackfileWriter::getCurrentVersion   hkpackfilewriter.cpp:300
namespace f4m_1417c6aa0 {
void hkString_snprintf(void*, void*, const char*, const char*);

void hkPackfileWriter_getCurrentVersion(void* apArg1, void* apArg2)
{
    hkString_snprintf(apArg1, apArg2, "%s", "hk_2014.1.0-r1");
}
}   // namespace f4m_1417c6aa0

// @f4 0x1417c6ab0
// hkPackfileWriter::findSectionFor   hkpackfilewriter.cpp:104
namespace f4m_1417c6ac0 {
// Havok 2014.1 hkClass.h
class hkClass
{
	public:
		const char* getName() const;
};

// hkClass::getParent (not in the shared symbol map)
extern "C" const hkClass* hkClass_getParent( const hkClass* klass );

// Havok 2014.1 hkCachedHashMap.h
struct hkStringMapOperations {};

template <typename Operations, typename Allocator = hkContainerHeapAllocator>
class hkCachedHashMap
{
	public:
		hkUlong getWithDefault( hkUlong key, hkUlong def ) const;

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
		__forceinline V getWithDefault( const char* key, V def ) const
		{
			return (V)m_map.getWithDefault( hkUlong(key), hkUlong(def) );
		}

	protected:
		hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// Havok 2014.1 hkPackfileWriter.h
class hkPackfileWriter : public hkReferencedObject
{
	public:
		typedef const char* SectionTag;

		struct PendingWrite
		{
			const void* m_pointer;
			const hkClass* m_klass;
			const void* m_origPointer;
			const hkClass* m_origClass;
			int m_sectionIndex;
			int m_dataSize;
		};

	protected:
		hkUint32 findSectionFor( const void* obj, const hkClass& k, SectionTag tag );
		hkUint32 sectionTagToIndex( SectionTag sectionTag );

	protected:
		hkArray<PendingWrite> m_pendingWrites;
		hkPointerMap<const void*, int> m_knownObjects;
		hkPointerMap<const void*, const char*> m_imports;
		hkPointerMap<const void*, const char*> m_exports;
		hkStringMap<const hkClass*> m_knownClasses;
		hkPointerMap<const void*, const void*> m_replacements;
		hkArray<char*> m_knownSections;
		hkStringMap<int> m_sectionTagToIndex;
		hkArray<hkVariant> m_objectsWithUnregisteredClass;

		hkInt32 m_contentsPtrPWIndex;
		hkInt32 m_contentsClassPWIndex;
		int m_numDataInstances;
		int m_numClassInstances;

		hkPointerMap<const void*, hkUint32> m_sectionOverrideByPointer;
		hkStringMap<hkUint32> m_sectionOverrideByType;
};

// src: PC_PDB_2019 0x1417c6ac0
hkUint32 hkPackfileWriter::findSectionFor( const void* obj, const hkClass& k, SectionTag tag )
{
	hkUint32 sectionIndex = m_sectionOverrideByPointer.getWithDefault( obj, hkUint32(-1) );
	if ( sectionIndex != hkUint32(-1) )
	{
		return sectionIndex;
	}

	const hkClass* c = &k;
	sectionIndex = m_sectionOverrideByType.getWithDefault( c->getName(), hkUint32(-1) );
	while ( sectionIndex == hkUint32(-1) )
	{
		c = hkClass_getParent( c );
		if ( c == nullptr )
		{
			return sectionTagToIndex( tag );
		}
		sectionIndex = m_sectionOverrideByType.getWithDefault( c->getName(), hkUint32(-1) );
	}
	return sectionIndex;
}
}   // namespace f4m_1417c6ac0

// @f4 0x1417c6fa0
// hkPackfileWriter::addPendingWrite   hkpackfilewriter.cpp:142
namespace f4m_1417c6fb0 {
// Havok: queues an object for writing into the packfile and counts it as a class or a data object.

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (class name)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (class name)
class hkArrayUtil {
public:
    // src: PC_PDB_2019 0x1414d7200
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elementSize);
};

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF  // src: Havok
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1417c8810
    void pushBack(const T& t)
    {
        if (m_size == getCapacity()) {
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        }
        new (m_data + m_size) T(t);
        m_size++;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
class hkClass;

// The class descriptor of hkClass itself.
extern const hkClass hkClassClass;

// src: Havok (class name)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    uint16_t m_memSizeAndFlags;  // src: Havok
    int16_t m_referenceCount;    // src: Havok
};

// src: Havok (class name)
class hkPackfileWriter : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (class name)
    struct PendingWrite {
        const void* m_pointer;      // src: reasoned name
        const hkClass* m_klass;     // src: reasoned name
        const void* m_pointerIn;    // src: reasoned name
        const hkClass* m_klassIn;   // src: reasoned name
        uint32_t m_sectionIndex;    // src: reasoned name
        int m_dataSize;             // src: reasoned name
    };

protected:
    // src: PC_PDB_2019 0x1417c6ac0
    uint32_t findSectionFor(const void* pointer, const hkClass& klass, const char* sectionHint);
    // src: PC_PDB_2019 0x1417c6fb0
    void addPendingWrite(const void* pointer, const hkClass& klass, const void* pointerIn, const hkClass& klassIn,
                         const char* sectionHint);

    hkArray<PendingWrite> m_pendingWrites;  // src: reasoned name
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    int m_numDataObjects;   // src: reasoned name
    int m_numClassObjects;  // src: reasoned name
};

// src: PC_PDB_2019 0x1417c6fb0
void hkPackfileWriter::addPendingWrite(const void* pointer, const hkClass& klass, const void* pointerIn,
                                       const hkClass& klassIn, const char* sectionHint)
{
    PendingWrite pend;
    pend.m_pointer = pointer;
    pend.m_klass = &klass;
    pend.m_pointerIn = pointerIn;
    pend.m_klassIn = &klassIn;
    pend.m_sectionIndex = findSectionFor(pointerIn, klassIn, sectionHint);
    pend.m_dataSize = -1;
    m_pendingWrites.pushBack(pend);
    m_numClassObjects += (&klass == &hkClassClass);
    m_numDataObjects += (&klass != &hkClassClass);
}
}   // namespace f4m_1417c6fb0

// @f4 0x1417c7090
// hkPackfileWriter::notDuplicateMetaData   hkpackfilewriter.cpp:173
namespace f4m_1417c70a0 {
extern const char* hkClass_getName(void* object);
extern int hkString_strCmp(const char* name, const char* kind);
extern void* hkCachedHashMap_getWithDefault(void* table, const char* name, uint32_t index);
extern uint32_t hkClass_getSignature(void* object, uint32_t index);
extern void hkErrStream_ctor(void* string, void* buffer, uint32_t capacity);
extern void* hkOstream_op_shift_left(void* string, const char* text);
extern int hkError_messageError(uint32_t code, void* buffer, const char* file, uint32_t line);
extern void hkErrStream_dtor(void* string);
extern int hkMapBase_getWithDefault(void* list, void* object, int64_t index);
extern void hkMapBase_insert(void* list, void* key, void* value, int64_t param);
extern void hkCachedHashMap_insert(void* table, const char* name, void* object);

extern const char DAT_142dc7788;
extern const char DAT_142dc7790;
extern const char DAT_142dc77c0;
extern const char DAT_142dc7828;
extern const char hkContainerHeapAllocator_s_alloc;

struct PackfileWriter_1417c70a0
{
    uint8_t unk00[0x20];   
    void* list20;          
    uint8_t unk28[0x28];   
    void* table50;         
    uint8_t unk58[0x10];   
    void* list68;          
};

struct Message_1417c70a0
{
    uint8_t unk00[0x20];   
};

int hkPackfileWriter_notDuplicateMetaData(PackfileWriter_1417c70a0* writer, void* metadata, void* candidate)
{
    if (!hkString_strCmp(hkClass_getName(candidate), &DAT_142dc7788))
    {
        void* found = hkCachedHashMap_getWithDefault(&writer->table50, hkClass_getName(metadata), 0);
        if (found != 0)
        {
            uint32_t existing = hkClass_getSignature(found, 0);
            uint32_t current = hkClass_getSignature(metadata, 0);
            if (current != existing)
            {
                Message_1417c70a0 message;
                char buffer[0x200];
                hkErrStream_ctor(&message, buffer, 0x200);
                const char* name = hkClass_getName(metadata);
                void* msg = hkOstream_op_shift_left(&message, &DAT_142dc7790);
                msg = hkOstream_op_shift_left(msg, name);
                hkOstream_op_shift_left(msg, &DAT_142dc77c0);
                if (hkError_messageError(0x2518721c, buffer, &DAT_142dc7828, 0xb8) != 0)
                    __debugbreak();
                hkErrStream_dtor(&message);
            }
            int index = hkMapBase_getWithDefault(&writer->list20, found, -1);
            hkMapBase_insert(&writer->list20, (void *)(&hkContainerHeapAllocator_s_alloc), metadata, (int64_t)index);
            hkMapBase_insert(&writer->list68, (void *)(&hkContainerHeapAllocator_s_alloc), metadata, (int64_t)found);
            return 0;
        }
        hkCachedHashMap_insert(&writer->table50, hkClass_getName(metadata), metadata);
        return 1;
    }
    return 1;
}
}   // namespace f4m_1417c70a0

// @f4 0x1417c7220
// hkPackfileWriter::sectionTagToIndex   hkpackfilewriter.cpp:91
namespace f4m_1417c7230 {
class hkMemoryAllocator { public: virtual void Slot0(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator singleton

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        m_data[m_size++] = t;
    }
    int getSize() const { return m_size; }
};

struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};

struct hkResult
{
    hkResult() : m_enum(0) {}
    int m_enum;
};

template <typename Ops, typename Alloc>
class hkCachedHashMap
{
public:
    hkResult get(uint64_t key, uint64_t* out) const;
    void insert(uint64_t key, uint64_t value);
    char m_storage[0x18];
};

template <typename V, typename Alloc>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
};

char* hkString_strDup(const char* s);   // hkString::strDup

class hkPackfileWriter
{
public:
    unsigned int sectionTagToIndex(const char* sectionTag);

    char pad00[0x78];
    hkArray<char*> m_knownSections;                                          // 0x78
    hkStringMap<int, hkContainerHeapAllocator> m_sectionTagToIndex;          // 0x88
};

// src: PC_PDB_2019 0x1417c7230
unsigned int hkPackfileWriter::sectionTagToIndex(const char* sectionTag)
{
    uint64_t index;
    if (m_sectionTagToIndex.get((uint64_t)sectionTag, &index).m_enum == 0)
        return (unsigned int)index;
    char* dup = hkString_strDup(sectionTag);
    int newIndex = m_knownSections.getSize();
    m_sectionTagToIndex.insert((uint64_t)dup, newIndex);
    m_knownSections.pushBack(dup);
    return newIndex;
}
}   // namespace f4m_1417c7230

// @f4 0x1417c72e0
// getExactClass   hkpackfilewriter.cpp:133
namespace f4m_1417c72f0 {
// hkPlanarPrelude.h only forward-declares hkClass; the exact-class query needs its hasVtable().
class hkClass
{
public:
    hkBool hasVtable() const;
};

// The engine's vtable-to-class registry; the headers only forward-declare it. getClassFromVirtualInstance
// is the seventh vtable slot (offset 0x30) behind the destructor and five other virtuals.
class hkVtableClassRegistry
{
public:
    virtual ~hkVtableClassRegistry();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual const hkClass* getClassFromVirtualInstance(const void* instance) const;
};

// src: PDB 1.10.155 getExactClass
const hkClass* getExactClass_f(const void* instance, const hkClass* klass, const hkVtableClassRegistry* registry)
{
    if (klass->hasVtable())
    {
        if (registry)
            return registry->getClassFromVirtualInstance(instance);
        else
            return 0;
    }

    return klass;
}
}   // namespace f4m_1417c72f0

// @f4 0x1417c7c40
// hkSerializeMultiMap<void const *,int,hkPointerMap<void const *,int,hkContainerHeapAllocator> >::~hkSerializeMultiMap<void const *,int,hkPointerMap<void const *,int,hkContainerHeapAllocator> >
namespace f4m_1417c7c50 {
class Allocator_1417c7c50 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkMapBase_clearAndDeallocate(void* obj, void* allocator);
void hkMapBase_dtor(void* obj);

struct BufferOwner_1417c7c50 {
    void* data;
    uint32_t unk08;
    int32_t count;
    uint64_t unk10;
    uint64_t unk18;
};

void hkSerializeMultiMap_dtor(BufferOwner_1417c7c50* buffer)
{
    hkMapBase_clearAndDeallocate(&buffer->unk10, reinterpret_cast<Allocator_1417c7c50*>(&hkContainerHeapAllocator_s_alloc));
    hkMapBase_dtor(&buffer->unk10);

    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        Allocator_1417c7c50* allocator = reinterpret_cast<Allocator_1417c7c50*>(&hkContainerHeapAllocator_s_alloc);
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417c7c50

// @f4 0x1417c7d60
// hkPackfileWriter::`scalar deleting destructor'
namespace f4m_1417c7d70 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct TlsContext_1417c7d70
{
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
    void* unk58;
};

struct TlsDispatcher_1417c7d70
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t value);
};

struct Object_1417c7d70
{
    uint64_t unk00;
    uint16_t unk08;
    uint16_t unk0a;
};

void hkPackfileWriter_dtor(Object_1417c7d70* object);

Object_1417c7d70* hkPackfileWriter_scalar_deleting_destructor(Object_1417c7d70* object, uint32_t flag)
{
    hkPackfileWriter_dtor(object);

    if (flag & 1)
    {
        uint32_t value = 0x138;
        if (object->unk0a != 0xffff)
            value = object->unk0a;

        TlsContext_1417c7d70* context = (TlsContext_1417c7d70*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        TlsDispatcher_1417c7d70* dispatcher = (TlsDispatcher_1417c7d70*)context->unk58;
        dispatcher->unk10(object, value);
    }

    return object;
}
}   // namespace f4m_1417c7d70

// @f4 0x1417c8550
// hkSerializeMultiMap<void const *,int,hkPointerMap<void const *,int,hkContainerHeapAllocator> >::getFreeIndex   hkserializemultimap.inl:10
namespace f4m_1417c8560 {
// The static member hkContainerHeapAllocator::s_alloc, declared as a placeholder global because the checker binds only
// placeholders.

// src: Havok 2014.1.0 SDK, Common/Serialize/Util/hkSerializeMultiMap.h and .inl, Common/Base/Container/Array/hkArray.h
// and .inl, hkArrayUtil.h, Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1417c8560 (hkSerializeMultiMap<const void*, int, hkPointerMap<const void*, int,
// hkContainerHeapAllocator> >::getFreeIndex), 0x1414d7200 (hkArrayUtil::_reserveMore)
// src: PDB 1.10.155 (the layout of hkSerializeMultiMap)
class hkMemoryAllocator;

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& operator[](int i) { return m_data[i]; }

    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        return m_data[m_size++];
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    T& expandOne() { return this->_expandOne(Allocator().get(this)); }
};

template <typename KEY, typename VALUE, typename ALLOC>
class hkPointerMap;

template <typename KEY, typename VALUE, typename INDEXMAPTYPE>
class hkSerializeMultiMap
{
protected:
    int getFreeIndex();

public:
    struct Value
    {
        uint8_t unknown000[0x4];
        int next;
    };

    hkArray<Value, hkContainerHeapAllocator> m_valueChain;
    uint8_t unknown010[0x10];
    int m_freeChainStart;
};

template <typename KEY, typename VALUE, typename INDEXMAPTYPE>
int hkSerializeMultiMap<KEY, VALUE, INDEXMAPTYPE>::getFreeIndex()
{
    int i;
    if (m_freeChainStart != -1)
    {
        i = m_freeChainStart;
        m_freeChainStart = m_valueChain[m_freeChainStart].next;
    }
    else
    {
        i = m_valueChain.getSize();
        m_valueChain.expandOne();
    }
    return i;
}

template int hkSerializeMultiMap<const void*, int, hkPointerMap<const void*, int, hkContainerHeapAllocator> >::getFreeIndex();
}   // namespace f4m_1417c8560

// @f4 0x1417c8700
// hkSerializeMultiMap<void const *,int,hkPointerMap<void const *,int,hkContainerHeapAllocator> >::insert   hkserializemultimap.inl:33
namespace f4m_1417c8710 {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

template<typename KEY>
struct hkMapOperations
{
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    VAL getWithDefault(KEY key, VAL def) const;

    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    hkBool32 insert(KEY key, VAL val) { return hkMapBase<KEY, VAL, OPS>::insert(Allocator::get(this), key, val); }
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    V getWithDefault(K key, V def) const { return V(m_map.getWithDefault(hkUlong(key), hkUlong(def))); }

    hkBool32 insert(K key, V val) { return m_map.insert(hkUlong(key), hkUlong(val)); }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

template<typename T, typename Allocator>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename K, typename V, typename M>
class hkSerializeMultiMap
{
public:
    struct Value
    {
        V   value;
        int next;
    };

    // Adds v to the front of the chain of k.
    // src: PC_PDB_2019 0x1417c8710
    hkBool32 insert(K k, const V& v)
    {
        int next = m_indexMap.getWithDefault(k, -1);
        int i = getFreeIndex();
        Value& slot = m_valueChain[i];
        slot.value = v;
        slot.next = next;
        return m_indexMap.insert(k, i);
    }

protected:
    int getFreeIndex();

public:
    hkArray<Value, hkContainerHeapAllocator> m_valueChain;
    M m_indexMap;
    int m_freeChainStart;
};

typedef const void* ConstVoidPtr;

template hkBool32 hkSerializeMultiMap<ConstVoidPtr, int, hkPointerMap<ConstVoidPtr, int, hkContainerHeapAllocator> >::insert(ConstVoidPtr k, const int& v);
}   // namespace f4m_1417c8710
