# Legal Notes

This file is a practical engineering note, not legal advice.

## Conservative conclusion

This repository should not be published as a public open-source repository in its current form.

The main reason is that the current working tree contains Movella/Xsens SDK materials copied into this repository, including headers, binaries, documentation, and example code. The license text bundled with those files is restrictive.

## Local evidence in this repository

1. [lib/license.txt](/f:/xsens_dot_SDK_py_313/lib/license.txt) states that use, modification, copying, or distribution of the code is prohibited unless expressly authorized by the agreement.
2. [SDK Files/Movella Technologies XDPC License Agreement.rtf](/f:/xsens_dot_SDK_py_313/SDK%20Files/Movella%20Technologies%20XDPC%20License%20Agreement.rtf) describes the SDK as licensed, not sold, reserves rights to Movella, and states that you do not have rights to the source code except as allowed by the EULA.

## Treat as non-public by default

Do not publicly redistribute these paths without explicit permission from Movella/Xsens:

- `include/`
- `lib/`
- `SDK Files/`
- `XDPC SDK/`
- copied official examples or docs

## Safer public GitHub approach

If you want a public repository, keep only code that you wrote yourself, such as:

- `src/`
- `python/`
- `CMakeLists.txt`
- `pyproject.toml`
- `README.md`
- `scripts/`
- your own rewritten examples and notes

Then require users to download the official SDK themselves and place the required headers/libs/DLLs locally during build or installation.

## Recommended release model

1. Keep this full repository private for local build and debugging.
2. Create a second public repository that contains only your wrapper code and build scripts.
3. In the public repository, document how users obtain the official SDK from Movella/Xsens on their own.

## Final confirmation

If you need certainty about redistribution rights, ask Movella/Xsens directly for written clarification covering:

- redistribution of headers
- redistribution of `.lib` and `.dll`
- redistribution of copied examples
- redistribution of SDK documentation

