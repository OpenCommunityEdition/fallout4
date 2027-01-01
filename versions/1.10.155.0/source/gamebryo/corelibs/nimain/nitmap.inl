template <class TKEY, class TVAL>
inline NiTMap<TKEY, TVAL>::NiTMap(unsigned int uiHashSize) : NiTMapBase<DFALL<NiTMapItem<TKEY, TVAL> >, TKEY, TVAL>(uiHashSize) {}

template <class TKEY, class TVAL>
inline NiTMap<TKEY, TVAL>::~NiTMap() {
    this->RemoveAll();
}

template <class TKEY, class TVAL>
inline NiTMapItem<TKEY, TVAL> *NiTMap<TKEY, TVAL>::NewItem() {
    return (NiTMapItem<TKEY, TVAL> *)this->m_kAllocator.Allocate();
}

template <class TKEY, class TVAL>
inline void NiTMap<TKEY, TVAL>::DeleteItem(NiTMapItem<TKEY, TVAL> *pkItem) {
    pkItem->m_val = 0;
    this->m_kAllocator.Deallocate(pkItem);
}
