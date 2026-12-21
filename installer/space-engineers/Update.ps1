param([switch]$Rollback,[switch]$Check)
$ErrorActionPreference='Stop'
$dir=Join-Path $env:ProgramW6432 'metasequoiaime\server'
$backup=Join-Path $dir 'backup-before-first-words-0111'
$original=@{
 'MetasequoiaImeServer.exe'='448264BABB98ECEB916094239A7613C3354BADE6E6897E2C7B9E6FC6606913D3'
 'MetasequoiaImeSettings.exe'='3A8ED0B912E2D468E9C10BF8F38146CB4E86748D98271AB9E43803D74AC85E65'
}
$preview=@{
 'MetasequoiaImeServer.exe'='2A2B2455FA7D3CF672C3E489F08A22768EF492C6248C1713EE7ACFFFC0C778DA'
 'MetasequoiaImeSettings.exe'='698E8AD94EA259CC2D9615C4BEAD4CAB46975770E16AB87BA1D957BA8AEBDA85'
}
$updated=@{}
foreach($file in $original.Keys){
 $updated[$file]=(Get-Content -LiteralPath (Join-Path $PSScriptRoot ($file+'.sha256')) -Raw).Trim()
 if($updated[$file] -notmatch '^[0-9A-F]{64}$'){throw 'Bad hash manifest'}
}
function Assert-FileDigest($path,$expected){
 if((Get-FileHash -Algorithm SHA256 -LiteralPath $path).Hash -ne $expected){throw "Unexpected version: $path"}
}
$names=@('MetasequoiaImeSettings.exe','MetasequoiaImeServer.exe')
$source=$PSScriptRoot
$want=$updated
$prior=@{}
if($Rollback){$source=$backup;$want=$original}
foreach($name in $names){
 Assert-FileDigest (Join-Path $source $name) $want[$name]
 $hash=(Get-FileHash -LiteralPath (Join-Path $dir $name)).Hash
 $prior[$name]=$hash
 if($hash -notin @($original[$name],$updated[$name],$preview[$name])){throw "Unsupported build: $name"}
 if($hash -ne $original[$name] -or (Test-Path -LiteralPath (Join-Path $backup $name))){
  Assert-FileDigest (Join-Path $backup $name) $original[$name]
 }
}
if($Check){Write-Output 'Package and installation hash checks passed';return}
if(!([Security.Principal.WindowsPrincipal][Security.Principal.WindowsIdentity]::GetCurrent()).IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)){throw 'Administrator required'}
foreach($folder in @((Split-Path $dir),$dir,$backup)){
 if((Test-Path -LiteralPath $folder) -and ((Get-Item -LiteralPath $folder).Attributes -band [IO.FileAttributes]::ReparsePoint)){throw 'Unexpected link'}
}
[IO.Directory]::CreateDirectory($backup) | Out-Null
$pending=@{}
$previous=@{}
$done=@()
try{
 foreach($name in $names){
  $target=Join-Path $dir $name
  $saved=Join-Path $backup $name
  if(!(Test-Path -LiteralPath $saved)){[IO.File]::Copy($target,$saved)}
  Assert-FileDigest $saved $original[$name]
  if((Get-FileHash -LiteralPath $target).Hash -eq $want[$name]){continue}
  Assert-FileDigest $target $prior[$name]
  $pending[$name]=Join-Path $dir ([IO.Path]::GetRandomFileName())
  $previous[$name]=Join-Path $dir ([IO.Path]::GetRandomFileName())
  [IO.File]::Copy((Join-Path $source $name),$pending[$name])
  Assert-FileDigest $pending[$name] $want[$name]
 }
 if(!$pending.Count){return}
 Add-Type -TypeDefinition @"
using System;
using System.Runtime.InteropServices;
public static class MsimeStop {
 [DllImport("user32.dll",CharSet=CharSet.Unicode)] public static extern IntPtr FindWindow(string name,string title);
 [DllImport("user32.dll")] public static extern bool PostMessage(IntPtr hwnd,uint msg,IntPtr w,IntPtr l);
 [DllImport("user32.dll")] public static extern uint GetWindowThreadProcessId(IntPtr hwnd,out uint id);
}
"@
 foreach($app in 'MetasequoiaImeWatchdog','MetasequoiaImeSettings','MetasequoiaImeServer'){
  foreach($proc in @(Get-Process -Name $app -ErrorAction SilentlyContinue)){
   if($proc.Path -ne (Join-Path $dir "$app.exe")){throw "Unexpected active program: $app"}
   if($app -ne 'MetasequoiaImeWatchdog'){
    $hwnd=[MsimeStop]::FindWindow('metasequoiaime_windows','metaseuqoiaimecandwnd')
    $msg=16
    if($app -eq 'MetasequoiaImeSettings'){$hwnd=[MsimeStop]::FindWindow('MetasequoiaImeSettingsWindow',$null);$msg=0x8005}
    [uint32]$ownerId=0
    [void][MsimeStop]::GetWindowThreadProcessId($hwnd,[ref]$ownerId)
    if($ownerId -eq $proc.Id){
     [void][MsimeStop]::PostMessage($hwnd,$msg,[IntPtr]::Zero,[IntPtr]::Zero)
     if($proc.WaitForExit(3500)){continue}
    }
   }
   if(!$proc.HasExited){$proc.Kill();if(!$proc.WaitForExit(3000)){throw "Failed to stop $app"}}
  }
 }
 foreach($name in $names){
  if(!$pending.ContainsKey($name)){continue}
  $target=Join-Path $dir $name
  [IO.File]::Replace($pending[$name],$target,$previous[$name])
  $done+=$name
  Assert-FileDigest $target $want[$name]
 }
}catch{
 foreach($name in $done){[IO.File]::Replace($previous[$name],(Join-Path $dir $name),$pending[$name])}
 throw
}finally{
 foreach($tmp in $pending.Values){if([IO.File]::Exists($tmp)){[IO.File]::Delete($tmp)}}
}
foreach($tmp in $previous.Values){if([IO.File]::Exists($tmp)){[IO.File]::Delete($tmp)}}
