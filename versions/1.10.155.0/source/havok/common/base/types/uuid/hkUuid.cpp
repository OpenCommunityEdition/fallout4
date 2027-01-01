#include <ctype.h>
#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/uuid/hkuuid.h"
#include "havok/common/base/types/uuid/hkuuid.local.h"

extern hkUuid s_nilUuid;

unsigned int hkUuidPseudoRandomGenerator::getRand32() {
    return m_randomGenerator.getRand();
}

hkUuid s_nilUuid(0, 0, 0, 0);

const hkUuid &hkUuid::getNil() {
    return s_nilUuid;
}

bool hkUuid::isValidUuidString(const char *apArg1) {
    if (hkString::strLen(apArg1) != 36)
        return false;
    __int64 cur = 0;
    do {
        if (!isxdigit(apArg1[cur]))
            return false;
        ++cur;
    } while (cur <= 7);
    __int64 iValue = cur;
    if (apArg1[8] == '-') {
        __int64 otherCur = 9;
        do {
            if (!isxdigit(apArg1[otherCur]))
                return false;
            ++otherCur;
        } while (otherCur <= 12);
        __int64 iOtherValue = otherCur;
        if (apArg1[13] == '-') {
            __int64 newCur = 14;
            do {
                if (!isxdigit(apArg1[newCur]))
                    return false;
                ++newCur;
            } while (newCur <= 17);
            __int64 iNewValue = newCur;
            if (apArg1[18] == '-') {
                __int64 nextCur = 19;
                do {
                    if (!isxdigit(apArg1[nextCur]))
                        return false;
                    ++nextCur;
                } while (nextCur <= 22);
                if (apArg1[23] == '-') {
                    __int64 lastCur = 24;
                    do {
                        if (!isxdigit(apArg1[lastCur]))
                            return false;
                        ++lastCur;
                    } while (lastCur <= 35);
                    return true;
                }
                iNewValue = nextCur;
            }
            iOtherValue = iNewValue;
        }
        iValue = iOtherValue;
    }
    return false;
}

hkUuid::hkUuid(unsigned int auiValue, unsigned int auiValue2, unsigned int auiValue3, unsigned int auiValue4) {
    m_data[0] = auiValue;
    m_data[1] = auiValue2;
    m_data[3] = auiValue4;
    m_data[2] = auiValue3;
}

hkUuid::hkUuid(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) {}
