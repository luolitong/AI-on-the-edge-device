# Parameter `DigitRetryMaxPerRound`
Default Value: `2`

!!! Warning
    This is an **Expert Parameter**! Only change it if you understand what it does!

Maximum number of digit ROIs that are retried within one measurement round. `0` means unlimited.

A ROI only counts when at least one neighbour inference was actually executed. ROIs above the limit keep their centre result; this is logged as `DigitRetry ... skipped (max per round ... reached)` at `WARN` level.

This bounds the extra run time per round (with `DigitRetryRadius = 1`, each retried ROI costs 8 additional inferences).

Only effective if `<Digits>.DigitRetryMode` is not `off`.
