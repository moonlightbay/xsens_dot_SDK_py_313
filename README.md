# xsens-dot-sdk (Python 3.13)

This repository builds Python 3.13 bindings for the Movella Xsens DOT PC SDK with `pybind11` and `scikit-build-core`. It also exposes the compatibility import name `movelladot_pc_sdk`.

## Current status

Conservative conclusion: this working tree should not be published as a public open-source GitHub repository in its current form.

The issue is not your wrapper code itself. The issue is that the repository currently contains vendor SDK materials, including:

- `include/`
- `lib/`
- `SDK Files/`
- `XDPC SDK/`
- copied official documentation and examples

Please review:

- [lib/license.txt](/f:/xsens_dot_SDK_py_313/lib/license.txt)
- [SDK Files/Movella Technologies XDPC License Agreement.rtf](/f:/xsens_dot_SDK_py_313/SDK%20Files/Movella%20Technologies%20XDPC%20License%20Agreement.rtf)
- [LEGAL.md](/f:/xsens_dot_SDK_py_313/LEGAL.md)

If you want a public GitHub repository, separate your wrapper code from the official Movella/Xsens SDK files.

## Reusing this package in another project

Two migration paths are practical.

### Option A: install the wheel you built here

This is the best choice for internal projects or team-local environments.

```powershell
.\scripts\build-wheel.ps1 -PythonExe E:\soft\miniconda\envs\movella313test2\python.exe
E:\soft\miniconda\envs\your_target_env\python.exe -m pip install .\dist\xsens_dot_sdk-0.1.0-*.whl
```

Then use it from the target project:

```python
import xsens_dot_sdk
import movelladot_pc_sdk
```

Notes:

- If the wheel bundles the required SDK DLL files, the target environment can usually run directly.
- If the wheel does not bundle DLL files, set `XSENS_DOT_SDK_BIN` before importing the package.
- The current project targets `Windows x64 + Python 3.13`.

### Option B: keep this repository as a private dependency

This works well when several internal projects share the same binding source.

Recommended flow:

1. Keep this repository private or add it as a private submodule.
2. Prepare the official SDK headers, `.lib`, and `.dll` files on the target machine.
3. Run the build scripts in this repository inside the target environment.
4. Install the generated wheel into the target project.

## Public GitHub-safe repository layout

If you want a public repository, keep only files that you wrote yourself, such as:

- `src/`
- `python/`
- `CMakeLists.txt`
- `pyproject.toml`
- `README.md`
- `LEGAL.md`
- `scripts/`
- rewritten examples and notes authored by you

Do not publish these paths unless Movella/Xsens explicitly authorizes redistribution:

- `include/`
- `lib/`
- `SDK Files/`
- `XDPC SDK/`
- copied official examples
- copied official HTML documentation
- vendor binaries

Before any public push, run:

```powershell
.\scripts\check-public-release.ps1
```

## Local build

Install build dependencies:

```powershell
python -m pip install -r requirements-build.txt
```

Build the wheel:

```powershell
.\scripts\build-wheel.ps1
```

Install the newest wheel:

```powershell
.\scripts\install-wheel.ps1
```

Install example dependencies:

```powershell
python -m pip install -r requirements-examples.txt
```

## Quick smoke test

```python
from xsens_dot_sdk import ConnectionManager

print("SDK version:", ConnectionManager.sdk_version())

mgr = ConnectionManager()
ports = mgr.detect_usb_devices()
print("USB ports:", [p.port_name for p in ports])
```

## Recommended next step

If your goal is "public GitHub repository plus self-service builds for other users", the cleanest path is:

1. Create a second repository that contains only your wrapper code.
2. Ask users to obtain the official SDK themselves.
3. Add an open-source license only after all vendor files are removed from the public repository.
