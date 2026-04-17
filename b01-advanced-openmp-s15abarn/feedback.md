|Assignment             |Max |Points|
|                       |    |      |
|01-stencils-a          |1.0 |1.0   |
|01-stencils-b          |1.0 |1.0   |
|01-stencils-c          |1.0 |1.0   |
|01-stencils-d          |3.0 |2.5   |
|01-stencils-e          |4.0 |4.0   |
|02-stencils-benchmark-a|4.0 |1.5   |
|02-stencils-benchmark-b|2.0 |1.5   |
|02-stencils-benchmark-c|2.0 |0.0   |
|02-stencils-benchmark-d|2.0 |0.5   |
|03-cg-a                |5.0 |0.0   |
|03-cg-b                |4.0 |0.0   |
|03-cg-c                |1.0 |1.0   |
|Total                  |30.0|14.0  |

Remarks
- 01-stencils-d:
  Lines 72 to 76
  This is not needed since every memory location is accessed by only a single thread. This will lower performance, though.
- 02-stencils-benchmark-a: The plots are very hard to read. The font size is to small relative to the plots. The y-axis has only two axis labels and logarithmic scaling which seems like a poor choice. Lines are plottet without markers, so one cannot see where measurement shave been taken. There multiple lines with the same colors that cannot be distinguished. Having three changing parameters within each plot and the legends (kernel type, pinning, and usage of precomputed indices) makes it very difficult to read them.
- 02-stencils-benchmark-a: The results are much lower than what they should be. I could not find the reason for this. Maybe it's related to how you built the code (the build directory is missing in your repo). However, it seems like OpenMP was linked and I don't know what else could lead to these results.
- 02-stencils-benchmark-b: Missing observations and reasoning on the usage of precomputed indices (dynidcs). For small working sets, using precomputed indices is better, likely because the performance is limited by computation, not by memory/cache bandwidth. Also, the reasoning why "push" is worse than "pull" here could be a little clearer: "This is because 'pull' has the simplest memory access patter"
- 02-stencils-benchmark-c: "In the "Performance for 128 Threads" plot, looking at the far right, the solid green line ('halopush static (spread)') is consistently the top performer" Either I'm going crazy or you were hallucinating. You even mention the plot and the color which means you must have looked at the plot.
- 02-stencils-benchmark-d: Similar here. No performance close to 50 Gflop/s is reached, it looks the maximum is ~20 Gflop/s.
- 03-cg-a: Missing parallelism in the implementation (it's unchanged). Running the job anyway does not make sense.
- 03-cg-b: Parts of the code have been adjusted for unknown reasons. Running the job without paralellism still does not make sense.
- 03-cg-b: The plots only show a small subset of the results. It's unclear what working set size and dynidcs settings are plotted. It's not usable at all.

---

Your status

All the remaining sheets are bonus, so the total number of points is 155.

Your total points: 43.5 / 155.0 (28.1%)  
Exercise presentation in the tutorial sessions: No