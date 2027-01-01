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
