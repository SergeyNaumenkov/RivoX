# RivoX

**A fast reactive UI system with compile-time graph-based updates.**

RivoX is an experimental UI framework and compiler for browser applications. You write views and components in `.rvx` files; the C++ compiler analyzes the source and generates JavaScript. The generated runtime tracks which DOM nodes depend on reactive values so updates can target affected nodes instead of diffing a complete virtual DOM tree.

> **Project status:** RivoX is under active development. Language syntax, generated output, and CLI behavior may change between revisions.

## What it includes

- **Declarative `.rvx` UI syntax** for HTML-like elements, attributes, and nested content.
- **Reusable components** declared with `@component`.
- **Reactive state** with `:ref` values, event handlers, and compiler-generated updates.
- **Control-flow directives** such as `@if` and `@for`.
- **Compile-time analysis** that reports syntax and semantic errors before the application runs.
- **JavaScript generation** and a small browser runtime for mounting and updating the UI.
- **A command-line tool** for creating, building, and running projects.

## Quick start

RivoX currently targets Windows and is built with Visual Studio C++ projects.

### Requirements

- Windows
- Visual Studio with the MSVC C++ toolset configured by the projects (`v145`)
- Windows SDK 10.0
- C++20 support

### Build RivoX

1. Clone the repository:

   ```powershell
   git clone https://github.com/SergeyNaumenkov/RivoX.git
   cd RivoX
   ```

2. Open `RivoX.all.slnx` in Visual Studio.
3. Select the **Release | x64** configuration and build the solution.
4. Keep the CLI and its runtime modules together. `Rivox.exe` loads `Rivo.Core.dll` and `Rivo.Compiler.dll`; the `new` command also needs `Rivox.Scaffold.dll` and the `template` directory beside the executable.

The project files currently target toolset `v145`. If that toolset is not installed, install it in Visual Studio or update the project toolset to one available on your machine.

### Create and run an application

Make sure the RivoX executable and its required modules are available from the terminal (for example, add their directory to `PATH`). Then:

```powershell
# Create a project in the current directory
rivox new MyFirstApp

# Enter the generated project
cd MyFirstApp

# Compile the configured entry file
rivox build

# Build and open the generated application
rivox run
```

If `rivox` is not on `PATH`, replace it with the path to `Rivox.exe`. The project generator creates a `default.json` configuration and copies the starter files into the new project.

## A small example

```text
@script
{
  const isVisible = Rivox.createState(true);

  function ToggleVisibility()
  {
    isVisible.set(value => !value);
  }
}

@view
{
  div
  {
    button(onClick: ToggleVisibility)
    {
      "Toggle"
    }

    @if(isVisible)
    {
      p
      {
        "Hello, RivoX!"
      }
    }
  }
}
```

Place the source in the configured entry file (by default, `content/index.rvx`) and run `rivox build` from the directory containing `default.json`.

## Repository layout

| Path | Purpose |
| --- | --- |
| `Rivo.Compiler/` | `.rvx` lexer, parser, semantic analysis, and JavaScript generation |
| `Rivo.Core/` | Core services, including filesystem support |
| `Rivox/` | CLI application and project build/run flow |
| `RivoX.Scaffold/` | Project creation and starter-template support |
| `Shared/` | Interfaces, shared compiler structures, and third-party headers |
| `Examples/` | Documentation site and sample applications |
| `1for_projects/template/` | Starter project files copied by the scaffold |

Useful examples:

- [`Examples/test/`](Examples/test/) — a small view with a toggle, conditional rendering, and a loop.
- [`Examples/todoapp/`](Examples/todoapp/) — a task-list UI with reactive state and event handlers.
- [`Examples/doc/`](Examples/doc/) — the RivoX documentation site.

## Current limitations

- RivoX is an early-stage project; expect incomplete features and breaking changes.
- The repository does not currently provide a packaged installer or a documented cross-platform build.
- Runtime DLLs and the scaffold template must be available to the CLI as described above.
- Some getting-started text in `Examples/doc/` may describe older CLI commands; the current CLI parser supports `new`, `build`, and `run`.
