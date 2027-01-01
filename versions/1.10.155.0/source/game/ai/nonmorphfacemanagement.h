#pragma once

namespace NonMorphFaceManagement { struct InstanceData; }

namespace NonMorphFaceManagement {

struct InstanceData {
    InstanceData(NonMorphFaceManagement::InstanceData & arData);
    InstanceData() : pInstanceData(0) {}
    ~InstanceData();
    NonMorphFaceManagement::InstanceData & operator=(NonMorphFaceManagement::InstanceData & arData);
    bool IsValid() const { return pInstanceData != 0; }
private:
    void * pInstanceData;  // 0x0
};

}  // namespace NonMorphFaceManagement
