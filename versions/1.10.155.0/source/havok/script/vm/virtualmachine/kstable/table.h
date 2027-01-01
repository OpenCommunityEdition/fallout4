#pragma once
#include "havok/havokenums.h"
#include "havok/script/vm/virtualmachine/memory/memorychunk.h"
#include "havok/script/vm/virtualmachine/vm-types.h"

namespace hkbInternal { struct lua_State; }
namespace hkbInternal { namespace hks { class InternString; struct HashTable; struct Metatable; }}

namespace hkbInternal {

namespace hks {

struct HashTable : public hkbInternal::hks::ChunkHeader {
    class Node {
        friend struct HashTable;
    public:
        bool isValidNode() const { return getValType() != hkbInternal::TNIL; }
        hkbInternal::HksObjectType getKeyTypeOfValidNode() const { return getKeyType(); }
        hkbInternal::HksObjectType getValTypeOfValidNode() const { return getValType(); }
        hkbInternal::HksObject getKeyOfValidNode() const { return get_key(); }
        hkbInternal::HksObject getValueOfValidNode() const { return get_value(); }
    private:
        bool compareKey(const hkbInternal::HksObject) const;
        hkbInternal::HksObject getKeyAsObject() const { return m_key; }
        float getKeyNumber() const { return RegNumber(m_key); }
        hkbInternal::hks::InternString * getKeyString() const { return RegString(m_key); }
        hkbInternal::HksObjectType getKeyType() const { return RegType(m_key); }
        hkbInternal::HksObjectType getValType() const { return RegType(m_value); }
        void setValue(const hkbInternal::HksObject value) { m_value = value; }
        void setValueObject(const hkbInternal::HksObject value) { m_value = MakeObject(value); }
        void setKey(const hkbInternal::HksObject key) { m_key = MakeObject(key); }
        hkbInternal::HksObject get_value() const { return m_value; }
        hkbInternal::HksObject get_key() const { return m_key; }
        hkbInternal::HksObject m_key;  // 0x0
        hkbInternal::HksObject m_value;  // 0x10
    };
    typedef unsigned int SlicedIntCount[25];
    static hkbInternal::hks::HashTable * Create(hkbInternal::lua_State *, unsigned int, unsigned int);
    unsigned int getArraySize() const { return m_arraySize; }
private:
    void insert(hkbInternal::lua_State *, const hkbInternal::HksObject *, const hkbInternal::HksObject *);
public:
    void insertString(hkbInternal::lua_State *, hkbInternal::hks::InternString *, const hkbInternal::HksObject *);
    void insertNumber(hkbInternal::lua_State *, const float, const hkbInternal::HksObject *);
    void insertInteger(hkbInternal::lua_State *, const int, const hkbInternal::HksObject *);
    hkbInternal::HksObject getByString(const hkbInternal::HksObject) const;
    hkbInternal::HksObject getByNumber(float) const;
    hkbInternal::HksObject getValue(const hkbInternal::HksObject *) const;
    void arrayInserts(hkbInternal::lua_State *, unsigned int, unsigned int, hkbInternal::HksObject *);
    unsigned int contiguousArraySize() const;
    void setArraySize(hkbInternal::lua_State *, unsigned int);
    hkbInternal::HksObject getNext(hkbInternal::HksObject *);
    void hksNext(hkbInternal::HksObject &, hkbInternal::HksObject &, hkbInternal::HksObject &) const;
    hkbInternal::HksObject getArrayValue(int) const;
    void * getArrayPart() const { return m_arrayPart; }
    unsigned int getHashSize() const { return m_mask + 1; }
    unsigned int getMask() const { return m_mask; }
    void setHashSize(unsigned int size) { m_mask = size - 1; }
    hkbInternal::hks::HashTable::Node * getHashPart() const { return m_hashPart; }
    hkbInternal::HksObject getArray(const unsigned int index) const { return m_arrayPart[index]; }
    hkbInternal::HksObjectType getArrayType(const unsigned int index) const { return RegType(m_arrayPart[index]); }
    static unsigned __int64 getHashPartBytes(unsigned int);
    bool isUsedForReffing(hkbInternal::lua_State *) const;
    void assertCanUseForReffing(hkbInternal::lua_State *) const;
    int prepareForReffing(hkbInternal::lua_State *);
protected:
    void setArrayCheckReffing(hkbInternal::lua_State *, const unsigned int index, const hkbInternal::HksObject value) { setArray(index, value); }
    void setArray(const unsigned int index, const hkbInternal::HksObject value) { m_arrayPart[index] = value; }
    hkbInternal::hks::HashTable::Node * findFreePlace();
    hkbInternal::hks::HashTable::Node * findKeyPosition(const hkbInternal::HksObject *) const;
    hkbInternal::hks::HashTable::Node * findKeyIntegerPosition(const int) const;
    hkbInternal::hks::HashTable::Node * findKeyStringPosition(hkbInternal::hks::InternString * const) const;
    hkbInternal::hks::HashTable::Node * insertNewKey(hkbInternal::lua_State *, const hkbInternal::HksObject *, const hkbInternal::HksObject *, int &);
    void doRehash(hkbInternal::lua_State *, const hkbInternal::HksObject *);
    void resize(hkbInternal::lua_State *, const unsigned int, const unsigned int);
    unsigned int countArrayKeys(unsigned int *);
    void countHashKeys(unsigned int *, unsigned int &, unsigned int &);
    unsigned int computeNewArraySize(unsigned int *, unsigned int &);
    void growArray(hkbInternal::lua_State *, const unsigned int);
    hkbInternal::HksObject getNextArray(hkbInternal::HksObject *) const;
    hkbInternal::HksObject getNextHash(hkbInternal::HksObject *) const;
    hkbInternal::HksObject searchTableForNext(hkbInternal::hks::HashTable::Node *, hkbInternal::HksObject *) const;
    hkbInternal::hks::HashTable::Node * hashPartAllocationToNodes(void *) const;
public:
    static void * hashNodesToAllocation(hkbInternal::hks::HashTable::Node *, unsigned int);
    unsigned int getVersion() const { return m_version; }
protected:

    // Three pointers of each node are before the hash part, in the opposite order: the chain, then the next and the previous node to visit.
    const Node * getNextNodeInChain(const Node * node) const { return *(reinterpret_cast<Node **>(m_hashPart) - (node - m_hashPart + 1)); }
    Node * getNextNodeInChain(Node * node) { return *(reinterpret_cast<Node **>(m_hashPart) - (node - m_hashPart + 1)); }
    void setNextNodeInChain(const Node * node, Node * next) { *(reinterpret_cast<Node **>(m_hashPart) - (node - m_hashPart + 1)) = next; }

    // The version is a shift register of 28 bits, above 4 bits that are zero.
    void incrementVersion() {
        unsigned int bit = ((m_version >> 4) ^ (m_version >> 6)) & 1;
        m_version = ((m_version >> 1) & 0x7ffffff0) | (bit << 31);
    }

    Node * getNextIterNode(const Node * node) const {
        return *(reinterpret_cast<Node **>(m_hashPart) - (getHashSize() + (node - m_hashPart)) - 1);
    }

    void setNextIterNode(const Node * node, Node * next) {
        *(reinterpret_cast<Node **>(m_hashPart) - (getHashSize() + (node - m_hashPart)) - 1) = next;
    }

    Node * getPrevIterNode(const Node * node) const {
        return *(reinterpret_cast<Node **>(m_hashPart) - (getHashSize() * 2 + (node - m_hashPart)) - 1);
    }

    void setPrevIterNode(const Node * node, Node * prev) {
        *(reinterpret_cast<Node **>(m_hashPart) - (getHashSize() * 2 + (node - m_hashPart)) - 1) = prev;
    }

public:
    void tableInsert(hkbInternal::lua_State *, const hkbInternal::HksObject *, const hkbInternal::HksObject *);
    void insertValueIntoArrayPart(hkbInternal::lua_State *, int, const hkbInternal::HksObject *);
    hkbInternal::HksObject getValueFromArrayPart(int);
    hkbInternal::hks::Metatable * m_meta;  // 0x10
protected:
    unsigned int m_version;  // 0x18
    unsigned int m_mask;  // 0x1c
    hkbInternal::hks::HashTable::Node * m_hashPart;  // 0x20
    hkbInternal::HksObject * m_arrayPart;  // 0x28
    unsigned int m_arraySize;  // 0x30
    hkbInternal::hks::HashTable::Node * m_freeNode;  // 0x38
    hkbInternal::hks::HashTable::Node * m_lastNode;  // 0x40
};

}  // namespace hks

}  // namespace hkbInternal
