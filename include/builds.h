#pragma once
// Preset character builds for the Builds screen. Platform-independent, so the logic is unit-tested on a PC.
//
// A build is a set of target stats (Vitality..Faith, the order of kFields[kFirstStat..kLastStat]) plus the
// gear it is played with. Applying a build only ever RAISES stats (a character can never go below the
// starting values of its class) and adds the gear you do not own yet, at +0. Undo puts the eight stats
// back to the file and removes the gear the build added in this session.
#include <cstddef>
#include <cstdint>

#include "save.h"

namespace dsr {

constexpr size_t kStatCount = kLastStat - kFirstStat + 1; // 8

struct StartClass {
    const char* name;
    uint32_t level;
    uint8_t stats[kStatCount];
};
extern const StartClass kStartClasses[];
extern const size_t kStartClassCount;

struct BuildItem {
    uint32_t tag, id; // matches an entry of kAddableItems
};

struct BuildDef {
    const char* name;
    const char* style;       // "Strength", "Tank", ...
    size_t startClass;       // index into kStartClasses: the class the guide's level is counted from
    uint32_t guideLevel;     // soul level the guide's stats add up to for that class
    uint8_t stats[kStatCount];
    const BuildItem* items;
    size_t itemCount;
    const char* credit;      // who made or published the build
    const char* note;        // what this preset changes from the guide, or "" if nothing
};
extern const BuildDef kBuilds[];
extern const size_t kBuildCount;

// Index into kAddableItems for a build item (searching the normal list only), or kAddableCount if unknown.
size_t buildItemAddable(const BuildItem& it);

// The value a stat ends up at when the build is applied: the build's value, or the current one if that is higher.
uint32_t buildTarget(const Save& s, const BuildDef& b, size_t stat); // stat in [0, kStatCount)

// Level the character would have after applying the build (uses the save's own level offset).
uint32_t buildLevelFor(const Save& s, const BuildDef& b);

struct BuildState {
    size_t statsToRaise = 0;   // stats below the build's value
    size_t owned = 0;          // gear already in the inventory (in the file as loaded)
    size_t staged = 0;         // gear added in this session
    size_t missing = 0;        // gear that applying would add
    bool applied() const { return statsToRaise == 0 && missing == 0; }
};
BuildState buildState(const Save& s, const BuildDef& b);

struct BuildApplyResult {
    size_t statsRaised = 0;
    size_t itemsAdded = 0;
    size_t itemsFailed = 0;    // no free slot, or the item could not be added
};
// Raises stats to the build's values and adds missing gear (one of each, +0). Nothing happens on a read-only save.
BuildApplyResult applyBuild(Save& s, const BuildDef& b);

// Puts Vitality..Faith (and Level) back to the file and removes this build's gear that was added in this
// session. Returns the number of things undone (stats plus items).
size_t undoBuild(Save& s, const BuildDef& b);

} // namespace dsr
