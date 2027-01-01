#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxy.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxyinternals.h"

int hknpCharacterProxyInternals::findContact(const hknpCharacterProxy::Contact &context,
    const hkArrayBase<hknpCharacterProxy::Contact> &list, float threshold) const {
    int best = -1;
    if (context.m_bodyB.isValid()) {
        float bestValue = threshold;
        for (int i = 0; i < list.getSize(); ++i) {
            const hknpCharacterProxy::Contact *candidate = &list[i];
            float fValue = const_cast<hknpCharacterProxyInternals *>(this)->compareContacts(context, *candidate);
            if (fValue < bestValue) {
                bestValue = fValue;
                best = i;
            }
        }
    }
    return best;
}
