#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\gamebryo\\corelibs\\nimain\\NiSwitchNode.inl"

inline void NiSwitchNode::UpdateOnlyActiveChild(bool bUpdateOnlyActive) {
    SetBit(bUpdateOnlyActive, UPDATE_ONLY_ACTIVE_CHILD_MASK);
}

inline bool NiSwitchNode::GetUpdateOnlyActiveChild() const {
    return GetBit(UPDATE_ONLY_ACTIVE_CHILD_MASK);
}

inline void NiSwitchNode::SetUpdateControllers(bool bUpdateControllers) {
    SetBit(bUpdateControllers, UPDATE_CONTROLLERS_MASK);
}

inline bool NiSwitchNode::GetUpdateControllers() const {
    return GetBit(UPDATE_CONTROLLERS_MASK);
}

inline NiAVObject *NiSwitchNode::GetActiveChild() const {
    return m_iIndex >= 0 && m_iIndex < (int)m_kChildren.GetSize() ? m_kChildren.GetAt(m_iIndex) : 0;
}

inline void NiSwitchNode::SetIndex(int aIndex) {
    if (aIndex >= -1 && aIndex < (int)m_kChildren.GetSize()) {
        if (m_iIndex != aIndex) {
            SetScenegraphChange();
        }

        m_iIndex = aIndex;
    } else {
        BSASSERT(37, false, "false");
    }
}
