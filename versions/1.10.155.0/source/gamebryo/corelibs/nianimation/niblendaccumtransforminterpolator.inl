inline NiBlendAccumTransformInterpolator::AccumArrayItem::AccumArrayItem() {
    ClearValues();
}

inline void NiBlendAccumTransformInterpolator::AccumArrayItem::ClearValues() {
    m_fLastTime = -FLT_MAX;
    m_kLastValue.MakeInvalid();
    m_kDeltaValue.MakeInvalid();
    m_kRefFrame = NiMatrix3::IDENTITY;
}

inline NiBlendAccumTransformInterpolator::NiBlendAccumTransformInterpolator(bool bManagerControlled, float fWeightThreshold,
    unsigned char ucArraySize) : NiBlendInterpolator(bManagerControlled, fWeightThreshold, ucArraySize), m_pkAccumArray(0), m_bReset(false) {
    if (m_ucArraySize > 0) {
        m_pkAccumArray = NiNew AccumArrayItem[m_ucArraySize];
    }
}

inline NiBlendAccumTransformInterpolator::NiBlendAccumTransformInterpolator() : m_pkAccumArray(0), m_bReset(false) {}

inline void NiBlendAccumTransformInterpolator::ClearAccumulatedTransform() {
    if (m_ucInterpCount == 1) {
        m_kAccumulatedTransformValue = NiQuatTransform();
    } else {
        m_kAccumulatedTransformValue.SetTranslate(NiPoint3::ZERO);
        m_kAccumulatedTransformValue.SetRotate(NiQuaternion::IDENTITY);
        m_kAccumulatedTransformValue.SetScale(1.0f);
    }

    m_bReset = true;
}

inline void NiBlendAccumTransformInterpolator::SetAccumulatedTransform(const NiQuatTransform &kTransform) {
    if (kTransform.IsTranslateValid()) {
        m_kAccumulatedTransformValue.SetTranslate(kTransform.GetTranslate());
    }

    if (kTransform.IsRotateValid()) {
        m_kAccumulatedTransformValue.SetRotate(kTransform.GetRotate());
    }

    if (kTransform.IsScaleValid()) {
        m_kAccumulatedTransformValue.SetScale(kTransform.GetScale());
    }

    m_bReset = true;
}
