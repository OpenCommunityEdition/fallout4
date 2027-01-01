#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x1417f0ba0
// hkXmlTagfileWriter::save   hkxmltagfilewriter.cpp:732
namespace f4m_1417f0bb0 {
// src: PC_PDB_2019 0x1417f0bb0

class hkDataObjectImpl;

class hkDataObject
{
public:
    hkDataObjectImpl* m_impl;
};

class hkTagfileWriter : public hkReferencedObject
{
public:
    class AddDataObjectListener : public hkReferencedObject
    {
    };

    struct Options
    {
        hkBool m_verbose;
        hkBool m_exact;
        hkBool m_writeSerializeIgnored;
        hkArray<unsigned short, hkContainerHeapAllocator> m_truePredicates;
    };

    virtual hkResult save(hkDataObject const& obj, hkStreamWriter* stream, AddDataObjectListener* userListener, Options const& options) = 0;
};

class hkXmlTagfileWriter : public hkTagfileWriter
{
public:
    virtual hkResult save(hkDataObject const& obj, hkStreamWriter* stream, AddDataObjectListener* userListener, Options const& options);
};

namespace
{
    struct SeenObjects;
    struct Context;
}

extern "C" void SeenObjects_ctor(SeenObjects* self, hkTagfileWriter::AddDataObjectListener* userListener);
extern "C" void SeenObjects_dtor(SeenObjects* self);
extern "C" void SeenObjects_scanObject(SeenObjects* self, hkDataObject const& obj);
extern "C" void Context_writeFile(Context* self, hkDataObject const& obj, hkStreamWriter* stream);

namespace
{
    struct Indent
    {
        Indent() : m_step(2), m_char(' ')
        {
            m_buf.pushBack('\0');
            m_buf.popBack();
        }

        hkArray<char, hkContainerHeapAllocator> m_buf;
        int m_step;
        char m_char;
    };

    struct SeenObjects
    {
        SeenObjects(hkTagfileWriter::AddDataObjectListener* userListener)
        {
            SeenObjects_ctor(this, userListener);
        }
        ~SeenObjects()
        {
            SeenObjects_dtor(this);
        }

        void* m_handleElem;
        int m_handleNumElems;
        int m_handleHashMod;
        void* m_pendingData;
        int m_pendingSize;
        int m_pendingCap;
        hkTagfileWriter::AddDataObjectListener* m_userListener;
        void* m_objectsData;
        int m_objectsSize;
        int m_objectsCap;
        void* m_typesData;
        int m_typesSize;
        int m_typesCap;
        void* m_nameMapElem;
        int m_nameMapNumElems;
        int m_nameMapHashMod;
        bool m_nameMapOps;
    };

    struct Context
    {
        Context(hkTagfileWriter::AddDataObjectListener* userListener, hkTagfileWriter::Options const& options)
            : m_seen(userListener)
            , m_options(&options)
        {
        }

        void writeFile(hkDataObject const& obj, hkStreamWriter* stream)
        {
            Context_writeFile(this, obj, stream);
        }

        Indent m_indent;
        SeenObjects m_seen;
        hkTagfileWriter::Options const* m_options;
    };
}

hkResult hkXmlTagfileWriter::save(hkDataObject const& obj, hkStreamWriter* stream, hkTagfileWriter::AddDataObjectListener* userListener, hkTagfileWriter::Options const& options)
{
    Context context(userListener, options);
    SeenObjects_scanObject(&context.m_seen, obj);
    context.writeFile(obj, stream);
    stream->flush();
    return hkResult(stream->isOk() ? HK_SUCCESS : HK_FAILURE);
}
}   // namespace f4m_1417f0bb0

// @f4 0x1417f1310
// `anonymous namespace'::Context::writeValue<hkDataArray_Value>   hkxmltagfilewriter.cpp:500
namespace f4m_1417f1320 {
// src: PC_PDB_2019 0x1417f1320

class hkDataObjectImpl;
class hkDataArrayImpl;

// Reference count shared by the tagfile data objects and arrays.
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}
    void addExternalReference() { ++m_externalCount; ++m_count; }
    void removeExternalReference()
    {
        --m_externalCount;
        if (--m_count == 0)
        {
            delete this;
        }
    }

    hkUint16 m_externalCount;
    hkUint16 m_memSize;
    int m_count;
};

namespace hkTypeManager
{
    enum SubType
    {
        SUB_TYPE_VOID = 0,
        SUB_TYPE_INVALID = 1,
        SUB_TYPE_BYTE = 2,
        SUB_TYPE_REAL = 3,
        SUB_TYPE_INT = 4,
        SUB_TYPE_CSTRING = 5,
        SUB_TYPE_CLASS = 6,
        SUB_TYPE_POINTER = 7,
        SUB_TYPE_ARRAY = 8,
        SUB_TYPE_TUPLE = 9
    };

    class Type
    {
    public:
        SubType getSubType() const { return m_subType; }
        Type* getParent() const { return m_parent; }
        bool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
        bool isReal() const { return m_subType == SUB_TYPE_REAL; }
        bool isClass() const { return m_subType == SUB_TYPE_CLASS; }
        int getTupleSize() const;

        SubType m_subType;
        Type* m_parent;
        int m_extra;
    };
}

int hkTypeManager_Type_getTupleSize(const hkTypeManager::Type* type);

struct hkDataObject_Handle
{
    const void* p0;
    const void* p1;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual hkDataObject_Handle getHandle() const = 0;
};

class hkDataObject
{
public:
    hkDataObject(hkDataObjectImpl* impl = 0) : m_impl(impl)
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
    hkDataObject_Handle getHandle() const
    {
        hkDataObject_Handle h = { 0, 0 };
        return m_impl ? m_impl->getHandle() : h;
    }

    hkDataObjectImpl* m_impl;
};

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual hkTypeManager::Type* getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve(int n) = 0;
    virtual void setSize(int size) = 0;
    virtual int getSize() const = 0;
    virtual void setAll(const hkBool* v, int n) = 0;
    virtual void setAll(const char* v, int n) = 0;
    virtual void setAll(const hkInt16* v, int n) = 0;
    virtual void setAll(const int* v, int n) = 0;
    virtual void setAll(const hkReal* v, int n) = 0;
    virtual const hkReal* asVec(int index) const = 0;
    virtual void setVec(int index, const hkReal* val) = 0;
    virtual const char* asString(int index) const = 0;
    virtual void setString(int index, const char* val) = 0;
    virtual hkReal asReal(int index) const = 0;
    virtual void setReal(int index, hkReal val) = 0;
    virtual int asInt(int index) const = 0;
    virtual void setInt(int index, int val) = 0;
    virtual hkInt64 asInt64(int index) const = 0;
    virtual void setInt64(int index, hkInt64 val) = 0;
    virtual hkDataObjectImpl* asObject(int index) const = 0;
    virtual void setObject(int index, hkDataObjectImpl* val) = 0;
    virtual hkDataArrayImpl* asArray(int index) const = 0;
};

class hkDataArray_Value
{
public:
    hkTypeManager::Type* getType() const { return m_impl->getType(); }
    const hkReal* asVec() const { return m_impl->asVec(m_index); }
    const char* asString() const { return m_impl->asString(m_index); }
    hkReal asReal() const { return m_impl->asReal(m_index); }
    hkInt64 asInt() const { return m_impl->asInt64(m_index); }
    hkDataObjectImpl* asObject() const { return m_impl->asObject(m_index); }
    hkDataArrayImpl* asArray() const { return m_impl->asArray(m_index); }

    hkDataArrayImpl* m_impl;
    int m_index;
};

class hkDataArray
{
public:
    hkDataArray(hkDataArrayImpl* impl) : m_impl(impl)
    {
        if (m_impl)
        {
            m_impl->addExternalReference();
        }
    }
    ~hkDataArray()
    {
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
    }
    int getSize() const { return m_impl->getSize(); }
    hkDataObjectImpl* asObjectAt(int i) const { return m_impl->asObject(i); }

    hkDataArrayImpl* m_impl;
};

namespace
{
    struct HandleOps
    {
    };

    class Indenter
    {
    public:
        void push();
        void pop();
        const char* cString() const { return m_indent.begin(); }

        hkArray<char> m_indent;
        int m_step;
        char m_char;
    };

    class Context
    {
    public:
        void writeFloat(hkOstream& os, float f);
        void writeObjectMembers(const hkDataObject& obj, hkOstream& os);
        void writeArray(const hkDataArray& arr, hkOstream& os);
        void writeReals(hkOstream& os, const hkReal* r, int numReals);
        template <typename Value> void writeValue(const Value& value, hkOstream& os);

        Indenter m_indenter;
        hkMapBase<hkDataObject_Handle, int, HandleOps> m_indexFromHandle;
    };
}

template <typename Value>
void Context::writeValue(const Value& value, hkOstream& os)
{
    hkTypeManager::Type* t = value.getType();
    switch (t->getSubType())
    {
        case hkTypeManager::SUB_TYPE_BYTE:
        case hkTypeManager::SUB_TYPE_INT:
        {
            os.printf("%I64i", value.asInt());
            break;
        }
        case hkTypeManager::SUB_TYPE_REAL:
        {
            writeFloat(os, value.asReal());
            break;
        }
        case hkTypeManager::SUB_TYPE_POINTER:
        {
            hkDataObject obj = value.asObject();
            hkDataObject_Handle h = { 0, 0 };
            os.printf("#%04i", m_indexFromHandle.getWithDefault(obj.m_impl ? obj.m_impl->getHandle() : h, -1));
            break;
        }
        case hkTypeManager::SUB_TYPE_CLASS:
        {
            // Q14: the conditional temporary is shaped for the bytes; the game keeps its constructed-flag store at entry.
            writeObjectMembers(t ? hkDataObject(value.asObject()) : hkDataObject(), os);
            os.printf("\n%s", m_indenter.cString());
            break;
        }
        case hkTypeManager::SUB_TYPE_CSTRING:
        {
            if (const char* s = value.asString())
            {
                hkStringBuf sb(s);
                sb.replace("&", "&amp;", hkStringBuf::REPLACE_ALL);
                sb.replace("<", "&lt;", hkStringBuf::REPLACE_ALL);
                sb.replace(">", "&gt;", hkStringBuf::REPLACE_ALL);
                os.write(sb.cString(), sb.getLength());
            }
            else
            {
                os.printf("<null/>");
            }
            break;
        }
        case hkTypeManager::SUB_TYPE_TUPLE:
        {
            if (t->isTuple() && t->getParent()->isReal() &&
                (t->m_extra == 4 || t->m_extra == 8 || t->m_extra == 12 || t->m_extra == 16))
            {
                int numReals = hkTypeManager_Type_getTupleSize(t);
                writeReals(os, value.asVec(), numReals);
                break;
            }
            // fall through
        }
        case hkTypeManager::SUB_TYPE_ARRAY:
        {
            if (t->getParent()->isClass())
            {
                hkDataArray a = value.asArray();
                m_indenter.push();
                for (int i = 0; i < a.getSize(); ++i)
                {
                    os.printf("\n%s<struct>", m_indenter.cString());
                    writeObjectMembers(a.asObjectAt(i), os);
                    os.printf("\n%s</struct>", m_indenter.cString());
                }
                m_indenter.pop();
                os.printf("\n%s", m_indenter.cString());
            }
            else
            {
                m_indenter.push();
                writeArray(value.asArray(), os);
                m_indenter.pop();
                os.printf("\n%s", m_indenter.cString());
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

template void Context::writeValue<hkDataArray_Value>(const hkDataArray_Value& value, hkOstream& os);
}   // namespace f4m_1417f1320

// @f4 0x1417f1770
// `anonymous namespace'::Context::writeValue<hkDataObject_Value>   hkxmltagfilewriter.cpp:500
namespace f4m_1417f1780 {
// src: PC_PDB_2019 0x1417f1780

class hkDataObjectImpl;
class hkDataArrayImpl;

// Reference count shared by the tagfile data objects and arrays.
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}
    void addExternalReference() { ++m_externalCount; ++m_count; }
    void removeExternalReference()
    {
        --m_externalCount;
        if (--m_count == 0)
        {
            delete this;
        }
    }

    hkUint16 m_externalCount;
    hkUint16 m_memSize;
    int m_count;
};

namespace hkTypeManager
{
    enum SubType
    {
        SUB_TYPE_VOID = 0,
        SUB_TYPE_INVALID = 1,
        SUB_TYPE_BYTE = 2,
        SUB_TYPE_REAL = 3,
        SUB_TYPE_INT = 4,
        SUB_TYPE_CSTRING = 5,
        SUB_TYPE_CLASS = 6,
        SUB_TYPE_POINTER = 7,
        SUB_TYPE_ARRAY = 8,
        SUB_TYPE_TUPLE = 9
    };

    struct Type
    {
    public:
        SubType getSubType() const { return m_subType; }
        Type* getParent() const { return m_parent; }
        bool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
        bool isReal() const { return m_subType == SUB_TYPE_REAL; }
        bool isClass() const { return m_subType == SUB_TYPE_CLASS; }
        int getTupleSize() const;

        SubType m_subType;
        Type* m_parent;
        int m_extra;
    };
}

int hkTypeManager_Type_getTupleSize(const hkTypeManager::Type* type);

struct hkDataObject_Handle
{
    const void* p0;
    const void* p1;
};

typedef const struct hkDataClass_MemberHandle* hkDataObject_MemberHandle;
class hkDataArrayImpl;

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual hkDataObject_Handle getHandle() const = 0;
    virtual const void* getClass() const = 0;
    virtual void unused3() = 0;
    virtual void unused4() = 0;
    virtual void unused5() = 0;
    virtual void unused6() = 0;
    virtual void unused7() = 0;
    virtual void unused8() = 0;
    virtual void unused9() = 0;
    virtual hkDataArrayImpl* asArray(hkDataObject_MemberHandle handle) = 0;
    virtual const char* asString(hkDataObject_MemberHandle handle) = 0;
    virtual hkInt64 asInt(hkDataObject_MemberHandle handle) = 0;
    virtual hkDataObjectImpl* asObject(hkDataObject_MemberHandle handle) = 0;
    virtual const hkReal* asVec(hkDataObject_MemberHandle handle, int numReals) = 0;
    virtual hkReal asReal(hkDataObject_MemberHandle handle) = 0;
};

class hkDataObject
{
public:
    hkDataObject(hkDataObjectImpl* impl = 0) : m_impl(impl)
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
    hkDataObject_Handle getHandle() const
    {
        hkDataObject_Handle h = { 0, 0 };
        return m_impl ? m_impl->getHandle() : h;
    }

    hkDataObjectImpl* m_impl;
};

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual hkTypeManager::Type* getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve(int n) = 0;
    virtual void setSize(int size) = 0;
    virtual int getSize() const = 0;
    virtual void setAll(const hkBool* v, int n) = 0;
    virtual void setAll(const char* v, int n) = 0;
    virtual void setAll(const hkInt16* v, int n) = 0;
    virtual void setAll(const int* v, int n) = 0;
    virtual void setAll(const hkReal* v, int n) = 0;
    virtual const hkReal* asVec(int index) const = 0;
    virtual void setVec(int index, const hkReal* val) = 0;
    virtual const char* asString(int index) const = 0;
    virtual void setString(int index, const char* val) = 0;
    virtual hkReal asReal(int index) const = 0;
    virtual void setReal(int index, hkReal val) = 0;
    virtual int asInt(int index) const = 0;
    virtual void setInt(int index, int val) = 0;
    virtual hkInt64 asInt64(int index) const = 0;
    virtual void setInt64(int index, hkInt64 val) = 0;
    virtual hkDataObjectImpl* asObject(int index) const = 0;
    virtual void setObject(int index, hkDataObjectImpl* val) = 0;
    virtual hkDataArrayImpl* asArray(int index) const = 0;
};

class hkDataObject_Value
{
public:
    hkTypeManager::Type* getType() const;
    const hkReal* asVec(int numReals) const { return m_impl->asVec(m_handle, numReals); }
    const char* asString() const { return m_impl->asString(m_handle); }
    hkReal asReal() const { return m_impl->asReal(m_handle); }
    hkInt64 asInt() const { return m_impl->asInt(m_handle); }
    hkDataObjectImpl* asObject() const { return m_impl->asObject(m_handle); }
    hkDataArrayImpl* asArray() const { return m_impl->asArray(m_handle); }

    hkDataObjectImpl* m_impl;
    hkDataObject_MemberHandle m_handle;
};

class hkDataArray_Value
{
public:
    hkTypeManager::Type* getType() const { return m_impl->getType(); }
    const hkReal* asVec(int numReals) const { return m_impl->asVec(m_index); }
    const char* asString() const { return m_impl->asString(m_index); }
    hkReal asReal() const { return m_impl->asReal(m_index); }
    hkInt64 asInt() const { return m_impl->asInt64(m_index); }
    hkDataObjectImpl* asObject() const { return m_impl->asObject(m_index); }
    hkDataArrayImpl* asArray() const { return m_impl->asArray(m_index); }

    hkDataArrayImpl* m_impl;
    int m_index;
};

class hkDataArray
{
public:
    hkDataArray(hkDataArrayImpl* impl) : m_impl(impl)
    {
        if (m_impl)
        {
            m_impl->addExternalReference();
        }
    }
    ~hkDataArray()
    {
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
    }
    int getSize() const { return m_impl->getSize(); }
    hkTypeManager::Type* getType() const { return m_impl->getType(); }
    hkDataArray_Value operator[](int i) const
    {
        hkDataArray_Value v;
        v.m_impl = m_impl;
        v.m_index = i;
        return v;
    }
    hkDataObjectImpl* asObjectAt(int i) const { return m_impl->asObject(i); }

    hkDataArrayImpl* m_impl;
};

int calcWrapMod(const hkTypeManager::Type* type);
const char* nameFromType(const hkTypeManager::Type* type);

namespace
{
    struct HandleOps
    {
    };

    class Indenter
    {
    public:
        void push();
        void pop();
        const char* cString() const { return m_indent.begin(); }

        hkArray<char> m_indent;
        int m_step;
        char m_char;
    };

    class Context
    {
    public:
        void writeFloat(hkOstream& os, float f);
        void writeObjectMembers(const hkDataObject& obj, hkOstream& os);
        void writeArray(const hkDataArray& arr, hkOstream& os);
        void writeReals(hkOstream& os, const hkReal* r, int numReals);
        template <typename Value> void writeValue(const Value& value, hkOstream& os);

        Indenter m_indenter;
        hkMapBase<hkDataObject_Handle, int, HandleOps> m_indexFromHandle;
    };
}

template <typename Value>
void Context::writeValue(const Value& value, hkOstream& os)
{
    hkTypeManager::Type* t = value.getType();
    switch (t->getSubType())
    {
        case hkTypeManager::SUB_TYPE_BYTE:
        case hkTypeManager::SUB_TYPE_INT:
        {
            os.printf("%I64i", value.asInt());
            break;
        }
        case hkTypeManager::SUB_TYPE_REAL:
        {
            writeFloat(os, value.asReal());
            break;
        }
        case hkTypeManager::SUB_TYPE_POINTER:
        {
            hkDataObject obj = value.asObject();
            hkDataObject_Handle h = { 0, 0 };
            os.printf("#%04i", m_indexFromHandle.getWithDefault(obj.m_impl ? obj.m_impl->getHandle() : h, -1));
            break;
        }
        case hkTypeManager::SUB_TYPE_CLASS:
        {
            // Q14: the conditional temporary is shaped for the bytes; the game keeps its constructed-flag store at entry.
            writeObjectMembers(t ? hkDataObject(value.asObject()) : hkDataObject(), os);
            os.printf("\n%s", m_indenter.cString());
            break;
        }
        case hkTypeManager::SUB_TYPE_CSTRING:
        {
            if (const char* s = value.asString())
            {
                hkStringBuf sb(s);
                sb.replace("&", "&amp;", hkStringBuf::REPLACE_ALL);
                sb.replace("<", "&lt;", hkStringBuf::REPLACE_ALL);
                sb.replace(">", "&gt;", hkStringBuf::REPLACE_ALL);
                os.write(sb.cString(), sb.getLength());
            }
            else
            {
                os.printf("<null/>");
            }
            break;
        }
        case hkTypeManager::SUB_TYPE_TUPLE:
        {
            if (t->isTuple() && t->getParent()->isReal() &&
                (t->m_extra == 4 || t->m_extra == 8 || t->m_extra == 12 || t->m_extra == 16))
            {
                int numReals = hkTypeManager_Type_getTupleSize(t);
                writeReals(os, value.asVec(numReals), numReals);
                break;
            }
            // fall through
        }
        case hkTypeManager::SUB_TYPE_ARRAY:
        {
            if (t->getParent()->isClass())
            {
                hkDataArray a = value.asArray();
                m_indenter.push();
                for (int i = 0; i < a.getSize(); ++i)
                {
                    os.printf("\n%s<struct>", m_indenter.cString());
                    writeObjectMembers(a.asObjectAt(i), os);
                    os.printf("\n%s</struct>", m_indenter.cString());
                }
                m_indenter.pop();
                os.printf("\n%s", m_indenter.cString());
            }
            else
            {
                m_indenter.push();
                writeArray(value.asArray(), os);
                m_indenter.pop();
                os.printf("\n%s", m_indenter.cString());
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

// Q14: writeArray is the game's own body (it matches at its address); the game's compiler saw it in this file,
// so it keeps the array handle in a register after the call. Defined inline here so the file has one target.
inline void Context::writeArray(const hkDataArray& arr, hkOstream& os)
{
    hkTypeManager::Type* type = arr.getType();
    int wrapMod = calcWrapMod(type);
    int column = 1;
    int size = arr.getSize();
    const char* tag = nameFromType(type);
    hkTypeManager::SubType st = type->getSubType();
    if (unsigned(st - hkTypeManager::SUB_TYPE_BYTE) <= unsigned(hkTypeManager::SUB_TYPE_INT - hkTypeManager::SUB_TYPE_BYTE))
    {
        tag = 0;
    }
    for (int i = 0; i < size; ++i)
    {
        if (--column == 0)
        {
            os.printf("\n%s", m_indenter.cString());
            column = wrapMod;
        }
        if (tag)
        {
            if (type->getSubType() == hkTypeManager::SUB_TYPE_CSTRING && arr[i].asString() == 0)
            {
                os.printf("<null/>");
            }
            else
            {
                os.printf("<%s>", tag);
                writeValue(arr[i], os);
                os.printf("</%s>", tag);
            }
        }
        else
        {
            writeValue(arr[i], os);
            os.printf(" ");
        }
    }
}

template void Context::writeValue<hkDataObject_Value>(const hkDataObject_Value& value, hkOstream& os);
}   // namespace f4m_1417f1780

// @f4 0x1417f1cf0
// `anonymous namespace'::Context::Context   hkxmltagfilewriter.cpp:388
namespace f4m_1417f1d00 {
// src: PC_PDB_2019 0x1417f1d00
// `anonymous namespace'::Context::Context (Havok/Common/Serialize/Tagfile/Xml/hkXmlTagfileWriter.cpp): the XML tagfile
// writer's state: an empty, null-terminated indent prefix (two spaces per level), the seen-object tracker and the options.

// src: PC_PDB_2019 (hkTagfileWriter, reduced)
class hkTagfileWriter
{
public:
    class AddDataObjectListener;
    struct Options;
};

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::SeenObjects, built by its own constructor)
    struct SeenObjects
    {
        void* m_storage[12];   // 18..78
    };
}

// `anonymous namespace'::SeenObjects::SeenObjects(hkTagfileWriter::AddDataObjectListener* listener)
void SeenObjects_ctor(SeenObjects* seen, hkTagfileWriter::AddDataObjectListener* listener);

namespace
{
    class Context
    {
    public:
        Context(hkTagfileWriter::AddDataObjectListener* listener, const hkTagfileWriter::Options& options);

        hkArray<char> m_indent;                        // 00
        int m_indentStep;                              // 10
        char m_indentChar;                             // 14
        SeenObjects m_seen;                            // 18
        const hkTagfileWriter::Options* m_options;     // 78
    };

    Context::Context(hkTagfileWriter::AddDataObjectListener* listener, const hkTagfileWriter::Options& options)
        : m_indentStep(2), m_indentChar(' ')
    {
        m_indent.pushBack(0);
        m_indent.popBack();
        SeenObjects_ctor(&m_seen, listener);
        m_options = &options;
    }
}
}   // namespace f4m_1417f1d00

// @f4 0x1417f1de0
// `anonymous namespace'::SeenObjects::SeenObjects   hkxmltagfilewriter.cpp:189
namespace f4m_1417f1df0 {
class hkTagfileWriter
{
public:
    class AddDataObjectListener;
};

struct hkDataObject_Handle
{
    void* m_p0;
    void* m_p1;
};

struct hkDataObject;
class hkDataClass;
struct hkStringMapOperations {};

template <typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Operations ops);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_operations;
};

struct Handle_1417f3020
{
    void* m_p0;
    void* m_p1;
};
template <typename T> struct MapOperations_1417f3020 {};

template <typename KEY, typename VAL, typename OPS>
class MapBase_1417f3020
{
public:
    MapBase_1417f3020() : m_elem(0), m_numElems(0), m_hashMod(-1) {}

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

unsigned int hkMapBase_insert(MapBase_1417f3020<Handle_1417f3020, int, MapOperations_1417f3020<Handle_1417f3020> >*, hkMemoryAllocator&, Handle_1417f3020, int);

namespace
{
    struct SeenObjects
    {
        SeenObjects(hkTagfileWriter::AddDataObjectListener* listener);

        MapBase_1417f3020<Handle_1417f3020, int, MapOperations_1417f3020<Handle_1417f3020> > m_objectIndex;
        hkArray<Handle_1417f3020, hkContainerHeapAllocator> m_handles;
        hkTagfileWriter::AddDataObjectListener* m_listener;
        hkArray<hkDataObject*, hkContainerHeapAllocator> m_objects;
        hkArray<hkDataClass*, hkContainerHeapAllocator> m_classes;
        hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_classIndex;
    };
}

// src: PC_PDB_2019 0x1417f1df0
SeenObjects::SeenObjects(hkTagfileWriter::AddDataObjectListener* listener)
    : m_listener(listener), m_classIndex(hkStringMapOperations())
{
    Handle_1417f3020 null = { 0, 0 };
    m_handles.pushBack(null);
    hkMapBase_insert(&m_objectIndex, hkContainerHeapAllocator::s_alloc, null, 0);
}
}   // namespace f4m_1417f1df0

// @f4 0x1417f2560
// `anonymous namespace'::SeenObjects::addClass   hkxmltagfilewriter.cpp:309
namespace f4m_1417f2570 {
struct hkStringMapOperations {};

template <typename Ops, typename Alloc = hkContainerHeapAllocator>
class hkCachedHashMap {
public:
    hkUint8 m_pad[0x18];
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;
    void insert(hkUlong key, hkUlong val);
};

class hkTypeManager {
public:
    struct Type {
        int m_subType;
        Type* findTerminal();
    };
};

extern "C" const char* hkTypeManager_Type_getTypeName(hkTypeManager::Type* t);

struct hkDataClass_MemberInfo {
    const char* m_name;
    const char* m_owner;
    hkTypeManager::Type* m_type;
    const void* m_defaultVal;

    hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_defaultVal(0) {}
};

class hkDataClassImpl;

class hkDataWorld {
public:
    virtual ~hkDataWorld();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual hkDataClassImpl* findClass(const char* name); // +0x50
};

class hkDataClassImpl {
public:
    virtual ~hkDataClassImpl();
    virtual hkDataWorld* getWorld() const;         // +0x08
    virtual const char* getName() const;           // +0x10
    virtual int getVersion() const;                // +0x18
    virtual hkDataClassImpl* getParent() const;    // +0x20
    virtual void v5();
    virtual int getNumDeclaredMembers() const;     // +0x30
};

class hkDataClass {
public:
    hkDataClassImpl* m_impl;
    hkDataClass(hkDataClassImpl* impl) : m_impl(impl) {}
    void getAllDeclaredMemberInfo(hkArrayBase<hkDataClass_MemberInfo>& out) const;
};

class TagfileCollector {
public:
    hkUint8 m_pad0[0x38];
    hkArray<hkDataClass> m_classes; // +0x38
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_classMap; // +0x48

    void collectClass(const hkDataClass& klass);
};

void TagfileCollector::collectClass(const hkDataClass& klass) {
    if ((int)m_classMap.getWithDefault((hkUlong)klass.m_impl->getName(), (hkUlong)-1) != -1) {
        return;
    }

    if (klass.m_impl->getParent()) {
        hkDataClass parent(klass.m_impl->getParent());
        collectClass(parent);
    }

    m_classMap.insert((hkUlong)klass.m_impl->getName(), (hkUlong)m_classes.getSize());
    m_classes.pushBack(klass);

    hkArray<hkDataClass_MemberInfo, hkContainerTempAllocator> members;
    members.setSize(klass.m_impl->getNumDeclaredMembers());
    klass.getAllDeclaredMemberInfo(members);

    for (int i = 0; i < members.getSize(); ++i) {
        hkTypeManager::Type* term = members[i].m_type->findTerminal();
        if (term->m_subType == 6) {
            hkDataClass sub(klass.m_impl->getWorld()->findClass(hkTypeManager_Type_getTypeName(term)));
            collectClass(sub);
        }
    }
}
}   // namespace f4m_1417f2570

// @f4 0x1417f2790
// `anonymous namespace'::SeenObjects::callListenerAndCache   hkxmltagfilewriter.cpp:293
namespace f4m_1417f27a0 {
// src: Havok SDK (hkDataObject.h): identifies a data object
struct hkDataObject_Handle {
    hkDataObject_Handle() : p0(0), p1(0) {}
    bool operator==(const hkDataObject_Handle& o) const { return o.p0 == p0 && o.p1 == p1; }
    bool operator!=(const hkDataObject_Handle& o) const { return !(*this == o); }

    void* p0;
    void* p1;
};

class hkDataClassImpl;

class hkDataClass {
public:
    hkDataClass(hkDataClassImpl* impl) : m_impl(impl) {}

    hkDataClassImpl* m_impl;
};

// src: Havok SDK (hkDataObjectImpl.h)
class hkDataRefCounted {
public:
    virtual ~hkDataRefCounted() {}

    void addReference() const { ++m_count; }
    void removeReference() const
    {
        if (--m_count == 0)
            delete this;
    }
    void addExternalReference() const
    {
        ++m_externalCount;
        addReference();
    }
    void removeExternalReference() const
    {
        --m_externalCount;
        removeReference();
    }

    mutable uint16_t m_externalCount;
    uint16_t m_memSize;
    mutable int m_count;
};

class hkDataObjectImpl : public hkDataRefCounted {
public:
    virtual hkDataObject_Handle getHandle() const = 0;
    virtual hkDataClassImpl* getClass() const = 0;
};

class hkDataObject {
public:
    hkDataObject(hkDataObjectImpl* impl = 0) : m_impl(impl)
    {
        if (m_impl)
            m_impl->addExternalReference();
    }
    hkDataObject(const hkDataObject& o) : m_impl(o.m_impl)
    {
        if (m_impl)
            m_impl->addExternalReference();
    }
    ~hkDataObject()
    {
        if (m_impl)
            m_impl->removeExternalReference();
    }
    hkDataObject& operator=(const hkDataObject& o)
    {
        if (o.m_impl)
            o.m_impl->addExternalReference();
        if (m_impl)
            m_impl->removeExternalReference();
        m_impl = o.m_impl;
        return *this;
    }
    bool isNull() const { return m_impl == 0; }
    hkDataObject_Handle getHandle() const
    {
        hkDataObject_Handle h;
        return m_impl ? m_impl->getHandle() : h;
    }
    hkDataObjectImpl* getImplementation() const { return m_impl; }
    hkDataClass getClass() const { return m_impl->getClass(); }

    hkDataObjectImpl* m_impl;
};

namespace {

struct HandleOps;

// src: Havok SDK (hkMapBase<hkDataObject_Handle, int, HandleOps>), the members this function needs
class HandleIndexMap {
public:
    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

class SeenObjects;

}  // namespace

// src: Havok SDK (hkTagfileWriter::AddDataObjectListener): lets the caller replace objects as they are written
class AddDataObjectListener {
public:
    virtual ~AddDataObjectListener();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual hkDataObject addDataObjectCallback(const hkDataObject& object) = 0;
};

namespace {

// Collects every object reachable from the root, with its index, before the XML is written.
class SeenObjects {
public:
    hkDataObject callListenerAndCache(const hkDataObject& object);

    HandleIndexMap m_indexFromHandle;
    hkArray<hkDataObject_Handle> m_objects;
    AddDataObjectListener* m_listener;
    hkArray<hkDataObject> m_cachedObjects;
};

// Lets the listener replace an object; a replacement is kept alive in m_cachedObjects.
// src: PC_PDB_2019 0x1417f27a0
hkDataObject SeenObjects::callListenerAndCache(const hkDataObject& object)
{
    if (m_listener) {
        hkDataObject obj = m_listener->addDataObjectCallback(object);
        if (object.getHandle() != obj.getHandle()) {
            m_cachedObjects.expandOne() = obj;
            return obj;
        }
    }
    return object;
}

}  // namespace
}   // namespace f4m_1417f27a0

// @f4 0x1417f38a0
// `anonymous namespace'::SeenObjects::scanObjectMembers   hkxmltagfilewriter.cpp:231
namespace f4m_1417f38b0 {
class hkTypeManager {
public:
    struct Type {
        int m_subType;
        int m_pad4;
        Type* m_parent;

        Type* findTerminal();
    };
};

class hkDataRefCounted {
public:
    virtual ~hkDataRefCounted();
    hkUint16 m_externalCount;
    hkUint16 m_padA;
    int m_count;

    __forceinline void addExternalReference() {
        ++m_externalCount;
        ++m_count;
    }

    __forceinline void removeExternalReference() {
        --m_externalCount;
        if (--m_count == 0) {
            delete this;
        }
    }
};

class hkDataObjectImpl;

class hkDataArrayImpl : public hkDataRefCounted {
public:
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int getSize() const;
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual hkDataObjectImpl* asObject(int idx) const;
};

class hkDataObject_Value;

class hkDataObjectImpl : public hkDataRefCounted {
public:
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int getMemberIterator() const;
    virtual int isValid(int it) const;
    virtual int getNextMember(int it) const;
    virtual void v8();
    virtual void getMemberValue(hkDataObject_Value& out, int it) const;
    virtual hkDataArrayImpl* asArray(void* handle) const;
    virtual void v11();
    virtual void v12();
    virtual hkDataObjectImpl* asObject(void* handle) const;
};

class hkDataObject_Value {
public:
    hkDataObjectImpl* m_impl;
    void* m_handle;

    hkTypeManager::Type* getType() const;
};

class hkDataObject {
public:
    hkDataObjectImpl* m_impl;

    __forceinline hkDataObject(hkDataObjectImpl* impl) : m_impl(impl) {
        if (m_impl) {
            m_impl->addExternalReference();
        }
    }
    __forceinline ~hkDataObject() {
        if (m_impl) {
            m_impl->removeExternalReference();
        }
    }
};

class hkDataArray {
public:
    hkDataArrayImpl* m_impl;

    __forceinline hkDataArray(hkDataArrayImpl* impl) : m_impl(impl) {
        if (m_impl) {
            m_impl->addExternalReference();
        }
    }
    __forceinline ~hkDataArray() {
        if (m_impl) {
            m_impl->removeExternalReference();
        }
    }
};

extern "C" void SeenObjects_scanObject(void* self, const hkDataObject& obj);

struct XmlCollector {
    void collect(const hkDataObject& obj);
};

void XmlCollector::collect(const hkDataObject& obj) {
    for (int it = obj.m_impl->getMemberIterator();
         obj.m_impl->isValid(it);
         it = obj.m_impl->getNextMember(it))
    {
        hkDataObject_Value val;
        obj.m_impl->getMemberValue(val, it);
        hkTypeManager::Type* t = val.getType();
        if (t->findTerminal()->m_subType == 6) {
            switch (t->m_subType) {
                case 8:
                case 9: {
                    hkTypeManager::Type* elem = t->m_parent;
                    if (elem->m_subType == 7 && elem->m_parent->m_subType == 6) {
                        hkDataArray arr(val.m_impl->asArray(val.m_handle));
                        int n = arr.m_impl->getSize();
                        for (int i = 0; i < n; ++i) {
                            hkDataObject elemObj(arr.m_impl->asObject(i));
                            SeenObjects_scanObject(this, elemObj);
                        }
                    } else if (elem->m_subType == 6) {
                        hkDataArray arr(val.m_impl->asArray(val.m_handle));
                        int n = arr.m_impl->getSize();
                        for (int i = 0; i < n; ++i) {
                            hkDataObject elemObj(arr.m_impl->asObject(i));
                            collect(elemObj);
                        }
                    }
                    break;
                }
                case 7: {
                    hkDataObject subObj(val.m_impl->asObject(val.m_handle));
                    SeenObjects_scanObject(this, subObj);
                    break;
                }
                case 6: {
                    hkDataObject subObj(val.m_impl->asObject(val.m_handle));
                    collect(subObj);
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_1417f38b0

// @f4 0x1417f3ea0
// `anonymous namespace'::Context::writeClass   hkxmltagfilewriter.cpp:392
namespace f4m_1417f3eb0 {
struct Type {
  int subType;
  Type *parent;
  int tupleSize;
  bool isVector() const {
    return parent->subType == 3 && (tupleSize == 4 || tupleSize == 8 ||
                                    tupleSize == 12 || tupleSize == 16);
  }
  int hkTypeManager_Type_getTupleSize();
  Type *hkTypeManager_Type_findTerminal();
  const char *hkTypeManager_Type_getTypeName();
};
extern const char *nameFromType(Type *);
struct MemberInfo {
  const char *name;
  void *owner;
  Type *type;
  const void *value;
  MemberInfo() : name(0), owner(0), type(0), value(0) {}
};
class hkDataClass {
public:
  struct Impl {
    virtual ~Impl();
    virtual void removeReference();
    virtual const char *getName() const;
    virtual int getVersion() const;
    virtual Impl *getParent() const;
    virtual void getWorld() const;
    virtual int getNumDeclaredMembers() const;
  } *impl;
  void hkDataClass_getAllDeclaredMemberInfo(hkArrayBase<MemberInfo> &) const;
};
struct Indenter {
  hkArray<char> text;
  int spaces;
  void Indenter_push();
  void pop() {
    text[text.getSize() - spaces] = 0;
    text.setSize(text.getSize() - spaces);
  }
};
extern const char DAT_142dc9e60[], DAT_142dc9eb4[], DAT_142dc9eb8[];
void Context_writeClass(Indenter &indent, const hkDataClass &klass,
                   hkOstream &stream) {
  klass.impl->getVersion();
  int version = klass.impl->getVersion();
  const char *name = klass.impl->getName();
  stream.printf("%s<class name=\"%s\" version=\"%i\"", indent.text.begin(),
                name, version);
  if (klass.impl->getParent())
    stream.printf(" parent=\"%s\"", klass.impl->getParent()->getName());
  stream.printf(DAT_142dc9e60);
  indent.Indenter_push();
  hkArray<MemberInfo, hkContainerTempAllocator> members;
  members.setSize(klass.impl->getNumDeclaredMembers());
  klass.hkDataClass_getAllDeclaredMemberInfo(members);
  for (int i = 0; i < members.getSize(); ++i) {
    const MemberInfo &member = members[i];
    Type *type = member.type;
    hkBool array = false;
    int count = 0;
    if (type->subType == 8) {
      array = true;
      type = type->parent;
    } else if (type->subType == 9 && !type->isVector()) {
      count = type->hkTypeManager_Type_getTupleSize();
      type = type->parent;
    }
    const char *prefix = indent.text.begin();
    const char *name = nameFromType(type);
    stream.printf("%s<member name=\"%s\" type=\"%s\"", prefix, member.name,
                  name);
    if (array)
      stream.printf(" array=\"true\"");
    if (count)
      stream.printf(" count=\"%i\"", count);
    Type *terminal = type->hkTypeManager_Type_findTerminal();
    if (terminal->subType == 6)
      stream.printf(" class=\"%s\"", terminal->hkTypeManager_Type_getTypeName());
    stream.printf(DAT_142dc9eb4);
  }
  indent.pop();
  stream.printf(DAT_142dc9eb8, indent.text.begin());
}
}   // namespace f4m_1417f3eb0

// @f4 0x1417f41d0
// `anonymous namespace'::Context::writeFile   hkxmltagfilewriter.cpp:684
namespace f4m_1417f41e0 {
class hkDataWorld;

struct hkDataObject_Handle
{
    void* uiUnknown00; // meaning unknown
    void* uiUnknown08; // meaning unknown
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();
    // @f4-second-body 0x141504b20
    void removeReference() const
    {
        if (--uiUnknown0C == 0)
        {
            delete this;
        }
    }

    // @f4-second-body 0x141504b00
    void removeExternalReference() const
    {
        --uiUnknown08;
        removeReference();
    }

    mutable hkUint16 uiUnknown08; // meaning unknown
    mutable int uiUnknown0C; // meaning unknown
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
    virtual hkDataWorld* UnknownVirtual08() const;
    virtual const char* getName() const;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual hkDataObject_Handle getHandle() const;
    virtual const hkDataClassImpl* getClass() const;
};

class hkDataClass
{
public:
    hkDataClassImpl* m_impl;
};

class hkDataObject
{
public:
    ~hkDataObject()
    {
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
    }

    // @f4-second-body 0x1415046e0
    const hkDataObject_Handle getHandle() const
    {
        const hkDataObject_Handle empty = { 0, 0 };
        return m_impl ? m_impl->getHandle() : empty;
    }

    hkDataObjectImpl* m_impl;
};

class hkDataWorld : public hkBaseObject
{
public:
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual hkDataObject findObject(const hkDataObject_Handle& handle) const;
};

class hkContentPredicate
{
public:
    enum PredicateIdEnum {};

    static hkContentPredicate* findPredicate(hkEnum<PredicateIdEnum, hkUint16> id);

    hkEnum<PredicateIdEnum, hkUint16> uiUnknown00; // meaning unknown

    const char* uiUnknown08; // meaning unknown
};

class hkTagfileWriter
{
public:
    class AddDataObjectListener;
    struct Options
    {
        hkBool uiUnknown00; // meaning unknown
        hkBool uiUnknown01; // meaning unknown
        hkArray<hkEnum<hkContentPredicate::PredicateIdEnum, hkUint16>> uiUnknown08; // meaning unknown
    };
};

struct hkStringMapOperations {};

template <typename Operations, typename Allocator>
class hkCachedHashMap
{
    void* uiUnknown00; // meaning unknown
    int uiUnknown08; // meaning unknown
    int uiUnknown0C; // meaning unknown
    Operations uiUnknown10; // meaning unknown
};

namespace
{
    struct HandleOps;

    struct Indenter
    {
        void push();
        // @f4-second-body 0x1417f31d0
        void pop()
        {
            m_buf[m_buf.getSize() - uiUnknown10] = 0;
            m_buf.setSize(m_buf.getSize() - uiUnknown10);
        }

        hkArray<char> m_buf; // meaning unknown
        int uiUnknown10; // meaning unknown
        char uiUnknown14; // meaning unknown
    };

    struct SeenObjects
    {
        hkMap<hkDataObject_Handle, int, HandleOps> uiUnknown00; // meaning unknown
        hkArray<hkDataObject_Handle> uiUnknown10; // meaning unknown
        hkTagfileWriter::AddDataObjectListener* uiUnknown20; // meaning unknown
        hkArray<hkDataObject> uiUnknown28; // meaning unknown
        hkArray<hkDataClass> uiUnknown38; // meaning unknown
        hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> uiUnknown48; // meaning unknown
    };

    class Context : public Indenter
    {
    public:
        void writeClass(const hkDataClass& klass, hkOstream& os);
        void writeObjectMembers(const hkDataObject& obj, hkOstream& os);
        void writeFile(const hkDataObject& topObj, hkStreamWriter* stream);

        SeenObjects uiUnknown18; // meaning unknown
        const hkTagfileWriter::Options* uiUnknown78; // meaning unknown
    };
}

// src: PC_PDB_2019 0x1417f41e0
void Context::writeFile(const hkDataObject& topObj, hkStreamWriter* stream)
{
    hkOstream os(stream);
    os.printf("<?xml version=\"1.0\" encoding=\"ascii\"?>");
    os.printf("\n<hktagfile version=\"%d\" sdkversion=\"%s\" maxpredicate=\"%d\" predicates=\"", 2, "hk_2014.1.0-r1", 21);
    for (const hkEnum<hkContentPredicate::PredicateIdEnum, hkUint16>* it = uiUnknown78->uiUnknown08.begin();
         it != uiUnknown78->uiUnknown08.end(); ++it)
    {
        os.printf("%d%s", int(*it), (it + 1 != uiUnknown78->uiUnknown08.end()) ? "," : "");
    }
    os.printf("\">\n");
    os.printf("<!-- ");
    for (const hkEnum<hkContentPredicate::PredicateIdEnum, hkUint16>* it = uiUnknown78->uiUnknown08.begin();
         it != uiUnknown78->uiUnknown08.end(); ++it)
    {
        os.printf("%s, ", hkContentPredicate::findPredicate(*it)->uiUnknown08);
    }
    os.printf("-->\n");

    push();
    for (int i = 0; i < uiUnknown18.uiUnknown38.getSize(); ++i)
    {
        writeClass(uiUnknown18.uiUnknown38[i], os);
    }

    hkDataWorld* world = topObj.m_impl->getClass()->UnknownVirtual08();
    for (int i = 1; i < uiUnknown18.uiUnknown10.getSize(); ++i)
    {
        hkDataObject obj = world->findObject(uiUnknown18.uiUnknown10[i]);
        const hkDataObject_Handle handle = obj.getHandle();
        struct ImplWrap { hkDataObjectImpl* p; } impl = { obj.m_impl };
        const int id = uiUnknown18.uiUnknown00.getWithDefault(handle, -1);
        const char* const className = impl.p->getClass()->getName();
        os.printf("\n%s<object id=\"#%04i\" type=\"%s\">", m_buf.begin(), id, className);
        writeObjectMembers(obj, os);
        os.printf("\n%s</object>", m_buf.begin());
    }
    pop();
    os.printf("\n</hktagfile>\n");
}
}   // namespace f4m_1417f41e0

// @f4 0x1417f4530
// `anonymous namespace'::Context::writeFloat   hkxmltagfilewriter.cpp:457
namespace f4m_1417f4540 {
class hkFloatParseUtil { public: static void calcFloatTextWithPoint(float,hkStringBuf&); };
struct XmlWriterOptions { bool verbose,writeFloatsAsHex; };
class Context { public: void writeFloat(hkOstream&,float); };
// src: PC_PDB_2019 0x1417f4540
void Context::writeFloat(hkOstream& os,float r) {
    hkStringBuf s;
    const XmlWriterOptions*const* options=reinterpret_cast<const XmlWriterOptions*const*>(reinterpret_cast<const char*>(this)+0x78);
    if ((*options)->writeFloatsAsHex) {
        unsigned bits;
        memcpy(&bits,&r,sizeof(bits));
        s.printf("x%08x",bits);
        if ((*options)->verbose) {
            hkStringBuf b;
            hkFloatParseUtil::calcFloatTextWithPoint(r,b);
            s.append(" <!-- ");
            s.append(b.cString());
            s.append(" -->");
        }
    } else hkFloatParseUtil::calcFloatTextWithPoint(r,s);
    os.write(s.cString(),s.getLength());
}
}   // namespace f4m_1417f4540

// @f4 0x1417f4780
// `anonymous namespace'::Context::writeObjectMembers   hkxmltagfilewriter.cpp:632
namespace f4m_1417f4790 {
class hkTypeManager {
public:
    struct Type {
        int m_subType;      // +0x00
        int m_pad4;
        Type* m_parent;     // +0x08
        int m_extra;        // +0x10
    };
};

class hkDataArrayImpl {
public:
    virtual ~hkDataArrayImpl();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int getSize() const; // +0x28

    hkUint16 m_externalCount; // +0x08
    hkUint16 m_padA;
    int m_count;              // +0x0c

    void addReference() { ++m_externalCount; ++m_count; }
    void removeReference() {
        --m_externalCount;
        if (--m_count == 0) {
            delete this;
        }
    }
};

class hkDataArray {
public:
    hkDataArrayImpl* m_impl;
    hkDataArray(hkDataArrayImpl* impl) : m_impl(impl) {
        if (m_impl) {
            m_impl->addReference();
        }
    }
    ~hkDataArray() {
        if (m_impl) {
            m_impl->removeReference();
        }
    }
    int getSize() const { return m_impl->getSize(); }
};

class hkDataObject_Value;

class hkDataObjectImpl {
public:
    virtual ~hkDataObjectImpl();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int getIterator() const;                  // +0x28
    virtual int isValid(int it) const;                // +0x30
    virtual int getNext(int it) const;                // +0x38
    virtual const char* getName(int it) const;        // +0x40
    virtual void getValue(hkDataObject_Value& out, int it) const; // +0x48
    virtual hkDataArrayImpl* asArray(void* handle) const; // +0x50
    virtual void* asObject(void* handle) const;       // +0x58
};

class hkDataObject {
public:
    hkDataObjectImpl* m_impl;
};

class hkDataObject_Value {
public:
    hkDataObjectImpl* m_impl;
    void* m_handle;

    hkTypeManager::Type* getType() const;
    hkDataArray asArray() const { return hkDataArray(m_impl->asArray(m_handle)); }
    void* asObject() const { return m_impl->asObject(m_handle); }
};

extern "C" void Indenter_push(void* writer);
extern "C" int worthPrinting(const hkDataObject_Value* val);
extern "C" const char* nameFromType(const hkTypeManager::Type* t);
extern "C" int hkTypeManager_Type_getTupleSize(const hkTypeManager::Type* t);
extern "C" void Context_writeValue(void* writer, const hkDataObject_Value* val, hkOstream* os);

class XmlWriter {
public:
    hkArray<char> m_indent; // +0x00
    int m_indentStep;       // +0x10

    void writeObjectFields(const hkDataObject& obj, hkOstream& os);
};

void XmlWriter::writeObjectFields(const hkDataObject& obj, hkOstream& os) {
    Indenter_push(this);

    int it = obj.m_impl->getIterator();
    while (obj.m_impl->isValid(it)) {
        hkDataObject_Value val;
        obj.m_impl->getValue(val, it);
        hkTypeManager::Type* type = val.getType();
        if (worthPrinting(&val)) {
            int subType = type->m_subType;
            bool isArrayOrTuple = (subType == 8) || (subType == 9 && (type->m_parent->m_subType != 3 || ((type->m_extra - 4) & 0xfffffff3) != 0));
            if (isArrayOrTuple) {
                const char* tagName = (subType == 9) ? "tuple" : "array";
                int size = (subType == 9) ? hkTypeManager_Type_getTupleSize(type) : val.asArray().getSize();
                const char* fieldName = obj.m_impl->getName(it);
                os.printf("\n%s<%s name=\"%s\" size=\"%i\">", m_indent.begin(), tagName, fieldName, size);
                Context_writeValue(this, &val, &os);
                os.printf("</%s>", tagName);
            } else {
                const char* tagName = nameFromType(type);
                if (type->m_subType == 5 && val.asObject() == 0) {
                    const char* fieldName = obj.m_impl->getName(it);
                    os.printf("\n%s<null name=\"%s\"/>", m_indent.begin(), fieldName);
                } else {
                    const char* fieldName = obj.m_impl->getName(it);
                    os.printf("\n%s<%s name=\"%s\">", m_indent.begin(), tagName, fieldName);
                    Context_writeValue(this, &val, &os);
                    os.printf("</%s>", tagName);
                }
            }
        }
        it = obj.m_impl->getNext(it);
    }

    m_indent[m_indent.getSize() - m_indentStep] = 0;
    m_indent.setSize(m_indent.getSize() - m_indentStep);
}
}   // namespace f4m_1417f4790

// @f4 0x1417f4a20
// `anonymous namespace'::Context::writeReals   hkxmltagfilewriter.cpp:487
namespace f4m_1417f4a30 {
class hkFloatParseUtil
{
public:
    static void calcFloatTextWithPoint(float value, hkStringBuf& text);
};

class hkTagfileWriter
{
public:
    class AddDataObjectListener;
    struct Options
    {
        hkBool m_useVerboseMode;
        hkBool m_writeFloatBits;
    };
};

struct hkDataObject_Handle;
class hkDataObject;
class hkDataClass;
struct hkStringMapOperations {};

template <typename Operations, typename Allocator>
class hkCachedHashMap
{
    struct Elem;
    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_operations;
};

namespace
{
    struct HandleOps;
    struct Context
    {
        void writeReals(hkOstream& os, const float* ra, int nreal);

        // Member names inferred from indentation, object collection, and class lookup.
        hkArray<char> m_indent;
        int m_indentStep;
        char m_indentChar;
        hkMap<hkDataObject_Handle, int, HandleOps> m_objectIndex;
        hkArray<hkDataObject_Handle> m_handles;
        hkTagfileWriter::AddDataObjectListener* m_listener;
        hkArray<hkDataObject> m_objects;
        hkArray<hkDataClass> m_classes;
        hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_classIndex;
        const hkTagfileWriter::Options* m_options;
    };
}

// src: PC_PDB_2019 0x1417f4a30
void Context::writeReals(hkOstream& os, const float* ra, int nreal)
{
    for (int i = 0; i < nreal; ++i)
    {
        if (i)
            os.printf(" ");

        float value = ra[i];
        hkStringBuf text;
        if (m_options->m_writeFloatBits)
        {
            text.printf("x%08x", reinterpret_cast<const hkUint32&>(value));
            if (m_options->m_useVerboseMode)
            {
                hkStringBuf comment;
                hkFloatParseUtil::calcFloatTextWithPoint(value, comment);
                text.append(" <!-- ");
                text.append(comment);
                text.append(" -->");
            }
        }
        else
        {
            hkFloatParseUtil::calcFloatTextWithPoint(value, text);
        }
        os.write(text.cString(), text.getLength());
    }
}
}   // namespace f4m_1417f4a30
