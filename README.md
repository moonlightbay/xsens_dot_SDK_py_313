# xsens-dot-sdk (Python 3.13)

`xsens-dot-sdk` is a Python 3.13 wrapper for the Movella Xsens DOT PC SDK. The bindings are implemented with `pybind11` and built with `scikit-build-core`.

The package exposes two import names:

- `xsens_dot_sdk`
- `movelladot_pc_sdk`

This repository contains only the wrapper and packaging code needed to build the Python extension.

## Scope

Current target:

- Windows x64
- Python 3.13
- Movella Xsens DOT PC SDK runtime

The project is intended to make the vendor SDK easier to use from modern Python environments, especially when the official package is not available for Python 3.13.

## Vendor Notice

This project is an unofficial wrapper around the Movella/Xsens DOT PC SDK.

Movella, Xsens, Xsens DOT, the original SDK, its headers, binaries, examples, and documentation remain the property of their respective owners. Any use of vendor-provided SDK files is still governed by the original vendor license terms and agreements.

This public repository does not claim ownership of the original Movella/Xsens SDK and is not a substitute for obtaining the official SDK and license rights from the vendor when required.

## Package Behavior

At runtime, the Python package loads the compiled extension module together with the required SDK DLL dependencies. Depending on how a wheel is built, those DLL files may be bundled into the wheel or supplied separately by the local environment.
