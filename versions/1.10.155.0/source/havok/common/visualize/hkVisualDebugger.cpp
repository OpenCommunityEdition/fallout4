#include "havok/common/visualize/hkvisualdebugger.h"

void hkVisualDebugger::SupressPollForNewClient(bool abValue) {
    s_SuppressPollForNewClients = abValue;
}
