# Parameter `AutoResyncTolerance`
Default Value: `0,2`

Maximum spread (max − min, in meter units) allowed between the rejected readings of one resync streak. Consecutive readings whose difference to the previous rejected reading exceeds this value — or whose total spread within the streak would exceed it — start a new streak.

It filters out oscillating misrecognitions (e.g. reading the same wheel alternatingly as `4067.x` and `4064.x`) while accepting real consumption movement (typically a few hundredths per interval).
