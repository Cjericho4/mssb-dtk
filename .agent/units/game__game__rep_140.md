## Sampling runner and 3D paths

`running_roundBasePosition` separates up to 17 X/Z input points into float arrays. It builds two curves and samples each at the requested time. `fn_3_28E4` uses the same evaluator on XY and XZ point pairs for 3D paths. `fn_3_2D6C` reads points from the circular position history. `fn_3_310C` reads them from an array. Both produce evenly spaced time samples.

`fn_3_155C` solves the tridiagonal system for one natural cubic spline. Write the first endpoint zero before the last endpoint zero. The order reproduces the retail stores.

The patch in `.agent/attempts/fn_3_1B24.curve-setup.patch` implements the remaining 2,748-byte setup function. It sums chord lengths, normalizes the time keys and solves the two component curves. The three remaining aligned rows concern the initial test in the time normalization loop. Retail compares r12 (initialized to 1) with the count using cmpw/bge. MWCC uses cmpwi/ble. Both handle count <= 1 the same way. An inline normalization helper and a guarded do/while produced larger diffs. Keep the standalone coefficient solver exact when modifying the inlined version.
