#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkStreamReader;
struct hkContainerHeapAllocator;
struct hkResult;
template <class T> class hkRefPtr;
template <class T> class hkTree;

class hkXmlParser : public hkReferencedObject {
public:
    enum NodeType {
        INVALID,
        START_ELEMENT,
        END_ELEMENT,
        CHARACTERS,
        MAX_ID,
    };
    struct Attribute {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkStringPtr name;  // 0x0
        hkStringPtr value;  // 0x8
    };
    struct Node : public hkReferencedObject {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Node(hkXmlParser::NodeType);
        hkXmlParser::StartElement * asStart();
        hkXmlParser::EndElement * asEnd();
        hkXmlParser::Characters * asCharacters();
        hkXmlParser::NodeType type;  // 0x10
    };
    struct StartElement : public hkXmlParser::Node {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        StartElement(const char *);
        const char * getAttribute(const char *, const char *) const;
        hkStringPtr name;  // 0x18
        hkArray<hkXmlParser::Attribute, hkContainerHeapAllocator> attributes;  // 0x20
    };
    struct EndElement : public hkXmlParser::Node {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        EndElement(const char *);
        hkStringPtr name;  // 0x18
    };
    struct Characters : public hkXmlParser::Node {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Characters(const char *, int);
        Characters(const char *);
        hkResult canonicalize(const char *);
        hkStringPtr text;  // 0x18
    };
    typedef hkTree<hkRefPtr<hkXmlParser::Node> > Tree;
    virtual hkResult nextNode(hkXmlParser::Node **, hkStreamReader *);
    virtual void putBack(hkXmlParser::Node *);
    virtual hkResult expandNode(hkXmlParser::StartElement *, hkTree<hkRefPtr<hkXmlParser::Node> > &, hkStreamReader *);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkXmlParser();
    virtual ~hkXmlParser();
    hkResult parse(hkTree<hkRefPtr<hkXmlParser::Node> > &, hkStreamReader *);
    static int translateEntities(char *, const char *);
    static int canonicalize(char *, const char *, const char *);
    const char * getLastError() const;
protected:
    hkArray<hkXmlParser::Node *, hkContainerHeapAllocator> m_pendingNodes;  // 0x10
    hkStringPtr m_lastError;  // 0x20
};
