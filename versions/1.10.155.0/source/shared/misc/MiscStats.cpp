#include "shared/misc/miscstats.local.h"

namespace MiscStatManager { namespace {

IMiscStatVisitorWrapper::IMiscStatVisitorWrapper(IMiscStatVisitor &arVisitor) : rVisitor(arVisitor) {}

}}  // namespace MiscStatManager
