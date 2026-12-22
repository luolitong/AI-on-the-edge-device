# Parameter `DigitRetryAggregate`
Default Value: `sumprob`

!!! Warning
    This is an **Expert Parameter**! Only change it if you understand what it does!

Rule used to merge the centre inference and the neighbour retry inferences into the final digit class:

- `sumprob`: sum the softmax probability of each class over all votes and take the class with the highest sum. Ties keep the centre result. Recommended: smooth, not dominated by a single high-confidence outlier.
- `maxprob`: take the class of the single vote with the highest top-1 probability. Ties keep the centre result. Can be misled by one confidently wrong offset (e.g. `4` at 0.98 vs. `9` at 0.96).
- `majority`: count the top-1 classes of all votes. A tie on the count is resolved by the higher accumulated probability of the tied classes; if still tied, the centre result is kept.

Only effective if `<Digits>.DigitRetryMode` is not `off`.
