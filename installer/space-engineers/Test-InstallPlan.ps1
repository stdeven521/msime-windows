$ErrorActionPreference='Stop'
. (Join-Path $PSScriptRoot 'Install-Plan.ps1')
$common=@{OriginalPath='base.dll';CompatiblePaths=@('base.dll','r7.dll')}
$cases=@(
 @('clean','',$false,$false,$false,'InstallBase'),
 @('stale registration','base.dll',$false,$false,$false,'InstallBase'),
 @('missing Server','base.dll',$true,$true,$false,'InstallBase'),
 @('valid base','base.dll',$true,$true,$true,'ApplyPatch'),
 @('repeat r7','r7.dll',$true,$true,$true,'ApplyPatch'),
 @('newer version','newer.dll',$true,$true,$true,'Reject'),
 @('corrupt base','base.dll',$true,$false,$true,'Reject'))
foreach($c in $cases){$got=try{Get-InstallPlan @common -RegisteredPath $c[1] -OriginalExists $c[2] -OriginalValid $c[3] -ServerExists $c[4]}catch{'Reject'}; if($got -ne $c[5]){throw "Failed $($c[0]): $got"};"PASS $($c[0]): $got"}
