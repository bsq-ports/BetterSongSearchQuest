#!/usr/bin/env pwsh
Param(
    [String] $qmodname = "",

    [Parameter(Mandatory = $false)]
    [Switch] $clean,

    [Parameter(Mandatory = $false)]
    [Switch]$release,

    [Parameter(Mandatory = $false)]
    [Switch] $help
)

$ErrorActionPreference = "Stop"
if ($help -eq $true) {
    Write-Output "`"BuildQmod <qmodName>`" - Copiles your mod into a `".so`" or a `".a`" library"
    Write-Output "`n-- Parameters --`n"
    Write-Output "qmodName `t The file name of your qmod"

    Write-Output "`n-- Arguments --`n"

    Write-Output "-Clean `t`t Performs a clean build on both your library and the qmod"

    exit
}

if ($qmodName -eq "") {
    Write-Output "Give a proper qmod name and try again"
    exit
}

& $PSScriptRoot/build.ps1 -clean:$clean -release:$release

if ($LASTEXITCODE -ne 0) {
    Write-Output "Failed to build, exiting..."
    exit $LASTEXITCODE
}

& qpm2 qmod manifest

if ($LASTEXITCODE -ne 0) {
    Write-Output "Failed to generate mod.json, exiting..."
    exit $LASTEXITCODE
}

# QPM2 currently discards these extension fields when serializing a manifest.
$template = Get-Content ./mod.template.json -Raw | ConvertFrom-Json -AsHashtable
$manifest = Get-Content ./mod.json -Raw | ConvertFrom-Json -AsHashtable
foreach ($field in 'ai', 'funding') {
    $manifest[$field] = $template[$field]
}
$modJsonRaw = $manifest | ConvertTo-Json -Depth 20
$modJsonRaw | Set-Content ./mod.json -Encoding utf8NoBOM

Write-Output "Validating mod.json..."
$schemaUrl = "https://raw.githubusercontent.com/Lauriethefish/QuestPatcher.QMod/main/QuestPatcher.QMod/Resources/qmod.schema.json"
if (!($modJsonRaw | Test-Json -Schema (Invoke-WebRequest $schemaUrl).Content)) {
    exit 1
}

$files = @('./mod.json', $manifest.coverImage)
foreach ($file in $manifest.modFiles + $manifest.lateModFiles + $manifest.libraryFiles) {
    $files += if (Test-Path "./build/$file") { "./build/$file" } else { "./extern/libs/$file" }
}
Compress-Archive -LiteralPath $files -DestinationPath "$qmodName.zip" -Force
Move-Item -LiteralPath "$qmodName.zip" -Destination "$qmodName.qmod" -Force
