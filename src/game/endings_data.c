#include "game/endings_data.h"

static const EndingInfo ENDINGS[NUM_ENDINGS] = {
    { 1,  "The Null-Set Wanderer",       "Equilibrium",  "Your choices cancel cleanly to zero; you step beyond the Citadel as a silent observer of pure axioms." },
    { 2,  "Keeper of the First Axiom",   "Order",        "You inherit the Truth Lantern and preserve the Boolean Pillars against the creeping fog of paradox." },
    { 3,  "Architect of the Dual",       "Duality",      "By flipping AND into OR across the spire, you reshape the realm into a mirrored sanctuary of logic." },
    { 4,  "Sovereign of the Venn",       "Synthesis",    "You unite all warring scholar guilds into a single harmonious union with zero wasted overlap." },
    { 5,  "Cartographer of Subsets",     "Discovery",    "With the Power-Set Prism, you map 2^n hidden worlds and unlock doors no mortal knew existed." },
    { 6,  "The Bijection Messenger",     "Precision",    "Every lock in the kingdom answers your one-to-one key; peace spreads across every connected tower." },
    { 7,  "Ending 7 (WIP)",  "TBD", "Pending." },
    { 8,  "Ending 8 (WIP)",  "TBD", "Pending." },
    { 9,  "Ending 9 (WIP)",  "TBD", "Pending." },
    { 10, "Ending 10 (WIP)", "TBD", "Pending." },
    { 11, "Ending 11 (WIP)", "TBD", "Pending." },
    { 12, "Ending 12 (WIP)", "TBD", "Pending." },
    { 13, "Ending 13 (WIP)", "TBD", "Pending." },
    { 14, "Ending 14 (WIP)", "TBD", "Pending." },
    { 15, "Ending 15 (WIP)", "TBD", "Pending." },
    { 16, "Ending 16 (WIP)", "TBD", "Pending." },
    { 17, "Ending 17 (WIP)", "TBD", "Pending." },
    { 18, "Ending 18 (WIP)", "TBD", "Pending." }
};

const EndingInfo *endings_get(i32 ending_id) {
    if (ending_id < 1 || ending_id > NUM_ENDINGS) return &ENDINGS[0];
    return &ENDINGS[ending_id - 1];
}
