#include "bsmain/xinisetting.h"
#include "shared/tesforms/world/bgscombinedcellgeometrydb.local.h"

namespace BSResource { bool EnableSignalOnPrefetch(bool); }

namespace BGSCombinedCellGeometryDB {

SettingT<INISettingCollection> bWarnFinishedCombinationNoCell("bWarnFinishedCombinationNoCell:General", false);

CDXHeader::CDXHeader() : Magic(0), Count(0) {}

CDXInfoKey::CDXInfoKey() : HighBits(0), LowBits(0) {}

CDXInfoKey::CDXInfoKey(const CDXInfoKey &aRhs) : HighBits(aRhs.HighBits), LowBits(aRhs.LowBits) {}

const CDXInfoKey &CDXInfoKey::operator=(const CDXInfoKey &aRhs) {
    HighBits = aRhs.HighBits;
    LowBits = aRhs.LowBits;
    return *this;
}

const CDXInfoKey &CDXInfoKey::QKey() const {
    return *this;
}

CDX::Pager::~Pager() {}

CDX::PsgBatchIter::~PsgBatchIter() {
    BSResource::EnableSignalOnPrefetch(bRestore);
}

PreloadTask::~PreloadTask() {}

void Unpacker::SetThreadAffinityEnabled(bool aEnabled) {}

void AcquireUnpackUpdate() {
    if (&Unpacker::QInstance())
        Unpacker::QInstance().AcquireUpdate();
}

void UnpackUpdate(unsigned int aTimeoutMS) {
    if (&Unpacker::QInstance())
        Unpacker::QInstance().Update(aTimeoutMS);
}

void ReleaseUnpackUpdate() {
    if (&Unpacker::QInstance())
        Unpacker::QInstance().ReleaseUpdate();
}

}  // namespace BGSCombinedCellGeometryDB
