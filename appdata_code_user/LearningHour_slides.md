---
marp: true
theme: default
paginate: true
size: 16:9
title: VS Code Learning Hour
description: Introductory VS Code workshop deck
---

# VS Code 

<div align="center">

![w:380](./assets/swiss.jpeg)

</div>

Swiss Army knife editor for cross-platform, multi-language work.


---

# Why VS Code

<style scoped>
	section.why-columns .why-layout {
		display: flex;
		align-items: center;
		justify-content: space-between;
		gap: 1.2rem;
	}

	section.why-columns .why-text {
		flex: 1 1 62%;
	}

	section.why-columns .why-image {
		flex: 0 0 30%;
		text-align: right;
	}

	section.why-columns .why-image img {
		width: 100%;
		max-width: 320px;
		max-height: 260px;
		object-fit: contain;
	}
</style>

<!-- _class: why-columns -->

<div class="why-layout">
<div class="why-text">

<ul>
<li>Cross-language/platform workflow in one editor</li>
<li>Search and symbol navigation scale well across repos</li>
<li>Extensions cover linting, formating, Vim, and ... </li>
<li><strong>... Copilot</strong></li>
</ul>

<p>Try: https://openvim.com/</p>

</div>
<div class="why-image">
<img src="./assets/crossplatform.png" alt="Cross-platform illustration" />
</div>
</div>

---

# Learning Goal: Become a Master

<style scoped>
	section.columns .goal-layout {
		display: flex;
		align-items: center;
		justify-content: space-between;
		gap: 1.2rem;
	}

	section.columns .goal-text {
		flex: 1 1 60%;
	}

	section.columns .goal-image {
		flex: 0 0 32%;
		text-align: right;
	}

	section.columns .goal-image img {
		width: 100%;
		max-width: 320px;
		max-height: 280px;
		object-fit: contain;
	}
</style>

<!-- _class: columns -->

<div class="goal-layout">
<div class="goal-text">

<ul>
<li>Command Palette and quick file navigation</li>
<li>User settings vs project settings</li>
<li>Debugging with launch.json</li>
<li>Tasks with tasks.json</li>
<li>Snippets</li>
<li>Multi-root workspaces</li>
</ul>

</div>
<div class="goal-image">
<img src="./assets/master.jpeg" alt="Swiss Army knife" />
</div>

</div>

---

# Powerful features to speed up your workflow

- Open files by name, not by folder drilling
- Search across the workspace early
- Jump to definitions instead of scrolling

---

# Core Shortcuts

- `Ctrl+P`: quick open files by name
- `Ctrl+Shift+P`: Command Palette
- `Ctrl+Shift+F`: search the whole workspace
- `Ctrl+F`: search the current file
- `Ctrl+Shift+O`: jump to symbol
- `F12`: go to definition
- `Alt+Left` / `Alt+Right`: back and forward

---

# Task 1: Explore the Repo

- Use `Ctrl+P` and glob patterns like `*.py`, `*server*`, `*client*`
- Use `Ctrl+Shift+F` to find `Feynman` across the repo
- Switch on regex mode and locate the misspelling `Feinman`
- Use the tree view in search results instead of opening files blindly

---

# Task 2: Command Palette

If you do not know where a feature lives, start in the Command Palette.

Starter commands:

- `Preferences: Open User Settings (JSON)`
- `Tasks: Run Task`
- `View: Toggle Terminal`
- `Preferences: Open Keyboard Shortcuts (JSON)`
- be creative and explore!

---

# Task 3: tasks.json is your friend 

... for repeatable commands, e.g. install dependencies, start services

- Using the Command Pallete `Tasks: Run Task` install
    - Python: Setup Environment
    - Python: Start TCP server
    - Python: Start TCP client
    - send a ping from the client

---

# Task 4: Snippets

- Open a Python source file and trigger the snippet by typing `shs_py_confidential_header`
- Search for `shs_py` to find project-local snippets
- Move global snippets into the user snippets folder when needed
- Open snippets from the Command Palette via `Preferences: Configure User Snippets`

Goal: reduce repetitive typing and standardize recurring code patterns.

---

# Task 5: Debugging

- Start the server with a task: `Ctrl+Shift+P`: Run Task -> `Python: Start TCP server`
- Create a `launch.json` configuration with Co-Pilot for the client
- Attach the debugger to the client
- Use breakpoints, call stack, and variable inspection
- Intercept a `ping` and change it to `pong`

Optional:

- Use `preLaunchTask`
- Add a dedicated server launch config

---

# User vs Project Settings

User settings:

- `settings.json`
- `keybindings.json`
- `snippets/`

Project-level settings:

- `tasks.json`
- `launch.json`
- `.code-workspace`
- `.vscode/settings.json`
- `.vscode/*.code-snippets`

---

# Takeaways

- Navigate with search, not with folders
- Debug with intent, not print statements alone
- Automate repeatable work with tasks
- Keep user and project configuration separate

Focus on speed of movement through the codebase.