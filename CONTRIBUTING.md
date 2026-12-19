## Build Instructions

### Environment Setup
- Run [dependencies.sh](./tooling/dependencies.sh)
- On Windows
  - Installs MSYS2, Git, VSCode
  - Installs the compilers and build tools under the `clang64/mingw-w64-clang-x86_64` MSYS2 toolchain
  - Adds `C:\msys64\clang64\bin` to the path
- On MacOS
  - Installs Homebrew
  - Installs the compilers and build tools with `brew`
- On Linux, 
  - Installs the packages

> [!NOTE]
> `dependencies.sh` only installs packages for Archlinux. If you use some
> other distribution, feel free to find the equivalent package names and add
> them to the script, thanks!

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