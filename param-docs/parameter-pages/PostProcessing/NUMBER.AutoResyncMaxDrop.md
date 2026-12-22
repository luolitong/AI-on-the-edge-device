# Parameter `AutoResyncMaxDrop`
Default Value: `0,30`

Maximum amount (in meter units) a stable reading may be **below** the current prevalue before it can be adopted by the downward auto resync. Candidates further below are treated as misrecognition (e.g. a wrong integer digit) and are never auto-adopted.

In addition to this limit the firmware requires that the raw reading matches the prevalue in all characters except the last two (so only the last decimals may differ) and that it contains at most one unrecognized digit `N`. Both together bound the realistically adoptable difference to a few `0.001`–`0.01`, which then self-corrects as soon as the next correct reading within `MaxRateValue` arrives.
