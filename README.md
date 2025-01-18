# Zero Cortex M7

## Project Structure

| Directory | Description                |
|-----------|----------------------------|
| `.vscode` | Visual Studio Code files.  |
| `bin`    | Compiled binary files.     |
| `cmake`  | CMake configuration files. |
| `build`  | CMake build files (temporary).         |
| `lib`     | External libraries.        |
| `src`    | Project sources.           |


## Development Environment Setup

This project requires the MCUXpresso toolchain from NXP, install this direct from the NXP website into your local system.

The build system expects the following environment variables to be set:

`ARMGCC_DIR` - this is the path to the directory containing the MCUXpresso ARM GCC, for example:

**LINUX**

`export ARMGCC_DIR=/opt/mcuxpresso-ide/ide/plugins/com.nxp.mcuxpresso.tools.linux_24.9.0.202407110857/tools`

**VS-Code**

The environment variables can also be set in the vscode user settings .json file, for example:

```json
    "cmake.environment": {
        "ARMGCC_DIR": "/opt/mcuxpresso-ide/ide/plugins/com.nxp.mcuxpresso.tools.linux_24.9.0.202407110857/tools"
    }
```
