# Additional upstream OrcaSlicer compatibility fixes for Snapmaker Orca Plus 2.4.3

Baseline: successful Windows Build #30, commit `1c851f378977ee666ca5e60218b832b83c649c68`. The stable branch remains unchanged. This branch is a candidate for a separate development build, not a released binary.

## Candidate implemented

- OrcaSlicer PR #18008, upstream commit `cba603cb71f6515ccdde9803d6e207b054395308`: retain native Windows static-box clipping of sibling/child controls. The relevant wxWidgets dependency exposes `MSWGetRegionWithoutChildren`. Adapted only the includes; Windows repaint regression test wired into the existing slic3rutils target. No G-code, printer profile, Spoolman, or MMU behavior changes.
- Tests: 18 filament-library and 3 packaging Python tests pass. `git diff --check` passes. Windows build and actual group-box regression test NOT executed yet. `BUILD_TESTS` is OFF by default, so a normal packaging run alone will not exercise that regression. Test from Temperature and Pressure Advance dialogs without sending a print; verify move/repaint/hidden controls.

- OrcaSlicer PR #18357: keep the delete button consistent with the currently edited preset and search visibility; update after preset refresh and save. Preserve Snapmaker's existing eligibility predicate and narrow update_preset_choice() helper. No preset removal, storage or sync behavior changes. Windows UI checks pending: open/close search with system, default, user and physical-printer presets; save a user preset and switch presets while the settings dialog is open.

## Not duplicated / deferred

- #17885, #18097, #18356 and the indented-tag portion of #17993 were already adapted at the stable baseline.
- #18006 (Klipper SAVE/RESTORE_GCODE_STATE preview) needs additional differing parser APIs and a reproducible preview regression; not cherry-picked.
- Original Orca native plugin execution is still disabled. No blind version merge.
- #18003 is not needed in this baseline because ParamsDialog::Popup still reparents to the mainframe on Windows; the upstream regression was caused by removing that call.
- #18160 is tied to wxWidgets 3.3; current Snapmaker code uses the available GetToolTipCtrl API. No change until dependency version is verified.
