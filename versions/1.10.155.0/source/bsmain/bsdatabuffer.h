#pragma once

class BSDataBufferHeapAllocator;
template <int T, class U> class BSTDataBuffer;

class BSDataBufferHeapAllocator {
public:
    static char * Allocate(unsigned int auiSize);
    static void Free(char * apMemory);
};

template <int T, class U>
class BSTDataBuffer {
public:
    enum SYSTEM_IDS {
        UNUSED = 255,
    };
    class Block {
    public:
        unsigned int QSize() const;
        unsigned char QID() const;
    private:
        Block(unsigned char aucID, unsigned int auiSize);
        Block();
        unsigned int uiSize : 24;
        unsigned int ucID : 8;
    };
    BSTDataBuffer(const BSTDataBuffer<T, BSDataBufferHeapAllocator> & auiSize);
    BSTDataBuffer(unsigned int auiSize);
    ~BSTDataBuffer();
    unsigned int QTotalSize() const;
    char * QStart() const;
    char * QEnd() const;
    bool SetSize(unsigned int auiSize);
    void SwapData(BSTDataBuffer<T, BSDataBufferHeapAllocator> &);
protected:
    void FreeBuffer();
private:
    void _AllocateBuffer(unsigned int auiSize);
    typename BSTDataBuffer<T, BSDataBufferHeapAllocator>::Block * _GetBlock(unsigned char aucID, unsigned int & arOffset) const;
    char * _AllocateBlock(unsigned char aucID, unsigned int auiSize);
    char * pBuffer;
    unsigned int uiSize;
};
