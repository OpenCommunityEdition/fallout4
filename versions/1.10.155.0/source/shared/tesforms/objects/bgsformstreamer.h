#pragma once
#include "bssystem/bsbasicstreamer.h"
#include "shared/fileio/tesfile.h"

class TESForm;

namespace BSStreamer {

class BGSFormStreamer {
public:
    BGSFormStreamer(unsigned int auiSize, bool abEndian);
    void WriteHeader();
    void ReadHeader();
    void WriteForm(const TESForm * apForm);
    void ReadForm(TESForm *& arpForm) const;
    const BSStreamer::ScrapStreamer & QSimpleStreamer() const;
    BSStreamer::ScrapStreamer & QSimpleStreamer();
    bool QMissingFiles() const;
private:
    BSStreamer::ScrapStreamer Streamer;  // 0x0
    TESFileCollection Files;  // 0x20
    bool bMissingFiles;  // 0x50
};

}  // namespace BSStreamer
