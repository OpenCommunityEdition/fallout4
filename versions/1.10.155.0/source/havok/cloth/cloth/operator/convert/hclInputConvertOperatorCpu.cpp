#include "havok/cloth/cloth/buffer/usage/hclbufferusagetracker.h"
#include "havok/cloth/cloth/operator/convert/hclinputconvertoperator.h"
#include "havok/cloth/cloth/transformset/usage/hcltransformsetusagetracker.h"

hclInputConvertOperator::~hclInputConvertOperator() {
}

unsigned int hclInputConvertOperator::spuElfsSupported() const {
    return 1;
}

void hclInputConvertOperator::getBufferUsage(hclBufferUsageTracker &arHclBufferUsageTracker) const {}

void hclInputConvertOperator::getTransformSetUsage(hclTransformSetUsageTracker &arHclTransformSetUsageTracker) const {}
