# Parameter `DigitRetryMode`
Default Value: `off`

!!! Warning
    This is an **Expert Parameter**! Only change it if you understand what it does!

Controls the optional low-confidence retry for digit recognition (`[Digits]`, only effective for the 11-class digit models, i.e. `CNNType = Digit`).

- `off`: every digit ROI is classified once on the configured crop. This is the default and keeps the previous behaviour unchanged.
- `failfast`: every digit ROI is classified once; only if the top-1 softmax probability of that ROI is **below** `<Digits>.DigitRetryThreshold`, the same ROI is additionally classified on the neighbour offsets of a square window around the configured ROI (`DigitRetryRadius`, default 3×3 = 8 extra inferences). All votes are merged with `<Digits>.DigitRetryAggregate`. At most `<Digits>.DigitRetryMaxPerRound` ROIs are retried per round.
- `always`: every digit ROI is retried, independent of its confidence (experimental, same cost as a full multi-offset vote). `DigitRetryMaxPerRound` still applies; set it to `0` for unlimited.

When a retry runs, a `WARN` log line `DigitRetry <number>/<roi> t=<time>: center ... offsets=... final=... elapsed=...ms votes=[...]` is written (visible with `LogLevel = 1`).

Notes:

- The retry can correct borderline / low-confidence misreads (e.g. a tie between `0` and `8`), but it cannot replace a correct ROI calibration: a systematic offset of 2 px or more usually produces the same wrong class on all neighbour offsets.
- The retry only changes the class written for that ROI; post-processing (including AutoResync) is unchanged.
- To disable the feature again, set `DigitRetryMode = off` (no firmware rollback needed).
