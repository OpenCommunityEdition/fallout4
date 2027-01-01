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
