#pragma once

struct PathFollowerActionExecuteData;
struct PathFollowerActionPrepareData;
struct PathFollowerStateUpdateData;

struct PathFollowerActionPrepareData {
    PathFollowerActionPrepareData() : fSpeedAtNode(0.0f) {}
    float fSpeedAtNode;  // 0x0
};

struct PathFollowerActionExecuteData {
    PathFollowerActionExecuteData() : fNextParameter(0.0f) {}
    float fNextParameter;  // 0x0
};

struct IPathFollowerAction {
    virtual ~IPathFollowerAction();
    virtual bool Init(const PathFollowerStateUpdateData &, float, float &);
    virtual bool Prepare(const PathFollowerStateUpdateData &, PathFollowerActionPrepareData &) = 0;
    virtual bool Execute(const PathFollowerStateUpdateData &, PathFollowerActionExecuteData &) = 0;
};
