#pragma once
#include "havok/common/serialize/util/xml/hkxmlparser.h"

template <class T> class hkRefPtr;

template <class T>
class hkTree {
public:
    struct Node {
        // TODO operator new: DEPENDENT * operator new(DEPENDENT, DEPENDENT *)
        // TODO operator new: DEPENDENT * operator new(DEPENDENT)
        // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT *)
        // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT)
        // TODO operator new[]: DEPENDENT * operator new[](DEPENDENT, DEPENDENT *)
        // TODO operator delete[]: DEPENDENT operator delete[](DEPENDENT *, DEPENDENT *)
        // TODO Node: DEPENDENT Node(const T &)
        hkTree<hkRefPtr<hkXmlParser::Node> >::Node * m_firstChild;
        hkTree<hkRefPtr<hkXmlParser::Node> >::Node * m_nextSibling;
        hkTree<hkRefPtr<hkXmlParser::Node> >::Node * m_parent;
        T m_value;
    };
    typedef hkTree<hkRefPtr<hkXmlParser::Node> >::Node * Iter;
    // TODO operator new: DEPENDENT * operator new(DEPENDENT, DEPENDENT *)
    // TODO operator new: DEPENDENT * operator new(DEPENDENT)
    // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT *)
    // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT)
    // TODO operator new[]: DEPENDENT * operator new[](DEPENDENT, DEPENDENT *)
    // TODO operator delete[]: DEPENDENT operator delete[](DEPENDENT *, DEPENDENT *)
    // TODO hkTree: DEPENDENT hkTree()
    // TODO ~hkTree: DEPENDENT ~hkTree()
    // TODO clear: DEPENDENT clear()
    hkTree<hkRefPtr<hkXmlParser::Node> >::Node * appendSibling(hkTree<hkRefPtr<hkXmlParser::Node> >::Node *, const T &);
    hkTree<hkRefPtr<hkXmlParser::Node> >::Node * appendChild(hkTree<hkRefPtr<hkXmlParser::Node> >::Node *, const T &);
    // TODO remove: DEPENDENT remove(hkTree<hkRefPtr<hkXmlParser::Node> >::Node *)
    // TODO setValue: DEPENDENT setValue(hkTree<hkRefPtr<hkXmlParser::Node> >::Node *, const T &)
    T & getValue(hkTree<hkRefPtr<hkXmlParser::Node> >::Node *) const;
    // TODO getDepth: DEPENDENT getDepth(hkTree<hkRefPtr<hkXmlParser::Node> >::Node *)
    // TODO getNumChildren: DEPENDENT getNumChildren(hkTree<hkRefPtr<hkXmlParser::Node> >::Node *)
    hkTree<hkRefPtr<hkXmlParser::Node> >::Node * iterGetFirst() const;
    hkTree<hkRefPtr<hkXmlParser::Node> >::Node * iterNext(hkTree<hkRefPtr<hkXmlParser::Node> >::Node *) const;
    hkTree<hkRefPtr<hkXmlParser::Node> >::Node * iterParent(hkTree<hkRefPtr<hkXmlParser::Node> >::Node *) const;
    hkTree<hkRefPtr<hkXmlParser::Node> >::Node * iterChildren(hkTree<hkRefPtr<hkXmlParser::Node> >::Node *) const;
    hkTree<hkRefPtr<hkXmlParser::Node> >::Node * iterNextPreOrder(hkTree<hkRefPtr<hkXmlParser::Node> >::Node *) const;
    hkTree<hkRefPtr<hkXmlParser::Node> >::Node * iterNextPreOrderSkippingChildren(hkTree<hkRefPtr<hkXmlParser::Node> >::Node *) const;
private:
    hkTree<hkRefPtr<hkXmlParser::Node> >::Node * m_root;
};
