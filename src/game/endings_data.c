#include "game/endings_data.h"

static const EndingInfo ENDINGS[NUM_ENDINGS] = {
    { 1,  "The Null-Set Wanderer",       "Equilibrium",  "Your choices cancel cleanly to zero; you step beyond the Citadel as a silent observer of pure axioms." },
    { 2,  "Keeper of the First Axiom",   "Order",        "You inherit the Truth Lantern and preserve the Boolean Pillars against the creeping fog of paradox." },
    { 3,  "Architect of the Dual",       "Duality",      "By flipping AND into OR across the spire, you reshape the realm into a mirrored sanctuary of logic." },
    { 4,  "Sovereign of the Venn",       "Synthesis",    "You unite all warring scholar guilds into a single harmonious union with zero wasted overlap." },
    { 5,  "Cartographer of Subsets",     "Discovery",    "With the Power-Set Prism, you map 2^n hidden worlds and unlock doors no mortal knew existed." },
    { 6,  "The Bijection Messenger",     "Precision",    "Every lock in the kingdom answers your one-to-one key; peace spreads across every connected tower." },
    { 7,  "Euler's Sky-Walker",          "Traversal",    "You cross every sky-bridge of the Graph Citadel exactly once, earning the title of Grand Eulerian." },
    { 8,  "Warden of the Spanning Tree", "Efficiency",   "Cutting every redundant cycle, you leave behind a lean, unbreakable network of n-1 bridges." },
    { 9,  "Master of the Complete Clique","Unity",       "Every tower links directly to all others; knowledge flows instantaneously across the Citadel." },
    { 10, "The Pigeonhole Oracle",       "Certainty",    "No secret can hide from your counting proofs—inevitability itself bends to your foresight." },
    { 11, "Lord of Permutations",        "Discipline",   "Sequence and ceremony reign supreme as you orchestrate the Citadel's grand clockwork." },
    { 12, "Sage of Combinations",        "Wisdom",       "Unburdened by order, you choose the finest council of scholars to guide the realm for centuries." },
    { 13, "Weaver of Recurrences",       "Continuity",   "Each era builds inductively upon the last, turning the Citadel into a living Fibonacci monument." },
    { 14, "The Contrapositive Knight",   "Valor",        "When direct assault fails, you prove victory from the reverse—and the shadow gates yield." },
    { 15, "Alchemist of Modular Rings",  "Harmony",      "Cycle after cycle resolves in congruence; the Sanctum's chimes ring in eternal prime resonance." },
    { 16, "Breaker of the Tautology",    "Rebellion",    "You shatter the rigid brass axioms, freeing the citizens to invent new theorems of their own." },
    { 17, "The Parity Phantom",          "Mystery",      "Balanced on the razor edge of odd and even bits, you vanish into legend as the Citadel's ghost." },
    { 18, "Grand Mathematician Supreme", "Ascension",    "Maximum XOR resonance and puzzle mastery align—you ascend as the immortal Steward of Discrete Truth!" }
};

const EndingInfo *endings_get(i32 ending_id) {
    if (ending_id < 1 || ending_id > NUM_ENDINGS) return &ENDINGS[0];
    return &ENDINGS[ending_id - 1];
}
