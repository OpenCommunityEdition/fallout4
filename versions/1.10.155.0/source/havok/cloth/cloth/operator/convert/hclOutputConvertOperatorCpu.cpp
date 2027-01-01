#include "havok/cloth/cloth/buffer/usage/hclbufferusagetracker.h"
#include "havok/cloth/cloth/operator/convert/hcloutputconvertoperator.h"
#include "havok/cloth/cloth/transformset/usage/hcltransformsetusagetracker.h"

hclOutputConvertOperator::~hclOutputConvertOperator() {
}

unsigned int hclOutputConvertOperator::spuElfsSupported() const {
    return 1;
}

void hclOutputConvertOperator::getBufferUsage(hclBufferUsageTracker &arHclBufferUsageTracker) const {}

void hclOutputConvertOperator::getTransformSetUsage(hclTransformSetUsageTracker &arHclTransformSetUsageTracker) const {}
