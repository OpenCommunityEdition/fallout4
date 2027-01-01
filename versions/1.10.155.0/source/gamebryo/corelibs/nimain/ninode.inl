inline void NiNode::CompactChildArray() {
    m_kChildren.Compact();
    m_kChildren.UpdateSize();
}

inline unsigned int NiNode::GetArrayCount() const {
    return m_kChildren.GetSize();
}

inline unsigned int NiNode::GetChildCount() const {
    return m_kChildren.GetEffectiveSize();
}

inline NiAVObject *NiNode::GetAt(unsigned int i) const {
    return m_kChildren.GetAt(i);
}

inline NiAVObject *NiNode::GetAtChecked(unsigned int i) const {
    if (GetArrayCount() <= i)
        return nullptr;
    return GetAt(i);
}

template <class Functor>
BSContainer::ForEachResult NiNode::ForEachChild(const Functor &aFunctor) const {
    BSContainer::ForEachResult econtinue = BSContainer::Continue;
    for (unsigned int uicurChild = 0; econtinue == BSContainer::Continue && uicurChild < GetArrayCount(); ++uicurChild) {
        NiAVObject *pchild = GetAt(uicurChild);
        if (pchild)
            econtinue = aFunctor(pchild);
    }
    return econtinue;
}
