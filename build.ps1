param(
    [switch]$Test,
    [switch]$Run
)

$ErrorActionPreference = "Stop"

if (-not (Get-Command gcc -ErrorAction SilentlyContinue)) {
    Write-Error "GCC was not found. Install GCC and add it to your PATH."
    exit 1
}

Push-Location $PSScriptRoot
try {
    New-Item -ItemType Directory -Force -Path ".\bin" | Out-Null

    $compilerFlags = @(
        "-std=c11",
        "-Wall",
        "-Wextra",
        "-Wpedantic",
        "-Iinclude"
    )
    $appSources = @(Get-ChildItem ".\src" -Filter "*.c" |
        Sort-Object Name |
        ForEach-Object { $_.FullName })

    & gcc @compilerFlags @appSources -o ".\bin\bus_system.exe"
    if ($LASTEXITCODE -ne 0) {
        exit $LASTEXITCODE
    }

    if ($Test) {
        $testSources = @(
            ".\tests\test_bus.c",
            ".\src\bus.c",
            ".\src\reservation.c"
        )
        & gcc @compilerFlags @testSources -o ".\bin\test_bus.exe"
        if ($LASTEXITCODE -ne 0) {
            exit $LASTEXITCODE
        }

        & ".\bin\test_bus.exe"
        if ($LASTEXITCODE -ne 0) {
            exit $LASTEXITCODE
        }
    }

    if ($Run) {
        & ".\bin\bus_system.exe"
        exit $LASTEXITCODE
    }

    Write-Output "Build successful: bin\bus_system.exe"
}
finally {
    Pop-Location
}
