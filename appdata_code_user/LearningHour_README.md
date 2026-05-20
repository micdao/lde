### VSCode: The Swiss Army Knife of Editors?
#### Why? 
    - Cross-platform / Cross-language support: Windows, Linux, C++, Python
    - Plugin ecosystem: VIM (!), linter, formatter, ...
    - Co-Pilot

##### Try it out: https://openvim.com/

#### Learning Goal: Become a Master
    - Command Palette and quick file navigation
    - user settings vs project settings
    - Debugging aka launch.json
    - tasks.json (build, service start up for manual test, ...)
    - snippets
    - <my_workspace>.code-workspace (multi-root workspace)

#### Get the Repo and pray it works
    https://github.com/micdao/lde


### VS Code Settings, create a git repository for your settings:

#### Windows location
`%APPDATA%\Code\User`

#### Linux location
`$HOME/.config/Code/User`

### Cheat Sheet
    - `Ctrl+P`: quick open files by name
    - `Ctrl+Shift+P`: Command panel

    - `Ctrl+Shift+F`: Search across the whole workspace
    - `Ctrl+F`: Search within the current file

    - `Ctrl+Shift+O`: jump to symbol in current file
    - `F12`: go to definition
    - `Alt+Left` and `Alt+Right`: go back and forward

### Extension 
dump extensions:
    code --list-extensions > extensions.txt

## Let's start

### Task 1: Explore the Repo
- `Ctrl+P` to open files like and use globbing to find  all python files `*.py` or all files containing `*server*` or `*client*`.
- `Ctrl+Shift+F` to find all occurrences of `Feynman` across the repo.
    - Try to use the tree view
    - Use Regex mode and find the misspelled `Feinman` (yeah, now you know..)

### Task 2: Explore the Command Palette
The Command Palette is the fastest way to discover VS Code.

- Open it with `Ctrl+Shift+P` (or `F1`)
- Search for commands by name instead of hunting through menus
- Good starter commands:
    - `Preferences: Open User Settings (JSON)`
    - `Tasks: Run Task`
        - Python: Setup Environment
        - Python: Start TCP server
    - `View: Toggle Terminal`
    - Locate your keybindings with `Preferences: Open Keyboard Shortcuts (JSON)`

Rule of thumb:
If you do not know where a feature lives, start in the Command Palette.

Hint: 
Don't click into the field, it a globbing file search

### Task 3: Snippets
- Open a python source file, e.g. `src/client_server/protocol.py`, and type `shs_py_confidential_header` and hit tab.
- Use `Ctrl+Shift+F` and search for `shs_py` to locate to *local* project specific snippet

#### Warning, changing your local configuration:
- move the `appdata_code_user/snippet/global.code-snippets` file to `%APPDATA%\Code\User\snippets` (your global user snippets folder)
    - open a cpp file and try the `cpp_global_snippet` snippet and type `cpp_rule_of_5` and hit tab

#### Info: Access snippets via Command Palette (F1):
- Open the global snippets file via Command Palette: `Preferences: Configure User Snippets` -> `global.code-snippets`

#### Find ideas for snippets
be creative

### Task 4: Lets get serious, Debugging!
- start server via a task:
    - Ctrl+Shift+P: Run Task -> Python: Start TCP server
- create a `launch.json` configuration with Co-Pilot to attach to the server process
    (Alternative, manually: `Run and Debug` view -> create a `launch.json` for Python)
- attach debugger to client 
    - use breakpoints, call and serverstack, and variable inspection to understand flow
    - intercept a `ping` and change to `pong`
- Optional: create a launch config to start the server and then attach to it with `preLaunchTask`
- Optional: create a launch config for the server

### Reminder!
Get comfortable moving around files quickly.

- `Ctrl+P`: quick open files by name
- `Ctrl+Shift+P`: Command panel

- `Ctrl+Shift+F`: Search across the whole workspace
- `Ctrl+F`: Search within the current file

#### if you now find, you also now search in replace:
- `Ctrl+H`: replace in current file
- `Ctrl+Shift+H`: replace in all files

### This stuff you know, but anyway
- `Ctrl+Shift+O`: jump to symbol in current file
- `F12`: go to definition
- `Alt+Left` and `Alt+Right`: go back and forward
- Rename symbol: `F2`
- Format document: usually `Shift+Alt+F`

Focus on these habits:
- Open files with search instead of drilling through folders
- Jump to definitions instead of scrolling
- Rename through the editor instead of manual search-and-replace when language support exists

### Search and refactor
VS Code is much faster once you use workspace search well.

- Use include and exclude globs in the search panel
- Use symbol rename when possible, plain text replace only when necessary

Best use cases:
- Find config keys across the repo
- Trace a feature by searching command IDs, setting names, or function names
- Update repeated text carefully with preview before replace

### Terminal, tasks, and automation
Use the integrated terminal for project commands and tasks for repeatable workflows.

- Open terminal with `` Ctrl+` ``
- Use `tasks.json` for repeatable commands like build, test, export, codegen, or setup
- Keep one-off experiments in the terminal, not in tasks
- Use `preLaunchTask` when debug should build first

Good task examples:
- build C++ with CMake
- run Python tests
- export installed extensions
- run linters or formatters

### Debugging
Use `launch.json` when you need debugger features.

- Set a breakpoint by clicking left of the line number
- Start debugging with `F5`
- Step over with `F10`
- Step into with `F11`
- Inspect variables, watch expressions, and call stack in the Run and Debug view

Use a task when you just want to run a command.
Use a launch config when you need breakpoints, step-through execution, or attach mode.

## Fast mental model

### global user settings:
- `settings.json`: editor and tool behavior
- `keybindings.json`: shortcuts
- `snippets/`: reusable text expansions

### local / project user settings:
- `tasks.json`: repeatable commands
- `launch.json`: debugging and run-under-debugger
- `.code-workspace`: multi-root workspace definition
-  `.vscode/settings.json`: project-specific editor and tool behavior
-  `.vscode/<project>.code-snippets`: project-specific snippets

### Tasks vs Launch
Use `launch.json` when you want VS Code to run or attach with debugging features such as breakpoints, call stack, variables, watch, and step-through execution.

Use `tasks.json` for the other stuff: starting servers, setup, be creative!

Common pattern:
- Put repeatable shell commands in `tasks.json`
- Put debug/run configurations in `launch.json`
- If needed, call a task from a launch config using `preLaunchTask`
