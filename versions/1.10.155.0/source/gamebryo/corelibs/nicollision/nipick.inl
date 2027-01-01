inline void NiPick::SetTarget(NiAVObject *pObject) {
    m_spRoot = pObject;
}

inline NiAVObject *NiPick::GetTarget() {
    return m_spRoot;
}

inline NiPick::Record *NiPick::Add(NiAVObject *pkObject) {
    return m_pickResults.AddNew(pkObject);
}

inline unsigned int NiPick::GetSize() {
    return m_pickResults.GetSize();
}

inline NiPick::Record::Record(NiAVObject *pObject)
    : m_intersect(NiPoint3::ZERO), m_normal(NiPoint3::ZERO), m_fDistance(0.0f), m_texture(NiPoint2::ZERO), m_usTriangleIndex(0) {
    Initialize(pObject);
    memset(m_usVertexIndex, 0, sizeof(m_usVertexIndex));
    m_color = NiColorA::BLACK;
}

inline NiAVObject *NiPick::Record::GetAVObject() {
    return m_spObject;
}

inline void NiPick::Record::Initialize(NiAVObject *pObject) {
    m_spObject = pObject;
    m_spProxyParent = nullptr;
}

inline void NiPick::Record::SetIntersection(const NiPoint3 &intersect) {
    m_intersect = intersect;
}

inline const NiPoint3 &NiPick::Record::GetIntersection() const {
    return m_intersect;
}

inline void NiPick::Record::SetDistance(float fDistance) {
    m_fDistance = fDistance;
}

inline float NiPick::Record::GetDistance() const {
    return m_fDistance;
}

inline void NiPick::Record::SetTriangleIndex(unsigned short usIndex) {
    m_usTriangleIndex = usIndex;
}

inline unsigned short NiPick::Record::GetTriangleIndex() const {
    return m_usTriangleIndex;
}

inline void NiPick::Record::SetTexture(const NiPoint2 &texture) {
    m_texture = texture;
}

inline const NiPoint2 &NiPick::Record::GetTexture() const {
    return m_texture;
}

inline void NiPick::Record::SetNormal(const NiPoint3 &normal) {
    m_normal = normal;
}

inline const NiPoint3 &NiPick::Record::GetNormal() const {
    return m_normal;
}

inline NiPick::Results::Results(unsigned int uiInitialSize, unsigned int uiGrowBy)
    : NiTScrapArray<Record *>(uiInitialSize, uiGrowBy), m_uiValidResults(0) {}

inline NiPick::Results::~Results() {
    for (unsigned int i = 0; i < NiTScrapArray<Record *>::GetSize(); ++i) {
        GetAt(i)->~Record();
        NiBSScrapAdapter::DeallocateFromScrap(GetAt(i));
    }
}

inline unsigned int NiPick::Results::GetSize() const {
    return m_uiValidResults;
}

inline unsigned int NiPick::Results::GetEffectiveSize() const {
    return m_uiValidResults;
}

inline NiPick::Record *NiPick::Results::GetAt(unsigned int uiIndex) const {
    return NiTScrapArray<Record *>::GetAt(uiIndex);
}

// The records stay for the next pick, unless they are to be deallocated.
inline void NiPick::Results::ClearArray(bool bDeallocateRecords) {
    m_uiValidResults = 0;
    if (bDeallocateRecords) {
        for (int i = 0; i < (int)NiTScrapArray<Record *>::GetSize(); ++i) {
            GetAt(i)->Initialize(nullptr);
            GetAt(i)->~Record();
            NiBSScrapAdapter::DeallocateFromScrap(GetAt(i));
        }
        RemoveAll();
    }
}

inline NiPick::Record *NiPick::Results::AddNew(NiAVObject *pObject) {
    Record *pRecord;
    if (m_uiValidResults < NiTScrapArray<Record *>::GetSize()) {
        pRecord = GetAt(m_uiValidResults);
        pRecord->Initialize(pObject);
    } else {
        pRecord = static_cast<Record *>(NiBSScrapAdapter::AllocateFromBSScrap(sizeof(Record)));
        new (pRecord) Record(pObject);
        Add(pRecord);
    }
    ++m_uiValidResults;
    return pRecord;
}
