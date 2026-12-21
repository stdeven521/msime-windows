param([switch]$Rollback)
$ErrorActionPreference = 'Stop'
try {
    if (-not [Environment]::Is64BitProcess) { throw 'Run the x64 setup on x64 Windows.' }
    if (Get-Process SpaceEngineers -ErrorAction SilentlyContinue) { throw 'Please save and exit Space Engineers before installation.' }
    . (Join-Path $PSScriptRoot 'Install-Plan.ps1')
    $original = Join-Path $env:windir 'System32\IME\MetasequoiaIME\msime_v0.11.1.1\MetasequoiaImeTsf.dll'
    $destination = Join-Path $env:windir 'System32\IME\MetasequoiaIME\msime_v0.11.1-se-diag-r7\MetasequoiaImeTsf.dll'
    $compatible = @($original,$destination)
    foreach ($r in 1..6) { $compatible += Join-Path $env:windir "System32\IME\MetasequoiaIME\msime_v0.11.1-se-diag-r$r\MetasequoiaImeTsf.dll" }
    $key = 'HKLM:\SOFTWARE\Classes\CLSID\{E3062E9A-D834-4637-8958-ED8CFA427D01}\InprocServer32'
    $current = if(Test-Path -LiteralPath $key) { (Get-Item -LiteralPath $key).GetValue('') } else { '' }
    $exists = Test-Path -LiteralPath $original
    $valid = $exists -and (Get-FileHash -LiteralPath $original).Hash -eq '1DBAE2537D61EF7A401CA80EFA842BF3541D8B8FC5B2675CB0EE800633D369C0'
    $server = Join-Path $env:ProgramFiles 'metasequoiaime\server\MetasequoiaImeServer.exe'
    Write-Host '[1/4] Checking installed files and registration...'
    $plan = Get-InstallPlan -RegisteredPath $current -OriginalExists $exists -OriginalValid $valid -ServerExists (Test-Path -LiteralPath $server) -OriginalPath $original -CompatiblePaths $compatible
    if ($Rollback) {
        if (-not $valid -or -not $current) { throw 'Original DLL or registration missing; rollback cannot be performed.' }
    } elseif ($plan -eq 'InstallBase') {
        Write-Host '[2/4] Opening the bundled full v0.11.1 installer. Complete its wizard; this program will continue automatically.'
        $base = Join-Path $PSScriptRoot 'MetasequoiaIME_Setup_v0.11.1.exe'
        if ((Get-FileHash -LiteralPath $base).Hash -ne '321B09FAB2C86C1072AE35E56158D8616698AF2416A8A0FFBED6DAFECB6F2A38') { throw 'Base installer hash mismatch.' }
        if ((Get-AuthenticodeSignature -LiteralPath $base).Status -ne 'Valid') { throw 'Cannot validate upstream installer signature.' }
        $process = Start-Process -FilePath $base -ArgumentList '/NORESTART' -Wait -PassThru
        if ($process.ExitCode -ne 0) { throw "Base installation was cancelled, failed or requires restart (exit $($process.ExitCode)). Patch was NOT applied. Restart if requested and run this setup again." }
        if (-not (Test-Path -LiteralPath $server)) { throw 'Base setup did not install the Server. Patch was NOT applied.' }
    } else { Write-Host '[2/4] Exact base installation found. No separate download is required.' }
    $update = Join-Path $PSScriptRoot 'Update.ps1'
    & $update -Check -Rollback:$Rollback
    $before = (Get-Item -LiteralPath $key).GetValue('')
    Write-Host '[3/4] Verifying and applying the tested r7 DLL...'
    & (Join-Path $PSScriptRoot 'Apply-R7.ps1') -Rollback:$Rollback
    $expected = if($Rollback) {$original} else {$destination}
    if ((Get-Item -LiteralPath $key).GetValue('') -ne $expected) { throw 'Post-install registration verification failed.' }
    $expectedHash = if($Rollback) {'1DBAE2537D61EF7A401CA80EFA842BF3541D8B8FC5B2675CB0EE800633D369C0'} else {'CDF00F9C00805835758F4F7F9D598B25A2C9D0C966A21A23EE8F2A4B9098026D'}
    if ((Get-FileHash -LiteralPath $expected).Hash -ne $expectedHash) { throw 'Post-install DLL hash verification failed.' }
    Write-Host '[4/4] Checking and updating the Server and Settings...'
    & $update -Rollback:$Rollback
    Write-Host 'Completed. Restart input applications.'
    exit 0
} catch {
    $message = $_.Exception.Message
    if ($before -and $before -in $compatible -and (Test-Path -LiteralPath $before)) {
        $now = (Get-Item -LiteralPath $key).GetValue('')
        if ($now -in @($original,$destination) -and $now -ne $before) {
            Set-Item -LiteralPath $key -Value $before
        }
    }
    $message | Set-Content -LiteralPath (Join-Path $PSScriptRoot 'failure.txt') -Encoding UTF8
    Write-Host $message -ForegroundColor Red
    exit 1
}
