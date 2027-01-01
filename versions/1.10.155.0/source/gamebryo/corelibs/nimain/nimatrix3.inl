#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\gamebryo\\corelibs\\nimain\\NiMatrix3.inl"

inline __m128 NiMatrix3ApplyToV4(const NiMatrix3 &arM, const __m128 &aV) {
    __m128 m0 = arM.QXMCol(0);
    __m128 m1 = arM.QXMCol(1);
    __m128 m2 = arM.QXMCol(2);
    __m128 v0 = DirectX::XMVectorSplatX(aV);
    __m128 v1 = DirectX::XMVectorSplatY(aV);
    __m128 v2 = DirectX::XMVectorSplatZ(aV);
    v0 = _mm_mul_ps(v0, m0);
    v1 = _mm_mul_ps(v1, m1);
    v2 = _mm_mul_ps(v2, m2);
    v0 = _mm_add_ps(v0, v1);
    v0 = _mm_add_ps(v0, v2);
    return v0;
}

inline __m128 NiMatrix3ApplyTransposeToV4(const NiMatrix3 &arM, const __m128 &aV) {
    __m128 v0 = arM.QXMCol(0);
    __m128 v1 = arM.QXMCol(1);
    __m128 v2 = arM.QXMCol(2);
    __m128 v3 = DirectX::g_XMIdentityR3;

    __m128 v4 = _mm_shuffle_ps(v0, v1, _MM_SHUFFLE(1, 0, 1, 0));
    __m128 v5 = _mm_shuffle_ps(v0, v1, _MM_SHUFFLE(3, 2, 3, 2));
    __m128 v6 = _mm_shuffle_ps(v2, v3, _MM_SHUFFLE(1, 0, 1, 0));
    __m128 v7 = _mm_shuffle_ps(v2, v3, _MM_SHUFFLE(3, 2, 3, 2));

    v0 = _mm_shuffle_ps(v4, v6, _MM_SHUFFLE(2, 0, 2, 0));
    v1 = _mm_shuffle_ps(v4, v6, _MM_SHUFFLE(3, 1, 3, 1));
    v2 = _mm_shuffle_ps(v5, v7, _MM_SHUFFLE(2, 0, 2, 0));

    v3 = DirectX::XMVectorSplatX(aV);
    v4 = DirectX::XMVectorSplatY(aV);
    v5 = DirectX::XMVectorSplatZ(aV);

    v0 = _mm_mul_ps(v3, v0);
    v1 = _mm_mul_ps(v4, v1);
    v2 = _mm_mul_ps(v5, v2);

    v0 = _mm_add_ps(v0, v1);
    v0 = _mm_add_ps(v0, v2);
    return v0;
}

// dest = mat * p0 + p1
inline void NiMatrixTimesPointPlusPoint(NiPoint3A &dest, const NiMatrix3 &mat, const NiPoint3A &p0, const NiPoint3A &p1) {
    dest = DirectX::XMVectorAdd(DirectX::XMVector3TransformNormal(p0, mat.XMLoad()), p1);
}

inline void NiMatrixTimesPointPlusPoint(NiPoint3 &dest, const NiMatrix3 &mat, const NiPoint3 &p0, const NiPoint3 &p1) {
    __m128 xmPoint0 = DirectX::XMLoadFloat3(reinterpret_cast<const DirectX::XMFLOAT3 *>(&p0));
    __m128 xmPoint1 = DirectX::XMLoadFloat3(reinterpret_cast<const DirectX::XMFLOAT3 *>(&p1));
    DirectX::XMStoreFloat3(reinterpret_cast<DirectX::XMFLOAT3 *>(&dest),
                           DirectX::XMVectorAdd(DirectX::XMVector3TransformNormal(xmPoint0, mat.XMLoad()), xmPoint1));
}

inline void NiMatrixStoreTranspose(const __m128 &aR0, const __m128 &aR1, const __m128 &aR2, NiMatrix3 &arDest) {
    __m128 v0 = aR0;
    __m128 v1 = aR1;
    __m128 v2 = aR2;
    __m128 v3 = DirectX::g_XMIdentityR3;

    __m128 v4 = _mm_shuffle_ps(v0, v1, _MM_SHUFFLE(1, 0, 1, 0));
    __m128 v5 = _mm_shuffle_ps(v0, v1, _MM_SHUFFLE(3, 2, 3, 2));
    __m128 v6 = _mm_shuffle_ps(v2, v3, _MM_SHUFFLE(1, 0, 1, 0));
    __m128 v7 = _mm_shuffle_ps(v2, v3, _MM_SHUFFLE(3, 2, 3, 2));

    v0 = _mm_shuffle_ps(v4, v6, _MM_SHUFFLE(2, 0, 2, 0));
    v1 = _mm_shuffle_ps(v4, v6, _MM_SHUFFLE(3, 1, 3, 1));
    v2 = _mm_shuffle_ps(v5, v7, _MM_SHUFFLE(2, 0, 2, 0));

    arDest.SetXMCol(0, v0);
    arDest.SetXMCol(1, v1);
    arDest.SetXMCol(2, v2);
    arDest.Verify();
}

inline NiMatrix3::NiMatrix3() {}

inline NiMatrix3::NiMatrix3(bool) {
    MakeZero();
}

inline NiMatrix3::NiMatrix3(const __m128 &col0, const __m128 &col1, const __m128 &col2) {
    m_pEntry[0].SetXMVector(col0);
    m_pEntry[1].SetXMVector(col1);
    m_pEntry[2].SetXMVector(col2);
    Verify();
}

inline void NiMatrix3::MakeZero() {
    m_pEntry[0].MakeZero();
    m_pEntry[1].MakeZero();
    m_pEntry[2].MakeZero();
}

inline void NiMatrix3::MakeRotation(float fAngle, const NiPoint3 &axis) {
    MakeRotation(fAngle, axis.x, axis.y, axis.z);
}

inline void NiMatrix3::GetRow(unsigned int uiRow, NiPoint3 &row) const {
    GetRow(uiRow, row.x, row.y, row.z);
}

inline void NiMatrix3::SetRow(unsigned int uiRow, const NiPoint3 &row) {
    SetRow(uiRow, row.x, row.y, row.z);
}

inline void NiMatrix3::GetRow(unsigned int uiRow, float &f0, float &f1, float &f2) const {
    BSASSERT(155, uiRow <= 2, "Row index %u out of range.", uiRow);
    f0 = m_pEntry[0].m_pt[uiRow];
    f1 = m_pEntry[1].m_pt[uiRow];
    f2 = m_pEntry[2].m_pt[uiRow];
}

inline void NiMatrix3::SetRow(unsigned int uiRow, float f0, float f1, float f2) {
    BSASSERT(169, uiRow <= 2, "Row index %u out of range.", uiRow);
    m_pEntry[0].m_pt[uiRow] = f0;
    m_pEntry[1].m_pt[uiRow] = f1;
    m_pEntry[2].m_pt[uiRow] = f2;
}

inline void NiMatrix3::GetRow(unsigned int uiRow, float *row) const {
    GetRow(uiRow, row[0], row[1], row[2]);
}

inline void NiMatrix3::SetRow(unsigned int uiRow, const float *row) {
    SetRow(uiRow, row[0], row[1], row[2]);
}

inline void NiMatrix3::GetCol(unsigned int uiCol, NiPoint3 &col) const {
    GetCol(uiCol, col.x, col.y, col.z);
}

inline void NiMatrix3::SetCol(unsigned int uiCol, const NiPoint3 &col) {
    SetCol(uiCol, col.x, col.y, col.z);
}

inline void NiMatrix3::GetCol(unsigned int uiCol, float &f0, float &f1, float &f2) const {
    BSASSERT(205, uiCol <= 2, "Column index %u out of range.", uiCol);
    f0 = m_pEntry[uiCol].m_pt[0];
    f1 = m_pEntry[uiCol].m_pt[1];
    f2 = m_pEntry[uiCol].m_pt[2];
}

inline void NiMatrix3::SetCol(unsigned int uiCol, float f0, float f1, float f2) {
    BSASSERT(219, uiCol <= 2, "Column index %u out of range.", uiCol);
    m_pEntry[uiCol].SetVector(f0, f1, f2);
}

inline void NiMatrix3::GetCol(unsigned int uiCol, float *col) const {
    GetCol(uiCol, col[0], col[1], col[2]);
}

inline void NiMatrix3::SetCol(unsigned int uiCol, const float *col) {
    SetCol(uiCol, col[0], col[1], col[2]);
}

inline float NiMatrix3::GetEntry(unsigned int uiRow, unsigned int uiCol) const {
    BSASSERT(243, uiCol <= 2 && uiRow <= 2, "row %u or colum %u index out of range.", uiRow, uiCol);
    return m_pEntry[uiCol].m_pt[uiRow];
}

inline void NiMatrix3::SetEntry(unsigned int uiRow, unsigned int uiCol, float fEntry) {
    BSASSERT(252, uiCol <= 2 && uiRow <= 2, "row %u or colum %u index out of range.", uiRow, uiCol);
    m_pEntry[uiCol].m_pt[uiRow] = fEntry;
    Verify();
}

inline NiPoint3A NiMatrix3::operator*(const NiPoint3 &pt) const {
    float fx = m_pEntry[0][0] * pt.x + m_pEntry[1][0] * pt.y + m_pEntry[2][0] * pt.z;
    float fy = m_pEntry[0][1] * pt.x + m_pEntry[1][1] * pt.y + m_pEntry[2][1] * pt.z;
    float fz = m_pEntry[0][2] * pt.x + m_pEntry[1][2] * pt.y + m_pEntry[2][2] * pt.z;
    return NiPoint3A(fx, fy, fz);
}

inline NiPoint3A NiMatrix3::operator*(const NiPoint3A &pt) const {
    return NiMatrix3ApplyToV4(*this, pt);
}

inline NiMatrix3 NiMatrix3::Inverse() const {
    NiMatrix3 inv;
    if (!Inverse(inv))
        inv.MakeZero();
    return inv;
}

inline bool NiMatrix3::Inverse(NiMatrix3 &inv) const {
    inv.m_pEntry[0][0] = m_pEntry[1][1] * m_pEntry[2][2] - m_pEntry[1][2] * m_pEntry[2][1];
    inv.m_pEntry[0][1] = m_pEntry[0][2] * m_pEntry[2][1] - m_pEntry[0][1] * m_pEntry[2][2];
    inv.m_pEntry[0][2] = m_pEntry[0][1] * m_pEntry[1][2] - m_pEntry[0][2] * m_pEntry[1][1];
    inv.m_pEntry[1][0] = m_pEntry[1][2] * m_pEntry[2][0] - m_pEntry[1][0] * m_pEntry[2][2];
    inv.m_pEntry[1][1] = m_pEntry[0][0] * m_pEntry[2][2] - m_pEntry[0][2] * m_pEntry[2][0];
    inv.m_pEntry[1][2] = m_pEntry[0][2] * m_pEntry[1][0] - m_pEntry[0][0] * m_pEntry[1][2];
    inv.m_pEntry[2][0] = m_pEntry[1][0] * m_pEntry[2][1] - m_pEntry[1][1] * m_pEntry[2][0];
    inv.m_pEntry[2][1] = m_pEntry[0][1] * m_pEntry[2][0] - m_pEntry[0][0] * m_pEntry[2][1];
    inv.m_pEntry[2][2] = m_pEntry[0][0] * m_pEntry[1][1] - m_pEntry[0][1] * m_pEntry[1][0];

    float fDet = m_pEntry[0][0] * inv.m_pEntry[0][0] + m_pEntry[0][1] * inv.m_pEntry[1][0] + m_pEntry[0][2] * inv.m_pEntry[2][0];
    if (NiAbs(fDet) <= 1e-06f)
        return false;

    float fInvDet = 1.0f / fDet;
    for (unsigned int uiCol = 0; uiCol < 3; uiCol++) {
        for (unsigned int uiRow = 0; uiRow < 3; uiRow++) {
            inv.m_pEntry[uiCol][uiRow] *= fInvDet;
        }

        inv.m_pEntry[uiCol][3] = 0.0f;
    }
    inv.Verify();
    return true;
}

inline NiMatrix3 &NiMatrix3::Transpose(NiMatrix3 &arTrans) const {
    __m128 v0 = QXMCol(0);
    __m128 v1 = QXMCol(1);
    __m128 v2 = QXMCol(2);
    __m128 v3 = DirectX::g_XMIdentityR3;

    __m128 v4 = _mm_shuffle_ps(v0, v1, _MM_SHUFFLE(1, 0, 1, 0));
    __m128 v5 = _mm_shuffle_ps(v0, v1, _MM_SHUFFLE(3, 2, 3, 2));
    __m128 v6 = _mm_shuffle_ps(v2, v3, _MM_SHUFFLE(1, 0, 1, 0));
    __m128 v7 = _mm_shuffle_ps(v2, v3, _MM_SHUFFLE(3, 2, 3, 2));

    v0 = _mm_shuffle_ps(v4, v6, _MM_SHUFFLE(2, 0, 2, 0));
    v1 = _mm_shuffle_ps(v4, v6, _MM_SHUFFLE(3, 1, 3, 1));
    v2 = _mm_shuffle_ps(v5, v7, _MM_SHUFFLE(2, 0, 2, 0));

    arTrans.SetXMCol(0, v0);
    arTrans.SetXMCol(1, v1);
    arTrans.SetXMCol(2, v2);
    arTrans.Verify();
    return arTrans;
}

inline void NiMatrix3::MultiplyTranspose(const NiPoint3 &arSrc, NiPoint3 &arDest) const {
    float x = m_pEntry[0][0] * arSrc.x + m_pEntry[0][1] * arSrc.y + m_pEntry[0][2] * arSrc.z;
    float y = m_pEntry[1][0] * arSrc.x + m_pEntry[1][1] * arSrc.y + m_pEntry[1][2] * arSrc.z;
    float z = m_pEntry[2][0] * arSrc.x + m_pEntry[2][1] * arSrc.y + m_pEntry[2][2] * arSrc.z;
    arDest.x = x;
    arDest.y = y;
    arDest.z = z;
}

inline void NiMatrix3::MultiplyTranspose(const NiPoint3A &arSrc, NiPoint3A &arDest) const {
    arDest = NiMatrix3ApplyTransposeToV4(*this, arSrc);
}

inline NiMatrix3::NiMatrix3(const NiPoint3 &col0, const NiPoint3 &col1, const NiPoint3 &col2) {
    SetCol(0, col0);
    SetCol(1, col1);
    SetCol(2, col2);
    Verify();
}

inline void NiMatrix3::MakeIdentity() {
    XMStore(DirectX::XMMatrixIdentity());
}

inline void NiMatrix3::MakeDiagonal(float fDiag0, float fDiag1, float fDiag2) {
    MakeZero();
    m_pEntry[0].SetX(fDiag0);
    m_pEntry[1].SetY(fDiag1);
    m_pEntry[2].SetZ(fDiag2);
    Verify();
}

// The angles turn the other way than those of DirectX.
inline void NiMatrix3::MakeXRotation(float fAngle) {
    XMStore(DirectX::XMMatrixRotationX(-fAngle));
    Verify();
}

inline void NiMatrix3::MakeYRotation(float fAngle) {
    XMStore(DirectX::XMMatrixRotationY(-fAngle));
    Verify();
}

inline void NiMatrix3::MakeZRotation(float fAngle) {
    XMStore(DirectX::XMMatrixRotationZ(-fAngle));
    Verify();
}

inline void NiMatrix3::MakeRotation(float fAngle, float x, float y, float z) {
    __declspec(align(16)) NiPoint4 va(x, y, z, 0.0f);
    XMStore(DirectX::XMMatrixRotationAxis(va.QXMVector(), -fAngle));
    Verify();
}

inline bool NiMatrix3::operator==(const NiMatrix3 &mat) const {
    return m_pEntry[0] == mat.m_pEntry[0] && m_pEntry[1] == mat.m_pEntry[1] && m_pEntry[2] == mat.m_pEntry[2];
}

inline NiMatrix3 NiMatrix3::operator*(const NiMatrix3 &mat) const {
    __m128 m1r0 = mat.QXMCol(0);
    __m128 m0r0 = QXMCol(0);
    __m128 m0r1 = QXMCol(1);
    __m128 m0r2 = QXMCol(2);
    __m128 v0 = DirectX::XMVectorSplatX(m1r0);
    __m128 v1 = DirectX::XMVectorSplatY(m1r0);
    __m128 v2 = DirectX::XMVectorSplatZ(m1r0);
    __m128 m1r1 = mat.QXMCol(1);
    v0 = _mm_mul_ps(v0, m0r0);
    v1 = _mm_mul_ps(v1, m0r1);
    v2 = _mm_mul_ps(v2, m0r2);
    v0 = _mm_add_ps(v0, v1);
    v0 = _mm_add_ps(v0, v2);

    v1 = DirectX::XMVectorSplatX(m1r1);
    v2 = DirectX::XMVectorSplatY(m1r1);
    __m128 v3 = DirectX::XMVectorSplatZ(m1r1);
    __m128 m1r2 = mat.QXMCol(2);
    v1 = _mm_mul_ps(v1, m0r0);
    v2 = _mm_mul_ps(v2, m0r1);
    v3 = _mm_mul_ps(v3, m0r2);
    v1 = _mm_add_ps(v1, v2);
    v1 = _mm_add_ps(v1, v3);

    v2 = DirectX::XMVectorSplatX(m1r2);
    v3 = DirectX::XMVectorSplatY(m1r2);
    __m128 v4 = DirectX::XMVectorSplatZ(m1r2);
    v2 = _mm_mul_ps(v2, m0r0);
    v3 = _mm_mul_ps(v3, m0r1);
    v4 = _mm_mul_ps(v4, m0r2);
    v2 = _mm_add_ps(v2, v3);
    v2 = _mm_add_ps(v2, v4);
    return NiMatrix3(v0, v1, v2);
}
