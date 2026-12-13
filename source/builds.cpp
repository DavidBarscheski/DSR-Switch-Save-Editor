#include "builds.h"

#include <algorithm>

namespace dsr {

// Starting classes of Dark Souls Remastered: soul level and Vitality, Attunement, Endurance, Strength,
// Dexterity, Resistance, Intelligence, Faith (the in-game class selection screen).
const StartClass kStartClasses[] = {
    {"Warrior", 4, {11, 8, 12, 13, 13, 11, 9, 9}},
    {"Knight", 5, {14, 10, 10, 11, 11, 10, 9, 11}},
    {"Wanderer", 3, {10, 11, 10, 10, 14, 12, 11, 8}},
    {"Thief", 5, {9, 11, 9, 9, 15, 10, 12, 11}},
    {"Bandit", 4, {12, 8, 14, 14, 9, 11, 8, 10}},
    {"Hunter", 4, {11, 9, 11, 12, 14, 11, 9, 9}},
    {"Sorcerer", 3, {8, 15, 8, 9, 11, 8, 15, 8}},
    {"Pyromancer", 1, {10, 12, 11, 12, 9, 12, 10, 8}},
    {"Cleric", 2, {11, 11, 9, 12, 8, 11, 8, 14}},
    {"Deprived", 6, {11, 11, 11, 11, 11, 11, 11, 11}},
};
const size_t kStartClassCount = sizeof(kStartClasses) / sizeof(kStartClasses[0]);

namespace {

enum : size_t { Warrior = 0, Knight, Wanderer, Thief, Bandit, Hunter, Sorcerer, Pyromancer, Cleric, Deprived };

constexpr uint32_t W = 0x00000000u, A = 0x10000000u, Rg = 0x20000000u, G = kGoodsTag; // weapon, armor, ring, goods

// Item ids are the game's own (the same ones the Add screen uses). Where the game has several entries for one
// boss weapon, the one listed on the Add screen is used; they all give the same weapon.
const BuildItem kGiantdad[] = {
    {W, 350000},  // Zweihander
    {W, 1453000}, // Grass Crest Shield
    {W, 1330000}, // Pyromancy Flame
    {A, 590000},  // Mask of the Father
    {A, 531000},  // Giant Armor
    {A, 532000},  // Giant Gauntlets
    {A, 533000},  // Giant Leggings
    {Rg, 100},    // Havel's Ring
    {Rg, 143},    // Ring of Favor and Protection
    {G, 4530},    // Black Flame
};
const BuildItem kBlackKnight[] = {
    {W, 753000},  // Black Knight Greataxe
    {W, 310000},  // Black Knight Sword
    {W, 1474000}, // Black Knight Shield
    {W, 1360000}, // Talisman
    {W, 1332000}, // Ascended Pyromancy Flame
    {A, 320000},  // Black Knight Helm
    {A, 321000},  // Black Knight Armor
    {A, 322000},  // Black Knight Gauntlets
    {A, 323000},  // Black Knight Leggings
    {Rg, 100},    // Havel's Ring
    {Rg, 128},    // Dark Wood Grain Ring
    {G, 5310},    // Wrath of the Gods
    {G, 5010},    // Great Heal
    {G, 4110},    // Great Combustion
};
const BuildItem kSlowWalk[] = {
    {W, 306000},  // Stone Greatsword
    {W, 1051000}, // Dragonslayer Spear
    {W, 1505000}, // Havel's Greatshield
    {A, 530000},  // Giant Helm
    {A, 531000},  // Giant Armor
    {A, 532000},  // Giant Gauntlets
    {A, 533000},  // Giant Leggings
    {Rg, 143},    // Ring of Favor and Protection
    {Rg, 109},    // Bloodbite Ring
};
const BuildItem kBleed[] = {
    {W, 1151000}, // Lifehunt Scythe
    {W, 9010000}, // Gold Tracer
    {W, 9002000}, // Bloodshield
    {W, 1330000}, // Pyromancy Flame
    {A, 202000},  // Gauntlets of Thorns
    {Rg, 143},    // Ring of Favor and Protection
    {Rg, 100},    // Havel's Ring
    {G, 4530},    // Black Flame
};
const BuildItem kQuality[] = {
    {W, 1100000}, // Halberd
    {W, 9010000}, // Gold Tracer
    {W, 1452000}, // Tower Kite Shield
    {W, 1330000}, // Pyromancy Flame
    {Rg, 143},    // Ring of Favor and Protection
    {Rg, 146},    // Wolf Ring
    {G, 4500},    // Great Chaos Fireball
    {G, 4040},    // Fire Tempest
};
const BuildItem kCrestfallen[] = {
    {W, 201000},  // Longsword
    {W, 1450000}, // Heater Shield
    {A, 171000},  // Chain Armor
    {A, 172000},  // Leather Gauntlets
    {A, 173000},  // Chain Leggings
    {Rg, 143},    // Ring of Favor and Protection
    {Rg, 146},    // Wolf Ring
};
const BuildItem kPyromancer[] = {
    {W, 406000},  // Quelaag's Furysword
    {W, 1330000}, // Pyromancy Flame
    {W, 1450000}, // Heater Shield
    {A, 540000},  // Crown of the Dark Sun
    {Rg, 128},    // Dark Wood Grain Ring
    {Rg, 115},    // Bellowing Dragoncrest Ring
    {G, 4500},    // Great Chaos Fireball
    {G, 4400},    // Power Within
    {G, 4110},    // Great Combustion
    {G, 4040},    // Fire Tempest
    {G, 4060},    // Fire Whip
    {G, 4200},    // Poison Mist
};
const BuildItem kSorcerer[] = {
    {W, 309000},  // Moonlight Greatsword
    {W, 204000},  // Balder Side Sword
    {W, 1306000}, // Tin Crystallization Catalyst
    {A, 540000},  // Crown of the Dark Sun
    {Rg, 143},    // Ring of Favor and Protection
    {Rg, 115},    // Bellowing Dragoncrest Ring
    {G, 3120},    // Crystal Magic Weapon
    {G, 3070},    // Crystal Soul Spear
    {G, 3050},    // Homing Crystal Soulmass
};
const BuildItem kFaith[] = {
    {W, 301000},  // Claymore
    {W, 204000},  // Balder Side Sword
    {W, 1366000}, // Darkmoon Talisman
    {W, 1450000}, // Heater Shield
    {A, 540000},  // Crown of the Dark Sun
    {Rg, 143},    // Ring of Favor and Protection
    {Rg, 146},    // Wolf Ring
    {G, 5510},    // Great Lightning Spear
    {G, 5320},    // Emit Force
    {G, 5900},    // Sunlight Blade
    {G, 5310},    // Wrath of the Gods
    {G, 5040},    // Replenishment
    {G, 5610},    // Great Magic Barrier
};
const BuildItem kKirk[] = {
    {W, 207000},  // Barbed Straight Sword
    {W, 1470000}, // Spiked Shield
    {W, 1330000}, // Pyromancy Flame
    {A, 200000},  // Helm of Thorns
    {A, 201000},  // Armor of Thorns
    {A, 202000},  // Gauntlets of Thorns
    {A, 203000},  // Leggings of Thorns
    {Rg, 143},    // Ring of Favor and Protection
    {Rg, 100},    // Havel's Ring
    {G, 4500},    // Great Chaos Fireball
    {G, 4040},    // Fire Tempest
};
const BuildItem kArtorias[] = {
    {W, 9012000}, // Abyss Greatsword
    {W, 9014000}, // Cleansing Greatshield
    {W, 1330000}, // Pyromancy Flame
    {A, 660000},  // Helm of Artorias
    {A, 661000},  // Armor of Artorias
    {A, 662000},  // Gauntlets of Artorias
    {A, 663000},  // Leggings of Artorias
    {Rg, 143},    // Ring of Favor and Protection
    {Rg, 146},    // Wolf Ring
    {G, 4400},    // Power Within
    {G, 4530},    // Black Flame
};

#define ITEMS(a) a, sizeof(a) / sizeof(a[0])

} // namespace

// Stats and gear are taken from the published guides named in `credit` (numbers and item lists only).
// Stats: Vitality, Attunement, Endurance, Strength, Dexterity, Resistance, Intelligence, Faith.
const BuildDef kBuilds[] = {
    {"Giantdad", "Tank", Bandit, 99, {48, 12, 66, 16, 10, 11, 8, 10}, ITEMS(kGiantdad),
     "Community build, as written up by GameSkinny and Screen Rant",
     "The guides use a Chaos Zweihander; this adds the plain one. They only list Vitality, Attunement, Endurance, "
     "Strength and Dexterity, so the rest stay at the Bandit's start."},
    {"Black Knight", "Strength", Bandit, 120, {47, 14, 40, 36, 18, 11, 8, 28}, ITEMS(kBlackKnight),
     "Baal-Avatar, Fextralife Dark Souls wiki",
     "The guide gives no soul level; 120 is what its stats add up to for a Bandit."},
    {"Slow-Walk", "Tank", Warrior, 120, {60, 8, 30, 50, 25, 11, 9, 9}, ITEMS(kSlowWalk),
     "JerpDoesGames, as listed by TheGamer", ""},
    {"Bleed", "Dexterity", Warrior, 120, {50, 12, 50, 16, 45, 11, 9, 9}, ITEMS(kBleed),
     "TheGamer; same stats in Gamers Decide's bleed build", ""},
    {"Quality", "Quality", Warrior, 120, {41, 12, 40, 40, 40, 11, 9, 9}, ITEMS(kQuality), "TheGamer", ""},
    {"Crestfallen Warrior", "Quality", Warrior, 120, {45, 8, 40, 40, 40, 11, 9, 9}, ITEMS(kCrestfallen), "TheGamer",
     "Plain gear you can find early, for a knight look."},
    {"Pure Pyromancer", "Pyromancy", Warrior, 120, {50, 28, 36, 13, 45, 11, 10, 9}, ITEMS(kPyromancer),
     "TheGamer; same stats in Gamers Decide's pyromancer build",
     "The Pyromancer class starts with 12 Resistance, so start as a Warrior or Hunter to match these stats."},
    {"MLG Sorcerer", "Sorcery", Warrior, 120, {38, 19, 25, 16, 40, 11, 44, 9}, ITEMS(kSorcerer),
     "TheGamer", ""},
    {"Faith", "Faith", Cleric, 120, {44, 23, 35, 16, 14, 11, 9, 50}, ITEMS(kFaith),
     "TheGamer; same stats in Gamers Decide's pure faith build",
     "The guides use a Divine Claymore; this adds the plain one."},
    {"Kirk, Knight of Thorns", "Dexterity", Warrior, 120, {45, 16, 40, 27, 45, 11, 9, 9}, ITEMS(kKirk), "TheGamer", ""},
    {"Knight Artorias", "Strength", Warrior, 120, {43, 12, 42, 31, 27, 11, 18, 18}, ITEMS(kArtorias), "TheGamer", ""},
};
const size_t kBuildCount = sizeof(kBuilds) / sizeof(kBuilds[0]);

#undef ITEMS

size_t buildItemAddable(const BuildItem& it) {
    for (size_t a = 0; a < kNormalAddableCount; a++)
        if (kAddableItems[a].tag == it.tag && kAddableItems[a].id == it.id) return a;
    return kAddableCount;
}

uint32_t buildTarget(const Save& s, const BuildDef& b, size_t stat) {
    if (stat >= kStatCount) return 0;
    return std::max<uint32_t>(s.get(kFirstStat + stat), b.stats[stat]);
}

uint32_t buildLevelFor(const Save& s, const BuildDef& b) {
    int64_t sum = 0;
    for (size_t i = 0; i < kStatCount; i++) sum += buildTarget(s, b, i);
    const FieldDef& lv = kFields[kFieldLevel];
    return (uint32_t)std::max<int64_t>(lv.minV, std::min<int64_t>(lv.maxV, sum - s.levelOffset()));
}

BuildState buildState(const Save& s, const BuildDef& b) {
    BuildState st;
    for (size_t i = 0; i < kStatCount; i++)
        if (s.get(kFirstStat + i) < b.stats[i]) st.statsToRaise++;
    for (size_t k = 0; k < b.itemCount; k++) {
        size_t a = buildItemAddable(b.items[k]);
        if (a >= kAddableCount) continue;
        if (s.addedThisSession(a)) st.staged++;
        else if (s.owns(a)) st.owned++;
        else st.missing++;
    }
    return st;
}

BuildApplyResult applyBuild(Save& s, const BuildDef& b) {
    BuildApplyResult r;
    if (!s.editable()) return r;
    for (size_t i = 0; i < kStatCount; i++) {
        if (s.get(kFirstStat + i) < b.stats[i]) {
            s.set(kFirstStat + i, b.stats[i]);
            r.statsRaised++;
        }
    }
    for (size_t k = 0; k < b.itemCount; k++) {
        size_t a = buildItemAddable(b.items[k]);
        if (a >= kAddableCount || s.owns(a)) continue; // owned (or already added): leave it alone
        AddResult res = s.addItem(a, 1);
        if (res == AddResult::Added) r.itemsAdded++;
        else r.itemsFailed++;
    }
    return r;
}

size_t undoBuild(Save& s, const BuildDef& b) {
    if (!s.editable()) return 0;
    size_t n = 0;
    for (size_t i = kFirstStat; i <= kLastStat; i++) {
        if (s.changed(i)) n++;
        s.revert(i);
    }
    s.revert(kFieldLevel);
    for (size_t k = 0; k < b.itemCount; k++) {
        size_t a = buildItemAddable(b.items[k]);
        if (a < kAddableCount && s.revertAdded(a)) n++;
    }
    return n;
}

} // namespace dsr
