# Functional guide

Statelis groups small, independent statistical and estimation operations for C99 applications. Public functions are separated into headers so an application can include and compile only the operations it needs.

## Descriptive statistics and robust estimators

Includes running min/max, means and medians, median absolute deviation, frugal median state, interval and queue-age means, and mean-error measurement. Stateful estimators keep their state in caller-owned structures.

## Histograms and distributions

Includes CDF normalization, contrast stretching, histogram merge/mode/range/sparsity helpers, and distance histograms. Array length, overlap and failure rules are specified per header.

## Probability and information measures

Includes binary probability operations, entropy and cross-entropy, likelihoods, divergence, surprisal, odds, and mixture/conditional operations. Fixed-point scales and valid probability domains are specified by each API.

## Classification, voting and clustering

Includes nearest-centre selection, argmax/argmin and margin operations, plurality and weighted voting, and cluster-centre updates.

## Robustness and signal helpers

Includes Huber clipping, anomaly scoring/counting, sensor vote aggregation, and related bounded-data helpers.

Read [the API reference](API_REFERENCE.md) for the actual declarations and adjacent contract comments. These functional labels are navigation aids; they do not imply interchangeable numerical contracts.
