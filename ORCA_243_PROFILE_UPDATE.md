# Snapmaker Orca Plus 2.4.3 – official profile bundle update

Based on Plus Build #31 (c7b5411f727801ee8cc9c33f1ffefba349824bc2).
Pin the exact official Snapmaker profile revision 1d1a3745a901408c9e816f9618bb1b169e247de6 (02.03.13.00), replacing 655b5b7f1711d1aa64d5fd00e061ba76514b0e4c (02.03.09.00). The complete official package is synced by the established CMake mechanism; no changes to user profile storage, Spoolman, plugin host or firmware.

## Scope
- 8 new U1 material groups: Generic EVA, HIPS, PE, PE-CF, PHA, TPU 90A; Snapmaker PAHT-CF and PLA Aero; each for 0.4, 0.6, 0.8 mm nozzles (+24 selectable presets, 8 base presets, 7 category entries).
- Existing U1 profiles revise temperatures, retraction, flow variants, and other settings. Their names, inheritance, filament IDs/types/vendor and compatibility remained stable. A renamed custom preset may still inherit system defaults; explicit custom overrides are not overwritten by this commit.
- The four U1 machine presets change the internal settings ID, stock toolchange macro order and stock end macro; stock printable height, start macro and bed mesh settings are unchanged. The complete upstream bundle also changes A250/A350 machine Z acceleration defaults (32 JSON files), which are not applicable to U1.
- New end macro uses a retract, M104, M106 and G3 Z movement before the existing end macro. It and the reordered toolchange temperature commands have not been tested on the user's customized PAXX/mUlt1ACE/R3MEN printer. Retain the user's currently working custom machine profile, including R3MEN height and mesh, and do not infer physical calibration or safety from successful compilation. No printer operation is included in this update.

## Checks
- Actual CMake sync to resources/profiles, exact pinned SHA verified.
- scripts/validate_u1_profile_bundle_update.py run against the synced package and the previously pinned bundle extracted to a separate directory: all manifest references and JSON duplicate keys validated; no removed profiles; 24 new selectable presets with valid inheritance and printer binding; existing U1 names/IDs/inheritance/type/vendor/compatibility stable; the machine change set confined to the three listed fields.
- 18 filament library and 3 packaging Python tests passed.
- Existing upstream extra profile checker encounters nameless auxiliary JSON files (including in original bundle). Diagnostic local-only skip revealed the same five pre-existing findings in both revisions: three abstract machine default-material references and two UTF-8 BOM files. No expansion of those failures; checker remains unmodified. Windows build and application startup still need verification.
