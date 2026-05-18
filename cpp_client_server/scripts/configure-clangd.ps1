$ErrorActionPreference = 'Stop'

Set-StrictMode -Version Latest

function Get-VsInstallPath {
    $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
    if (Test-Path $vswhere) {
        $installPath = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        if ($LASTEXITCODE -eq 0 -and $installPath) {
            return $installPath.Trim()
        }
    }

    $root = 'C:\Program Files\Microsoft Visual Studio\2022'
    if (-not (Test-Path $root)) {
        throw 'Visual Studio 2022 installation not found.'
    }

    $candidate = Get-ChildItem -Path $root -Directory |
        Sort-Object Name |
        Select-Object -Last 1
    if (-not $candidate) {
        throw 'Visual Studio 2022 installation not found.'
    }

    return $candidate.FullName
}

$projectRoot = Split-Path -Parent $PSScriptRoot
$buildDir = Join-Path $projectRoot 'build-clangd'
$vsInstallPath = Get-VsInstallPath
$vsDevCmd = Join-Path $vsInstallPath 'Common7\Tools\VsDevCmd.bat'
$cmake = Join-Path $vsInstallPath 'Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe'
$ninja = Join-Path $vsInstallPath 'Common7\IDE\CommonExtensions\Microsoft\CMake\Ninja\ninja.exe'

foreach ($path in @($vsDevCmd, $cmake, $ninja)) {
    if (-not (Test-Path $path)) {
        throw "Required Visual Studio tool not found: $path"
    }
}

if (Test-Path $buildDir) {
    Remove-Item $buildDir -Recurse -Force
}

$tempScript = Join-Path $env:TEMP ("configure-clangd-" + [Guid]::NewGuid().ToString() + '.cmd')
$cmdBody = @"
@echo off
call "$vsDevCmd" -arch=x64 -host_arch=x64
if errorlevel 1 exit /b %errorlevel%
"$cmake" -S "$projectRoot" -B "$buildDir" -G Ninja -DCMAKE_MAKE_PROGRAM="$ninja" -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
"@

Set-Content -Path $tempScript -Value $cmdBody -Encoding Ascii

try {
    & cmd.exe /c $tempScript
    if ($LASTEXITCODE -ne 0) {
        exit $LASTEXITCODE
    }
}
finally {
    Remove-Item $tempScript -ErrorAction SilentlyContinue
}

$compileCommands = Join-Path $buildDir 'compile_commands.json'
if (-not (Test-Path $compileCommands)) {
    throw "clangd compile database was not generated at $compileCommands"
}

Write-Host "Generated $compileCommands"