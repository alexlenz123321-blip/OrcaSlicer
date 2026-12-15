# OrcaSlicer 2.5.4 compatibility backport (experimental)

Base: Snapmaker Orca 2.4.2 Final, fork commit 6f96dd3ca. Previous Build #27 remains untouched.

This is not upstream OrcaSlicer 2.5.4. It preserves Snapmaker’s U1 integration, app identity, profile submodule and Spoolman additions. The Python runtime patches from Build #27 are retained, but native Orca plugin installation is not implemented.

Upstream review: v2.5.3..v2.5.4 (100 commits). Source patches which applied without conflict were reviewed and ported. Several small incompatible-context patches were adapted. Other patches need prerequisite subsystems, different profile data, or explicit validation.

Local checks: 18 existing filament-library Python tests passed. New C++ regression cases for indented reserved tags and grouped first-layer bounds added, not run locally. Windows CI compilation and actual printer testing pending.

## Commit-by-commit review

| Commit | Status | Subject |
|---|---|---|
| `0500c9cfa` | Not ported: preserve Snapmaker version/localization | Set the version to 2.5.4-rc |
| `3713dd2b3` | Deferred: missing source architecture | Fix a crash when a Bambu Lab H3C connects (#17974) src/slic3r/GUI/DeviceCore/DevExtruderSystem.cpp |
| `b889234ff` | Deferred: divergent code | fix: stop macOS text replacement rewriting multiline settings fields (#17976) |
| `7ffd9cdce` | Deferred: printer/profile differences | Snapmaker U1: fix the generic 0.2 mm filament profiles (#17760) |
| `3bb8a6448` | Deferred: divergent code | Don't call the backup callback after the main window cleared it |
| `818948abf` | Deferred: divergent code | Announce backup tasks queued while the main window was rebuilt |
| `e3aa752cc` | Deferred: divergent code | Fix a crash in the object list after arranging |
| `56ce5b92d` | Ported (source) | Leave out the first cell of a grid line when it is outside the grid |
| `576cb6f7c` | Already present with additional logging. | Don't divide by zero when hints.ini has no hints |
| `2ccc3516d` | Adapted remaining profile-open dialog; project/G-code already decoded. | Decode the last folder of the open dialogs from UTF-8 |
| `7bedd6b40` | Deferred: missing source architecture | Read a filament the CLI filament map leaves out as nozzle 1 src/OrcaSlicer.cpp |
| `6ff3ae5e1` | Deferred: divergent code | Deselect through the canvas when a Shift click selects nothing |
| `b2d35272d` | Deferred: divergent code | Skip drawing the Move, Rotate and Scale tools with nothing selected |
| `a8816425f` | Deferred: divergent code | Keep the preset sync thread away from the app while it shuts down |
| `e3ab7d96f` | Ported (source) | Release the macOS drive observer when the GUI shuts down |
| `df48679e0` | Ported (source) | Read the dragged volume again on every step of a surface drag |
| `3e86a139d` | Ported (source) | Don't read an object index from a selection of several objects |
| `bde928193` | Deferred: missing source architecture | Trace texture color boundaries without recursion src/libslic3r/TextureToColor/ColorUtils.cpp |
| `ec2a6200c` | Ported (source) | fix plate delete iterator invalidation (#18057) |
| `538e69ef6` | Deferred: missing source architecture | Fix: Make mesh displacement preview see-through while painting to show painted area (#17928) src/slic3r/GUI/Gizmos/GLGizmoTextureDisplacement.cpp,src/slic3r/GUI/Gizmos/GLGizmoTextureDisplacement.hpp |
| `3ba8b24a2` | Adapted: indented tags; no virtual command architecture in Snapmaker. | Process indented virtual commands and tags in G-code like unindented ones (#17993) |
| `611c30014` | Deferred: missing source architecture | Match QIDI Box slots to the preset named after the slot's filament (#17901) src/slic3r/Utils/QidiPrinterAgent.cpp,src/slic3r/Utils/QidiPrinterAgent.hpp |
| `1a2d5af0a` | Deferred: divergent code | Keep a modifier's sparse infill flow ratio on its own infill (#17994) |
| `01e2fb418` | Ported (source) | Fix first-layer bounding boxes for grouped print instances (#17885) |
| `f929fe939` | Deferred: divergent code | fix: use filament shrinkage on models painted all over with one filament (#18065) |
| `67dc0aabe` | Deferred: divergent code | Fix cloud features staying off after login when the setup wizard was closed (#15265) |
| `cba603cb7` | Deferred: divergent code | Fix Windows group-box painting over calibration controls (#18008) |
| `3a8e4bebf` | Ported (source) | Fix: Painted object thumbnails uses bright colors if object sliced while selected and thumbnails not updating on remapping colors on AMS (#18037) |
| `5a9e01ab5` | Deferred: missing source architecture | Preserve a saved Moonraker printer's model when another preset is selected (#17969) src/slic3r/Utils/MoonrakerPrinterAgent.cpp,src/slic3r/Utils/MoonrakerPrinterAgent.hpp |
| `43c34c8c9` | Deferred: divergent code | Slice with a bed temperature of 0 on printers other than Bambu Lab (#18109) |
| `ba36cb3aa` | Deferred: missing source architecture | Show the error when a plugin fails to import (#18091) src/slic3r/plugin/PythonInterpreter.cpp |
| `04a79b69e` | Deferred: divergent code | Handle Klipper SAVE_GCODE_STATE / RESTORE_GCODE_STATE in the G-code preview (#18006) |
| `026fdec24` | Deferred: printer/profile differences | Add PrintaLot PP profiles for Bambu Lab 0.4 mm printers (#18070) |
| `438389f0e` | Deferred: printer/profile differences | Add PrintaLot PETG-CF profiles for Bambu Lab printers (#18071) |
| `994d4ca66` | Deferred: upstream test dependencies | Add <iterator> for the Klipper G-code state test |
| `95d35729f` | Deferred: missing source architecture | Redock sidebar on clicking close button (#18050) src/slic3r/GUI/AuiMgr.cpp,src/slic3r/GUI/AuiMgr.hpp |
| `e64d6e794` | Deferred: missing source architecture | Fix filaments after the first using filament 1's settings (#17779) src/OrcaSlicer.cpp |
| `8d24240c5` | Deferred: divergent code | Fix garbled filament names in AMS and flow dynamics calibration (#18033) |
| `82487fc98` | Deferred: printer/profile differences | Add PrintaLot PETG-CF profile for the Qidi Q2 (#18149) |
| `b4f0b41b4` | Ported (source) | fix: Toolchanger prime tower accounting (#18097) |
| `cc45f4f39` | Deferred: missing source architecture | Preserve a saved printer's model when restarting with another preset (#18132) src/slic3r/GUI/DeviceCore/DevManager.cpp,src/slic3r/GUI/DeviceCore/DevManager.h |
| `691b3ce3a` | Ported (source) | Preserve each instance's Z rotation after a cut (#17995) |
| `459e01db1` | Deferred: divergent code | fix(gui): keep the settings dialog above the main window on Windows (#18003) |
| `15b8e40f3` | Deferred: printer/profile differences | Add PrintaLot PLA Flex profiles across Bambu Lab models and nozzle variants (#18110) |
| `7268c5548` | Ported (source) | Fix holes next to the extra internal bridge layer (#18011) |
| `1c0c8bc98` | Deferred: divergent code | Honor “On build plate only” for normal support enforcers (#18113) |
| `0850c1ccb` | Deferred: divergent code | Fix Windows tooltip colors after switching themes (#18160) |
| `3b28aaf1c` | Deferred: printer/profile differences | Qidi Q2: pass the minimal chamber temperature to PRINT_START (#18157) |
| `7c74e7d6f` | Deferred: divergent code | Put support-only filaments on the X2D's Bowden nozzle (#18154) |
| `6adcdcb1e` | Deferred: divergent code | Update color paint gizmo on filament or mixed filament list changes (#17903) |
| `e12a90faa` | Deferred: missing source architecture | Keep a layer's filament colors when its pause is part of a filament change (#18185) src/libvgcode/src/Layers.cpp,src/libvgcode/src/Layers.hpp |
| `a8478abf4` | Deferred: divergent code | By object: travel to the next object at the height a filament change lifted to (#18153) |
| `35e3c42ff` | Deferred: printer/profile differences | Only write chamber temperature commands when the printer supports it (#17353) |
| `1b4a52b12` | Deferred: missing source architecture | Accept decimal sketch values in comma locales (#18163) src/slic3r/GUI/CAD/SketchInlineEditor.cpp,src/slic3r/GUI/CAD/SketchInlineEditor.hpp |
| `ead451c8b` | Deferred: printer/profile differences | Add PrintaLot Sensaflex (TPS) profiles and the TPS filament type (#18221) |
| `781a05549` | Deferred: divergent code | Keep the prime tower where it was put on a bed with a centred origin (#18219) |
| `4d655c69d` | Ported (source) | Destroy settings controls that no reuse pool takes back (#18208) |
| `558bc7bbe` | Ported (source) | Don't hang on exit when the backup thread died holding its lock |
| `23416fbe8` | Deferred: divergent code | Close the object list's name editor before its rows are deleted |
| `f7a8111e7` | Ported (source) | Skip a deleted plate when its name edit is cancelled |
| `2c16b7eab` | Ported (source) | Keep object list shortcuts on after clicking a layer or range name |
| `769c95a65` | Ported (source) | Arrange a model exactly as tall as the printer onto the plate |
| `48a942a85` | Deferred: divergent code | Scroll a grouped dropdown to the selected row, not its item index |
| `f83adfea0` | Deferred: divergent code | Copy the last physical filament when a filament is added |
| `de8ea4555` | Deferred: divergent code | Show the Objects list tooltips on Linux (#18205) |
| `9c8421b23` | Deferred: divergent code | Stop the calibration print worker when its progress panel is destroyed (#18206) |
| `3b8475f42` | Ported (source) | Run a job's progress indicator calls on the main thread (#18189) |
| `790ad48cc` | Ported (source) | Accept a comma or a point as the decimal separator in canvas number fields (#18188) |
| `c473e8d20` | Deferred: printer/profile differences | Fix Prusa MK4 MMU3 profiles to match the official ones (#18254) |
| `767e40088` | Deferred: divergent code | Fix incorrect prime tower filament use estimate for MMU3 and similar printers config. (#18260) |
| `81c97a70d` | Deferred: missing source architecture | Forward the 3MF plate index when the Moonraker print host falls back to print/start (#18276) src/slic3r/Utils/Moonraker.cpp,src/slic3r/Utils/Moonraker.hpp |
| `c3ae3f048` | Deferred: divergent code | Stop the custom camera page while the Device tab is hidden (#18316) |
| `3d6e98e8d` | Deferred: upstream test dependencies | Add the two includes clang-tidy asks for in the picked tests |
| `432f6245b` | Deferred: divergent code | Fix material selection for non-Bambu printer agents (#18259) |
| `2aff493cf` | Deferred: divergent code | Fix filament mapping popup for single-extruder agents (#18224) |
| `2aaa8f13e` | Deferred: missing source architecture | fix: restore LAN send and print for Creality K-series printers (#18138) src/slic3r/Utils/CrealityPrintAgent.cpp,src/slic3r/Utils/CrealityPrintAgent.hpp,src/slic3r/Utils/IPrinterAgent.hpp,src/slic3r/Utils/MoonrakerPrinterAgent.cpp,src/slic3r/Utils/MoonrakerPrinterAgent.hpp |
| `152c8b211` | Deferred: missing source architecture | Select the print host's printer after switching to another printer agent (#17788) src/slic3r/GUI/DeviceCore/DevManager.cpp,src/slic3r/GUI/DeviceCore/DevManager.h |
| `02d4b383f` | Deferred: divergent code | Drop X/Y size compensation when fuzzy skin painting applies (#18136) |
| `f397dfb75` | Deferred: missing source architecture | Keep user filament presets when reopening multi-filament 3MF projects (#18277) src/OrcaSlicer.cpp |
| `223a36894` | Adapted to existing flow-variant overrides. | Allow filament toolchange retraction overrides when ordinary retraction is zero (#18278) |
| `0a62c9150` | Deferred: missing source architecture | Use Moonraker print start API in printer agent (#18247) src/slic3r/Utils/MoonrakerPrinterAgent.cpp |
| `8fc67fda0` | Deferred: divergent code | macOS: keep dialogs above main frame after Cmd+Tab (#18231) |
| `ef8348ffc` | Deferred: divergent code | Omit bed_temperature_formula for non-BBL printers and add tests (#15067) |
| `52329366b` | Ported (source) | Fix grid support losing a fill line below another support (#18352) |
| `fc910d77a` | Deferred: missing source architecture | Turn the QIDI Box off when a filament is mapped to the external spool (#18258) src/slic3r/Utils/QidiPrinterAgent.cpp,src/slic3r/Utils/QidiPrinterAgent.hpp |
| `f9a2286b1` | Adapted to existing toggle_field signature. | Fix issue with bottom shell thickness and spiral vases (#11496) |
| `19c9bc44c` | Deferred: divergent code | fix: support interface ironing has no effect for Tree Slim/Strong/Hybrid (#15159) |
| `cddfdacaa` | Ported (source) | Fix Save As default directory on Linux (#15447) |
| `c82e7d292` | Deferred: upstream test dependencies | Include ExtrusionEntity.hpp in the support material tests |
| `bcdb6de7b` | Deferred: missing source architecture | Show the QIDI external spool in the print dialog on current firmware (#18336) src/slic3r/Utils/MoonrakerPrinterAgent.cpp,src/slic3r/Utils/MoonrakerPrinterAgent.hpp,src/slic3r/Utils/QidiPrinterAgent.cpp,src/slic3r/Utils/QidiPrinterAgent.hpp |
| `4220e8af0` | Deferred: divergent code | Fix the preset delete button showing for system presets and missing for user presets (#18357) |
| `c5551ca5e` | Deferred: missing source architecture | Stop macOS rewriting text in every G-code field (#18094) src/slic3r/GUI/IMEXModesCtrl.cpp |
| `210133cfd` | Deferred: divergent code | Fix Connection names for bundled printers and limit preset exports to user presets (#18257) |
| `3b03d5d9c` | Adapted: weak parent reference to avoid stale window. | Fix bed shape crash when closing with invalid input (#18356) |
| `9fd91dd07` | Deferred: printer/profile differences | Match Prusa MK4S filament profiles to PrusaSlicer 2.5.16 (#17909) |
| `a952abede` | Deferred: printer/profile differences | Bump the Prusa profile version after #17909 (#18151) |
| `f2a8dd9ca` | Deferred: printer/profile differences | Fix Prusa bed temperatures on Textured PEI and match PrusaSlicer (#18331) |
| `8edf1c167` | Deferred: printer/profile differences | Sovol Zero: keep the start purge on the bed (#18360) |
| `709d84e77` | Not ported: preserve Snapmaker version/localization | Refresh the Translation Catalogs for 2.5.4 |
| `74449c731` | Not ported: preserve Snapmaker version/localization | Set the Version to 2.5.4 |
