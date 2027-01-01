#include "havok/common/base/container/commandstream/hkcommandstream.local.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/system/io/ostream/hkostream.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaseiterators.h"
#include "havok/source/common/base/container/commandstream/hkcommandstream.h"
#include "havok/source/common/base/types/hkbasetypes.h"

hkBlockStreamCommandWriter::hkBlockStreamCommandWriter() {
    m_writer.m_blockStream = 0;
}

void ErrorCommandDispatcher::exec(const hkCommand &arCommand) {}

void ErrorCommandDispatcher::print(const hkCommand &arCommand, hkOstream &arOstream) const {}

hkPrimaryCommandDispatcher::~hkPrimaryCommandDispatcher() {}

void hkPrimaryCommandDispatcher::registerDispatcher(hkCommand::PrimaryType aePrimaryType,
                                                    hkSecondaryCommandDispatcher *apSecondaryCommandDispatcher) {
    m_commandDispatcher[aePrimaryType] = apSecondaryCommandDispatcher;
}

void hkPrimaryCommandDispatcher::exec(const hkCommand &arCommand) {
    m_commandDispatcher[arCommand.m_primaryType]->exec(arCommand);
}

void hkPrimaryCommandDispatcher::print(const hkCommand &arCommand, hkOstream &arOstream) {
    m_commandDispatcher[arCommand.m_primaryType]->print(arCommand, arOstream);
}
