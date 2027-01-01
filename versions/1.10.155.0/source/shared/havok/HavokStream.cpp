#include "bscore/bsthread.h"
#include "bshavok/bhkmultithreadedsystem.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfile.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "shared/havok/havokstream.h"
#include "shared/havok/havokstream.local.h"

namespace BSHavok { void SetHavokStackSize(const BSThread *, unsigned int, unsigned int); }

SettingT<INISettingCollection> bDisableHavokAsserts("bDisableHavokAsserts:HAVOK", false);

#ifdef BETAVERSION
SettingT<INISettingCollection> sDisableHavokAssertList("sDisableHavokAssertList:HAVOK", "");
#endif

namespace HavokSystem {

void SetupEventSinks() {}

void SetDebugStairQuery() {}

void SetDebugCollisionQuery() {}

void SetDebugMaterialQuery() {}

void SetDebugHiResQuery() {}

void ApplyINISettings() {}

}  // namespace HavokSystem

namespace HavokSystem { namespace {

ApplyEditorDataFunctor::ApplyEditorDataFunctor() {
    ulTriggerLayer = 0;
    ulSensorLayer = 0;
}

}}  // namespace HavokSystem

namespace HavokSystem {

void HavokStackFunc(const BSThread *apThread, unsigned int auiThreadNum) {
    if (auiThreadNum < bhkMultithreadedSystem::QInstance().QMaxNumHavokJobThreads())
        BSHavok::SetHavokStackSize(apThread, 204800, auiThreadNum + 1);
}

}  // namespace HavokSystem

HavokFileStreambufReader::~HavokFileStreambufReader() {
    if (pFile && bOwned)
        delete pFile;
}

int HavokFileStreambufReader::read(void *apBuf, int aiBytes) {
    return pFile->Read(apBuf, aiBytes);
}

int HavokFileStreambufReader::sysGetFileSize() {
    if (pFile)
        return pFile->GetSize();
    return -1;
}

HavokFileStreambufWriter::~HavokFileStreambufWriter() {
    if (bOwned && pFile)
        delete pFile;
}

int HavokFileStreambufWriter::write(const void *apBuf, int aiBytes) {
    return pFile->Write(apBuf, aiBytes);
}

void HavokFileStreambufWriter::flush() {}
