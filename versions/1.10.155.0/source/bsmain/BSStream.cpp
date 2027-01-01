#include "bsmain/bsstream.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

bool BSStream::Load(char *apFileName, unsigned __int64 apStream) {
    return NiStream::Load(apFileName, apStream);
}

bool BSStream::Save(char *&apcBuffer, unsigned __int64 &auiBufferSize) {
    return NiStream::Save(apcBuffer, auiBufferSize);
}

bool BSStream::Load(NiBinaryStream *apFileName) {
    return NiStream::Load(apFileName);
}

bool BSStream::Save(NiBinaryStream *apFileName) {
    return NiStream::Save(apFileName);
}

bool BSStream::Load(const char *apFileName) {
    return Load(apFileName, 0);
}

void BSStream::FreeAllObjects() {
    RemoveAllObjects();
    m_uiLinkIndex = 0;
    m_uiLinkBlockIndex = 0;
    FreeLoadData();
}
