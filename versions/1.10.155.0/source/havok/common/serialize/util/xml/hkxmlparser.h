#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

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
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Attribute);
        hkStringPtr name;
        hkStringPtr value;
    };
    struct StartElement;
    struct EndElement;
    struct Characters;
    struct Node : public hkReferencedObject {
        HK_DECLARE_CLASS_ALLOCATOR(Node);
        Node(NodeType nodeType) : type(nodeType) {}
        StartElement *asStart();
        EndElement *asEnd();
        Characters *asCharacters();
        NodeType type;
    };
    struct StartElement : public Node {
        HK_DECLARE_CLASS_ALLOCATOR(StartElement);
        StartElement(const char *elementName) : Node(START_ELEMENT), name(elementName) {}
        const char *getAttribute(const char *, const char *) const;
        hkStringPtr name;
        hkArray<Attribute, hkContainerHeapAllocator> attributes;
    };
    struct EndElement : public Node {
        HK_DECLARE_CLASS_ALLOCATOR(EndElement);
        EndElement(const char *elementName) : Node(END_ELEMENT), name(elementName) {}
        hkStringPtr name;
    };
    struct Characters : public Node {
        HK_DECLARE_CLASS_ALLOCATOR(Characters);
        Characters(const char *characters, int length) : Node(CHARACTERS), text(characters, length) {}
        Characters(const char *);
        hkResult canonicalize(const char *);
        hkStringPtr text;
    };
    typedef hkTree<hkRefPtr<Node> > Tree;
    virtual hkResult nextNode(Node **, hkStreamReader *);
    virtual void putBack(Node *);
    virtual hkResult expandNode(StartElement *, hkTree<hkRefPtr<Node> > &, hkStreamReader *);
    HK_DECLARE_CLASS_ALLOCATOR(hkXmlParser);
    hkXmlParser();
    virtual ~hkXmlParser();
    hkResult parse(hkTree<hkRefPtr<Node> > &, hkStreamReader *);
    static int translateEntities(char *, const char *);
    static int canonicalize(char *, const char *, const char *);
    const char *getLastError() const;
protected:
    hkArray<Node *, hkContainerHeapAllocator> m_pendingNodes;
    hkStringPtr m_lastError;
};
