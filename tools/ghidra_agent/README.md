# Ghidra Agent Pipeline

This folder provides a repeatable headless Ghidra pipeline for Codex/agent analysis.

## Defaults

- Ghidra: `C:\Users\katop\Documents\ghidra_10.1.4_PUBLIC`
- RPX: `C:\Users\katop\Documents\code\Minecraft.Client.rpx`
- Project: `C:\wiiuCode\OpenDiamond\build\ghidra\MinecraftClient`
- Output: `C:\wiiuCode\OpenDiamond\build\ghidra\out`

The `build` directory is already ignored by git, so generated Ghidra projects and exports stay local.

## Commands

Import/analyze the RPX:

```powershell
powershell -ExecutionPolicy Bypass -File tools\ghidra_agent\Invoke-GhidraAgent.ps1 -Mode Analyze
```

Export all functions to `functions.tsv`:

```powershell
powershell -ExecutionPolicy Bypass -File tools\ghidra_agent\Invoke-GhidraAgent.ps1 -Mode Functions
```

Decompile a function by address:

```powershell
powershell -ExecutionPolicy Bypass -File tools\ghidra_agent\Invoke-GhidraAgent.ps1 -Mode Decompile -Address 0x031B2B54
```

Decompile a function by name:

```powershell
powershell -ExecutionPolicy Bypass -File tools\ghidra_agent\Invoke-GhidraAgent.ps1 -Mode Decompile -Function "Minecraft::setCameraEntity"
```

Use `-NoImport` after the project has already been imported when only processing existing analysis:

```powershell
powershell -ExecutionPolicy Bypass -File tools\ghidra_agent\Invoke-GhidraAgent.ps1 -Mode Functions -NoImport
```
