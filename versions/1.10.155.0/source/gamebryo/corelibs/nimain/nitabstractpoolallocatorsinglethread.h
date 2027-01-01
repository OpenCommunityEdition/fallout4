#pragma once

// Nodes of one size from blocks of ms_uiBlockSize of them.
template <class T>
class NiTAbstractPoolAllocatorSingleThread {
public:
    class AllocNode {
        void *m_pkData; // the block, in its first node

    public:
        AllocNode *m_pkNext;
        T m_element;
    };

    static void _SDMShutdown();
    static void SetBlockSize(unsigned int uiBlockSize);
    static void EnsureFreeMem();
    static void CreateFreeMem();

protected:
    static AllocNode *ms_pkBlockHeader;
    static AllocNode *ms_pkFreeMem;
    static unsigned int ms_uiBlockSize;
};
