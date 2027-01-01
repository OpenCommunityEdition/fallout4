#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\gamebryo\\corelibs\\nimain\\NiMatrix3.inl"

inline __m128 NiMatrix3ApplyToV4(const NiMatrix3 &arMatrix, const __m128 &arVector) {
    __m128 xmResult = DirectX::XMVectorMultiply(DirectX::XMVectorSplatX(arVector), arMatrix.QXMCol(0));
    xmResult = DirectX::XMVectorMultiplyAdd(DirectX::XMVectorSplatY(arVector), arMatrix.QXMCol(1), xmResult);
    return DirectX::XMVectorMultiplyAdd(DirectX::XMVectorSplatZ(arVector), arMatrix.QXMCol(2), xmResult);
}

inline __m128 NiMatrix3ApplyTransposeToV4(const NiMatrix3 &arMatrix, const __m128 &arVector) {
    DirectX::XMMATRIX xmTranspose = DirectX::XMMatrixTranspose(arMatrix.XMLoad());
    __m128 xmResult = DirectX::XMVectorMultiply(DirectX::XMVectorSplatX(arVector), xmTranspose.r[0]);
    xmResult = DirectX::XMVectorMultiplyAdd(DirectX::XMVectorSplatY(arVector), xmTranspose.r[1], xmResult);
    return DirectX::XMVectorMultiplyAdd(DirectX::XMVectorSplatZ(arVector), xmTranspose.r[2], xmResult);
}

// dest = mat * p0 + p1
inline void NiMatrixTimesPointPlusPoint(NiPoint3A &dest, const NiMatrix3 &mat, const NiPoint3A &p0, const NiPoint3A &p1) {
    dest = DirectX::XMVectorAdd(DirectX::XMVector3TransformNormal(p0, mat.XMLoad()), p1);
}

inline void NiMatrixStoreTranspose(const __m128 &arCol0, const __m128 &arCol1, const __m128 &arCol2, NiMatrix3 &arDest) {
    arDest.XMStore(DirectX::XMMatrixTranspose(DirectX::XMMATRIX(arCol0, arCol1, arCol2, DirectX::g_XMIdentityR3)));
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
    BSASSERT(155, uiRow < 3, "Row index %u out of range.", uiRow);
    f0 = m_pEntry[0].m_pt[uiRow];
    f1 = m_pEntry[1].m_pt[uiRow];
    f2 = m_pEntry[2].m_pt[uiRow];
}

inline void NiMatrix3::SetRow(unsigned int uiRow, float f0, float f1, float f2) {
    BSASSERT(169, uiRow < 3, "Row index %u out of range.", uiRow);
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
    BSASSERT(205, uiCol < 3, "Column index %u out of range.", uiCol);
    f0 = m_pEntry[uiCol].m_pt[0];
    f1 = m_pEntry[uiCol].m_pt[1];
    f2 = m_pEntry[uiCol].m_pt[2];
}

inline void NiMatrix3::SetCol(unsigned int uiCol, float f0, float f1, float f2) {
    BSASSERT(219, uiCol < 3, "Column index %u out of range.", uiCol);
    m_pEntry[uiCol].SetVector(f0, f1, f2);
}

inline void NiMatrix3::GetCol(unsigned int uiCol, float *col) const {
    GetCol(uiCol, col[0], col[1], col[2]);
}

inline void NiMatrix3::SetCol(unsigned int uiCol, const float *col) {
    SetCol(uiCol, col[0], col[1], col[2]);
}

inline float NiMatrix3::GetEntry(unsigned int uiRow, unsigned int uiCol) const {
    BSASSERT(243, uiRow < 3 && uiCol < 3, "row %u or colum %u index out of range.", uiRow, uiCol);
    return m_pEntry[uiCol].m_pt[uiRow];
}

inline void NiMatrix3::SetEntry(unsigned int uiRow, unsigned int uiCol, float fEntry) {
    BSASSERT(252, uiRow < 3 && uiCol < 3, "row %u or colum %u index out of range.", uiRow, uiCol);
    m_pEntry[uiCol].m_pt[uiRow] = fEntry;
    Verify();
}

inline NiPoint3A NiMatrix3::operator*(const NiPoint3 &pt) const {
    return NiPoint3A(m_pEntry[0].v.x * pt.x + m_pEntry[1].v.x * pt.y + m_pEntry[2].v.x * pt.z,
                     m_pEntry[0].v.y * pt.x + m_pEntry[1].v.y * pt.y + m_pEntry[2].v.y * pt.z,
                     m_pEntry[0].v.z * pt.x + m_pEntry[1].v.z * pt.y + m_pEntry[2].v.z * pt.z);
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
    inv.m_pEntry[0].v.x = m_pEntry[1].v.y * m_pEntry[2].v.z - m_pEntry[2].v.y * m_pEntry[1].v.z;
    inv.m_pEntry[0].v.y = m_pEntry[2].v.y * m_pEntry[0].v.z - m_pEntry[0].v.y * m_pEntry[2].v.z;
    inv.m_pEntry[0].v.z = m_pEntry[0].v.y * m_pEntry[1].v.z - m_pEntry[1].v.y * m_pEntry[0].v.z;
    inv.m_pEntry[1].v.x = m_pEntry[2].v.x * m_pEntry[1].v.z - m_pEntry[1].v.x * m_pEntry[2].v.z;
    inv.m_pEntry[1].v.y = m_pEntry[0].v.x * m_pEntry[2].v.z - m_pEntry[2].v.x * m_pEntry[0].v.z;
    inv.m_pEntry[1].v.z = m_pEntry[1].v.x * m_pEntry[0].v.z - m_pEntry[0].v.x * m_pEntry[1].v.z;
    inv.m_pEntry[2].v.x = m_pEntry[1].v.x * m_pEntry[2].v.y - m_pEntry[2].v.x * m_pEntry[1].v.y;
    inv.m_pEntry[2].v.y = m_pEntry[2].v.x * m_pEntry[0].v.y - m_pEntry[0].v.x * m_pEntry[2].v.y;
    inv.m_pEntry[2].v.z = m_pEntry[0].v.x * m_pEntry[1].v.y - m_pEntry[1].v.x * m_pEntry[0].v.y;

    float fDet = m_pEntry[0].v.x * inv.m_pEntry[0].v.x + m_pEntry[0].v.y * inv.m_pEntry[1].v.x + m_pEntry[0].v.z * inv.m_pEntry[2].v.x;
    if (fabsf(fDet) <= 1e-06f)
        return false;

    float fInvDet = 1.0f / fDet;
    for (unsigned int uiCol = 0; uiCol < 3; uiCol++) {
        inv.m_pEntry[uiCol][0] *= fInvDet;
        inv.m_pEntry[uiCol][1] *= fInvDet;
        inv.m_pEntry[uiCol][2] *= fInvDet;
        inv.m_pEntry[uiCol][3] = 0.0f;
    }
    inv.Verify();
    return true;
}

inline NiMatrix3 &NiMatrix3::Transpose(NiMatrix3 &arTrans) const {
    NiMatrixStoreTranspose(QXMCol(0), QXMCol(1), QXMCol(2), arTrans);
    return arTrans;
}

inline void NiMatrix3::MultiplyTranspose(const NiPoint3 &arSrc, NiPoint3 &arDest) const {
    float fX = m_pEntry[0].v.x * arSrc.x + m_pEntry[0].v.y * arSrc.y + m_pEntry[0].v.z * arSrc.z;
    float fY = m_pEntry[1].v.x * arSrc.x + m_pEntry[1].v.y * arSrc.y + m_pEntry[1].v.z * arSrc.z;
    float fZ = m_pEntry[2].v.x * arSrc.x + m_pEntry[2].v.y * arSrc.y + m_pEntry[2].v.z * arSrc.z;
    arDest.x = fX;
    arDest.y = fY;
    arDest.z = fZ;
}

inline void NiMatrix3::MultiplyTranspose(const NiPoint3A &arSrc, NiPoint3A &arDest) const {
    arDest = NiMatrix3ApplyTransposeToV4(*this, arSrc);
}

inline NiMatrix3::NiMatrix3(const NiPoint3 &col0, const NiPoint3 &col1, const NiPoint3 &col2) {
    m_pEntry[0].SetVector(col0);
    m_pEntry[1].SetVector(col1);
    m_pEntry[2].SetVector(col2);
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
    NiPoint4 axis(x, y, z, 0.0f);
    XMStore(DirectX::XMMatrixRotationNormal(DirectX::XMVector3Normalize(axis.QXMVector()), -fAngle));
    Verify();
}

inline bool NiMatrix3::operator==(const NiMatrix3 &mat) const {
    return m_pEntry[0] == mat.m_pEntry[0] && m_pEntry[1] == mat.m_pEntry[1] && m_pEntry[2] == mat.m_pEntry[2];
}

inline NiMatrix3 NiMatrix3::operator*(const NiMatrix3 &mat) const {
    __m128 xmCol0 = NiMatrix3ApplyToV4(*this, mat.QXMCol(0));
    __m128 xmCol1 = NiMatrix3ApplyToV4(*this, mat.QXMCol(1));
    __m128 xmCol2 = NiMatrix3ApplyToV4(*this, mat.QXMCol(2));
    return NiMatrix3(xmCol0, xmCol1, xmCol2);
}
