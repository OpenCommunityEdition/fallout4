#pragma once

class BSSpinLock;

template <class T>
class NiTAbstractPoolAllocator {
public:
    class AllocNode {
        // TODO m_pkData: its type differs between instantiations, such as ?
    public:
        NiTAbstractPoolAllocator<unsigned __int64>::AllocNode * m_pkNext;
        T m_element;
    };
    static void _SDMShutdown();
    static void SetBlockSize(unsigned int);
    static void EnsureFreeMem();
    static void CreateFreeMem();
    static void Lock();
    static void Unlock();
protected:
    static typename NiTAbstractPoolAllocator<T>::AllocNode * ms_pkBlockHeader;
    static typename NiTAbstractPoolAllocator<T>::AllocNode * ms_pkFreeMem;
    static unsigned int ms_uiBlockSize;
    static BSSpinLock ms_kSpinLock;
};
