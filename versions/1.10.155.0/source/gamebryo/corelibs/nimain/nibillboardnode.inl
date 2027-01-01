inline void NiBillboardNode::SetMode(FaceMode eMode) {
    SetField((unsigned short)eMode, MODE_MASK, MODE_POS);
}

inline NiBillboardNode::FaceMode NiBillboardNode::GetMode() const {
    return (FaceMode)GetField(MODE_MASK, MODE_POS);
}

inline NiBillboardNode::NiBillboardNode() : NiNode(0), m_uFlags(ROTATE_ABOUT_UP) {}
