#pragma once

template <class T>
class NiTAbstractPoolAllocatorSingleThread {
public:
    class AllocNode {
        // TODO m_pkData: its type differs between instantiations, such as ?
    public:
        NiTAbstractPoolAllocatorSingleThread<unsigned __int64>::AllocNode * m_pkNext;
        T m_element;
    };
    // TODO _SDMShutdown: DEPENDENT _SDMShutdown()
    // TODO SetBlockSize: DEPENDENT SetBlockSize(DEPENDENT)
    // TODO EnsureFreeMem: DEPENDENT EnsureFreeMem()
    // TODO CreateFreeMem: DEPENDENT CreateFreeMem()
protected:
    static NiTAbstractPoolAllocatorSingleThread<unsigned __int64>::AllocNode * ms_pkBlockHeader;
    static NiTAbstractPoolAllocatorSingleThread<unsigned __int64>::AllocNode * ms_pkFreeMem;
    static DEPENDENT ms_uiBlockSize;
};
