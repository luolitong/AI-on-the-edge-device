# Parameter `AutoResyncMaxAhead`
Default Value: `5,0`

Maximum distance (in meter units) the stable rejected reading may be ahead of the current prevalue before it is adopted automatically. Larger gaps are considered suspicious (e.g. a misrecognized integer digit) and are not auto-corrected — `prevalue.ini` then needs to be reset manually.

Note that a meter typically advances far less than this value per day, so the default covers multi-hour to multi-day stalls.
