#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/system/io/writer/array/hkarraystreamwriter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"

extern const hkClass hkArrayStreamWriterClass;

const hkClass hkArrayStreamWriterClass("hkArrayStreamWriter", 0, sizeof(hkArrayStreamWriter), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);

hkMemoryTrack::hkMemoryTrack(int aiValue) {
    m_numBytesRead = 0;
    m_numSectorsUnloaded = 0;
    m_numBytesLastSector = aiValue;
    m_numBytesPerSector = aiValue;
}

void hkMemoryTrack::unloadReadSectors() {
    int count = (m_numBytesRead - m_numBytesPerSector * m_numSectorsUnloaded) / m_numBytesPerSector;
    for (int i = 0; i < count; ++i) {
        int sectorSize = m_numBytesPerSector;
        unsigned char *sector = m_sectors[0];
        hkMemoryRouter::getInstance().heap().blockFree(sector, sectorSize);
        m_sectors.removeAtAndCopy(0);
        ++m_numSectorsUnloaded;
    }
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

int hkMemoryTrackStreamReader::read(void *buf, int nbytes) {
    if (isOk()) {
        int y = const_cast<hkMemoryTrack *>(m_track)->getAvailable();
        int bytesRead = nbytes < y ? nbytes : y;
        if (nbytes > const_cast<hkMemoryTrack *>(m_track)->getAvailable()) {
            m_overflowOffset = m_track->m_numBytesRead + nbytes;
            return 0;
        }
        const_cast<hkMemoryTrack *>(m_track)->read(buf, bytesRead);
        if (m_unloadSectorsAfterRead) {
            const_cast<hkMemoryTrack *>(m_track)->unloadReadSectors();
            if (m_track->m_numBytesRead == const_cast<hkMemoryTrack *>(m_track)->getSize()) {
                const_cast<hkMemoryTrack *>(m_track)->clear();
                m_overflowOffset = -1;
            }
        }
        return bytesRead;
    }
    return 0;
}

int hkMemoryTrackStreamReader::skip(int aiValue) {
    return 0;
}
