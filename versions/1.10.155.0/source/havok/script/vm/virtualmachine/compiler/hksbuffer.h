#pragma once
#include <new>
#include <string.h>
#include "havok/script/vm/virtualmachine/memoryutils.h"

namespace hkbInternal { struct lua_State; }
namespace hkbInternal { namespace hks { class HksCharacterBuffer; }}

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

template <class T, int SIZE>
class HksStaticVector {
public:
    typedef T * iterator;

    HksStaticVector(const HksStaticVector<T, SIZE> &);
    HksStaticVector(hkbInternal::lua_State *);
    HksStaticVector() : m_data(reinterpret_cast<T *>(m_dataStorage)), m_currentPosition(m_data - 1) {}

    HksStaticVector<T, SIZE> & operator=(const HksStaticVector<T, SIZE> & other) {
        if (this != &other) {
            if (other.m_currentPosition >= other.m_data)
                m_currentPosition = m_data + (other.m_currentPosition - other.m_data);
            else
                m_currentPosition = m_data - 1;
            memcpy(m_dataStorage, other.m_dataStorage, sizeof(m_dataStorage));
        }
        return *this;
    }

    unsigned int push(const T & value) {
        ++m_currentPosition;
        *m_currentPosition = value;
        return static_cast<unsigned int>(m_currentPosition - m_data);
    }

    int canPush() const { return m_currentPosition < m_data || static_cast<unsigned int>(m_currentPosition - m_data) < SIZE - 1; }
    T & getTop() const { return *m_currentPosition; }
    T & pop() { return *m_currentPosition--; }
    T * getNextPlace() const { return m_currentPosition + 1; }
    T & increment() { return *++m_currentPosition; }
    void decrement() { --m_currentPosition; }
    T & unsafeIndex(const unsigned int index) { return m_data[index]; }
    const T & unsafeIndex(const unsigned int index) const { return m_data[index]; }
    const T & operator[](const unsigned int index) const { return unsafeIndex(index); }
    unsigned int getSize() const { return static_cast<unsigned int>(m_currentPosition - m_data + 1); }
    void copyOut(T * out, const unsigned __int64 size) const { memcpy(out, m_data, size * sizeof(T)); }
    unsigned __int64 getStorageSize() const { return SIZE; }
    iterator getEndIterator() { return m_currentPosition; }
    iterator getStartIterator() { return m_data; }
protected:
    unsigned __int64 m_dataStorage[(SIZE * sizeof(T) + sizeof(unsigned __int64) - 1) / sizeof(unsigned __int64)];
    T * m_data;
    T * m_currentPosition;
};

// A list of blocks of SIZE elements, the first of them in the vector itself. KEEP blocks stay allocated when the vector shrinks.
template <class T, int SIZE, int KEEP>
class HksDynamicVector {
public:
    class Node {
    public:
        Node(Node * prev) : m_buffer(reinterpret_cast<T *>(m_bufferStorage)), m_nextNode(0), m_prevNode(prev) { prev->m_nextNode = this; }
        Node() : m_buffer(reinterpret_cast<T *>(m_bufferStorage)), m_nextNode(0), m_prevNode(0) {}
        unsigned __int64 m_bufferStorage[(SIZE * sizeof(T) + sizeof(unsigned __int64) - 1) / sizeof(unsigned __int64)];
        T * m_buffer;
        Node * m_nextNode;
        Node * m_prevNode;
    };

    class iterator {
        friend class HksDynamicVector<T, SIZE, KEEP>;
    public:
        T * getValue() const { return m_iterPos; }

        T * next() {
            if (!m_iterPos)
                return 0;
            if (m_iterPos == m_iterNode->m_buffer + (SIZE - 1)) {
                if (m_iterNode->m_nextNode) {
                    m_iterNode = m_iterNode->m_nextNode;
                    m_iterPos = m_iterNode->m_buffer;
                    ++m_index;
                } else {
                    m_iterPos = 0;
                    m_iterNode = 0;
                }
            } else {
                ++m_iterPos;
                ++m_index;
            }
            if (m_iterPos == m_container->m_bufferNextPlace) {
                m_iterPos = 0;
                m_iterNode = 0;
            }
            return m_iterPos;
        }

        T * prev() {
            if (!m_iterPos)
                return 0;
            if (m_iterPos == m_iterNode->m_buffer) {
                if (m_iterNode->m_prevNode) {
                    m_iterNode = m_iterNode->m_prevNode;
                    m_iterPos = m_iterNode->m_buffer + (SIZE - 1);
                    --m_index;
                } else {
                    m_iterNode = 0;
                    m_iterPos = 0;
                }
            } else {
                --m_iterPos;
                --m_index;
            }
            return m_iterPos;
        }

        unsigned int getIndex() const { return m_index; }
    protected:
        iterator(HksDynamicVector<T, SIZE, KEEP> * container, Node * node, T * pos, unsigned int index)
            : m_container(container), m_iterNode(node), m_iterPos(pos), m_index(index) {}
        HksDynamicVector<T, SIZE, KEEP> * m_container;
        Node * m_iterNode;
        T * m_iterPos;
        unsigned int m_index;
    };

    HksDynamicVector(hkbInternal::lua_State * state)
        : m_state(state), m_stackNode(), m_bufferNextPlace(0), m_size(0), m_storageSize(0) {
        m_bufferCurrentPlace = 0;
        m_firstNode = &m_stackNode;
        m_currentNode = &m_stackNode;
        m_bufferNextPlace = m_firstNode->m_buffer;
        m_storageSize = SIZE;
    }

    ~HksDynamicVector() {
        Node * node = m_firstNode->m_nextNode;
        while (node) {
            Node * next = node->m_nextNode;
            freeMemoryNoHeader(m_state, node, sizeof(Node), Alloc_Dynamic_Buffer);
            node = next;
        }
    }

    void operator=(const HksDynamicVector<T, SIZE, KEEP> &);

    unsigned int push(const T & value) {
        *m_bufferNextPlace = value;
        increment();
        return m_size - 1;
    }

    T & getTop() const { return *m_bufferCurrentPlace; }
    T & getBottom() const { return *m_firstNode->m_buffer; }

    T & pop() {
        T & top = *m_bufferCurrentPlace;
        decrement();
        return top;
    }

    T * getNextPlace() const { return m_bufferNextPlace; }

    void reset() {
        unsigned int kept = 0;
        unsigned int index = 0;
        Node * node = m_firstNode;
        while (node) {
            Node * current = node;
            node = node->m_nextNode;
            if (index == KEEP - 1) {
                current->m_nextNode = 0;
                kept = index + 1;
            } else if (index >= KEEP) {
                freeMemoryNoHeader(m_state, current, sizeof(Node), Alloc_Dynamic_Buffer);
            } else {
                ++kept;
            }
            ++index;
        }
        m_currentNode = &m_stackNode;
        m_size = 0;
        m_bufferNextPlace = m_currentNode->m_buffer;
        m_bufferCurrentPlace = 0;
        m_storageSize = kept * SIZE;
    }

    T & increment() {
        T * place = m_bufferNextPlace;
        m_bufferCurrentPlace = place;
        m_bufferNextPlace = place + 1;
        if (m_bufferNextPlace >= m_currentNode->m_buffer + SIZE) {
            if (m_currentNode->m_nextNode)
                m_currentNode = m_currentNode->m_nextNode;
            else
                allocNewNode();
            m_bufferNextPlace = m_currentNode->m_buffer;
        }
        ++m_size;
        return *place;
    }

    void destructDecrement() {
        m_bufferCurrentPlace->~T();
        decrement();
    }

    void decrement() {
        if (m_bufferCurrentPlace > m_currentNode->m_buffer && m_bufferCurrentPlace < m_currentNode->m_buffer + SIZE) {
            --m_bufferCurrentPlace;
            --m_bufferNextPlace;
        } else if (m_bufferCurrentPlace == m_currentNode->m_buffer) {
            if (m_currentNode->m_prevNode)
                m_bufferCurrentPlace = m_currentNode->m_prevNode->m_buffer + (SIZE - 1);
            else
                m_bufferCurrentPlace = 0;
            --m_bufferNextPlace;
        } else {
            Node * prev = m_currentNode->m_prevNode;
            if (prev && prev->m_buffer + (SIZE - 1) == m_bufferCurrentPlace) {
                --m_bufferCurrentPlace;
                m_bufferNextPlace = prev->m_buffer + (SIZE - 1);
                Node * node = m_currentNode;
                for (unsigned int i = 0; node && i < KEEP; ++i)
                    node = node->m_nextNode;
                if (node) {
                    node->m_prevNode->m_nextNode = 0;
                    freeMemoryNoHeader(m_state, node, sizeof(Node), Alloc_Dynamic_Buffer);
                    m_storageSize -= SIZE;
                }
                m_currentNode = m_currentNode->m_prevNode;
            }
        }
        --m_size;
    }

    T & unsafeIndex(const unsigned int index) const {
        const unsigned int nodeIndex = index / SIZE;
        const unsigned int place = index % SIZE;
        if (m_size / SIZE == nodeIndex)
            return m_currentNode->m_buffer[place];
        Node * node = m_firstNode;
        for (unsigned int i = 0; i < nodeIndex; ++i)
            node = node->m_nextNode;
        return node->m_buffer[place];
    }

    T & operator[](const unsigned int index) const { return unsafeIndex(index); }
    unsigned int getSize() const { return m_size; }

    void copyOut(T * out, const unsigned __int64) {
        const unsigned int size = m_size;
        unsigned int copied = 0;
        Node * node = m_firstNode;
        while (size - copied > SIZE) {
            memcpy(out + copied, node->m_buffer, SIZE * sizeof(T));
            node = node->m_nextNode;
            copied += SIZE;
        }
        memcpy(out + copied, node->m_buffer, (size - copied) * sizeof(T));
    }

    unsigned __int64 getStorageSize() const { return m_storageSize; }
protected:
    __forceinline void allocNewNode() {
        Node * node = new (getMemoryNoHeader(m_state, sizeof(Node), Alloc_Dynamic_Buffer)) Node(m_currentNode);
        m_storageSize += SIZE;
        m_currentNode = node;
    }
public:
    iterator getEndIterator() {
        if (m_bufferCurrentPlace) {
            iterator end(this, m_currentNode, m_bufferNextPlace, m_size);
            end.prev();
            return end;
        }
        return iterator(this, 0, 0, 0);
    }

    iterator getStartIterator() {
        if (m_bufferCurrentPlace)
            return iterator(this, m_firstNode, m_firstNode->m_buffer, 0);
        return iterator(this, 0, 0, 0);
    }
protected:
    hkbInternal::lua_State * const m_state;
    Node m_stackNode;
    Node * m_firstNode;
    Node * m_currentNode;
    T * m_bufferCurrentPlace;
    T * m_bufferNextPlace;
    unsigned int m_size;
    unsigned int m_storageSize;
};

template <class T, int SIZE, int KEEP>
class HksDynamicDestructVector : public HksDynamicVector<T, SIZE, KEEP> {
public:
    HksDynamicDestructVector(hkbInternal::lua_State * state) : HksDynamicVector<T, SIZE, KEEP>(state) {}
    HksDynamicDestructVector();

    ~HksDynamicDestructVector() {
        for (typename HksDynamicVector<T, SIZE, KEEP>::iterator it = this->getStartIterator(); it.getValue(); it.next())
            it.getValue()->~T();
    }

    void reset();
};

}  // namespace hks

}  // namespace hkbInternal
