#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/serialize/util/xml/hkxmlparser.h"

template <class T> class hkRefPtr;

template <class T>
class hkTree {
public:
    struct Node {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Node);
        Node(const T &);
        hkTree<hkRefPtr<hkXmlParser::Node> >::Node *m_firstChild;
        hkTree<hkRefPtr<hkXmlParser::Node> >::Node *m_nextSibling;
        hkTree<hkRefPtr<hkXmlParser::Node> >::Node *m_parent;
        T m_value;
    };
    typedef hkTree<hkRefPtr<hkXmlParser::Node> >::Node *Iter;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkTree);
    hkTree();
    ~hkTree();
    void clear();
    hkTree<hkRefPtr<hkXmlParser::Node> >::Node *appendSibling(hkTree<hkRefPtr<hkXmlParser::Node> >::Node *, const T &);
    hkTree<hkRefPtr<hkXmlParser::Node> >::Node *appendChild(hkTree<hkRefPtr<hkXmlParser::Node> >::Node *, const T &);
    void remove(hkTree<hkRefPtr<hkXmlParser::Node> >::Node *);
    void setValue(hkTree<hkRefPtr<hkXmlParser::Node> >::Node *, const T &);
    T &getValue(hkTree<hkRefPtr<hkXmlParser::Node> >::Node *) const;
    int getDepth(hkTree<hkRefPtr<hkXmlParser::Node> >::Node *) const;
    int getNumChildren(hkTree<hkRefPtr<hkXmlParser::Node> >::Node *) const;
    hkTree<hkRefPtr<hkXmlParser::Node> >::Node *iterGetFirst() const;
    hkTree<hkRefPtr<hkXmlParser::Node> >::Node *iterNext(hkTree<hkRefPtr<hkXmlParser::Node> >::Node *) const;
    hkTree<hkRefPtr<hkXmlParser::Node> >::Node *iterParent(hkTree<hkRefPtr<hkXmlParser::Node> >::Node *) const;
    hkTree<hkRefPtr<hkXmlParser::Node> >::Node *iterChildren(hkTree<hkRefPtr<hkXmlParser::Node> >::Node *) const;
    hkTree<hkRefPtr<hkXmlParser::Node> >::Node *iterNextPreOrder(hkTree<hkRefPtr<hkXmlParser::Node> >::Node *) const;
    hkTree<hkRefPtr<hkXmlParser::Node> >::Node *iterNextPreOrderSkippingChildren(hkTree<hkRefPtr<hkXmlParser::Node> >::Node *) const;
private:
    hkTree<hkRefPtr<hkXmlParser::Node> >::Node *m_root;
};
