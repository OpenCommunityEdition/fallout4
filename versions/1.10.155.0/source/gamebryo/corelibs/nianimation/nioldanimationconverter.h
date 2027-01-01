#pragma once

class NiLookAtController;
class NiObject;
class NiObjectNET;
class NiPathController;
class NiRollController;
class NiStream;
class NiTimeController;

class NiOldAnimationConverter {
public:
    static void Convert(NiStream & kStream, NiObject * pkObject);
protected:
    static void RecurseScene(NiStream & kStream, NiObjectNET * pkObject);
    static void ConvertLookAtController(NiLookAtController * pkController);
    static void ConvertRollController(NiRollController * pkController);
    static void ConvertPathController(NiPathController * pkController);
    static void SynchronizeTimeControllers(const NiTimeController * pkSrc, NiTimeController * pkDest);
};
