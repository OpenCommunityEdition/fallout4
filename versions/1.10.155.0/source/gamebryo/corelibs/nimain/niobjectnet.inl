inline NiTimeController *NiObjectNET::GetControllers() const {
    return m_spControllers;
}

inline unsigned short NiObjectNET::GetExtraDataSize() const {
    return pExtra ? static_cast<unsigned short>(pExtra->GetSize()) : 0;
}

inline NiExtraData *NiObjectNET::GetExtraDataAt(unsigned short usExtraDataIndex) const {
    return pExtra ? pExtra->GetAt(usExtraDataIndex) : nullptr;
}

template <class Functor>
BSContainer::ForEachResult NiObjectNET::ForEachExtraData(const Functor &aFunctor) const {
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (unsigned short i = 0; i < GetExtraDataSize() && eResult != BSContainer::Stop; ++i) {
        NiExtraData *pExtraData = GetExtraDataAt(i);
        if (pExtraData)
            eResult = aFunctor(pExtraData);
    }
    return eResult;
}
