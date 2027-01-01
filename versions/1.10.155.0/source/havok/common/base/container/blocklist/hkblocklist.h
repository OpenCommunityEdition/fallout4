#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

template <class T, int N> class hkBlockList;

template <class T, int N>
class hkBlockList {
public:
    struct Block {
        void initialize();
        hkBlockList<unsigned int, 512>::Block *m_next;
        T m_data[126];
    };
    class BatchWriter {
    public:
        BatchWriter();
        void setToStartOfList(hkBlockList<T, N> *);
        void writeBatch(const T *, int);
        void finalize();
    protected:
        hkBlockList<unsigned int, 512>::Block *addBlockAtEnd(hkBlockList<unsigned int, 512>::Block *);
    public:
        hkPadSpu<hkBlockList<T, N> *> m_blockList;
        hkPadSpu<hkBlockList<unsigned int, 512>::Block *> m_currentBlock;
        hkPadSpu<int> m_currentElement;
        hkPadSpu<hkBlockList<unsigned int, 512>::Block *> m_prevBlock;
    };
    class BatchConsumer {
    public:
        BatchConsumer();
        ~BatchConsumer();
        void setToStartOfList(hkBlockList<T, N> *);
        void finalize();
        void setNumElements(int);
        int accessBatch(T *&);
        int getElements(T *&);
    protected:
        void removeBlockFromStart(hkBlockList<unsigned int, 512>::Block *, hkBlockList<unsigned int, 512>::Block *);
        hkPadSpu<hkBlockList<T, N> *> m_blockList;
        hkPadSpu<hkBlockList<unsigned int, 512>::Block *> m_currentBlock;
        hkPadSpu<int> m_currentElement;
        hkPadSpu<int> m_numElementsToRead;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkBlockList);
    hkBlockList();
protected:
    hkBlockList<unsigned int, 512>::Block *m_firstBlock;
    int m_numBlocks;
    int m_numTotalElements;
};
