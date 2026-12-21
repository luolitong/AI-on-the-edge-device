# Parameter `AutoResyncEnabled`
Default Value: `true`

Enables the automatic recovery from a stale `prevalue.ini` ("Rate too high" deadlock).

If a reading is rejected because its change compared to the prevalue exceeds `<NUMBER>.MaxRateValue`, the rejected reading is remembered. When `<NUMBER>.AutoResyncCount` consecutive rejected readings agree with each other within `<NUMBER>.AutoResyncTolerance` and are at most `<NUMBER>.AutoResyncMaxAhead` ahead of the prevalue, the device adopts the latest reading as new prevalue and reports it normally (`no error`) instead of rejecting every following reading.

Typical case: a digit wheel rolls over and one reading is misrecognized too high (e.g. `4068.006` instead of `4066.0xx`), so it is rejected as "Rate too high". Meanwhile the real meter keeps counting past `prevalue + MaxRateValue`, so every later correct reading is rejected as well and no webhook / MQTT update is sent until `prevalue.ini` is reset manually. With AutoResync the stable higher reading is adopted after the configured number of rounds.

!!! Note
    - Only readings **above** the current prevalue can trigger a resync. Persistent `Neg. Rate` rejections (prevalue accidentally set too high) are not auto-corrected.
    - Jumps larger than `<NUMBER>.AutoResyncMaxAhead` are never auto-adopted.
    - The message log contains a warning `AutoResync: ... adopted stable higher reading ...` whenever the recovery happens.
