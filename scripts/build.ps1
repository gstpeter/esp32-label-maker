# ESP32 Label Maker — Docker build helper
param(
    [ValidateSet("build", "dev", "shell")]
    [string]$Action = "build"
)

$ErrorActionPreference = "Stop"
$ProjectRoot = Split-Path -Parent $PSScriptRoot
$ComposeFile = Join-Path $ProjectRoot "docker\docker-compose.yml"

Push-Location $ProjectRoot
try {
    switch ($Action) {
        "build" {
            docker compose -f $ComposeFile run --rm build
        }
        "dev" {
            docker compose -f $ComposeFile run --rm dev
        }
        "shell" {
            docker compose -f $ComposeFile run --rm dev
        }
    }
} finally {
    Pop-Location
}
