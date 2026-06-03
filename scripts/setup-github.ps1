# Create GitHub repo and push (requires: gh auth login)
param(
    [string]$RepoName = "esp32-label-maker",
    [ValidateSet("public", "private")]
    [string]$Visibility = "public"
)

$ErrorActionPreference = "Stop"
$ProjectRoot = Split-Path -Parent $PSScriptRoot

Push-Location $ProjectRoot
try {
    gh auth status
    if (-not (git remote get-url origin 2>$null)) {
        gh repo create $RepoName --$Visibility --source=. --remote=origin --push
    } else {
        git push -u origin main
    }
    Write-Host "Repository ready: $(gh repo view --json url -q .url)"
} catch {
    Write-Host "Run 'gh auth login' first, then re-run: .\scripts\setup-github.ps1"
    exit 1
} finally {
    Pop-Location
}
