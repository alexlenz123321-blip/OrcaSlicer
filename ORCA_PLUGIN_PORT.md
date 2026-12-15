# OrcaSlicer native plugin backport

Source: upstream [v2.5.4 plugin directory](https://github.com/OrcaSlicer/OrcaSlicer/tree/v2.5.4/src/slic3r/plugin), introduced by upstream commit ecddf3d18f.

This is the first native component of the backport, based on the Snapmaker Final fork with the selected 2.5.4 fixes. It does not replace the Snapmaker printer/network/MMU implementation or the existing filament library and Spoolman integration.

## Available in this stage
* File menu > Orca plugin packages: inspect, import, list, refresh and remove local packages.
* Reused upstream package descriptors, PEP 723 and wheel metadata readers, install-state schema and path containment helper.
* Imports .py and universal Python .whl files into the usual orca_plugins data directory, with a disabled install-state, no permissions and no active capabilities.
* No code, wheel extraction, dependency installer or native Python extension is executed. Existing package identifiers are never intentionally overwritten.
* The metadata reader is bounded, and wheel names are checked for traversal and duplicates.

## Required before activating a real plugin
1. Port the bundled Python interpreter, dependencies and plugin lifecycle without loading unapproved packages.
2. Port the permission audit, prompts and tests, including path/network/process/event policies.
3. Adapt the upstream Python host bindings and lifecycle callbacks to Snapmaker GUI, slicing, printer and filament APIs. Do not stub printer control or bypass authorization.
4. Port capability/UI registration and then the OrcaCloud catalog if compatible.
5. Exercise representative upstream plugins and regression-test native Windows install, U1 communication, multi-material and existing custom features.

This stage is package management only. Import does not guarantee future runtime compatibility. Existing migrated packages also display as inactive.
