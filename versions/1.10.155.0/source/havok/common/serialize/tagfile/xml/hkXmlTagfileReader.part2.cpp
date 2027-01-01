#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417ed040
// `anonymous namespace'::Reader::~Reader   hkxmltagfilereader.cpp:142
namespace f4m_1417ed050 {
class Dummy;
struct hkStringMapOperations {};

template <typename Ops, typename Alloc>
struct hkCachedHashMap {
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    hkUint8 m_pad[8];
    ~hkCachedHashMap();
    Dummy* getIterator() const;
    hkBool isValid(Dummy* it) const;
    Dummy* getNext(Dummy* it) const;
    hkUlong getKey(Dummy* it) const;
    hkUlong getValue(Dummy* it) const;
    void clear();
};

namespace hkString {
    void strFree(char* s, hkMemoryAllocator& a);
}

struct hkDataObjectImpl {
    virtual ~hkDataObjectImpl();
    hkUint16 m_externalCount;
    hkUint16 m_pad;
    hkUint32 m_count;
};

class hkDataObject {
public:
    hkDataObjectImpl* m_impl;
    ~hkDataObject() {
        hkDataObjectImpl* p = m_impl;
        if (p) {
            p->m_externalCount--;
            if (--p->m_count == 0) {
                delete p;
            }
        }
    }
};

struct StringPool {
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_map;
    __forceinline ~StringPool() {
        for (Dummy* it = m_map.getIterator(); ; it = m_map.getNext(it)) {
            hkBool valid = m_map.isValid(it);
            if (!valid) break;
            hkString::strFree((char*)m_map.getKey(it), hkContainerHeapAllocator::s_alloc);
        }
        m_map.clear();
    }
};

struct hkXmlStreamParser {
    hkUint8 m_pad[0xb8];
    virtual ~hkXmlStreamParser();
};

struct PendingEntry {
    hkUint8 m_pad[0x28];
};

extern "C" void ReferenceInfo_dtor(PendingEntry* p);

struct XmlTagfileReader {
    hkXmlStreamParser m_parser;
    hkArray<void*> m_a1;
    hkArray<void*> m_a2;
    hkUint64 m_padE0;
    StringPool m_stringCache;
    hkArray<void*> m_a3;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_pendingMap;
    hkArray<hkDataObject> m_objects;

    ~XmlTagfileReader();
};

XmlTagfileReader::~XmlTagfileReader() {
    for (Dummy* it = m_pendingMap.getIterator(); ; it = m_pendingMap.getNext(it)) {
        hkBool valid = m_pendingMap.isValid(it);
        if (!valid) break;
        PendingEntry* p = (PendingEntry*)m_pendingMap.getValue(it);
        if (p) {
            ReferenceInfo_dtor(p);
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(PendingEntry));
        }
    }
}
}   // namespace f4m_1417ed050

// @f4 0x1417ed630
// `anonymous namespace'::Reader::readHeader   hkxmltagfilereader.cpp:1118
namespace f4m_1417ed640 {
struct hkSubString
{
    hkSubString() : begin(0), end(0) {}

    const char* begin;
    const char* end;
    hkBool operator==(const char* text) const;
};

class hkXmlStreamParser
{
public:
    enum Token { ProcessingInstruction, StartElement };   // src: reasoned names (0: the <?xml ?> block, 1: an opening tag)
    Token advance();
    Token _skipWhiteSpace();   // 0x1417edaf0 (the map files Reader::_skipWhiteSpace at the same address)
    hkSubString getBlockName() const;
    hkResult getValue(const char* name, hkSubString& value) const;
    hkResult getIntAttribute(const char* name, int& value) const;
    template <class T>
    hkResult getIntListAttribute(const char* name, hkArray<T>& values) const;
};

// hkError::messageAssert (PC_PDB_2019 0x1416ddfb0; the symbol map has no name for it, so it is called by its address name)
int hkError_messageWarning(int id, const char* description, const char* file, int line);

namespace hkXmlTagfile
{
    struct Header
    {
        int m_version;
        hkStringPtr m_sdkVersion;
        int m_maxpredicate;
        hkArray<unsigned short> m_truePredicates;
    };
}

namespace
{
class Reader
{
public:
    hkResult readHeader(hkXmlTagfile::Header& out);

private:
    hkXmlStreamParser parser;
};

// src: PC_PDB_2019 0x1417ed640
hkResult Reader::readHeader(hkXmlTagfile::Header& out)
{
    parser.advance();
    if (parser._skipWhiteSpace() == hkXmlStreamParser::ProcessingInstruction)
        parser.advance();

    if (parser._skipWhiteSpace() != hkXmlStreamParser::StartElement ||
        !(parser.getBlockName() == "hktagfile") ||
        parser.getIntAttribute("version", out.m_version) == HK_FAILURE)
        return HK_FAILURE;

    switch (out.m_version)
    {
    case 1:
    case 2:
        {
            hkSubString sdkVersionStr;
            if (parser.getValue("sdkversion", sdkVersionStr) == HK_SUCCESS)
            {
                const char* begin = sdkVersionStr.begin;
                out.m_sdkVersion.set(begin + 1, static_cast<int>(sdkVersionStr.end - begin) - 2);
            }

            if (out.m_version >= 2 &&
                (parser.getIntAttribute("maxpredicate", out.m_maxpredicate) != HK_SUCCESS ||
                 parser.getIntListAttribute("predicates", out.m_truePredicates) == HK_FAILURE))
                return HK_FAILURE;
            return HK_SUCCESS;
        }
    default:
        {
            char assertBuf[512]; // Diagnostic text buffer.
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Unrecognised tagfile version " << out.m_version;
            hkError_messageWarning(0x23c6037f, assertBuf, "Tagfile\\Xml\\hkXmlTagfileReader.cpp", 1178);
        }
        return HK_FAILURE;
    }
}
}
}   // namespace f4m_1417ed640

// @f4 0x1417ed8f0
// `anonymous namespace'::Reader::_getString   hkxmltagfilereader.cpp:200
namespace f4m_1417ed900 {
// src: PC_PDB_2019 0x1417ed900
// `anonymous namespace'::Reader::_getString(hkSubString const& text)
// Returns the interned copy of the text, adding it to the reader's string cache the first time.

// src: PDB 1.10.155
struct hkSubString
{
    const char* m_start;
    const char* m_end;
};

// src: PDB 1.10.155
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// src: PDB 1.10.155 - hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: PDB 1.10.155
struct hkResult
{
    int m_error;
};

// src: PDB 1.10.155 - hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>
struct hkStringCache
{
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    void* m_ops;
};

extern hkResult& hkArrayUtil_reserve(hkResult& result, hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);
extern char* hkString_strNcpy(char* dest, const char* src, int count);
extern char* hkString_strDup(const char* str, hkMemoryAllocator& alloc);
extern void* hkCachedHashMap_findKey(void* map, const char* key);
extern void* hkCachedHashMap_getKey(void* map, void* key);
extern void hkCachedHashMap_insert(void* map, void* key, int value);
extern char* hkCachedHashMap_isValid(void* map, char* isValidOut, void* key);
extern void hkCachedHashMap_setValue(void* map, void* key, int value);

// src: PDB 1.10.155
struct Reader
{
    char m_pad0[0xE8];
    hkStringCache m_stringCache;
};

// src: PDB 1.10.155 - hkInplaceArray<char, 128, hkContainerHeapAllocator>
struct hkCharBuffer
{
    char* m_data;
    int m_size;
    int m_capacityAndFlags;
    char m_storage[128];

    hkCharBuffer()
    {
        m_data = m_storage;
        m_size = 0;
        m_capacityAndFlags = (int)0x80000000 | 128;
    }

    ~hkCharBuffer()
    {
        m_size = 0;
        if ((m_capacityAndFlags & (int)0x80000000) == 0)
        {
            hkMemoryAllocator* alloc = &hkContainerHeapAllocator_s_alloc;
            alloc->bufFree(m_data, m_capacityAndFlags & 0x3FFFFFFF);
        }
    }

    void reserve(int n, hkResult& result)
    {
        if (n > (m_capacityAndFlags & 0x3FFFFFFF))
        {
            int doubled = 2 * (m_capacityAndFlags & 0x3FFFFFFF);
            int newSize = (n < doubled) ? doubled : n;
            hkArrayUtil_reserve(result, hkContainerHeapAllocator_s_alloc, this, newSize, 1);
        }
    }
};

const char* Reader_getString(Reader* self, const hkSubString& text)
{
    hkCharBuffer buffer;
    union
    {
        hkResult reserveResult;
        char isValidResult;
    } scratch;
    int len = (int)(text.m_end - text.m_start);
    int n = len + 1;

    if (n > 128)
    {
        buffer.reserve(n, scratch.reserveResult);
    }

    buffer.m_size = n;
    hkString_strNcpy(buffer.m_data, text.m_start, len);
    buffer.m_data[len] = 0;

    char* str = buffer.m_data;
    void* key = hkCachedHashMap_findKey(&self->m_stringCache, str);
    hkCachedHashMap_isValid(&self->m_stringCache, &scratch.isValidResult, key);

    char* result;
    if (!scratch.isValidResult)
    {
        result = hkString_strDup(str, hkContainerHeapAllocator_s_alloc);
        hkCachedHashMap_insert(&self->m_stringCache, result, 1);
    }
    else
    {
        result = (char*)hkCachedHashMap_getKey(&self->m_stringCache, key);
        hkCachedHashMap_setValue(&self->m_stringCache, key, 1);
    }

    return result;
}
}   // namespace f4m_1417ed900

// @f4 0x1417edbb0
// `anonymous namespace'::Reader::_parseClassDefinition   hkxmltagfilereader.cpp:314
namespace f4m_1417edbc0 {
struct hkSubString {
    const char* m_start;
    const char* m_end;
    hkBool operator==(const char* s) const;
};

class hkTypeManager {
public:
    struct Type {};
    Type* makeArray(Type* t);
    Type* makeTuple(Type* t, int count);
};

struct CinfoMember {
    const char* m_name;
    hkTypeManager::Type* m_type;
    const void* m_valuePtr;
};

struct ClassCinfo {
    const char* m_name;
    int m_version;
    int m_padC;
    const char* m_parent;
    hkArray<CinfoMember> m_members;
};

class hkDataWorld {
public:
    virtual ~hkDataWorld();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void newClass(const ClassCinfo& cinfo);
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void* findClass(const char* name) const;
    virtual void v11();
    virtual hkTypeManager* getTypeManager();
};

class hkXmlStreamParser {
public:
    enum Token {
        TOKEN_EOF = 0,
        TOKEN_TEXT = 1,
        TOKEN_START_ELEMENT = 2,
        TOKEN_END_ELEMENT = 3
    };
    Token advance();
    Token _skipWhiteSpace();
    hkSubString getBlockName() const;
    hkResult getIntAttribute(const char* name, int& out) const;
};

class XmlTagfileReader : public hkXmlStreamParser {
public:
    hkUint8 m_pad0[0xb8];
    hkDataWorld* m_world;

    hkResult readClass();
};

extern "C" void Reader_pushBlock(XmlTagfileReader* self);
extern "C" const char* Reader_getAttribute(XmlTagfileReader* self, const char* attr);
extern "C" hkTypeManager::Type* Reader_getType(XmlTagfileReader* self, const char* typeName, const char* className);
extern "C" hkBool* Reader_getBoolAttribute(XmlTagfileReader* self, hkBool* out, const char* attr, int def);
extern "C" hkResult* Reader_popBlock(XmlTagfileReader* self, hkResult* out);

static __forceinline hkResult callEnd(XmlTagfileReader* self) {
    hkResult r;
    return *Reader_popBlock(self, &r);
}

hkResult XmlTagfileReader::readClass() {
    Reader_pushBlock(this);
    const char* name = Reader_getAttribute(this, "name");
    if (!name) {
        return HK_FAILURE;
    }

    int version = 0;
    getIntAttribute("version", version);
    const char* parent = Reader_getAttribute(this, "parent");

    ClassCinfo cinfo;
    cinfo.m_name = name;
    cinfo.m_version = version;
    cinfo.m_parent = parent;

    hkTypeManager* tm = m_world->getTypeManager();
    advance();
    while (_skipWhiteSpace() == TOKEN_START_ELEMENT) {
        if (!(getBlockName() == "member")) {
            break;
        }
        const char* mname = Reader_getAttribute(this, "name");
        const char* mtype = Reader_getAttribute(this, "type");
        const char* mclass = Reader_getAttribute(this, "class");
        if (!mname || !mtype) {
            return HK_FAILURE;
        }
        hkTypeManager::Type* t = Reader_getType(this, mtype, mclass);
        if (!t) {
            return HK_FAILURE;
        }
        hkBool isArr;
        if (*Reader_getBoolAttribute(this, &isArr, "array", 0)) {
            t = tm->makeArray(t);
        }
        int count = 0;
        getIntAttribute("count", count);
        if (count > 0) {
            t = tm->makeTuple(t, count);
        }
        CinfoMember& m = cinfo.m_members.expandOne();
        m.m_name = mname;
        m.m_type = t;
        m.m_valuePtr = 0;
        if (mclass) {
            m_world->findClass(mclass);
        }
        advance();
    }

    if (callEnd(this) == HK_FAILURE) {
        return HK_FAILURE;
    }
    advance();
    m_world->newClass(cinfo);
    return HK_SUCCESS;
}
}   // namespace f4m_1417edbc0

// @f4 0x1417eebe0
// `anonymous namespace'::Reader::_parseString   hkxmltagfilereader.cpp:516
namespace f4m_1417eebf0 {
struct hkSubString
{
    const char* m_start;
    const char* m_end;

    __forceinline hkSubString() {}
    __forceinline hkSubString(const char* start, const char* end) : m_start(start), m_end(end) {}
    __forceinline hkSubString(const hkStringBuf& buf) : m_start(buf.cString()), m_end(buf.cString() + buf.getLength()) {}
    hkSubString(const char* s);
    hkBool operator==(const char* s) const;
    hkBool operator!=(const char* s) const;
    __forceinline int length() const { return static_cast<int>(m_end - m_start); }
};

struct hkStringMapOperations
{
    int m_dummy;
};

template <typename OPS, typename ALLOC = hkContainerHeapAllocator>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    hkCachedHashMap(OPS ops = OPS());
    ~hkCachedHashMap();

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator it) const;
    void insert(hkUlong key, hkUlong val);
    hkUlong getKey(Iterator it) const;

    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong val;
    };

    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    OPS m_ops;
};

extern "C" void hkCachedHashMap_setValue(
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>* map,
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::Iterator it,
    hkUlong val);

class hkXmlStreamParser : public hkReferencedObject
{
public:
    enum Token
    {
        TOKEN_EOF = 0,
        TOKEN_BLOCK_START = 1,
        TOKEN_BLOCK_START_END = 2,
        TOKEN_BLOCK_END = 3,
        TOKEN_TEXT = 4,
        TOKEN_WHITESPACE = 5,
        TOKEN_ERROR = 6
    };

    virtual ~hkXmlStreamParser();

    Token advance();
    hkSubString getBlockName() const;
    hkSubString getLexeme() const;
    __forceinline Token getToken() const { return m_token; }

    static hkBool __cdecl needsDecode(const hkSubString& s);
    static hkResult __cdecl decodeString(const hkSubString& s, hkStringBuf& out);

public:
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_entities;
    hkArray<void*> m_unknown1;
    hkArray<char> m_unknown2;
    char m_lex[0x58];
    hkArray<hkSubString> m_attrs;
    Token m_token;
};

template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
public:
    typedef typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator Iterator;

    __forceinline Iterator findKey(const char* key) const
    {
        return m_map.findKey(reinterpret_cast<hkUlong>(key));
    }
    __forceinline hkBool isValid(Iterator it) const
    {
        return m_map.isValid(it);
    }
    __forceinline const char* getKey(Iterator it) const
    {
        return reinterpret_cast<const char*>(m_map.getKey(it));
    }
    __forceinline void setValue(Iterator it, V val)
    {
        hkCachedHashMap_setValue(&m_map, it, static_cast<hkUlong>(val));
    }
    __forceinline void insert(const char* key, V val)
    {
        m_map.insert(reinterpret_cast<hkUlong>(key), static_cast<hkUlong>(val));
    }

protected:
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStorageStringMap : public hkStringMap<V, Allocator>
{
public:
    __forceinline const char* insert(const char* key, V val)
    {
        typename hkStringMap<V, Allocator>::Iterator it = this->findKey(key);
        if (this->isValid(it) == false)
        {
            key = hkString::strDup(key, Allocator::s_alloc);
            hkStringMap<V, Allocator>::insert(key, val);
        }
        else
        {
            key = this->getKey(it);
            this->setValue(it, val);
        }
        return key;
    }
};

namespace
{
    class Reader
    {
    protected:
        void _pushBlock();
        hkResult _popBlock();
        hkResult _parseString(const char*& stringOut);

        hkXmlStreamParser m_parser;
        char m_readerPad[0x30];
        hkStorageStringMap<int> m_stringMap;
        hkArray<const char*> m_blockStack;
    };

    // src: PC_PDB_2019 0x1417eebf0
    hkResult Reader::_parseString(const char*& stringOut)
    {
        stringOut = 0;

        hkSubString blockName = m_parser.getBlockName();
        if (blockName == "null")
        {
            m_parser.advance();
            return HK_SUCCESS;
        }
        if (!(blockName == "string"))
        {
            return HK_FAILURE;
        }

        if (m_parser.getToken() == hkXmlStreamParser::TOKEN_BLOCK_START_END)
        {
            m_parser.advance();
            stringOut = "";
            return HK_SUCCESS;
        }
        if (m_parser.getToken() != hkXmlStreamParser::TOKEN_BLOCK_START)
        {
            return HK_FAILURE;
        }

        _pushBlock();
        hkXmlStreamParser::Token tok = m_parser.advance();
        if (tok == hkXmlStreamParser::TOKEN_BLOCK_END)
        {
            stringOut = "";
            return _popBlock();
        }

        hkStringBuf buf;
        while (tok == hkXmlStreamParser::TOKEN_TEXT || tok == hkXmlStreamParser::TOKEN_WHITESPACE)
        {
            hkSubString lexeme = m_parser.getLexeme();
            buf.append(lexeme.m_start, lexeme.length());
            tok = m_parser.advance();
        }

        if (hkXmlStreamParser::needsDecode(buf))
        {
            hkStringBuf decodeBuf;
            hkXmlStreamParser::decodeString(buf, decodeBuf);
            buf = decodeBuf;
        }

        stringOut = m_stringMap.insert(buf.cString(), 1);
        return _popBlock();
    }
}
}   // namespace f4m_1417eebf0

// @f4 0x1417ef4b0
// `anonymous namespace'::Reader::_fixUpReferences   hkxmltagfilereader.cpp:1097
namespace f4m_1417ef4c0 {
struct hkStringMapOperations;

// src: PC_PDB_2019 (hkCachedHashMap<OPS, Allocator>: string-keyed map with cached hashes)
template <typename OPS, typename Allocator>
class hkCachedHashMap
{
public:
	typedef class Dummy* Iterator;

	Iterator getIterator() const;
	Iterator getNext(Iterator it) const;
	hkUlong getValue(Iterator it) const;
	hkBool isValid(Iterator it) const;
};

// src: Havok (hkStringMap<V>: typed wrapper over the cached hash map)
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
public:
	typedef typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator Iterator;

	Iterator getIterator() const { return m_map.getIterator(); }
	Iterator getNext(Iterator i) const { return m_map.getNext(i); }
	V getValue(Iterator i) const { return (V)m_map.getValue(i); }
	hkBool isValid(Iterator i) const { return m_map.isValid(i); }

	hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// src: Havok (hkDataRefCounted: external handle count and total count)
class hkDataRefCounted
{
public:
	virtual ~hkDataRefCounted();

	void addExternalReference()
	{
		++m_externalCount;
		++m_count;
	}

	void removeExternalReference()
	{
		--m_externalCount;
		if (--m_count == 0)
		{
			delete this;
		}
	}

	hkUint16 m_externalCount;  // 08
	int m_count;              // 0C
};

// src: Havok (hkDataObjectImpl; slot 22 assigns an object to a member)
class hkDataObjectImpl : public hkDataRefCounted
{
public:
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
		virtual void VirtualSlot12();
		virtual void VirtualSlot13();
		virtual void VirtualSlot14();
		virtual void VirtualSlot15();
		virtual void VirtualSlot16();
		virtual void VirtualSlot17();
		virtual void VirtualSlot18();
		virtual void VirtualSlot19();
		virtual void VirtualSlot20();
		virtual void VirtualSlot21();
		virtual void assign(int aMember, hkDataObjectImpl* apValue);
};

// src: Havok (hkDataArrayImpl; slot 23 sets an object element)
class hkDataArrayImpl : public hkDataRefCounted
{
public:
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
		virtual void VirtualSlot12();
		virtual void VirtualSlot13();
		virtual void VirtualSlot14();
		virtual void VirtualSlot15();
		virtual void VirtualSlot16();
		virtual void VirtualSlot17();
		virtual void VirtualSlot18();
		virtual void VirtualSlot19();
		virtual void VirtualSlot20();
		virtual void VirtualSlot21();
		virtual void VirtualSlot22();
		virtual void setObject(hkUlong aIndex, hkDataObjectImpl* apValue);
};

// src: Havok (hkDataObject: handle holding an external reference)
class hkDataObject
{
public:
	explicit hkDataObject(hkDataObjectImpl* apImpl) : m_impl(apImpl)
	{
		if (m_impl)
		{
			m_impl->addExternalReference();
		}
	}

	~hkDataObject()
	{
		if (m_impl)
		{
			m_impl->removeExternalReference();
		}
	}

	hkDataObjectImpl* getImpl() const { return m_impl; }

	hkDataObjectImpl* m_impl;
};

namespace
{
	// src: Havok (hkXmlTagfileReader.cpp Reader: objects referenced by id before they were read)
	class Reader
	{
	public:
		struct MemberRef
		{
			hkDataObjectImpl* m_owner;  // 00
			int m_member;               // 08
		};

		struct ArrayRef
		{
			hkDataArrayImpl* m_array;  // 00
			hkUlong m_index;           // 08
		};

		struct Pending
		{
			hkDataObjectImpl* m_object;      // 00
			hkArray<MemberRef> m_memberRefs; // 08
			hkArray<ArrayRef> m_arrayRefs;   // 18
		};

		hkResult _fixUpReferences();

		char m_reader[0x110];
		hkStringMap<Pending*> m_pendingFromId;  // 110
	};

	// src: PC_PDB_2019 0x1417ef4c0
	hkResult Reader::_fixUpReferences()
	{
		for (hkStringMap<Pending*>::Iterator it = m_pendingFromId.getIterator();
			m_pendingFromId.isValid(it); it = m_pendingFromId.getNext(it))
		{
			Pending* pending = m_pendingFromId.getValue(it);
			if (!pending->m_object)
			{
				return HK_FAILURE;
			}
			for (int i = 0; i < pending->m_memberRefs.getSize(); ++i)
			{
				hkDataObject obj(pending->m_object);
				const MemberRef& ref = pending->m_memberRefs[i];
				ref.m_owner->assign(ref.m_member, obj.getImpl());
			}
			for (int i = 0; i < pending->m_arrayRefs.getSize(); ++i)
			{
				const ArrayRef& ref = pending->m_arrayRefs[i];
				ref.m_array->setObject(ref.m_index, pending->m_object);
			}
		}
		return HK_SUCCESS;
	}
}
}   // namespace f4m_1417ef4c0
