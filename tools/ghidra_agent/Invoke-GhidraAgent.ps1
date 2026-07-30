param(
    [ValidateSet("Analyze", "Functions", "Decompile")]
    [string]$Mode = "Functions",

    [string]$GhidraHome = "C:\Users\katop\Documents\ghidra_10.1.4_PUBLIC",
    [string]$ProjectDir = "C:\wiiuCode\OpenDiamond\build\ghidra",
    [string]$ProjectName = "MinecraftClient",
    [string]$RpxPath = "C:\Users\katop\Documents\code\Minecraft.Client.rpx",
    [string]$ProgramName = "Minecraft.Client.rpx",
    [string]$OutputDir = "C:\wiiuCode\OpenDiamond\build\ghidra\out",
    [string]$Function = "",
    [string]$Address = "",
    [switch]$NoImport
)

$ErrorActionPreference = "Stop"

$analyzeHeadless = Join-Path $GhidraHome "support\analyzeHeadless.bat"
$scriptDir = Join-Path $PSScriptRoot "scripts"

if (!(Test-Path $analyzeHeadless)) {
    throw "analyzeHeadless.bat was not found: $analyzeHeadless"
}

if (!(Test-Path $scriptDir)) {
    throw "Ghidra script directory was not found: $scriptDir"
}

New-Item -ItemType Directory -Force -Path $ProjectDir | Out-Null
New-Item -ItemType Directory -Force -Path $OutputDir | Out-Null

function Invoke-Headless {
    param([string[]]$Arguments)

    Write-Host "[ghidra-agent] $analyzeHeadless $($Arguments -join ' ')"
    & $analyzeHeadless @Arguments
    if ($LASTEXITCODE -ne 0) {
        throw "Ghidra headless failed with exit code $LASTEXITCODE"
    }
}

function Import-Program {
    if ($NoImport) {
        return
    }
    if (!(Test-Path $RpxPath)) {
        throw "RPX file was not found: $RpxPath"
    }

    Invoke-Headless @(
        $ProjectDir,
        $ProjectName,
        "-import", $RpxPath,
        "-overwrite"
    )
}

switch ($Mode) {
    "Analyze" {
        Import-Program
    }
    "Functions" {
        Import-Program
        $outputPath = Join-Path $OutputDir "functions.tsv"
        Invoke-Headless @(
            $ProjectDir,
            $ProjectName,
            "-process", $ProgramName,
            "-scriptPath", $scriptDir,
            "-postScript", "ExportFunctions.py", $outputPath,
            "-noanalysis"
        )
        Write-Host "[ghidra-agent] wrote $outputPath"
    }
    "Decompile" {
        Import-Program
        $target = if ($Address) { $Address } else { $Function }
        if (!$target) {
            throw "Specify -Function or -Address for Decompile mode."
        }

        $safeName = ($target -replace '[\\/:*?"<>| ]', '_')
        $outputPath = Join-Path $OutputDir ("decompile_{0}.c" -f $safeName)
        Invoke-Headless @(
            $ProjectDir,
            $ProjectName,
            "-process", $ProgramName,
            "-scriptPath", $scriptDir,
            "-postScript", "DecompileFunction.py", $target, $outputPath,
            "-noanalysis"
        )
        Write-Host "[ghidra-agent] wrote $outputPath"
    }
}
