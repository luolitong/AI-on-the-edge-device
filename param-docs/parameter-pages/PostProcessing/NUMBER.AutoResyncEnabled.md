# Parameter `AutoResyncEnabled`
Default Value: `true`

Enables the automatic recovery from a stale `prevalue.ini` deadlock in both directions:

**Upward (`Rate too high`)**: If a reading is rejected because its change compared to the prevalue exceeds `<NUMBER>.MaxRateValue`, the rejected reading is remembered. When `<NUMBER>.AutoResyncCount` consecutive rejected readings agree with each other within `<NUMBER>.AutoResyncTolerance` and are at most `<NUMBER>.AutoResyncMaxAhead` ahead of the prevalue, the device adopts the latest reading as new prevalue and reports it normally (`no error`) instead of rejecting every following reading.

Typical case: a digit wheel rolls over and one reading is misrecognized too high (e.g. `4068.006` instead of `4066.0xx`), so it is rejected as "Rate too high". Meanwhile the real meter keeps counting past `prevalue + MaxRateValue`, so every later correct reading is rejected as well and no webhook / MQTT update is sent until `prevalue.ini` is reset manually. With AutoResync the stable higher reading is adopted after the configured number of rounds.

**Downward (`Neg. Rate`)**: If readings are rejected because they are below the prevalue, they are remembered as well. When `<NUMBER>.AutoResyncCount` consecutive rejected readings are stable (spread and step within `<NUMBER>.AutoResyncDownTolerance`), are at most `<NUMBER>.AutoResyncMaxDrop` below the prevalue, match the prevalue in all raw characters except the last two, and contain at most one `N`, the device adopts the latest reading as new prevalue and reports it normally.

Typical case: a red decimal wheel stops between two digits and keeps yielding `N`; the firmware substitutes the stale prevalue digit, so every round reads a few `0.001` too low and is rejected as "Neg. Rate" forever. With AutoResync the stable lower reading is adopted after the configured rounds.

!!! Note
    - Jumps larger than `<NUMBER>.AutoResyncMaxAhead` (upward) or `<NUMBER>.AutoResyncMaxDrop` (downward) are never auto-adopted.
    - A sharp downward candidate or one with more than one `N` is never auto-adopted; the device keeps rejecting it.
    - Any accepted reading, missing-digit rejection or rejection in the other direction resets the respective streak.
    - The message log contains a warning `AutoResync: ... adopted stable higher/lower reading ...` whenever a recovery happens. This requires `LogLevel` >= `2` (`WARNING`).
