#include <string.h>
#include "bscore/newoverloads.inl"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/niformarray.h"

void NiFormArray::InsertFormAt(unsigned int aiIndex, TESForm *apForm) {
    Compact();
    if (aiIndex > m_uiSize) {
        SetAtGrow(aiIndex, apForm);
    } else {
        unsigned int newsize = m_uiSize + 1;
        if (m_uiMaxSize < newsize)
            SetSize(newsize + m_uiGrowBy);
        memmove(&m_pBase[aiIndex + 1], &m_pBase[aiIndex], static_cast<unsigned __int64>(m_uiSize - aiIndex) * 8);
        ++m_uiSize;
        m_uiESize = m_uiSize;
        m_pBase[aiIndex] = apForm;
    }
}

void NiFormArray::InsertArrayAt(unsigned int aiIndex, NiFormArray *apArray) {
    Compact();
    apArray->Compact();
    unsigned int newsize = m_uiSize + apArray->m_uiSize;
    if (m_uiMaxSize < newsize)
        SetSize(m_uiGrowBy + newsize);
    memmove(&m_pBase[aiIndex + apArray->m_uiSize], &m_pBase[aiIndex], static_cast<unsigned __int64>(m_uiSize - aiIndex) * 8);
    m_uiSize += apArray->m_uiSize;
    m_uiESize = m_uiSize;
    ourMemcpy(&m_pBase[aiIndex], apArray->m_pBase, static_cast<unsigned __int64>(apArray->m_uiSize) * 8);
}

TESForm *NiFormArray::GetFormAt(unsigned int aiIndex) const {
    if (aiIndex < m_uiSize)
        return m_pBase[aiIndex];
    return 0;
}
