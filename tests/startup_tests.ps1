$ErrorActionPreference='Stop'
$root=Split-Path $PSScriptRoot -Parent
. (Join-Path $root 'package/Startup-Helpers.ps1')
$fixtureRoot=Join-Path $root ('build/tests/startup-'+[guid]::NewGuid())
New-Item -ItemType Directory -Path $fixtureRoot -Force | Out-Null
$path=Join-Path $fixtureRoot 'bridge.log'
$start=[datetime]::UtcNow.AddMinutes(-1)
$count=0
function Assert([bool]$condition,[string]$message){if(-not $condition){throw $message};$script:count++}
Assert ($null -eq (Get-VRSessionLog -Path $path -ProcessId 123 -ProcessStartUtc $start)) 'Missing log must not qualify'
[IO.File]::WriteAllText($path,"100 PID=123 r7.34`n101 Render callback 1 cameraValid=1 OpenGLContext=1`n")
$snapshot=Get-VRSessionLog -Path $path -ProcessId 123 -ProcessStartUtc $start
Assert ($snapshot.SceneReady -and -not $snapshot.VRReady) 'A valid scene must not imply headset initialization'
Assert ($null -eq (Get-VRSessionLog -Path $path -ProcessId 12 -ProcessStartUtc $start)) 'PID prefix must not match another process'
Assert ($null -eq (Get-VRSessionLog -Path $path -ProcessId 124 -ProcessStartUtc $start)) 'Different process log must not qualify'
Assert ($null -eq (Get-VRSessionLog -Path $path -ProcessId 123 -ProcessStartUtc ([datetime]::UtcNow.AddMinutes(1)))) 'Stale file timestamp must not qualify'
[IO.File]::WriteAllText($path,"100 r7.34`n101 Render callback 1 cameraValid=1 OpenGLContext=1`n")
Assert ($null -eq (Get-VRSessionLog -Path $path -ProcessId 123 -ProcessStartUtc $start)) 'Legacy log without process marker must not qualify'
[IO.File]::WriteAllText($path,"100 PID=123 r7.34`n101 Render callback 1 cameraValid=1 OpenGLContext=0`n")
Assert (-not (Get-VRSessionLog -Path $path -ProcessId 123 -ProcessStartUtc $start).SceneReady) 'Non-OpenGL scene must not qualify'
[IO.File]::WriteAllText($path,"100 PID=123 r7.34`n"+('x'*100000)+"`n101 Render callback 1 cameraValid=1 OpenGLContext=1`n102 OpenVR initialized; experimental stereo enabled`n")
$snapshot=Get-VRSessionLog -Path $path -ProcessId 123 -ProcessStartUtc $start
Assert ($snapshot.SceneReady -and $snapshot.VRReady) 'Large log must retain readiness from tail and identity from header'
Assert ($snapshot.Text.Length -le 65536) 'Tail read must remain bounded'
[IO.File]::WriteAllText($path,"100 PID=123 r7.34`n101 Render callback 240 cameraValid=1 OpenGLContext=1 VRInitialized=1`n")
Assert ((Get-VRSessionLog -Path $path -ProcessId 123 -ProcessStartUtc $start).VRReady) 'Repeated enable must recognize current VR state heartbeat'
Assert ($null -eq (Find-SteamVRStartup -RegistryPath (Join-Path $fixtureRoot 'missing.json'))) 'Missing runtime registry must fall back to Steam URL'
$runtime=Join-Path $fixtureRoot 'Steam VR'
New-Item -ItemType Directory -Path (Join-Path $runtime 'bin/win64') -Force | Out-Null
[IO.File]::WriteAllText((Join-Path $runtime 'bin/win64/vrstartup.exe'),'fixture only, never executed')
$registry=Join-Path $fixtureRoot 'openvrpaths.vrpath'
@{runtime=@((Join-Path $fixtureRoot 'absent'),$runtime)} | ConvertTo-Json | Set-Content -LiteralPath $registry
Assert ((Find-SteamVRStartup -RegistryPath $registry) -eq (Join-Path $runtime 'bin/win64/vrstartup.exe')) 'Runtime discovery must choose an existing entry and support spaces'
$launcher=Get-Content -LiteralPath (Join-Path $root 'package/Enable-VR.ps1') -Raw
Assert ($launcher -notmatch 'CloseMainWindow|Stop-Process|taskkill') 'Launcher must not disconnect running SteamVR clients'
foreach($script in Get-ChildItem -LiteralPath (Join-Path $root 'package') -Filter '*.ps1'){
 $parseErrors=$null;$tokens=$null
 [void][Management.Automation.Language.Parser]::ParseFile($script.FullName,[ref]$tokens,[ref]$parseErrors)
 Assert ($parseErrors.Count -eq 0) ('PowerShell syntax: '+$script.Name)
}
Write-Host "$count startup/log/PowerShell checks passed. No game or headset process was started."
