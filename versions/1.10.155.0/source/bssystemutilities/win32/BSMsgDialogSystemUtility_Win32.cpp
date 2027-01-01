#include "bssystemutilities/bsmsgdialogsystemutility.h"

BSMsgDialogSystemUtility &BSMsgDialogSystemUtility::QInstance() {
    static BSMsgDialogSystemUtility stmsgDialogSystemUtility;
    return stmsgDialogSystemUtility;
}
