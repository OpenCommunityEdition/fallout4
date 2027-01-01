#pragma once

namespace NonMorphFaceManagement { struct InstanceData; }

namespace NonMorphFaceManagement {

struct InstanceData {
    InstanceData(NonMorphFaceManagement::InstanceData & arData);
    InstanceData();
    ~InstanceData();
    NonMorphFaceManagement::InstanceData & operator=(NonMorphFaceManagement::InstanceData & arData);
    bool IsValid() const;
private:
    void * pInstanceData;  // 0x0
};

}  // namespace NonMorphFaceManagement
