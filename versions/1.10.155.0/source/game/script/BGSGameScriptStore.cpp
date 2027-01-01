#include "bscore/bsstring.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcelocation.h"
#include "bsresource/bsresourcestream.h"
#include "bsresource/bsresourcestreambase.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobjecttypeinfo.h"
#include "game/script/bgsgamescriptstore.h"

extern const char sScriptCompiledExtC[];
#undef BS_FILE
#define BS_FILE "Script\\BGSGameScriptStore.cpp"
#include <ctype.h>
#include <string.h>
namespace BSResource { struct Location; ErrorCode GetOrCreateStream(const char *apNameText, BSTSmartPointer<Stream> &arpResult, bool abWriteable = false, Location *apOptionalStart = nullptr); }
namespace BSResource { unsigned int QPathSeparator(); }
namespace GameScript { namespace {
const char sScriptCompiledExtC[] = ".pex";
const char *const sScriptsSubfolderNamespaceC = "scripts:";
const unsigned __int64 uiSubFolderNamespaceLenC = strlen(sScriptsSubfolderNamespaceC);
const char *const sScriptFolderRootC = "Scripts/";
const char *const sArchiveOrderFileNameC = "ScriptArchiveOrder.txt";
const char *const sArchiveOrderFileNameNoExtC = "ScriptArchiveOrder";
} }

namespace GameScript { namespace {

BSResource::ID kScriptID(sScriptCompiledExtC);

// The parts of a name are separated by colons, and each of them but the last one is a folder.
void ConvertObjNameToPath(const char *asObjectName, BSFixedString &arsPath) {
    const char *sFirstPositionChar = strchr(asObjectName, ':');
    if (sFirstPositionChar) {
        unsigned int uiNameLen = BSstrlen(asObjectName);
        char *sEditableBuffer = static_cast<char *>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uiNameLen + 1, 8));
        BSstrcpy(sEditableBuffer, uiNameLen + 1, asObjectName);
        char *sCurrentDelimiter = sEditableBuffer + (sFirstPositionChar - asObjectName);
        while (sCurrentDelimiter) {
            *sCurrentDelimiter = BSResource::QPathSeparator();
            sCurrentDelimiter = strchr(sCurrentDelimiter, ':');
        }
        arsPath << sEditableBuffer;
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(sEditableBuffer);
    } else {
        arsPath << asObjectName;
    }
}

// Takes what comes after the last folder "scripts", without the extension.
void ConvertObjPathToName(const char *asPath, BSFixedString &arsObjectName) {
    unsigned int uiPathLen = BSstrlen(asPath);
    char *sEditableBuffer = static_cast<char *>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uiPathLen + 1, 8));
    char *sLowerBuffer = static_cast<char *>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uiPathLen + 1, 8));
    for (unsigned int i = 0; i < uiPathLen + 1; ++i) {
        char cCurChar = asPath[i];
        if (cCurChar == '\\' || cCurChar == '/')
            cCurChar = ':';
        sEditableBuffer[i] = cCurChar;
        sLowerBuffer[i] = tolower(cCurChar);
    }

    char *sNextLocation = strstr(sLowerBuffer, sScriptsSubfolderNamespaceC);
    char *sNextSearchStart = sLowerBuffer;
    char *sObjNameStartLocation = sLowerBuffer;
    while (sNextLocation) {
        // the folder can also have a name that only ends in this
        if (sNextLocation == sNextSearchStart || *(sNextLocation - 1) == ':')
            sObjNameStartLocation = sNextLocation + uiSubFolderNamespaceLenC;
        sNextSearchStart = sNextLocation + uiSubFolderNamespaceLenC;
        sNextLocation = strstr(sNextSearchStart, sScriptsSubfolderNamespaceC);
    }
    sObjNameStartLocation = sEditableBuffer + (sObjNameStartLocation - sLowerBuffer);

    char *sExtLocation = strchr(sObjNameStartLocation, '.');
    if (sExtLocation)
        *sExtLocation = '\0';
    arsObjectName << sObjNameStartLocation;
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(sLowerBuffer);
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(sEditableBuffer);
}

void LoadScriptFromFullFilename(const char *asFilename, BSScript::IVirtualMachine &arkVM) {
    BSFixedString sObjectName;
    ConvertObjPathToName(asFilename, sObjectName);
    // the list names itself, too
    if (BSstricmp(sObjectName, sArchiveOrderFileNameNoExtC) != 0) {
        BSTSmartPointer<BSScript::ObjectTypeInfo> pObjType;
        arkVM.GetScriptObjectType(sObjectName, pObjType);
    }
}

}}  // namespace GameScript

namespace GameScript {

// Loads the scripts in the order that they have in the archive, so that the drive does not need to seek.
void PreloadScriptArchive(BSScript::IVirtualMachine &arkVM) {
    char sFilename[260];
    BSsprintf(sFilename, sizeof(sFilename), "%s%s", sScriptFolderRootC, sArchiveOrderFileNameC);
    BSTSmartPointer<BSResource::Stream> pOrderStream;
    if (BSResource::GetOrCreateStream(sFilename, pOrderStream) == BSResource::EC_NONE &&
        pOrderStream->Open(true, true) == BSResource::EC_NONE) {
        unsigned int uiRemainingSize = pOrderStream->QTotalSize();
        MemoryManager::AutoScrapBuffer kBuffer(uiRemainingSize, 8);
        char *pBuffer = static_cast<char *>(kBuffer.QPtr());
        unsigned int uiBufferPos = 0;
        bool bContinue = true;
        while (bContinue && uiRemainingSize > 0) {
            unsigned __int64 ulBytesRead = 0;
            bContinue = pOrderStream->Read(pBuffer + uiBufferPos, uiRemainingSize, ulBytesRead) == BSResource::EC_NONE && ulBytesRead > 0;
            uiRemainingSize -= static_cast<unsigned int>(ulBytesRead);
            uiBufferPos += static_cast<unsigned int>(ulBytesRead);
        }

        unsigned int uiBufferSize = pOrderStream->QTotalSize() - uiRemainingSize;
        unsigned int uiFilenamePos = 0;
        sFilename[0] = '\0';
        for (unsigned int i = 0; i < uiBufferSize; ++i) {
            char cCurChar = pBuffer[i];
            if (cCurChar == '\r' || cCurChar == '\n' || uiFilenamePos >= sizeof(sFilename)) {
                // the end of a line
                sFilename[BSMIN(static_cast<unsigned int>(sizeof(sFilename) - 1), uiFilenamePos)] = '\0';
                if (sFilename[0] != '\0') {
                    LoadScriptFromFullFilename(sFilename, arkVM);
                    sFilename[0] = '\0';
                    uiFilenamePos = 0;
                }
            } else {
                sFilename[uiFilenamePos++] = cCurChar;
            }
        }
        sFilename[BSMIN(static_cast<unsigned int>(sizeof(sFilename) - 1), uiFilenamePos)] = '\0';
        if (sFilename[0] != '\0')
            LoadScriptFromFullFilename(sFilename, arkVM);
    } else {
        arkVM.PostErrorToLogger("Failed to load script order file - initial load time may be slow", BSScript::ErrorLogger::ERR_WARNING);
    }
}

Store::~Store() {
    Close();
}

bool Store::Open(const char *asName) {
    if (!bOpen) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 239);
        BSFixedString sObjectName;
        ConvertObjNameToPath(asName, sObjectName);
        char sFilename[260];
        BSsprintf(sFilename, sizeof(sFilename), "%s%s%s", sScriptFolderRootC, static_cast<const char *>(sObjectName), sScriptCompiledExtC);
        if (BSResource::GetOrCreateStream(sFilename, spStream) == BSResource::EC_NONE) {
            if (spStream->Open(true, true) == BSResource::EC_NONE) {
                if (!spStream->GetName(sResourceName))
                    sResourceName = BSFixedString::QEmptyString();
                bOpen = true;
                bGood = true;
                ulCurPos = 0;
            }
        }
        if (!bOpen) {
            bGood = false;
            spStream = 0;
        }
    }
    return bGood;
}

void Store::Close() {
    if (bOpen) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 295);
        spStream->Close();
        spStream = 0;
        sResourceName = BSFixedString::QEmptyString();
        bOpen = false;
    }
}

bool Store::GetIsEOS() const {
    return !GetIsOpen() || !GetIsGood() || ulCurPos == spStream->QTotalSize();
}

unsigned __int64 Store::GetSize() const {
    if (GetIsOpen() && GetIsGood())
        return spStream->QTotalSize();
    return 0;
}

unsigned __int64 Store::GetPosition() const {
    if (GetIsOpen() && GetIsGood())
        return ulCurPos;
    return 0xFFFFFFFFFFFFFFFF;
}

BSStorageDefs::ErrorCode Store::Seek(__int64 aiOffset, BSStorageDefs::SeekMode aeSeekMode) const {
    BSStorageDefs::ErrorCode eRetVal = BSStorageDefs::FAILED;
    if (GetIsOpen() && GetIsGood() && !GetIsEOS()) {
        BSResource::SeekMode eSeekMode = BSResource::SM_CUR;
        switch (aeSeekMode) {
        case BSStorageDefs::BEGIN:
            eSeekMode = BSResource::SM_SET;
            break;
        case BSStorageDefs::END:
            eSeekMode = BSResource::SM_END;
            break;
        }
        if (spStream->Seek(aiOffset, eSeekMode, ulCurPos) == BSResource::EC_NONE)
            eRetVal = BSStorageDefs::NONE;
    }
    return eRetVal;
}

BSStorageDefs::ErrorCode Store::Read(unsigned __int64 auiNumBytes, unsigned char *const aucBytes) const {
    BSStorageDefs::ErrorCode eRetVal = BSStorageDefs::NONE;
    if (auiNumBytes > 0) {
        memset(aucBytes, 0, auiNumBytes);
        eRetVal = GetIsEOS() ? BSStorageDefs::FAILED : BSStorageDefs::NONE;
        if (eRetVal == BSStorageDefs::NONE) {
            unsigned __int64 ulBytesLeft = auiNumBytes;
            unsigned __int64 ulBufferPos = 0;
            do {
                unsigned __int64 ulBytesRead = 0;
                if (spStream->Read(aucBytes + ulBufferPos, ulBytesLeft, ulBytesRead) != BSResource::EC_NONE)
                    bGood = false;
                ulCurPos += ulBytesRead;
                ulBufferPos += ulBytesRead;
                ulBytesLeft -= ulBytesRead;
            } while (ulBytesLeft > 0 && !GetIsEOS());
            eRetVal = GetIsGood() && ulBytesLeft == 0 ? BSStorageDefs::NONE : BSStorageDefs::FAILED;
        }
    }
    return eRetVal;
}

}  // namespace GameScript
