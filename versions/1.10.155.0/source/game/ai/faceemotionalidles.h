#pragma once

namespace FaceEmotionalIdles { struct InstanceData; }

namespace FaceEmotionalIdles {

struct InternalManagement;

struct InstanceData {
    InstanceData(FaceEmotionalIdles::InstanceData & arData);
    InstanceData();
    ~InstanceData();
    FaceEmotionalIdles::InstanceData & operator=(FaceEmotionalIdles::InstanceData & arData);
    bool IsValid() const { return uiInstanceHandle != 0xFFFFFFFF; }
private:
    friend struct InternalManagement;
    unsigned int uiInstanceHandle;  // 0x0
};

}  // namespace FaceEmotionalIdles
