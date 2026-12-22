# Parameter `DigitRetryThreshold`
Default Value: `0.8`

!!! Warning
    This is an **Expert Parameter**! Only change it if you understand what it does!

Top-1 softmax probability below which a digit ROI is retried when `<Digits>.DigitRetryMode = failfast`.

The comparison is strict: a ROI with top-1 probability **equal** to the threshold is not retried. A confident `N` (e.g. a rolling red wheel with probability 1.0) is therefore never retried; only the probability matters, not the class.

Valid range: `0.0` to `1.0` (values outside are clamped). A value of `0.0` effectively disables the `failfast` retry; higher values retry more ROIs (and cost more time).

Suggested starting point for evaluation: `0.8`. Lower values (e.g. `0.6`) trigger less often.
