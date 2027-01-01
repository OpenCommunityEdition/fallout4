template <class TKEY, class TVAL>
inline NiTPointerMap<TKEY, TVAL>::NiTPointerMap(unsigned int uiHashSize) : NiTMapBase<NiTPointerAllocator<size_t>, TKEY, TVAL>(uiHashSize) {}

template <class TKEY, class TVAL>
inline NiTPointerMap<TKEY, TVAL>::~NiTPointerMap() {
    this->RemoveAll();
}

template <class TKEY, class TVAL>
inline NiTMapItem<TKEY, TVAL> *NiTPointerMap<TKEY, TVAL>::NewItem() {
    return (NiTMapItem<TKEY, TVAL> *)this->m_kAllocator.Allocate();
}

template <class TKEY, class TVAL>
inline void NiTPointerMap<TKEY, TVAL>::DeleteItem(NiTMapItem<TKEY, TVAL> *pkItem) {
    pkItem->m_val = 0;
    this->m_kAllocator.Deallocate(pkItem);
}
