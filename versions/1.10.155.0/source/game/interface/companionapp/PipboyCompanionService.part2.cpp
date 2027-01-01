#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <string>
#include <windows.h>
#include <new>
#include <cstdint>

// @f4 0x1409fd370
// PipboyCompanionService::SendDataUpdate   pipboycompanionservice.cpp:129
namespace f4m_1409fd380 {
class BSByteBuffer {
public:
    void Clear();

    uint8_t auiData00[0x18];
    uint8_t* pBuffer;  // +0x18
    uint8_t auiData20[8];
    uint64_t uiSize;   // +0x28
};

class BSBinarySerializer {
public:
    BSBinarySerializer(BSByteBuffer& arBuffer);

    BSByteBuffer* pBuffer;
};

class PipboyDataManager {
public:
    void SerializeChanges(BSBinarySerializer& arSerializer, bool abFullSync);

    uint8_t auiData00[0x15];
    bool bHasChanges;  // +0x15
};

extern PipboyDataManager* DAT_1458d0af0;  // the PipboyDataManager singleton

class BSCompanionConnection {
public:
    enum MESSAGE_TYPE : uint8_t {  // values not needed here
    };

    void QueueMessage(const uint8_t* apMessage, uint64_t aSize, MESSAGE_TYPE aType);
};

template <class T>
class BSCompanionService {
public:
    virtual ~BSCompanionService();

    uint32_t uiData08;
    BSSpinLock kConnectionLock;  // +0x0C
    uint32_t uiData14;
    BSCompanionConnection* pConnection;  // +0x18
    uint8_t auiData20[0x170];
    volatile bool bShuttingDown;  // +0x190 (read as a volatile flag)
    uint8_t auiData191[7];
};

class PipboyCompanionService : public BSCompanionService<PipboyCompanionService> {
public:
    void SendDataUpdate();

    void* pLocalMapRenderedSink;      // +0x198: BSTEventSink<LocalMapRendered::Event>
    void* pLocalMapPostRenderedSink;  // +0x1A0: BSTEventSink<LocalMapPostRendered::Event>
    volatile bool bFullSyncDone;  // +0x1A8
    volatile long UpdateSentThisFrame;  // +0x1AC
    uint8_t* pCachedMapData;  // +0x1B0
    uint32_t pCachedMapMemorySize;  // +0x1B8
    void* spLocalMapTexture;  // +0x1C0: NiPointer<NiTexture>
    BSByteBuffer SerializationBuffer;  // +0x1C8
};

// src: PC_PDB_2019 0x1409fd380
void PipboyCompanionService::SendDataUpdate()
{
    if (_InterlockedCompareExchange(&UpdateSentThisFrame, 1, 0) == 0) {
        BSAutoLock<BSSpinLock> kAutoLock(kConnectionLock);
        if (pConnection && !bShuttingDown) {
        PipboyDataManager* pManager = DAT_1458d0af0;
        if (!bFullSyncDone || pManager->bHasChanges) {
            BSBinarySerializer kSerializer(SerializationBuffer);
            pManager->SerializeChanges(kSerializer, !bFullSyncDone);
            pConnection->QueueMessage(SerializationBuffer.pBuffer, SerializationBuffer.uiSize, static_cast<BSCompanionConnection::MESSAGE_TYPE>(3));
            SerializationBuffer.Clear();
            bFullSyncDone = true;
        }
        }
    }
}
}   // namespace f4m_1409fd380

// @f4 0x1409fd480
// PipboyCompanionService::ReceiveCompanionCommands   pipboycompanionservice.cpp:150
namespace f4m_1409fd490 {
inline void operator delete(void* memory) {
    MemoryManager::Instance().Deallocate(memory, false);
}

namespace Json {
enum ValueType { nullValue };
class Value {
public:
    Value(ValueType type = nullValue);
    ~Value();
    unsigned __int64 value_;
    unsigned type_;
    void* comments_;
    size_t start_, limit_;
};
class Writer {
public:
    virtual ~Writer();
    virtual std::string write(const Value&) = 0;
};
class FastWriter : public Writer {
public:
    FastWriter();
    ~FastWriter() {}
    virtual std::string write(const Value&);
    std::string document_;
    bool yamlCompatiblityEnabled_, dropNullPlaceholders_, omitEndingLineFeed_;
};
}

class PipboyCommandResult {
public:
    virtual ~PipboyCommandResult();
    virtual void Serialize(Json::Value&) const;
    unsigned uiCommandId;
    bool bSuccess, bRefresh;
};
class PipboyCommand {
public:
    virtual ~PipboyCommand();
    const PipboyCommandResult* Validate();
    const PipboyCommandResult* Execute();
};
class BSCompanionConnection {
public:
    enum MESSAGE_TYPE : unsigned char { commandResult = 6 };
    bool IsReceptionQueueEmpty();
    Json::Value UnqueueReceivedMessage();
    void QueueMessage(const unsigned char*, size_t, MESSAGE_TYPE);
    void ClearReceptionQueue();
};
class PipboyDataManager;
extern bool PipboyDataManager_IsDataAvailable(const PipboyDataManager*);
extern PipboyDataManager* DAT_1458d0af0;

class PipboyCompanionService {
public:
    char connectionState[12];
    BSSpinLock ConnectionLock;
    BSCompanionConnection* pConnection;
    char threadState[0x170];
    volatile bool bShouldCleanConnection;
    void ReceiveCompanionCommands();
private:
    static PipboyCommand* CreateCommand(Json::Value&);
};

// src: PC_PDB_2019 0x1409fd490
void PipboyCompanionService::ReceiveCompanionCommands() {
    BSAutoLock<BSSpinLock> lock(ConnectionLock);
    if (pConnection && !bShouldCleanConnection) {
        if (PipboyDataManager_IsDataAvailable(DAT_1458d0af0)) {
            while (!pConnection->IsReceptionQueueEmpty()) {
                Json::Value commandData = pConnection->UnqueueReceivedMessage();
                PipboyCommand* command = CreateCommand(commandData);
                if (command) {
                    const PipboyCommandResult* result = command->Validate();
                    if (result->bSuccess) result = command->Execute();
                    if (result->bRefresh) {
                        Json::Value json;
                        result->Serialize(json);
                        std::string resultMessage = Json::FastWriter().write(json);
                        pConnection->QueueMessage(reinterpret_cast<const unsigned char*>(resultMessage.c_str()),
                                                  resultMessage.size(), BSCompanionConnection::commandResult);
                    }
                    delete command;
                }
            }
        } else {
            pConnection->ClearReceptionQueue();
        }
    }
}
}   // namespace f4m_1409fd490

// @f4 0x1409fda60
// PipboyCompanionService::CreateCommand   pipboycompanionservice.cpp:206
namespace f4m_1409fda70 {
extern void* AllocateDefaultAlignedBytes(size_t aSize);

// src: PC_PDB_2019 0x1409fda70
class BSFixedStringCS {
public:
    const char* data;
    const char* QString() const;
};

extern "C" {
    extern BSFixedStringCS PipboyCompanionService_CommandIdKeySC;
    extern BSFixedStringCS PipboyCompanionService_CommandTypeKeySC;
    extern BSFixedStringCS PipboyCompanionService_CommandArgumentsKeySC;
}

namespace Json {

class Value {
public:
    uint64_t m_storage[5];
    Value& operator[](const char* key);
    unsigned int asUInt() const;
};

} // namespace Json

// src: PC_PDB_2019 0x1409fda70
class PipboyCommand {
public:
    uint64_t m_baseFields[4];

    static void* operator new(size_t aSize) {
        return AllocateDefaultAlignedBytes(aSize);
    }

    virtual ~PipboyCommand();
    virtual void Init(Json::Value& arArgs);
};

class UseItemCommand : public PipboyCommand {
public:
    uint64_t m_extra[2];
    UseItemCommand(unsigned int aId);
};

class DropItemCommand : public PipboyCommand {
public:
    uint64_t m_extra[5];
    DropItemCommand(unsigned int aId);
};

class SetQuickkeyCommand : public PipboyCommand {
public:
    uint64_t m_extra[5];
    SetQuickkeyCommand(unsigned int aId);
};

class ToggleComponentFavoriteCommand : public PipboyCommand {
public:
    uint64_t m_extra[1];
    ToggleComponentFavoriteCommand(unsigned int aId);
};

class SortInventoryCommand : public PipboyCommand {
public:
    uint64_t m_extra[1];
    SortInventoryCommand(unsigned int aId);
};

class ToggleQuestActiveStatusCommand : public PipboyCommand {
public:
    uint64_t m_extra[2];
    ToggleQuestActiveStatusCommand(unsigned int aId);
};

class SetCustomMapMarkerCommand : public PipboyCommand {
public:
    uint64_t m_extra[2];
    SetCustomMapMarkerCommand(unsigned int aId);
};

class RemoveCustomMapMarkerCommand : public PipboyCommand {
public:
    RemoveCustomMapMarkerCommand(unsigned int aId);
};

class CheckFastTravelCommand : public PipboyCommand {
public:
    CheckFastTravelCommand(unsigned int aId);
};

class FastTravelCommand : public PipboyCommand {
public:
    uint64_t m_extra[1];
    FastTravelCommand(unsigned int aId);
};

class ToggleRadioStationCommand : public PipboyCommand {
public:
    uint64_t m_extra[1];
    ToggleRadioStationCommand(int aId);
};

class LocalMapSnapshotCommand : public PipboyCommand {
public:
    LocalMapSnapshotCommand(unsigned int aId);
};

class ClearIdleCommand : public PipboyCommand {
public:
    ClearIdleCommand(unsigned int aId);
};

class CheckHardcoreFastTravelCommand : public PipboyCommand {
public:
    uint64_t m_extra[1];
    CheckHardcoreFastTravelCommand(unsigned int aId);
};

// src: PC_PDB_2019 0x1409fda70
class PipboyCompanionService {
public:
    static PipboyCommand* CreateCommand(Json::Value& arCommandData);
};

// src: PC_PDB_2019 0x1409fda70
PipboyCommand* PipboyCompanionService::CreateCommand(Json::Value& arCommandData) {
    unsigned int uiId = arCommandData[PipboyCompanionService_CommandIdKeySC.QString()].asUInt();
    int iType = static_cast<int>(arCommandData[PipboyCompanionService_CommandTypeKeySC.QString()].asUInt());
    Json::Value& rArgs = arCommandData[PipboyCompanionService_CommandArgumentsKeySC.QString()];

    PipboyCommand* pCommand = nullptr;
    switch (iType) {
    case 5:
        pCommand = new ToggleQuestActiveStatusCommand(uiId);
        break;
    case 6:
        pCommand = new SetCustomMapMarkerCommand(uiId);
        break;
    case 7:
        pCommand = new RemoveCustomMapMarkerCommand(uiId);
        break;
    case 8:
        pCommand = new CheckFastTravelCommand(uiId);
        break;
    case 9:
        pCommand = new FastTravelCommand(uiId);
        break;
    case 12:
        pCommand = new ToggleRadioStationCommand(static_cast<int>(uiId));
        break;
    case 0:
        pCommand = new UseItemCommand(uiId);
        break;
    case 1:
        pCommand = new DropItemCommand(uiId);
        break;
    case 2:
        pCommand = new SetQuickkeyCommand(uiId);
        break;
    case 4:
        pCommand = new SortInventoryCommand(uiId);
        break;
    case 3:
        pCommand = new ToggleComponentFavoriteCommand(uiId);
        break;
    case 13:
        pCommand = new LocalMapSnapshotCommand(uiId);
        break;
    case 14:
        pCommand = new ClearIdleCommand(uiId);
        break;
    case 15:
        pCommand = new CheckHardcoreFastTravelCommand(uiId);
        break;
    default:
        break;
    }

    if (pCommand) {
        pCommand->Init(rArgs);
    }
    return pCommand;
}
}   // namespace f4m_1409fda70
