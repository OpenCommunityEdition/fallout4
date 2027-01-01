#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141943ca0
// hkXmlParser::StartElement::getAttribute   hkxmlparser.cpp:15
namespace f4m_141943cb0 {
struct Slot_141943cb0 {
    uint64_t key;   
    uint64_t value; 
};

struct SlotArray_141943cb0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Slot_141943cb0* items; 
    int32_t unk28;        
    uint32_t unk2c;
};

int hkString_strCmp(uint64_t key, void* context);

void* hkXmlParser_StartElement_getAttribute(SlotArray_141943cb0* array, void* context, void* defaultValue)
{
    for (int index = 0; index < array->unk28; ++index)
    {
        uint64_t key = array->items[index].key & ~(uint64_t)1;
        int result;
        if (key != 0)
        {
            if (context == 0)
                continue;
            result = hkString_strCmp(key, context);
        }
        else
        {
            result = context ? -1 : 0;
        }
        if (result == 0)
            return (void*)(array->items[index].value & ~(uint64_t)1);
    }
    return defaultValue;
}
}   // namespace f4m_141943cb0

// @f4 0x141943e30
// hkXmlParser::hkXmlParser   hkxmlparser.cpp:246
namespace f4m_141943e40 {
extern const char DAT_142de0a18;

struct XmlParserSubObject_141943e40 {
    uint8_t unk00;                            
};

struct XmlParserObject_141943e40 {
    const void* vtable;                       
    uint32_t flags;                           
    uint8_t unk0c[4];                         
    uint64_t* pointer10;                      
    uint32_t words[2];                        
    XmlParserSubObject_141943e40 subObject;   
};

void hkStringPtr_ctor(XmlParserSubObject_141943e40* subObject);

static inline void ClearWord_141943e40(uint32_t* word, uint32_t value)
{
    *word = value;
}

XmlParserObject_141943e40* hkXmlParser_ctor(XmlParserObject_141943e40* object)
{
    object->flags = 0xffff0001u;
    const void** vtableSlot = &object->vtable;
    *vtableSlot = (const void*)&DAT_142de0a18;
    ClearWord_141943e40(&object->words[1], 0x80000000u);
    object->pointer10 = 0;
    ClearWord_141943e40(&object->words[0], 0);
    hkStringPtr_ctor(&object->subObject);
    return object;
}
}   // namespace f4m_141943e40

// @f4 0x1419445a0
// hkXmlParser::putBack   hkxmlparser.cpp:500
namespace f4m_1419445b0 {
struct PointerArray_1419445b0 {
    void** data;         
    uint32_t unk08;      
    uint32_t unk0c;      
};

struct Object_1419445b0 {
    uint32_t unk00;      
    uint32_t unk04;      
    uint32_t unk08;      
    uint32_t unk0c;      
    uint32_t unk10;      
    uint32_t unk14;      
    uint32_t unk18;      
    uint32_t capacityBits; 
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, PointerArray_1419445b0* array, uint32_t allocatorTag);

void hkXmlParser_putBack(Object_1419445b0* owner, void* value)
{
    PointerArray_1419445b0* array = (PointerArray_1419445b0*)&owner->unk10;

    if (array->unk08 == (owner->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 8);

    array->data[(int64_t)(int32_t)array->unk08] = value;
    array->unk08++;
}
}   // namespace f4m_1419445b0

// @f4 0x1419449e0
// hkXmlParser::parse   hkxmlparser.cpp:566
namespace f4m_1419449f0 {
struct hkResult
{
    hkResult(int e = 0) throw() : m_enum(e) {}
    int m_enum;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    int memSizeAndRefs;
    int pad;
};

class hkStreamReader : public hkReferencedObject
{
public:
};

class hkStringPtr
{
public:
    void printf(const char* fmt, ...) throw();
    const char* m_stringAndFlag;
};

template <class T> struct hkRefPtr { T* m_pntr; };
template <class T> struct hkTree { void* m_root; };

class hkXmlParser : public hkReferencedObject
{
public:
    struct Node
    {
        char pad00[0x10];
        int m_type;     // 0x10
    };

    hkResult parse(hkTree<hkRefPtr<Node> >& tree, hkStreamReader* reader);

    virtual void Slot3();
    virtual hkResult nextNode(Node*& node);
    virtual void Slot5();
    virtual hkResult parseNode(Node* node, hkTree<hkRefPtr<Node> >& tree, hkStreamReader* reader);

    char pad10[0x20 - 0x10];
    hkStringPtr m_lastError;    // 0x20
};

// src: PC_PDB_2019 0x1419449f0
hkResult hkXmlParser::parse(hkTree<hkRefPtr<Node> >& tree, hkStreamReader* reader)
{
    Node* n;
    if (nextNode(n).m_enum != 0)
        return hkResult(1);
    if (!n)
        return hkResult(0);
    if (n->m_type != 1)
    {
        m_lastError.printf("Document does not start with an element.");
        return hkResult(1);
    }
    return parseNode(n, tree, reader);
}
}   // namespace f4m_1419449f0

// @f4 0x141944a80
// hkXmlParser::translateEntities   hkxmlparser.cpp:76
namespace f4m_141944a90 {
// hkXmlParser.h
class hkXmlParser
{
	public:
			/// Replace xml entities with their ascii equivalents.
		static int translateEntities(char* dst, const char* src);
};

// src: PC_PDB_2019 0x141944a90
int hkXmlParser::translateEntities(char* dst, const char* src)
{
	char* d = dst;
	// Q14: a separate read cursor; the game re-reads the source char each pass.
	const char* s = src;
	while( *s )
	{
		char c = *s++;
		if( c == '&' )
		{
			const char* start = s;
			while( *s != ';' )
			{
				if( *s == 0 )
				{
					return -1;
				}
				s++;
			}
			s++;
			if( *start == '#' )
			{
				int len = int(s - start) - 2;
				if( len >= 10 )
				{
					return -1;
				}
				char buf[16];
				hkString::strNcpy(buf, start + 1, len);
				buf[len] = 0;
				*d++ = char(hkString::atoi(buf));
			}
			else
			{
				const char* entities[] = { "<lt", ">gt", "&amp", "\"quot", "'apos", 0 };
				int i;
				for( i = 0; entities[i]; ++i )
				{
					char ch = entities[i][0];
					const char* name = entities[i] + 1;
					if( hkString::strNcmp(start, name, hkString::strLen(name)) == 0 )
					{
						*d++ = ch;
						break;
					}
				}
				if( entities[i] == 0 )
				{
					return -1;
				}
			}
		}
		else
		{
			*d++ = c;
		}
	}
	*d = 0;
	return int(d - dst);
}
}   // namespace f4m_141944a90

// @f4 0x141944c30
// hkXmlParser::canonicalize   hkxmlparser.cpp:149
namespace f4m_141944c40 {
class hkXmlParser
{
	public:
			/// Replace "spaceChars" with a single space then remove duplicate whitespace.
		static int canonicalize(char* dst, const char* src, const char* spaceChars);
};

static inline bool isSpaceChar(char c, const char* spaceChars)
{
	switch( c )
	{
		case ' ':
		case '\t':
		case '\n':
		case '\r':
			return true;
	}
	const char* s = spaceChars;
	if( s )
	{
		while( *s )
		{
			if( c == *s++ )
			{
				return true;
			}
		}
	}
	return false;
}

// src: PC_PDB_2019 0x141944c40
int hkXmlParser::canonicalize(char* dst, const char* src, const char* spaceChars)
{
	char* d = dst;
	hkBool lastWasSpace = true;
	for( int i = 0; src[i]; )
	{
		char c = src[i++];
		if( isSpaceChar(c, spaceChars) )
		{
			if( lastWasSpace )
			{
				continue;
			}
			*d = ' ';
			lastWasSpace = true;
		}
		else
		{
			lastWasSpace = false;
			*d = c;
		}
		d++;
	}
	if( d != dst && lastWasSpace )
	{
		d[-1] = 0;
		return int(d - dst);
	}
	*d = 0;
	return int(d - dst);
}
}   // namespace f4m_141944c40

// @f4 0x141944d40
// eatWhite   hkxmlparser.cpp:189
namespace f4m_141944d50 {
// src: PC_PDB_2019 0x141944d50
const char* eatWhite(const char* p)
{
    while (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r')
        ++p;
    return p;
}
}   // namespace f4m_141944d50

// @f4 0x141945060
// eatComment   hkxmlparser.cpp:320
namespace f4m_141945070 {
// Stand-in for Havok's hkBufferedStreamReader (vtable 0x142dc3388; no shared header declares it yet): the four
// hkReferencedObject slots, then isOk (+0x20, returns hkBool), read (+0x28), skip (+0x30) and peek (+0x38);
// isSeekTellSupported, seek and tell follow at +0x40..+0x50 and are not needed here.
// peek() fills buf without consuming it; skip() consumes.
class hkBufferedStreamReader : public hkReferencedObject
{
public:
    virtual bool isOk() const;
    virtual int read(char* buf, int capacity);
    virtual void skip(int count);
    virtual int peek(char* buf, int capacity);
};

// src: PC_PDB_2019 0x141945070
void eatComment(char* buf, int bufSize, int bufCapacity, hkBufferedStreamReader* sb)
{
    const char endMarker[4] = "-->";   // Q14: a string initializer (not a brace list) selects the register assignment
    size_t comment = 0;
    int consumed = 0;
    while (true)
    {
        const int64_t length = bufSize;
        if (bufSize > 0)   // Q14: the guard around the loop keeps `current = buf` in the loop preheader
        {
            char* current = buf;
            do
            {
                char c = *current;
                if (c == endMarker[comment])
                {
                    ++comment;
                    if (endMarker[comment] == 0)
                        break;
                }
                else if (c != '-')
                {
                    comment = 0;
                }
                ++current;
                ++consumed;
            } while (current - buf < length);
        }
        if (consumed != bufSize)
        {
            sb->skip(consumed + 1);
            return;
        }
        sb->skip(bufSize);
        bufSize = sb->peek(buf, bufCapacity);
        if (bufSize == 0)
            return;
        // Q14: the reset at the end of the body (not at its top) keeps the loop exit as `je` out / `jmp` back,
        // without loop alignment padding
        consumed = 0;
    }
}
}   // namespace f4m_141945070

// @f4 0x141945140
// hkArrayUtil::constructWithCopy<hkXmlParser::Attribute>   hkarrayutil.inl:33
namespace f4m_141945150 {
extern void hkStringPtr_ctor_2(uint64_t, uint64_t);

void hkArrayUtil_constructWithCopy(int64_t argument1,uint32_t argument2,int64_t argument3)
{
  uint64_t value1;

  if (0 < (int)argument2) {
    value1 = (uint64_t)argument2;
    do {
      if (argument1 != 0) {
        hkStringPtr_ctor_2((uint64_t)(argument1), (uint64_t)(argument3));
        hkStringPtr_ctor_2((uint64_t)(argument1 + 8), (uint64_t)(argument3 + 8));
      }
      argument1 = argument1 + 0x10;
      value1 = value1 - 1;
    } while (value1 != 0);
  }
  return;
}
}   // namespace f4m_141945150

// @f4 0x1419451b0
// hkArrayUtil::destruct<hkXmlParser::Attribute>   hkarrayutil.inl:66
namespace f4m_1419451c0 {
void hkStringPtr_dtor(void* entry);

struct Object_1419451c0 {
    uint64_t unk00;
    uint64_t unk08;
};

void hkArrayUtil_destruct(Object_1419451c0* entries, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        Object_1419451c0* entry = &entries[index];
        hkStringPtr_dtor(&entry->unk08);
        hkStringPtr_dtor(entry);
    }
}
}   // namespace f4m_1419451c0

// @f4 0x141945320
// hkXmlParser::Attribute::Attribute
namespace f4m_141945330 {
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

void hkStringPtr_ctor_2(void*, void*);

void* hkXmlParser_Attribute_ctor(Object2* apArg1, Object* apArg2)
{
    hkStringPtr_ctor_2(apArg1, apArg2);
    hkStringPtr_ctor_2(&apArg1->m8, &apArg2->m8);
    return apArg1;
}
}   // namespace f4m_141945330

// @f4 0x141945350
// hkXmlParser::Attribute::Attribute
namespace f4m_141945360 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_ctor(void*);

void* hkXmlParser_Attribute_ctor_2(Object* apArg1)
{
    hkStringPtr_ctor(apArg1);
    hkStringPtr_ctor(&apArg1->m8);
    return apArg1;
}
}   // namespace f4m_141945360

// @f4 0x141945370
// hkXmlParser::Characters::Characters   hkxmlparser.h:91
namespace f4m_141945380 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142de09f0[];
void hkStringPtr_ctor_3(void*);

void* hkXmlParser_Characters_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 3;
    apArg1->m0 = DAT_142de09f0;
    hkStringPtr_ctor_3(&apArg1->m18);
    return apArg1;
}
}   // namespace f4m_141945380

// @f4 0x1419453b0
// hkXmlParser::Characters::Characters   hkxmlparser.h:92
namespace f4m_1419453c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142de09f0[];
void hkStringPtr_ctor_4(void*);

void* hkXmlParser_Characters_ctor_2(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 3;
    apArg1->m0 = DAT_142de09f0;
    hkStringPtr_ctor_4(&apArg1->m18);
    return apArg1;
}
}   // namespace f4m_1419453c0

// @f4 0x1419453f0
// hkXmlParser::EndElement::EndElement   hkxmlparser.h:83
namespace f4m_141945400 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142de09c8[];
void hkStringPtr_ctor_3(void*);

void* hkXmlParser_EndElement_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 2;
    apArg1->m0 = DAT_142de09c8;
    hkStringPtr_ctor_3(&apArg1->m18);
    return apArg1;
}
}   // namespace f4m_141945400

// @f4 0x1419454b0
// hkXmlParser::StartElement::StartElement   hkxmlparser.h:71
namespace f4m_1419454c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    void* m20; // +0x20
    int m28; // +0x28
    unsigned int m2c; // +0x2c
};

extern unsigned char DAT_142de09a0[];
void hkStringPtr_ctor_3(void*);

void* hkXmlParser_StartElement_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 1;
    apArg1->m0 = DAT_142de09a0;
    hkStringPtr_ctor_3(&apArg1->m18);
    apArg1->m2c = 0x80000000;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    return apArg1;
}
}   // namespace f4m_1419454c0

// @f4 0x141945500
// hkArray<hkXmlParser::Node *,hkContainerHeapAllocator>::~hkArray<hkXmlParser::Node *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141945510 {
// src: PC_PDB_2019 0x140060630 (twin 0x141945510)

struct hkMemoryAllocator_141945510 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141945510 {
    uint64_t f;
};

template <typename T>
struct hkArray_141945510 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141945510*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141945510<Elem_141945510>;
}   // namespace f4m_141945510

// @f4 0x141945610
// hkRefPtr<hkXmlParser::Node>::~hkRefPtr<hkXmlParser::Node>   hkrefptr.inl:61
namespace f4m_141945620 {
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

struct hkRefPtr_141945620 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141945620();
};

hkRefPtr_141945620::~hkRefPtr_141945620() {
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
}   // namespace f4m_141945620

// @f4 0x141945670
// hkXmlParser::Attribute::~Attribute
namespace f4m_141945680 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_dtor(void*);

void hkXmlParser_Attribute_dtor(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m8);
    hkStringPtr_dtor(apArg1);
}
}   // namespace f4m_141945680

// @f4 0x141945690
// hkXmlParser::Characters::~Characters
namespace f4m_1419456a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142c4a7c0[];
void hkStringPtr_dtor(void*);

void* hkXmlParser_Characters_dtor(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m18);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1419456a0

// @f4 0x1419456c0
// hkXmlParser::EndElement::~EndElement
namespace f4m_1419456d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142c4a7c0[];
void hkStringPtr_dtor(void*);

void* hkXmlParser_EndElement_dtor(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m18);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1419456d0

// @f4 0x1419456f0
// hkTree<hkRefPtr<hkXmlParser::Node> >::Node::~Node
namespace f4m_141945700 {
// src: PC_PDB_2019 0x141945700

class hkReferencedObject {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void DeleteThis();

    unsigned short m_referenceCount;
    unsigned short m_memSizeAndFlags;
};

class Node {
public:
    Node* m_firstChild;
    Node* m_nextSibling;
    Node* m_parent;
    hkReferencedObject* m_value;
};

void hkTree_Node_dtor(Node* self) {
    hkReferencedObject* object = self->m_value;
    if (object && object->m_memSizeAndFlags != 0) {
        unsigned int* refCount = reinterpret_cast<unsigned int*>(
            reinterpret_cast<char*>(object) + 8);
        unsigned int oldValue;
        unsigned int newValue;
        do {
            oldValue = *refCount;
            unsigned int difference = (oldValue - 1) ^ oldValue;
            newValue = (difference & 0xffff) ^ oldValue;
        } while (_InterlockedCompareExchange(reinterpret_cast<long*>(refCount),
                     static_cast<long>(newValue), static_cast<long>(oldValue)) !=
                 static_cast<long>(oldValue));
        if (static_cast<unsigned short>(newValue) == 0)
            object->DeleteThis();
    }
    self->m_value = 0;
}
}   // namespace f4m_141945700

// @f4 0x141945770
// hkXmlParser::StartElement::~StartElement
namespace f4m_141945780 {
struct Object;
struct Object2;

void hkStringPtr_dtor(void*);

struct Attribute
{
    uint64_t m0; // +0x0
    uint64_t m8; // +0x8

    ~Attribute()
    {
        hkStringPtr_dtor((uint8_t*)this + 8);
        hkStringPtr_dtor(this);
    }
};

struct Object
{
    void* __restrict m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
    uint8_t pad19[7];
    hkArray<Attribute, hkContainerHeapAllocator> attributes; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_142c4a7c0[];
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;
void hkStringPtr_dtor(void*);

void* hkXmlParser_StartElement_dtor(Object* apArg1)
{
    apArg1->attributes.clearAndDeallocate();
    hkStringPtr_dtor(&apArg1->m18);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141945780

// @f4 0x141945810
// hkXmlParser::Characters::operator new   hkxmlparser.h:90
namespace f4m_141945820 {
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

void hkXmlParser_Characters_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141945820

// @f4 0x141945840
// hkXmlParser::EndElement::operator new   hkxmlparser.h:82
namespace f4m_141945850 {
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

void hkXmlParser_EndElement_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141945850

// @f4 0x141945870
// hkTree<hkRefPtr<hkXmlParser::Node> >::Node::operator new   hktree.h:24
namespace f4m_141945880 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkTree_Node_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x20));
  return;
}
}   // namespace f4m_141945880

// @f4 0x1419458a0
// hkXmlParser::StartElement::operator new   hkxmlparser.h:70
namespace f4m_1419458b0 {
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

void hkXmlParser_StartElement_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1419458b0

// @f4 0x1419458d0
// hkXmlParser::Attribute::operator delete   hkxmlparser.h:42
namespace f4m_1419458e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkXmlParser_Attribute_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_1419458e0

// @f4 0x141945910
// hkXmlParser::Characters::operator delete   hkxmlparser.h:90
namespace f4m_141945920 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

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
};

class hkXmlParser {
public:
    class Characters : public hkReferencedObject {
    public:
        static void operator delete(void* p, size_t nbytes);
    };
};

// src: PC_PDB_2019 0x141945920
void hkXmlParser::Characters::operator delete(void* p, size_t nbytes) {
    hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, static_cast<int>(b->m_memSizeAndFlags == 0xffff ? nbytes : b->m_memSizeAndFlags));
}
}   // namespace f4m_141945920

// @f4 0x141945960
// hkXmlParser::EndElement::operator delete   hkxmlparser.h:82
namespace f4m_141945970 {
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

void hkXmlParser_EndElement_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141945970

// @f4 0x1419459b0
// hkTree<hkRefPtr<hkXmlParser::Node> >::Node::operator delete   hktree.h:24
namespace f4m_1419459c0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkTree_Node_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return;
}
}   // namespace f4m_1419459c0

// @f4 0x1419459f0
// hkXmlParser::Node::operator delete   hkxmlparser.h:54
namespace f4m_141945a00 {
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

void hkXmlParser_Node_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141945a00

// @f4 0x141945a40
// hkXmlParser::StartElement::operator delete   hkxmlparser.h:70
namespace f4m_141945a50 {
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

void hkXmlParser_StartElement_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141945a50

// @f4 0x141945a90
// hkXmlParser::operator delete   hkxmlparser.h:27
namespace f4m_141945aa0 {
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

void hkXmlParser_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141945aa0

// @f4 0x141945b20
// hkXmlParser::Attribute::`scalar deleting destructor'
namespace f4m_141945b30 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkStringPtr_dtor(void* object);

struct ThreadContext_141945b30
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
    void* allocator;
};

struct AllocatorDispatch_141945b30
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t flags);
};

void* hkXmlParser_Attribute_scalar_deleting_destructor(void* object, uint32_t flags)
{
    hkStringPtr_dtor((char*)object + 8);
    hkStringPtr_dtor(object);

    if ((flags & 1) != 0 && object != 0)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadContext_141945b30* context = (ThreadContext_141945b30*)tls;
        AllocatorDispatch_141945b30* dispatch = (AllocatorDispatch_141945b30*)context->allocator;
        void** vtable = *(void***)dispatch;
        ((void (*)(void*, void*, uint32_t))vtable[2])(dispatch, object, 0x10);
    }

    return object;
}
}   // namespace f4m_141945b30

// @f4 0x141945b80
// hkXmlParser::Characters::`scalar deleting destructor'
namespace f4m_141945b90 {
void hkStringPtr_dtor(void* self);

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern char DAT_142c4a7c0;

struct Allocator_141945b90 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* ptr, uint32_t size);
};

struct TlsBlock_141945b90 {
    char pad00[0x58];
    Allocator_141945b90* allocator;
};

struct Object_141945b90 {
    void* vtable;
    uint16_t unk08;
    uint16_t memSize;
};

Object_141945b90* hkXmlParser_Characters_scalar_deleting_destructor(Object_141945b90* self, int flags)
{
    hkStringPtr_dtor((char*)self + 0x18);
    self->vtable = &DAT_142c4a7c0;

    if (flags & 1)
    {
        uint32_t size = 0x20;
        if (self->memSize != 0xffff)
            size = self->memSize;

        TlsBlock_141945b90* tls = (TlsBlock_141945b90*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Allocator_141945b90* allocator = tls->allocator;
        allocator->unk10(self, size);
    }

    return self;
}
}   // namespace f4m_141945b90

// @f4 0x141945bf0
// hkXmlParser::EndElement::`scalar deleting destructor'
namespace f4m_141945c00 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct hkXmlParserEndElement;
struct hkMemoryRouter;
struct hkMemoryAllocator;

struct hkXmlParserEndElement
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short m_memSize; // +0xa, upper half of m_memSizeAndRefCount
    uint8_t padc[0xc];
    unsigned char m18; // +0x18
};

struct hkMemoryRouter
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m_heap; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void vf1();
    virtual void* blockFree(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142c4a7c0[];
void* hkStringPtr_dtor(void*, int);
extern "C" __declspec(dllimport) hkMemoryRouter* __stdcall TlsGetValue(int);

// src: PC_PDB_2019 0x141945c00 (hkXmlParser::EndElement vector deleting destructor)
void* hkXmlParserEndElement_VectorDeletingDestructor(hkXmlParserEndElement* self, int flags)
{
    hkStringPtr_dtor(&self->m18, flags);
    self->m0 = DAT_142c4a7c0;
    int value5 = flags;
    if ((flags & 1) != 0)
    {
        int value2 = 0x20;
        if (self->m_memSize != 0xffff)
        {
            value2 = self->m_memSize;
        }
        hkMemoryRouter* result2 = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m_heap->blockFree(self, value2);
        value5 = value2;
    }
    return self;
}
}   // namespace f4m_141945c00

// @f4 0x141945c60
// hkTree<hkRefPtr<hkXmlParser::Node> >::Node::`scalar deleting destructor'
namespace f4m_141945c70 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(Object*, int);
};


extern int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

Object* hkTree_Node_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m18 != 0)
    {
        HkRemoveReference(apArg1->m18);
    }
    apArg1->m18 = 0;
    if ((apArg2 & 1) != 0)
    {
        TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->vf2(apArg1, 0x20);
    }
    return apArg1;
}
}   // namespace f4m_141945c70

// @f4 0x141945cf0
// hkXmlParser::Node::`scalar deleting destructor'
namespace f4m_141945d00 {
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

hkObj* target_141945d00(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141945d00

// @f4 0x141945d50
// hkXmlParser::StartElement::`scalar deleting destructor'
namespace f4m_141945d60 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkXmlParser_StartElement_dtor(void* self);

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

hkObj* target_141945d60(hkObj* self, uint32_t flags) {
    hkXmlParser_StartElement_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141945d60

// @f4 0x141945db0
// hkXmlParser::`scalar deleting destructor'
namespace f4m_141945dc0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkXmlParser_dtor(void* self);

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

hkObj* target_141945dc0(hkObj* self, uint32_t flags) {
    hkXmlParser_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141945dc0

// @f4 0x141945e10
// hkArrayBase<hkXmlParser::Node *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141945e20 {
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
}   // namespace f4m_141945e20

// @f4 0x141945f00
// hkArrayBase<hkXmlParser::Node *>::_pushBack   hkarray.inl:274
namespace f4m_141945f10 {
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

namespace hkXmlParser { struct Node; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141945f10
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

template void hkArrayBase<hkXmlParser::Node*>::_pushBack(hkMemoryAllocator& alloc, hkXmlParser::Node* const& t);
}   // namespace f4m_141945f10

// @f4 0x141945f50
// hkArrayBase<hkXmlParser::Attribute>::_pushBack   hkarray.inl:274
namespace f4m_141945f60 {
struct PointerArray_1419445b0;

struct PairEntry_141945f60
{
    uint64_t unk00;
    uint64_t unk08;
};

struct PairEntryArray_141945f60
{
    PairEntry_141945f60* data;
    int32_t size;
    uint32_t capacityBits;
};
void hkArrayUtil_reserveMore(void*,PointerArray_1419445b0*,uint32_t);
void hkStringPtr_ctor_2(void* dest, const void* src);

void hkArrayBase_pushBack(PairEntryArray_141945f60* array, void* lock, const PairEntry_141945f60* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (PointerArray_1419445b0*)array, 0x10);

    PairEntry_141945f60* slot = array->data + array->size;
    if (slot != 0)
    {
        hkStringPtr_ctor_2(&slot->unk00, &entry->unk00);
        hkStringPtr_ctor_2(&slot->unk08, &entry->unk08);
    }

    array->size++;
}
}   // namespace f4m_141945f60

// @f4 0x141945fc0
// hkTree<hkRefPtr<hkXmlParser::Node> >::appendChild   hktree.inl:33
namespace f4m_141945fd0 {
// src: PC_PDB_2019 0x141945fd0
// hkTree<hkRefPtr<hkXmlParser::Node> >::appendChild -- named hkTree_appendChild (Q9 flag accepted per pack.json)

namespace hkXmlParser
{
    struct Node : public hkReferencedObject
    {
    };
}

struct TreeListNode
{
    TreeListNode* m_firstChild;    // +0x00
    TreeListNode* m_nextSibling;   // +0x08
    TreeListNode* m_parent;        // +0x10
    hkRefPtr<hkXmlParser::Node> m_value; // +0x18

    TreeListNode(const hkRefPtr<hkXmlParser::Node>& value)
        : m_firstChild(0), m_nextSibling(0), m_parent(0), m_value(value)
    {
    }
};

struct TreeHolder
{
    TreeListNode* m_root;          // +0x00
};

extern "C" TreeListNode* hkTree_appendChild(TreeHolder* self, TreeListNode* iter, const hkRefPtr<hkXmlParser::Node>& value)
{
    void* mem = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(TreeListNode));
    TreeListNode* n = ::new (mem) TreeListNode(value);
    n->m_parent = iter;

    if (iter)
    {
        TreeListNode* child = iter->m_firstChild;
        if (child)
        {
            TreeListNode* next = child->m_nextSibling;
            while (next)
            {
                child = next;
                next = child->m_nextSibling;
            }
            child->m_nextSibling = n;
        }
        else
        {
            iter->m_firstChild = n;
        }
    }
    else
    {
        TreeListNode* child = self->m_root;
        if (child)
        {
            TreeListNode* next = child->m_nextSibling;
            while (next)
            {
                child = next;
                next = child->m_nextSibling;
            }
            child->m_nextSibling = n;
        }
        else
        {
            self->m_root = n;
        }
    }
    return n;
}
}   // namespace f4m_141945fd0

// @f4 0x141946170
// hkTree<hkRefPtr<hkXmlParser::Node> >::clear   hktree.inl:23
namespace f4m_141946180 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void hkTree_remove(Object*, void*);

void hkTree_clear(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        hkTree_remove(apArg1, apArg1->m0);
        apArg1->m0 = 0;
    }
}
}   // namespace f4m_141946180

// @f4 0x1419461a0
// hkArray<hkXmlParser::Node *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1419461b0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419461b0)

struct hkMemoryAllocator_1419461b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1419461b0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419461b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419461b0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419461b0<Elem_1419461b0>;
}   // namespace f4m_1419461b0

// @f4 0x1419462e0
// hkArray<char,hkContainerHeapAllocator>::insertAt   hkarray.h:355
namespace f4m_1419462f0 {
// src: PC_PDB_2019 0x1419462f0
// hkArray<char, hkContainerHeapAllocator>::insertAt
// Inserts count elements at the given index through the array base's splice path.

class hkMemoryAllocator
{
};

struct hkContainerHeapAllocator
{
};

// The engine's allocator instances.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
};

template <class T, class ALLOC>
class hkArray : public hkArrayBase<T>
{
public:
	void insertAt(int i, T const* t, int count);
};

template <class T, class ALLOC>
void hkArray<T, ALLOC>::insertAt(int i, T const* t, int count)
{
	_insertAt(hkContainerHeapAllocator_s_alloc, i, t, count);
}

template void hkArray<char, hkContainerHeapAllocator>::insertAt(int i, char const* t, int count);
}   // namespace f4m_1419462f0

// @f4 0x141946320
// hkArray<hkXmlParser::Node *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141946330 {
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
}   // namespace f4m_141946330

// @f4 0x1419463f0
// hkTree<hkRefPtr<hkXmlParser::Node> >::remove   hktree.inl:82
namespace f4m_141946400 {
namespace hkXmlParser
{
    struct Node : hkReferencedObject {};
}

// src: PC_PDB_2019 0x141946400
class hkTree
{
public:
    struct Node
    {
        Node* m_firstChild;
        Node* m_nextSibling;
        Node* m_parent;
        void* m_value;
    };

    Node* m_root;

    void remove(Node* iter);
};

void hkTree::remove(Node* iter)
{
    Node* node = iter;
    Node* parent = iter->m_parent;
    if (parent)
    {
        if (parent->m_firstChild == iter)
        {
            parent->m_firstChild = 0;
        }
        else
        {
            Node* child = parent->m_firstChild;
            while (child->m_nextSibling != iter)
            {
                child = child->m_nextSibling;
            }
            child->m_nextSibling = iter->m_nextSibling;
        }
        iter->m_parent = 0;
    }

    for (;;)
    {
        Node* child = node->m_firstChild;
        while (child)
        {
            node = child;
            child = child->m_firstChild;
        }

        Node* next = node->m_nextSibling;
        if (!next)
        {
            next = node->m_parent;
        }
        if (node->m_parent)
        {
            node->m_parent->m_firstChild = 0;
        }

        hkXmlParser::Node* value = static_cast<hkXmlParser::Node*>(node->m_value);
        if (value)
        {
            value->removeReference();
        }
        node->m_value = 0;

        hkMemoryRouter::getInstance().heap().blockFree(node, sizeof(Node));

        node = next;
        if (!node)
        {
            break;
        }
    }
}
}   // namespace f4m_141946400

// @f4 0x141946510
// hkArray<hkXmlParser::Attribute,hkContainerHeapAllocator>::swap   hkarray.inl:590
namespace f4m_141946520 {
void hkArray_swap(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace f4m_141946520

// @f4 0x141946540
// hkRefPtr<hkXmlParser::Node>::val   hkrefptr.inl:127
namespace f4m_141946550 {
// src: PC_PDB_2019 0x141946550  hkXmlParser::Node* hkRefPtr<hkXmlParser::Node>::val() const
struct hkRefPtr_val
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* hkRefPtr_val::getPtr() const
{
    return ptr;
}
}   // namespace f4m_141946550
