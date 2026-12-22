# Parameter `DigitRetryRadius`
Default Value: `1`

!!! Warning
    This is an **Expert Parameter**! Only change it if you understand what it does!

Radius (in pixels) of the square neighbour window used for the digit retry, around the configured ROI position:

- `0`: no neighbour offsets (retry is a no-op)
- `1`: 3×3 window, 8 additional inferences per retried ROI (recommended)
- `2`: 5×5 window, 24 additional inferences per retried ROI (experimental, significantly slower)
- `3`: 7×7 window, 48 additional inferences per retried ROI (maximum, experimental)

Offsets that would leave the aligned image are skipped. The centre crop is always classified first and counts as one vote.

Only effective if `<Digits>.DigitRetryMode` is not `off`.
