param([switch]$Rollback)
$ErrorActionPreference = 'Stop'
$identity = [Security.Principal.WindowsIdentity]::GetCurrent()
$principal = [Security.Principal.WindowsPrincipal]::new($identity)
if (-not $principal.IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)) {
    throw 'Run the setup executable to request elevation.'
}
if (Get-Process SpaceEngineers -ErrorAction SilentlyContinue) { throw 'Save and exit Space Engineers first.' }
$original = "$env:windir\System32\IME\MetasequoiaIME\msime_v0.11.1.1\MetasequoiaImeTsf.dll"
$destinationDir = "$env:windir\System32\IME\MetasequoiaIME\msime_v0.11.1-se-diag-r7"
$destination = Join-Path $destinationDir 'MetasequoiaImeTsf.dll'
$key = 'HKLM:\SOFTWARE\Classes\CLSID\{E3062E9A-D834-4637-8958-ED8CFA427D01}\InprocServer32'
$current = (Get-Item -LiteralPath $key).GetValue('')
if ($current -notin @($original,$destination,"$env:windir\System32\IME\MetasequoiaIME\msime_v0.11.1-se-diag-r6\MetasequoiaImeTsf.dll","$env:windir\System32\IME\MetasequoiaIME\msime_v0.11.1-se-diag-r5\MetasequoiaImeTsf.dll","$env:windir\System32\IME\MetasequoiaIME\msime_v0.11.1-se-diag-r4\MetasequoiaImeTsf.dll","$env:windir\System32\IME\MetasequoiaIME\msime_v0.11.1-se-diag-r3\MetasequoiaImeTsf.dll","$env:windir\System32\IME\MetasequoiaIME\msime_v0.11.1-se-diag-r2\MetasequoiaImeTsf.dll","$env:windir\System32\IME\MetasequoiaIME\msime_v0.11.1-se-diag-r1\MetasequoiaImeTsf.dll")) { throw "Unexpected registered DLL: $current. No changes made." }
if ((Get-FileHash -LiteralPath $original).Hash -ne '1DBAE2537D61EF7A401CA80EFA842BF3541D8B8FC5B2675CB0EE800633D369C0') {
    throw 'Original DLL changed since backup. No changes made.'
}
$debugKey = 'HKCU:\Software\Metasequoia\Debug'
if ($Rollback) {
    $marker = Join-Path $destinationDir 'early-game-trace.enabled'
    if (Test-Path -LiteralPath $marker) { Remove-Item -LiteralPath $marker }
    Set-Item -LiteralPath $key -Value $original
    if (Test-Path -LiteralPath $debugKey) { Set-ItemProperty -LiteralPath $debugKey -Name EarlyGameTrace -Type DWord -Value 0 }
    'Restored original x64 COM path; diagnostics disabled. Restart tested applications.' | Set-Content (Join-Path $PSScriptRoot 'install-result.txt')
} else {
    $source = Join-Path $PSScriptRoot 'MetasequoiaImeTsf.dll'
    if ((Get-Item -LiteralPath $source).VersionInfo.FileVersion -ne '0.11.1.9007') { throw 'Wrong diagnostic version.' }
    $sourceHash = (Get-FileHash -LiteralPath $source).Hash
    $expectedHash = (Get-Content (Join-Path $PSScriptRoot 'dll-sha256.txt')).Trim()
    if ($sourceHash -ne $expectedHash) { throw 'Diagnostic payload hash mismatch.' }
    New-Item -ItemType Directory -Force -Path $destinationDir | Out-Null
    if (-not (Test-Path -LiteralPath $destination) -or (Get-FileHash -LiteralPath $destination).Hash -ne $sourceHash) { Copy-Item -LiteralPath $source -Destination $destination -Force }
    if ((Get-FileHash -LiteralPath $destination).Hash -ne $sourceHash) { throw 'Installed hash mismatch.' }
    New-Item -Path $debugKey -Force | Out-Null
    Set-ItemProperty -LiteralPath $debugKey -Name EarlyGameTrace -Type DWord -Value 0
    $marker = Join-Path $destinationDir 'early-game-trace.enabled'
    if (Test-Path -LiteralPath $marker) { Remove-Item -LiteralPath $marker }
    Set-Item -LiteralPath $key -Value $destination
    "Installed $destination`r`nSHA256=$sourceHash`r`nOriginal=$original" | Set-Content (Join-Path $PSScriptRoot 'install-result.txt')
}
