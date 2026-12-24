## Build Instructions

### Environment Setup
#### Windows
1. Install Git with `winget install Git.Git`, then clone the repo
2. Run [dependencies.sh](./tooling/dependencies.sh) from **Git Bash**. It
   - installs MSYS2
   - installs the compiler and build tools from the MSYS2 `clang64` toolchain
   - adds `C:\msys64\clang64\bin` to your `PATH`
3. Open the **MSYS2 CLANG64** shell from the start menu, and use it for the build steps below

#### Linux
- Run [dependencies.sh](./tooling/dependencies.sh) to install the compiler and build tools

> [!NOTE]
> `dependencies.sh` only supports Arch Linux. On other distributions, install the
> equivalent packages yourself, and feel free to add them to the script, thanks!

#### macOS
Not supported, as the engine needs OpenGL 4.6 and macOS stops at 4.1.

### Build Steps
```bash
make init  # Git submodule fetch
make       # Debug build with CMake
code .     # Open in VSCode
```

### IDE Support
#### General
- CMake generates a `compile_commands.json`, so any IDE/editor with clangd LSP should work.
- The [.clang-format] and [.editorconfig] files standardize the formatting and indentation rules
- `make reformat` reformats the source files in git, so that can be used from CLI to format the files.
- Neovim & Emacs users can figure this out on their own :wink:
- Qt Creator supports CMake and is a good, cross-platform VSCode alternative

[.clang-format]: ./.clang-format
[.editorconfig]: ./.editorconfig

#### VSCode
- [extensions.json] lists some extensions which are nice to have, for debugging, code navigation etc.
- See [.vscode] for an example VSCode config.

[extensions.json]: ./tooling/vscode/.vscode/extensions.json
[.vscode]: ./tooling/vscode/.vscode

## Style
- Types: `VertexAttribute`
- Enums: `VERTEX_ATTRIBUTE_TYPE_POSITION`
- Functions: `renderer_SetVertexAttributes` 
- Members, parameters, local/global variables use snake-case.
- Use short names wherever obvious like `GLFWwindow *w` in glfw callbacks, or `lua_State *L` in lua wrappers
- Avoid typedefs on enums/structs, fine for function pointers, or opaque handles.
- Avoid opaque handles

## LLM Policy
- It's not about LLMs, technology itself is quite neutral
- It's about the behaviours it makes convenient, like passive illusion of progress
- It doesn't make you more creative or rigorous, you produce average code and miss out on insights
- Exceptions exist, like some one off tool which you just need and don't have time to put together
- So don't use LLMs