#include <directxmath.h>
#include <xmmintrin.h>
#include "bscore/bsassert.h"
#include "bscore/memorymanager.h"
#include "bscore/newoverloads.h"
#include "bsmain/bscurrent.h"

static const DirectX::XMVECTORF32 ZeroC = {0.0f, 0.0f, 0.0f, 0.0f};

namespace BSCurrent {

Velocities::Velocities() {
    Linear = ZeroC;
    Angular = ZeroC;
}

const Action *Action::GetNext() const {
    const Action *pact = reinterpret_cast<const Action *>(reinterpret_cast<const __m128 *>(this) + GetSize());
    return pact;
}

void Action::Clear() {
    Linear = ZeroC;
    Angular = ZeroC;
    ParamA[0] = ZeroC;
}

}  // namespace BSCurrent

BSCurrent::ActionArray::~ActionArray() {
    ourMemalignFree(pBuffer);
}

namespace BSCurrent {

void ActionArray::CalcCount() {
    const Action *piter = QFirst();
    while (piter) {
        ++uiCount;
        piter = GetNext(piter);
    }
}

Action *ActionArray::Add(unsigned int auiSize) {
    Action *pact = nullptr;
    // The terminator has a place of its own.
    if (uiEffectiveSize + auiSize <= uiBufferSize + Action::QSize(Action::NONE)) {
        pact = GetAt(uiEffectiveSize);
        uiEffectiveSize += auiSize;
        ++uiCount;
    }
    return pact;
}

#ifndef BETAVERSION
const Action *ActionArray::GetNext(const Action *apAction) const {
    const Action *plast = GetAt(uiEffectiveSize);
    BSASSERT(397, apAction >= QFirst() && apAction < plast, "Action out of array bounds.");
    const Action *pnext = apAction->GetNext();
    return pnext < plast ? pnext : nullptr;
}
#endif

}  // namespace BSCurrent

BSCurrent::Action *BSCurrent::ActionArray::GetFirstActionOfType(BSCurrent::Action::TYPE aeType, BSCurrent::Action *apStartAt) const {
    Action *pret = 0;
    const Action *piter;
    if (uiEffectiveSize)
        piter = apStartAt ? apStartAt : QFirst();
    else
        piter = 0;
    while (!pret && piter) {
        if (const_cast<Action *>(piter)->GetType() == aeType)
            pret = const_cast<Action *>(piter);
        piter = GetNext(piter);
    }
    return pret;
}
