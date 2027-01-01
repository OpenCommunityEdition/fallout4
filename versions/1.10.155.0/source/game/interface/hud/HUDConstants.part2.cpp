#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x142a79070
// `dynamic initializer for 'HUDCRC32::HDT_FLASH_METER''   hudconstants.cpp:42
namespace f4m_142a79080 {
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_FLASH_METER;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_HDT_FLASH_METER();

// src: The initializer's string literal supplies the name.
void InitializeHdtFlashMeterFixedString()
{
    BSFixedString_ctor(&HUDCRC32_HDT_FLASH_METER, "HDT_FLASH_METER");
    atexit_f(destroy_HDT_FLASH_METER);
}
}   // namespace f4m_142a79080

// @f4 0x142a790a0
// `dynamic initializer for 'HUDCRC32::HDT_HIDE_METER''   hudconstants.cpp:40
namespace f4m_142a790b0 {
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_HIDE_METER;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_HDT_HIDE_METER();

// src: The initializer's string literal supplies the name.
void InitializeHdtHideMeterFixedString()
{
    BSFixedString_ctor(&HUDCRC32_HDT_HIDE_METER, "HDT_HIDE_METER");
    atexit_f(destroy_HDT_HIDE_METER);
}
}   // namespace f4m_142a790b0

// @f4 0x142a790d0
// `dynamic initializer for 'HUDCRC32::HDT_HIDE_STEALTH_METER''   hudconstants.cpp:46
namespace f4m_142a790e0 {
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_HIDE_STEALTH_METER;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_HDT_HIDE_STEALTH_METER();

// src: The initializer's string literal supplies the name.
void InitializeHdtHideStealthMeterFixedString()
{
    BSFixedString_ctor(&HUDCRC32_HDT_HIDE_STEALTH_METER, "HDT_HIDE_STEALTH_METER");
    atexit_f(destroy_HDT_HIDE_STEALTH_METER);
}
}   // namespace f4m_142a790e0

// @f4 0x142a79100
// `dynamic initializer for 'HUDCRC32::HDT_HIDE_SUBTITLE''   hudconstants.cpp:35
namespace f4m_142a79110 {
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_HIDE_SUBTITLE;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_HDT_HIDE_SUBTITLE();

// src: The initializer's string literal supplies the name.
void InitializeHdtHideSubtitleFixedString()
{
    BSFixedString_ctor(&HUDCRC32_HDT_HIDE_SUBTITLE, "HDT_HIDE_SUBTITLE");
    atexit_f(destroy_HDT_HIDE_SUBTITLE);
}
}   // namespace f4m_142a79110

// @f4 0x142a79130
// `dynamic initializer for 'HUDCRC32::HDT_INVALID''   hudconstants.cpp:22
namespace f4m_142a79140 {
extern unsigned char HUDCRC32_HDT_INVALID[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_HDT_INVALID();

void init_HDT_INVALID()
{
    BSFixedString_ctor_2(HUDCRC32_HDT_INVALID);
    atexit_f(destroy_HDT_INVALID);
}
}   // namespace f4m_142a79140

// @f4 0x142a79150
// `dynamic initializer for 'HUDCRC32::HDT_LOCATION_DISCOVERED''   hudconstants.cpp:43
namespace f4m_142a79160 {
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_LOCATION_DISCOVERED;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_HDT_LOCATION_DISCOVERED();

// src: The initializer's string literal supplies the name.
void InitializeHdtLocationDiscoveredFixedString()
{
    BSFixedString_ctor(&HUDCRC32_HDT_LOCATION_DISCOVERED, "HDT_LOCATION_DISCOVERED");
    atexit_f(destroy_HDT_LOCATION_DISCOVERED);
}
}   // namespace f4m_142a79160

// @f4 0x142a79180
// `dynamic initializer for 'HUDCRC32::HDT_OBJECTIVE_ADDED''   hudconstants.cpp:29
namespace f4m_142a79190 {
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_OBJECTIVE_ADDED;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_HDT_OBJECTIVE_ADDED();

// src: The initializer's string literal supplies the name.
void InitializeHdtObjectiveAddedFixedString()
{
    BSFixedString_ctor(&HUDCRC32_HDT_OBJECTIVE_ADDED, "HDT_OBJECTIVE_ADDED");
    atexit_f(destroy_HDT_OBJECTIVE_ADDED);
}
}   // namespace f4m_142a79190

// @f4 0x142a791b0
// `dynamic initializer for 'HUDCRC32::HDT_OBJECTIVE_COMPLETED''   hudconstants.cpp:30
namespace f4m_142a791c0 {
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_OBJECTIVE_COMPLETED;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_HDT_OBJECTIVE_COMPLETED();

// src: The initializer's string literal supplies the name.
void InitializeHdtObjectiveCompletedFixedString()
{
    BSFixedString_ctor(&HUDCRC32_HDT_OBJECTIVE_COMPLETED, "HDT_OBJECTIVE_COMPLETED");
    atexit_f(destroy_HDT_OBJECTIVE_COMPLETED);
}
}   // namespace f4m_142a791c0

// @f4 0x142a791e0
// `dynamic initializer for 'HUDCRC32::HDT_OBJECTIVE_FAILED''   hudconstants.cpp:31
namespace f4m_142a791f0 {
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_OBJECTIVE_FAILED;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_HDT_OBJECTIVE_FAILED();

// src: The initializer's string literal supplies the name.
void InitializeHdtObjectiveFailedFixedString()
{
    BSFixedString_ctor(&HUDCRC32_HDT_OBJECTIVE_FAILED, "HDT_OBJECTIVE_FAILED");
    atexit_f(destroy_HDT_OBJECTIVE_FAILED);
}
}   // namespace f4m_142a791f0

// @f4 0x142a79210
// `dynamic initializer for 'HUDCRC32::HDT_QUEST_ADDED''   hudconstants.cpp:25
namespace f4m_142a79220 {
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_QUEST_ADDED;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_HDT_QUEST_ADDED();

// src: The initializer's string literal supplies the name.
void InitializeHdtQuestAddedFixedString()
{
    BSFixedString_ctor(&HUDCRC32_HDT_QUEST_ADDED, "HDT_QUEST_ADDED");
    atexit_f(destroy_HDT_QUEST_ADDED);
}
}   // namespace f4m_142a79220

// @f4 0x142a79240
// `dynamic initializer for 'HUDCRC32::HDT_QUEST_COMPLETED''   hudconstants.cpp:26
namespace f4m_142a79250 {
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_QUEST_COMPLETED;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_HDT_QUEST_COMPLETED();

// src: The initializer's string literal supplies the name.
void InitializeHdtQuestCompletedFixedString()
{
    BSFixedString_ctor(&HUDCRC32_HDT_QUEST_COMPLETED, "HDT_QUEST_COMPLETED");
    atexit_f(destroy_HDT_QUEST_COMPLETED);
}
}   // namespace f4m_142a79250

// @f4 0x142a79270
// `dynamic initializer for 'HUDCRC32::HDT_QUEST_FAILED''   hudconstants.cpp:27
namespace f4m_142a79280 {
struct FixedString { const char* text; };
extern FixedString HUDCRC32_HDT_QUEST_FAILED;
void BSFixedString_ctor(FixedString* string, const char* text);

void destroy_HDT_QUEST_FAILED();
int atexit_f(void (*cleanup)());

int init_HDT_QUEST_FAILED()
{
    BSFixedString_ctor(&HUDCRC32_HDT_QUEST_FAILED, "HDT_QUEST_FAILED");
    return atexit_f(destroy_HDT_QUEST_FAILED);
}
}   // namespace f4m_142a79280

// @f4 0x142a792a0
// `dynamic initializer for 'HUDCRC32::HDT_REFRESH_METERS''   hudconstants.cpp:41
namespace f4m_142a792b0 {
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_REFRESH_METERS;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_HDT_REFRESH_METERS();

// src: The initializer's string literal supplies the name.
void InitializeHdtRefreshMetersFixedString()
{
    BSFixedString_ctor(&HUDCRC32_HDT_REFRESH_METERS, "HDT_REFRESH_METERS");
    atexit_f(destroy_HDT_REFRESH_METERS);
}
}   // namespace f4m_142a792b0

// @f4 0x142a792d0
// `dynamic initializer for 'HUDCRC32::HDT_SET_FORCE_SHOW_METER''   hudconstants.cpp:38
namespace f4m_142a792e0 {
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_SET_FORCE_SHOW_METER;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_HDT_SET_FORCE_SHOW_METER();

// src: The initializer's string literal supplies the name.
void InitializeHdtSetForceShowMeterFixedString()
{
    BSFixedString_ctor(&HUDCRC32_HDT_SET_FORCE_SHOW_METER, "HDT_SET_FORCE_SHOW_METER");
    atexit_f(destroy_HDT_SET_FORCE_SHOW_METER);
}
}   // namespace f4m_142a792e0

// @f4 0x142a79300
// `dynamic initializer for 'HUDCRC32::HDT_SET_MODE''   hudconstants.cpp:33
namespace f4m_142a79310 {
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_SET_MODE;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_HDT_SET_MODE();

// src: The initializer's string literal supplies the name.
void InitializeHdtSetModeFixedString()
{
    BSFixedString_ctor(&HUDCRC32_HDT_SET_MODE, "HDT_SET_MODE");
    atexit_f(destroy_HDT_SET_MODE);
}
}   // namespace f4m_142a79310

// @f4 0x142a79330
// `dynamic initializer for 'HUDCRC32::HDT_SHOW_HIT_MARKER''   hudconstants.cpp:37
namespace f4m_142a79340 {
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_SHOW_HIT_MARKER;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_HDT_SHOW_HIT_MARKER();

// src: The initializer's string literal supplies the name.
void InitializeHdtShowHitMarkerFixedString()
{
    BSFixedString_ctor(&HUDCRC32_HDT_SHOW_HIT_MARKER, "HDT_SHOW_HIT_MARKER");
    atexit_f(destroy_HDT_SHOW_HIT_MARKER);
}
}   // namespace f4m_142a79340

// @f4 0x142a79360
// `dynamic initializer for 'HUDCRC32::HDT_SHOW_LOCATION''   hudconstants.cpp:44
namespace f4m_142a79370 {
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_SHOW_LOCATION;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_HDT_SHOW_LOCATION();

// src: The initializer's string literal supplies the name.
void InitializeHdtShowLocationFixedString()
{
    BSFixedString_ctor(&HUDCRC32_HDT_SHOW_LOCATION, "HDT_SHOW_LOCATION");
    atexit_f(destroy_HDT_SHOW_LOCATION);
}
}   // namespace f4m_142a79370

// @f4 0x142a79390
// `dynamic initializer for 'HUDCRC32::HDT_SHOW_STEALTH_METER''   hudconstants.cpp:45
namespace f4m_142a793a0 {
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_SHOW_STEALTH_METER;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_HDT_SHOW_STEALTH_METER();

// src: The initializer's string literal supplies the name.
void InitializeHdtShowStealthMeterFixedString()
{
    BSFixedString_ctor(&HUDCRC32_HDT_SHOW_STEALTH_METER, "HDT_SHOW_STEALTH_METER");
    atexit_f(destroy_HDT_SHOW_STEALTH_METER);
}
}   // namespace f4m_142a793a0

// @f4 0x142a793c0
// `dynamic initializer for 'HUDCRC32::HDT_SHOW_SUBTITLE''   hudconstants.cpp:34
namespace f4m_142a793d0 {
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_SHOW_SUBTITLE;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_HDT_SHOW_SUBTITLE();

// src: The initializer's string literal supplies the name.
void InitializeHdtShowSubtitleFixedString()
{
    BSFixedString_ctor(&HUDCRC32_HDT_SHOW_SUBTITLE, "HDT_SHOW_SUBTITLE");
    atexit_f(destroy_HDT_SHOW_SUBTITLE);
}
}   // namespace f4m_142a793d0

// @f4 0x142a793f0
// `dynamic initializer for 'HUDCRC32::HDT_UPDATE_HUD_OPACITY''   hudconstants.cpp:36
namespace f4m_142a79400 {
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_UPDATE_HUD_OPACITY;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_HDT_UPDATE_HUD_OPACITY();

// src: The initializer's string literal supplies the name.
void InitializeHdtUpdateHudOpacityFixedString()
{
    BSFixedString_ctor(&HUDCRC32_HDT_UPDATE_HUD_OPACITY, "HDT_UPDATE_HUD_OPACITY");
    atexit_f(destroy_HDT_UPDATE_HUD_OPACITY);
}
}   // namespace f4m_142a79400

// @f4 0x142bc8490
// `dynamic atexit destructor for 'HUDCRC32::HDT_FLASH_METER''
namespace f4m_142bc84a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_FLASH_METER;
void BSFixedString_dtor(void *object);

void destroy_HDT_FLASH_METER() { BSFixedString_dtor(&HUDCRC32_HDT_FLASH_METER); }
}   // namespace f4m_142bc84a0

// @f4 0x142bc84a0
// `dynamic atexit destructor for 'HUDCRC32::HDT_HIDE_METER''
namespace f4m_142bc84b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_HIDE_METER;
void BSFixedString_dtor(void *object);

void destroy_HDT_HIDE_METER() { BSFixedString_dtor(&HUDCRC32_HDT_HIDE_METER); }
}   // namespace f4m_142bc84b0

// @f4 0x142bc84b0
// `dynamic atexit destructor for 'HUDCRC32::HDT_HIDE_STEALTH_METER''
namespace f4m_142bc84c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_HIDE_STEALTH_METER;
void BSFixedString_dtor(void *object);

void destroy_HDT_HIDE_STEALTH_METER() { BSFixedString_dtor(&HUDCRC32_HDT_HIDE_STEALTH_METER); }
}   // namespace f4m_142bc84c0

// @f4 0x142bc84c0
// `dynamic atexit destructor for 'HUDCRC32::HDT_HIDE_SUBTITLE''
namespace f4m_142bc84d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_HIDE_SUBTITLE;
void BSFixedString_dtor(void *object);

void destroy_HDT_HIDE_SUBTITLE() { BSFixedString_dtor(&HUDCRC32_HDT_HIDE_SUBTITLE); }
}   // namespace f4m_142bc84d0

// @f4 0x142bc84d0
// `dynamic atexit destructor for 'HUDCRC32::HDT_INVALID''
namespace f4m_142bc84e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_INVALID;
void BSFixedString_dtor(void *object);

void destroy_HDT_INVALID() { BSFixedString_dtor(&HUDCRC32_HDT_INVALID); }
}   // namespace f4m_142bc84e0

// @f4 0x142bc84e0
// `dynamic atexit destructor for 'HUDCRC32::HDT_LOCATION_DISCOVERED''
namespace f4m_142bc84f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_LOCATION_DISCOVERED;
void BSFixedString_dtor(void *object);

void destroy_HDT_LOCATION_DISCOVERED() { BSFixedString_dtor(&HUDCRC32_HDT_LOCATION_DISCOVERED); }
}   // namespace f4m_142bc84f0

// @f4 0x142bc84f0
// `dynamic atexit destructor for 'HUDCRC32::HDT_OBJECTIVE_ADDED''
namespace f4m_142bc8500 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_OBJECTIVE_ADDED;
void BSFixedString_dtor(void *object);

void destroy_HDT_OBJECTIVE_ADDED() { BSFixedString_dtor(&HUDCRC32_HDT_OBJECTIVE_ADDED); }
}   // namespace f4m_142bc8500

// @f4 0x142bc8500
// `dynamic atexit destructor for 'HUDCRC32::HDT_OBJECTIVE_COMPLETED''
namespace f4m_142bc8510 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_OBJECTIVE_COMPLETED;
void BSFixedString_dtor(void *object);

void destroy_HDT_OBJECTIVE_COMPLETED() { BSFixedString_dtor(&HUDCRC32_HDT_OBJECTIVE_COMPLETED); }
}   // namespace f4m_142bc8510

// @f4 0x142bc8510
// `dynamic atexit destructor for 'HUDCRC32::HDT_OBJECTIVE_FAILED''
namespace f4m_142bc8520 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_OBJECTIVE_FAILED;
void BSFixedString_dtor(void *object);

void destroy_HDT_OBJECTIVE_FAILED() { BSFixedString_dtor(&HUDCRC32_HDT_OBJECTIVE_FAILED); }
}   // namespace f4m_142bc8520

// @f4 0x142bc8520
// `dynamic atexit destructor for 'HUDCRC32::HDT_QUEST_ADDED''
namespace f4m_142bc8530 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_QUEST_ADDED;
void BSFixedString_dtor(void *object);

void destroy_HDT_QUEST_ADDED() { BSFixedString_dtor(&HUDCRC32_HDT_QUEST_ADDED); }
}   // namespace f4m_142bc8530

// @f4 0x142bc8530
// `dynamic atexit destructor for 'HUDCRC32::HDT_QUEST_COMPLETED''
namespace f4m_142bc8540 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_QUEST_COMPLETED;
void BSFixedString_dtor(void *object);

void destroy_HDT_QUEST_COMPLETED() { BSFixedString_dtor(&HUDCRC32_HDT_QUEST_COMPLETED); }
}   // namespace f4m_142bc8540

// @f4 0x142bc8540
// `dynamic atexit destructor for 'HUDCRC32::HDT_QUEST_FAILED''
namespace f4m_142bc8550 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_QUEST_FAILED;
void BSFixedString_dtor(void *object);

void destroy_HDT_QUEST_FAILED() { BSFixedString_dtor(&HUDCRC32_HDT_QUEST_FAILED); }
}   // namespace f4m_142bc8550

// @f4 0x142bc8550
// `dynamic atexit destructor for 'HUDCRC32::HDT_REFRESH_METERS''
namespace f4m_142bc8560 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_REFRESH_METERS;
void BSFixedString_dtor(void *object);

void destroy_HDT_REFRESH_METERS() { BSFixedString_dtor(&HUDCRC32_HDT_REFRESH_METERS); }
}   // namespace f4m_142bc8560

// @f4 0x142bc8560
// `dynamic atexit destructor for 'HUDCRC32::HDT_SET_FORCE_SHOW_METER''
namespace f4m_142bc8570 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_SET_FORCE_SHOW_METER;
void BSFixedString_dtor(void *object);

void destroy_HDT_SET_FORCE_SHOW_METER() { BSFixedString_dtor(&HUDCRC32_HDT_SET_FORCE_SHOW_METER); }
}   // namespace f4m_142bc8570

// @f4 0x142bc8570
// `dynamic atexit destructor for 'HUDCRC32::HDT_SET_MODE''
namespace f4m_142bc8580 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_SET_MODE;
void BSFixedString_dtor(void *object);

void destroy_HDT_SET_MODE() { BSFixedString_dtor(&HUDCRC32_HDT_SET_MODE); }
}   // namespace f4m_142bc8580

// @f4 0x142bc8580
// `dynamic atexit destructor for 'HUDCRC32::HDT_SHOW_HIT_MARKER''
namespace f4m_142bc8590 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_SHOW_HIT_MARKER;
void BSFixedString_dtor(void *object);

void destroy_HDT_SHOW_HIT_MARKER() { BSFixedString_dtor(&HUDCRC32_HDT_SHOW_HIT_MARKER); }
}   // namespace f4m_142bc8590

// @f4 0x142bc8590
// `dynamic atexit destructor for 'HUDCRC32::HDT_SHOW_LOCATION''
namespace f4m_142bc85a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_SHOW_LOCATION;
void BSFixedString_dtor(void *object);

void destroy_HDT_SHOW_LOCATION() { BSFixedString_dtor(&HUDCRC32_HDT_SHOW_LOCATION); }
}   // namespace f4m_142bc85a0

// @f4 0x142bc85a0
// `dynamic atexit destructor for 'HUDCRC32::HDT_SHOW_STEALTH_METER''
namespace f4m_142bc85b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_SHOW_STEALTH_METER;
void BSFixedString_dtor(void *object);

void destroy_HDT_SHOW_STEALTH_METER() { BSFixedString_dtor(&HUDCRC32_HDT_SHOW_STEALTH_METER); }
}   // namespace f4m_142bc85b0

// @f4 0x142bc85b0
// `dynamic atexit destructor for 'HUDCRC32::HDT_SHOW_SUBTITLE''
namespace f4m_142bc85c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_SHOW_SUBTITLE;
void BSFixedString_dtor(void *object);

void destroy_HDT_SHOW_SUBTITLE() { BSFixedString_dtor(&HUDCRC32_HDT_SHOW_SUBTITLE); }
}   // namespace f4m_142bc85c0

// @f4 0x142bc85c0
// `dynamic atexit destructor for 'HUDCRC32::HDT_UPDATE_HUD_OPACITY''
namespace f4m_142bc85d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_UPDATE_HUD_OPACITY;
void BSFixedString_dtor(void *object);

void destroy_HDT_UPDATE_HUD_OPACITY() { BSFixedString_dtor(&HUDCRC32_HDT_UPDATE_HUD_OPACITY); }
}   // namespace f4m_142bc85d0
