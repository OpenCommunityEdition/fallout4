#include "bsmain/xinisetting.h"
#include "bsmenu/bsscaleformtranslator.h"
#ifdef BETAVERSION
#include "bsmenu/bsscaleformtranslator.local.h"
#include "bssystem/bsfile.h"
#endif

SettingT<INISettingCollection> bWriteTranslationFile("bWriteTranslationFile:Interface", false);

namespace {

#ifdef BETAVERSION
WriteMapEntry::WriteMapEntry(BSFile *apFile) : pFile(apFile) {}
#endif

}  // namespace

void BSScaleformTranslator::OverwriteTranslationFile() {}
