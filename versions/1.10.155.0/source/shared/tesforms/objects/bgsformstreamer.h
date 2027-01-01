#pragma once
#include "bscore/bsassert.h"
#include "bssystem/bsbasicstreamer.h"
#include "shared/fileio/tesfile.h"

#undef BS_FILE
#define BS_FILE "g:\\_F4\\Code\\GameSln\\Shared/TESForms/Objects/BGSFormStreamer.h"

class TESForm;

namespace BSStreamer {

class BGSFormStreamer {
public:
    BGSFormStreamer(unsigned int auiSize, bool abEndian);
    void WriteHeader();
    void ReadHeader();
    void WriteForm(const TESForm *apForm);
    void ReadForm(TESForm *&arpForm) const;
    const BSStreamer::ScrapStreamer &QSimpleStreamer() const { return Streamer; }
    BSStreamer::ScrapStreamer &QSimpleStreamer() { return Streamer; }
    bool QMissingFiles() const;

    template <class T>
    void WriteData(const T &arData) { Streamer << arData; }
    template <class T>
    void ReadData(T &arData) const { Streamer >> arData; }

    template <class T>
    void WriteForm(const T *apData) { WriteForm(static_cast<const TESForm *>(apData)); }
    template <class T>
    void ReadForm(T **appData) const {
        BSASSERT(86, appData, "Passed invalid param to BGSFormStreamer::ReadData");
        TESForm *pform = 0;
        ReadForm(pform);
        *appData = static_cast<T *>(pform);
    }
private:
    BSStreamer::ScrapStreamer Streamer;
    TESFileCollection Files;
    bool bMissingFiles;
};

}  // namespace BSStreamer
