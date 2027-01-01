#pragma once

class hclOperator;
class hclOperatorExecutionData;

class hclOperatorDispatcher {
public:
    static void _dispatchCpu(const hclOperator *, const hclOperatorExecutionData &);
};
