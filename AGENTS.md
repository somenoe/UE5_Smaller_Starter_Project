# AGENTS.md

How we use the tools and the development cycle. Read this first if you're new.

## How we work

- Implement feature logic as **pure static functions** on `AStarterHUD` / `AStarterPlayerController` so it can be tested headlessly (e.g. `GetGridFontSize`, `RenderGameScene`, `GenerateWallGrid`, `AddLeaderboardTime`, color getters). The live Slate widgets call these.
- Add an automation test for every new behavior. Tests go in `Source/StarterRuntime/Private/StarterRuntimeTests.cpp` using `IMPLEMENT_SIMPLE_AUTOMATION_TEST`, categorized under `StarterRuntime.*`.
- Follow existing code style: tabs, `TEXT("...")` literals, existing Slate widget patterns (`SOverlay`, `SVerticalBox`, `SHorizontalBox`, `STextBlock`, `SRichTextBlock`). Don't add comments unless asked.
- Movement is polled each frame in `PlayerTick` via `IsInputKeyDown` (not OS key-repeat events) so direction changes are instant.
- High-DPI note: the game viewport runs at a 1.6x layout scale. Grid/win-scene fonts are sized from the **logical** viewport (`GetCurrentViewportSize() / GetLayoutScale()`), never the physical pixel size.
- Any code change is not done until it builds and the tests pass. Run [Build](#build) and [Test](#test) and confirm the results before considering a task complete.

## Build

Build the standalone game:

```
& "C:\Program Files\Epic Games\UE_5.8\Engine\Build\BatchFiles\Build.bat" -project="C:\Users\psd\pj\UE5_Smaller_Starter_Project\Starter.uproject" StarterGame Win64 Development -WaitMutex -FromMsBuild
```

- Output: `Binaries\Win64\StarterGame.exe`.
- Kill any running `StarterGame` process first, otherwise the build fails with "Unable to build while Live Coding is active".

## Test

Run the full automation suite (builds `StarterEditor`, then runs `Automation RunTests Starter`):

```
& "C:\Users\psd\pj\UE5_Smaller_Starter_Project\Tools\Scripts\RunTests.ps1"
```

(or `.\RunTests.cmd` from the project root).

Verify the results in `Saved\Logs\Starter.log`:

- `rg -c "Result=\{Success\}" Saved\Logs\Starter.log` — expected test count (currently 39).
- `rg -n "Result=\{Fail" Saved\Logs\Starter.log` — should return nothing.
- `rg -n "EXIT CODE" Saved\Logs\Starter.log` — must end with `EXIT CODE: 0`.

## Run

```
& "C:\Users\psd\pj\UE5_Smaller_Starter_Project\Tools\Scripts\RunGame.ps1"
```

(or `.\RunGame.cmd`, or launch `Binaries\Win64\StarterGame.exe` directly). Standalone log: `Saved\Cooked\Windows\Starter\Saved\Logs\Starter.log`.

## Commits

- Only commit when explicitly asked.
- Short imperative subject line, optional body for detail. Examples from history:

  - `Add walls to game grid and fix DPI overflow`
  - `Fix WASD movement delay when changing direction`
  - `Add win scene with top-ten leaderboard`
  - `Color the map characters`

- Stage only the intended files (`git status` / `git diff` first), never commit secrets, and use `-m` for subject plus `-m` lines for body.
