[CmdletBinding()]
param()

Set-StrictMode -Version 2.0
$ErrorActionPreference = 'Stop'

# Resolve every path inside PowerShell.  This avoids passing a directory ending
# in a backslash through cmd.exe -> powershell.exe argument parsing.
$ProjectRoot = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
$ErrorLog = Join-Path $ProjectRoot 'build-error-latest.log'

function Write-BootstrapLog([string]$Message) {
    try {
        Add-Content -LiteralPath $ErrorLog -Encoding UTF8 -Value (
            '[{0}] {1}' -f (Get-Date -Format 'yyyy-MM-dd HH:mm:ss.fff'), $Message
        )
    } catch {}
}

try {
    if (![string]::IsNullOrWhiteSpace($env:SKSE_TOOLCHAIN_ROOT)) {
        $ToolchainRoot = [IO.Path]::GetFullPath($env:SKSE_TOOLCHAIN_ROOT)
    } else {
        # Preferred: SkyrimBuild\_toolchain sits next to this project.
        $ToolchainRoot = [IO.Path]::GetFullPath((Join-Path $ProjectRoot '..\_toolchain'))
        if (!(Test-Path -LiteralPath $ToolchainRoot -PathType Container)) {
            $ToolchainRoot = [IO.Path]::GetFullPath((Join-Path $env:USERPROFILE 'SkyrimBuild\_toolchain'))
        }
    }

    $Builder = Join-Path $ToolchainRoot 'SKSEBuildStandard\Build-SKSE-Mod.ps1'
    Write-BootstrapLog ('PowerShell bootstrap project: ' + $ProjectRoot)
    Write-BootstrapLog ('PowerShell bootstrap toolchain: ' + $ToolchainRoot)
    Write-BootstrapLog ('PowerShell bootstrap builder: ' + $Builder)

    if (!(Test-Path -LiteralPath $ToolchainRoot -PathType Container)) {
        throw ('Toolchain directory not found: ' + $ToolchainRoot)
    }
    if (!(Test-Path -LiteralPath $Builder -PathType Leaf)) {
        throw ('Central builder not found: ' + $Builder)
    }
    if (!(Test-Path -LiteralPath (Join-Path $ProjectRoot 'skse-build.json') -PathType Leaf)) {
        throw ('Project build config not found: ' + (Join-Path $ProjectRoot 'skse-build.json'))
    }

    $env:SKSE_TOOLCHAIN_ROOT = $ToolchainRoot

    # Invoke the central script as a PowerShell script, not through another
    # cmd.exe/native argument boundary.  Parse/start errors are catchable here.
    Push-Location $ProjectRoot
    try {
        & $Builder -ProjectRoot $ProjectRoot
        $rc = $LASTEXITCODE
    } finally {
        Pop-Location
    }

    if ($null -eq $rc) { $rc = 0 }
    if ($rc -ne 0) {
        Write-BootstrapLog ('Central builder returned exit code ' + $rc)
        exit $rc
    }
    exit 0
}
catch {
    Write-BootstrapLog ('BOOTSTRAP ERROR: ' + $_.Exception.Message)
    if ($_.InvocationInfo -and $_.InvocationInfo.PositionMessage) {
        Write-BootstrapLog ('POSITION: ' + ($_.InvocationInfo.PositionMessage -replace "`r?`n", ' '))
    }
    if ($_.ScriptStackTrace) {
        Write-BootstrapLog ('STACK: ' + ($_.ScriptStackTrace -replace "`r?`n", ' | '))
    }
    Write-Host ''
    Write-Host 'BUILD FAILED DURING POWERSHELL BOOTSTRAP'
    Write-Host ('Upload this file: ' + $ErrorLog)
    exit 1
}
