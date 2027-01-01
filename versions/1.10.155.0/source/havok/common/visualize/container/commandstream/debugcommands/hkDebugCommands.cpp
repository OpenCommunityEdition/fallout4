#include "havok/common/base/system/io/ostream/hkostream.h"
#include "havok/common/visualize/container/commandstream/debugcommands/hkdebugcommands.h"

void hkDebugLineCommand::printCommand(hkOstream &arOstream) const {
    arOstream << "hkDebugLineCommand Start=" << m_start << " End=" << m_end << " Color=" << m_color;
}
