#pragma once

namespace hkbInternal { struct lua_State; }
namespace hkbInternal { namespace hks { class HksCharacterBuffer; template <class T, int U, int V> class HksDynamicVector; template <class T, int U> class HksStaticVector; }}

namespace hkbInternal {

namespace hks {

class HksCharacterBuffer {
public:
    HksCharacterBuffer(hkbInternal::lua_State *, unsigned __int64);
    ~HksCharacterBuffer();
    void reset();
    int push(char);
    void pop();
    const char * getBuffer() const;
    unsigned __int64 getDataLen() const;
    void setDataLen(unsigned __int64);
    void replaceChar(char, char);
private:
    void operator=(const hkbInternal::hks::HksCharacterBuffer &);
protected:
    hkbInternal::lua_State * const m_state;  // 0x0
    char * m_buffer;  // 0x8
    unsigned __int64 m_bufferSize;  // 0x10
    unsigned __int64 m_dataLen;  // 0x18
};

template <class T, int U>
class HksStaticVector {
public:
    HksStaticVector(const hkbInternal::hks::HksStaticVector<T, U> &);
    HksStaticVector(hkbInternal::lua_State *);
    HksStaticVector();
    hkbInternal::hks::HksStaticVector<T, U> & operator=(const hkbInternal::hks::HksStaticVector<T, U> &);
    unsigned int push(const T &);
    int canPush() const;
    T & getTop() const;
    T & pop();
    T * getNextPlace() const;
    T & increment();
    void decrement();
    T & unsafeIndex(const unsigned int);
    const T & unsafeIndex(const unsigned int) const;
    const T & operator[](const unsigned int) const;
    unsigned int getSize() const;
    void copyOut(T *, const unsigned __int64) const;
    unsigned __int64 getStorageSize() const;
    typename hkbInternal::hks::HksStaticVector<T, U>::iterator getEndIterator();
    typename hkbInternal::hks::HksStaticVector<T, U>::iterator getStartIterator();
    // TODO m_dataStorage: its type differs between instantiations, such as unsigned __int64[2]
protected:
    T * m_data;
    T * m_currentPosition;
};

template <class T, int U, int V>
class HksDynamicVector {
public:
    class Node {
    public:
        typedef typename hkbInternal::hks::HksDynamicVector<T, U, V>::Node::<unnamed-type-static_assertion_failed_line_314> static_assertion_failed_line_314[1];
        Node(typename hkbInternal::hks::HksDynamicVector<T, U, V>::Node *);
        Node();
        // TODO m_bufferStorage: its type differs between instantiations, such as unsigned __int64[192]
        T * m_buffer;
        typename hkbInternal::hks::HksDynamicVector<T, U, V>::Node * m_nextNode;
        typename hkbInternal::hks::HksDynamicVector<T, U, V>::Node * m_prevNode;
    };
    class iterator {
    public:
        T * getValue() const;
        T * next();
        T * prev();
        unsigned int getIndex() const;
    protected:
        iterator(hkbInternal::hks::HksDynamicVector<T, U, V> *, typename hkbInternal::hks::HksDynamicVector<T, U, V>::Node *, T *, unsigned int);
        hkbInternal::hks::HksDynamicVector<T, U, V> * m_container;
        typename hkbInternal::hks::HksDynamicVector<T, U, V>::Node * m_iterNode;
        T * m_iterPos;
        unsigned int m_index;
    };
    HksDynamicVector(hkbInternal::lua_State *);
    ~HksDynamicVector();
    void operator=(const hkbInternal::hks::HksDynamicVector<T, U, V> &);
    unsigned int push(const T &);
    T & getTop() const;
    T & getBottom() const;
    T & pop();
    T * getNextPlace() const;
    void reset();
    T & increment();
    void destructDecrement();
    void decrement();
    T & unsafeIndex(const unsigned int) const;
    T & operator[](const unsigned int) const;
    unsigned int getSize() const;
    void copyOut(T *, const unsigned __int64);
    unsigned __int64 getStorageSize() const;
protected:
    void allocNewNode();
public:
    typename hkbInternal::hks::HksDynamicVector<T, U, V>::iterator getEndIterator();
    typename hkbInternal::hks::HksDynamicVector<T, U, V>::iterator getStartIterator();
protected:
    hkbInternal::lua_State * const m_state;
    typename hkbInternal::hks::HksDynamicVector<T, U, V>::Node m_stackNode;
    typename hkbInternal::hks::HksDynamicVector<T, U, V>::Node * m_firstNode;
    typename hkbInternal::hks::HksDynamicVector<T, U, V>::Node * m_currentNode;
    T * m_bufferCurrentPlace;
    T * m_bufferNextPlace;
    unsigned int m_size;
    unsigned int m_storageSize;
};

template <class T, int U, int V>
class HksDynamicDestructVector : public hkbInternal::hks::HksDynamicVector<T, U, V> {
public:
    HksDynamicDestructVector(hkbInternal::lua_State *);
    HksDynamicDestructVector();
    ~HksDynamicDestructVector();
    void reset();
};

}  // namespace hks

}  // namespace hkbInternal
