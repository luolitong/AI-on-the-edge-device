# Parameter `AutoResyncCount`
Default Value: `3`

Number of consecutive rejected readings that must agree with each other before the automatic resync adopts the reading as new prevalue. Values below `2` are clamped to `2` to avoid reacting to a single misrecognized reading.

The same count is used for the upward (`Rate too high`) and the downward (`Neg. Rate`) resync. The time span covered is `AutoResyncCount` × the capture interval (e.g. `3` × `5 min` = `15 min`).
