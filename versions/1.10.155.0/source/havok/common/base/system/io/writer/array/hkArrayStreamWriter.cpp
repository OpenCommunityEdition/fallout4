#include "havok/common/base/system/io/writer/array/hkarraystreamwriter.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkMemoryTrack::hkMemoryTrack(int aiValue) {
    m_numBytesRead = 0;
    m_numSectorsUnloaded = 0;
    m_numBytesLastSector = aiValue;
    m_numBytesPerSector = aiValue;
}

void hkMemoryTrackStreamWriter::clear() {
    m_track->clear();
}

int hkMemoryTrackStreamWriter::write(const void *apBuffer, int aiValue) {
    m_track->write(apBuffer, aiValue);
    return aiValue;
}

hkMemoryTrackStreamReader::~hkMemoryTrackStreamReader() {
    if (m_memType == MEMORY_TAKE) {
        const hkMemoryTrack *pTrack = m_track;
        delete pTrack;
    }
}

int hkMemoryTrackStreamReader::skip(int aiValue) {
    return 0;
}
