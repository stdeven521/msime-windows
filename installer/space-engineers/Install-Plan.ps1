function Get-InstallPlan {
    param([string]$RegisteredPath, [bool]$OriginalExists, [bool]$OriginalValid,
          [bool]$ServerExists, [string]$OriginalPath, [string[]]$CompatiblePaths)
    if ($RegisteredPath -and $RegisteredPath -notin $CompatiblePaths) {
        throw 'Detected another IME version. Refusing to downgrade or overwrite its registration.'
    }
    if ($OriginalExists -and -not $OriginalValid) {
        throw 'The original DLL does not match v0.11.1. Refusing to overwrite it.'
    }
    if (-not $OriginalExists -or -not $ServerExists -or -not $RegisteredPath) { return 'InstallBase' }
    return 'ApplyPatch'
}
