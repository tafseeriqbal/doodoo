# doodoo

A minimal, fast terminal-based TODO manager that integrates seamlessly with org-mode.

## Features

- **Quick task entry** - Add tasks from the command line in seconds
- **Interactive calendar** - Visual date picker built with ncurses (no external dependencies)
- **Org-mode integration** - Stores tasks in standard org-mode format
- **Deadline & Schedule support** - Distinguishes between deadlines and scheduled dates
- **Configurable** - Point to any org file on your system
- **Lightweight** - Pure C++, minimal dependencies

## Why doodoo?

Built out of frustration with slow, overcomplicated TODO apps. If you live in the terminal and use org-mode, this is for you.

## Requirements

- Linux
- ncurses library
- C++17 compiler (g++)

## Installation

### Install dependencies

**Arch**
```bash
sudo pacman -S ncurses
```

**Debian/Ubuntu:**
```bash
sudo apt install libncurses5-dev libncurses-dev
```

### Build and install

```bash
git clone https://github.com/tafseeriqbal/doodoo.git
cd doodoo
make
sudo make install
```

This installs the binary to `/usr/local/bin/doodoo`.

## Configuration

On first use, set your org file location:

```bash
doodoo --config ~/org/inbox/todos.org
```

This creates a config file at `~/.config/doodoo/config`.

## Usage

### Add a simple task

```bash
doodoo "clean dishes"
```

### Add a task with a deadline

```bash
doodoo "finish project" --deadline
```

A calendar will pop up. Navigate with arrow keys, press Enter to select.

### Add a scheduled task

```bash
doodoo "start learning rust" --schedule
```

A calendar will pop up. Navigate with arrow keys, press Enter to select.

### View all tasks

```bash
doodoo --view
```

### Get help

```bash
doodoo --help
```

## Org-Mode Format

Tasks are stored in standard org-mode format:

```org
* TODO clean dishes

* TODO finish project
  DEADLINE: <2025-10-15 Wed>

* TODO start learning rust
  SCHEDULED: <2025-10-20 Mon>
```

This means you can edit your tasks in any org-mode compatible editor (Emacs, Neovim with org plugins, etc.).

## Project Structure

```
doodoo/
├── src/
│   ├── todo.cpp      # Main CLI logic
│   ├── calendar.cpp  # Interactive calendar
│   └── calendar.h    # Calendar header
├── Makefile
└── README.md
```

## Development

Built as a learning project to explore:
- C++ systems programming
- ncurses TUI development
- Linux file I/O and configuration
- CLI tool design

## Future Ideas

- Mark tasks as complete
- Filter/search tasks
- Priority levels
- Recurring tasks
- Export to different formats

## License

MIT License - do whatever you want with it.

## Contributing

This is a personal learning project, but if you find it useful and want to contribute, feel free to open issues or PRs.

---

**Author:** [tafseeriqbal](https://github.com/tafseeriqbal)
