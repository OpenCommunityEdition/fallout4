#pragma once

class BGSFormChanges;

struct DeleteFormChangesBufferFunctor {
    void operator()(unsigned int, const BGSFormChanges &);
};
