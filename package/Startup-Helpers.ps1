# Log reads are bounded and shared with the renderer writer. No game files are changed.
function Get-VRSessionLog {
 param([string]$Path,[int]$ProcessId,[datetime]$ProcessStartUtc)
 if(-not(Test-Path -LiteralPath $Path -PathType Leaf)){return $null}
 $file=Get-Item -LiteralPath $Path
 if($file.LastWriteTimeUtc -lt $ProcessStartUtc){return $null}
 $stream=$null
 try {
  $stream=[IO.File]::Open($Path,[IO.FileMode]::Open,[IO.FileAccess]::Read,[IO.FileShare]::ReadWrite)
  $headerBytes=New-Object byte[] 2048
  $headerCount=$stream.Read($headerBytes,0,$headerBytes.Length)
  $header=[Text.Encoding]::UTF8.GetString($headerBytes,0,$headerCount)
  if($header -notmatch ('\bPID='+[regex]::Escape([string]$ProcessId)+'\b')){return $null}
  [void]$stream.Seek([Math]::Max(0,$stream.Length-65536),[IO.SeekOrigin]::Begin)
  $tailBytes=New-Object byte[] 65536
  $tailCount=$stream.Read($tailBytes,0,$tailBytes.Length)
  $tail=[Text.Encoding]::UTF8.GetString($tailBytes,0,$tailCount)
  [pscustomobject]@{Text=$tail;SceneReady=($tail -match 'cameraValid=1 OpenGLContext=1');VRReady=($tail -match 'OpenVR initialized; experimental stereo enabled|VRInitialized=1')}
 } catch [IO.IOException] {return $null}
 finally {if($null -ne $stream){$stream.Dispose()}}
}
function Find-SteamVRStartup {
 param([string]$RegistryPath=(Join-Path $env:LOCALAPPDATA 'openvr\openvrpaths.vrpath'))
 if(Test-Path -LiteralPath $RegistryPath){
  try {
   foreach($candidate in (Get-Content -LiteralPath $RegistryPath -Raw | ConvertFrom-Json).runtime){
    $startup=Join-Path $candidate 'bin\win64\vrstartup.exe'
    if(Test-Path -LiteralPath $startup -PathType Leaf){return $startup}
   }
  } catch {Write-Warning 'Could not read the SteamVR runtime location; the Steam launch link will be used.'}
 }
 return $null
}
