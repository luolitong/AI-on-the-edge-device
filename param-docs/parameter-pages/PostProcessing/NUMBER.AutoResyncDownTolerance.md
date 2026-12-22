# Parameter `AutoResyncDownTolerance`
Default Value: `0,05`

Maximum spread (max − min) and maximum step between consecutive candidates (in meter units) allowed within a downward (`Neg. Rate`) resync streak.

A rejected reading that is below the prevalue is only considered for automatic adoption when it is part of a stable series: each new candidate must differ from the previous one by at most this value and the total spread of the streak must stay within this value. Larger changes (e.g. a wheel transition moving on by a few hundredths) restart the streak.

The downward tolerance is intentionally much tighter than `<NUMBER>.AutoResyncTolerance` because a small, stable deviation of the least significant digits is typical for a misrecognized red decimal wheel, whereas larger swings indicate a real recognition error that must not be adopted silently.
