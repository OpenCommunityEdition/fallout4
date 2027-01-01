#include "gamebryo/corelibs/nimain/nifrustum.h"

NiFrustum::NiFrustum(float fLeft, float fRight, float fTop, float fBottom, float fNear, float fFar, bool bOrtho) {
    m_fLeft = fLeft;
    m_fRight = fRight;
    m_fTop = fTop;
    m_fBottom = fBottom;
    m_fNear = fNear;
    m_fFar = fFar;
    m_bOrtho = bOrtho;
}
