#include <intrin.h>
#include "havok/common/base/system/error/hkerror.h"
#include "havok/common/base/system/io/ostream/hkostream.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/base/threadsafetycheck/hknpthreadsafetycheck.h"

hknpThreadSafetyCheck::hknpThreadSafetyCheck() : m_criticalSection(0), m_enabled(true) {
    m_state.m_numReaders = 0;
    m_state.m_numWriters = 0;
    m_state.m_writerThreadId = 0xFFFFFF;
    if (m_state.m_writerThreadId != 0xFFFFFF) {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, 512);
        ostr << *reinterpret_cast<const hkOstream::CustomFormater *>("Thread safety check packing error.");
        if (hkError::messageError(985482089, assertBuf, "Base\\ThreadSafetyCheck\\hknpThreadSafetyCheck.cpp", 28))
            __debugbreak();
    }
}

void hknpThreadSafetyCheck::setEnabled(bool abValue) {
    m_enabled = abValue;
}
