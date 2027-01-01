#include <directxmath.h>
#include "bscore/bsassert.h"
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

const Action *ActionArray::GetNext(const Action *apAction) const {
    const Action *plast = GetAt(uiEffectiveSize);
    BSASSERT(397, apAction >= QFirst() && apAction < plast, "Action out of array bounds.");
    const Action *pnext = apAction->GetNext();
    return pnext < plast ? pnext : nullptr;
}

}  // namespace BSCurrent
