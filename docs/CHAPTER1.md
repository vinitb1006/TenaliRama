# Chapter 1 — "The Door of Wit" (Full Design & Script)

> Original narrative based on public-domain Tenali Rama folk tradition. All dialogue written for this game.

## Logline

Vijayanagara, 1520 CE. A penniless poet named Tenali Rama arrives at the greatest city in the world with nothing but his wits. The court of Emperor Krishnadevaraya opens for no flatterer — Rama must earn his way through gates, gossip and three royal questions, answering everything with wit instead of gold.

## Structure (playable in ~20–30 minutes)

| Beat | Type | Location |
|---|---|---|
| Prologue title card | Quest trigger (subtitle) | Player spawn |
| The Great Gate — first wit exchange | Dialogue choices | Great Gate |
| The Case of the Queen's Sari — **deduction puzzle** | Investigation (3 suspect interviews) + accusation | Great Bazaar |
| Token in hand — passing Bhima | Dialogue (flag-gated choice) | Great Gate |
| Chamberlain's riddle — *What can you keep after you give it away?* | Wit riddle | Palace courtyard doors |
| The King's Three Questions — **wit trial finale** | Timed-feel dialogue ladder with Wit-Point gates | Throne hall |

## Core mechanic: Wit Points

- Clever choices earn **Wit Points**; blunt or flattering choices **lose** them.
- Some choices are **wit-gated** (hidden until enough Wit) — e.g. the extra-flair accusation of Meenakshi's thief needs 60 Wit, and the King's sharpest answer needs 40.
- Wit also persists in the save — it is the RPG stat of the whole game (future chapters: court reputation, unlocking better paths through wit duels).
- Displayed on HUD; shown on each choice as `(+15 Wit)`.

## The deduction puzzle (bazaar)

Three suspects passed the merchant's loom: Somas the fruit seller, Nagaraju the barber, Kesava the potter.

Clue chain (each interview sets a clue flag; Kesava's confession is the decisive one):
1. **Somas**: saw the barber fussing with a silk-wrapped bundle (red herring).
2. **Nagaraju**: too poor for silk; only shaved **Vittala the tailor** — twice, and the tailor was nervous.
3. **Kesava**: traded pots to Vittala for a **silk kerchief** the tailor called "found silk."

Accusing the barber or fruit seller costs 8 Wit and Meenakshi sends you back. The correct answer — **Vittala the tailor** — requires connecting shears + "found silk" + the nervous tailor. Reward: the **Court Token** (+30 Wit, +40 for the wit-gated flourish accusation).

## The King's Three Questions (finale)

| Question | Flatterer's answer (costs) | True answer (rewards) |
|---|---|---|
| Sweetest thing in the world? | "Your victories" (−5) | "A mother's milk" (+15) |
| Greatest wealth? | "The gold of Anegondi" (−5) | "Contentment — the wealth no thief can carry off" (+15; +20 gated version at 50 Wit) |
| Bravest man in Vijayanagara? | "Yourself" (−5) | "The man who speaks unwelcome truth to his king" (+25, gated at 40 Wit) or "The man who admits fear and rides anyway" (+25, gated at 25 Wit) |

Passing all three unlocks the court position: **KingsTrialPassed** → quest completes → Chapter 1 ends with Rama as the Emperor's wit.

## Quest data (machine-readable)

- Dialogue: `Content/Data/dialogue_chapter1.json`
- Quest: `Content/Data/quests_chapter1.json`
- Triggers: `GatesReached` (spawn area), `PalaceCourtyard` (courtyard volume) — spawned by `Tools/build_chapter1_level.py`
- Story flags raised by dialogue: `ClueSomas`, `ClueNagaraju`, `ClueKesava`, `CourtToken`, `SilkThiefExposed`, `GuardConvinced`, `PalaceRiddleSolved`, `Riddle1Solved`, `Riddle2Solved`, `Riddle3Solved`, `KingsTrialPassed`

## Replay/branches

Wrong answers never soft-lock: every trial can be re-attempted by talking again. The wit-gated "flourish" choices create a light replay incentive (finish Chapter 1 above 60 Wit to have seen the best lines).

## Chapter 2 hooks (future)

- Chief Priest Raghavacharya's antagonism (introduced but unresolved)
- The King's promise: "Vijayanagara will test you again"
- Wit Points carried over via the save system
- The serial-independent tale queue: the Brinjal story, the three dolls, the golden mangoes — all public domain, all future chapters
