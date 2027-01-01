#include "bssystemutilities/bsdiscbootsystemutility.h"

BSDiscBootSystemUtility &BSDiscBootSystemUtility::QInstance() {
    static BSDiscBootSystemUtility stdiscBootSystemUtility;
    return stdiscBootSystemUtility;
}
